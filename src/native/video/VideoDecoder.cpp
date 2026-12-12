#include "native/video/VideoDecoder.hpp"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/imgutils.h>
#include <libswscale/swscale.h>
}

#include <chrono>
#include <cstring>

namespace thkkd {

struct VideoStream::FfmpegCtx {
    AVFormatContext* fmt = nullptr;
    AVCodecContext* dec = nullptr;
    SwsContext* sws = nullptr;
    AVPacket* pkt = nullptr;
    AVFrame* frame = nullptr;
    int video_stream = -1;
    AVRational time_base{1, 1000};
    double default_frame_sec = 1.0 / 30.0;
    int w = 0;
    int h = 0;

    ~FfmpegCtx() { reset(); }

    void reset() {
        if (sws) { sws_freeContext(sws); sws = nullptr; }
        if (frame) { av_frame_free(&frame); }
        if (pkt) { av_packet_free(&pkt); }
        if (dec) { avcodec_free_context(&dec); }
        if (fmt) { avformat_close_input(&fmt); }
        video_stream = -1;
        w = h = 0;
    }
};

VideoStream::VideoStream() : ff_(std::make_unique<FfmpegCtx>()) {}
VideoStream::~VideoStream() { close(); }

bool VideoStream::open(const std::string& path) {
    close();
    path_ = path;

    if (avformat_open_input(&ff_->fmt, path_.c_str(), nullptr, nullptr) < 0) {
        ff_->reset();
        return false;
    }
    if (avformat_find_stream_info(ff_->fmt, nullptr) < 0) {
        ff_->reset();
        return false;
    }
    const AVCodec* codec = nullptr;
    int idx = av_find_best_stream(ff_->fmt, AVMEDIA_TYPE_VIDEO, -1, -1, &codec, 0);
    if (idx < 0 || !codec) {
        ff_->reset();
        return false;
    }
    ff_->video_stream = idx;
    AVStream* st = ff_->fmt->streams[idx];
    ff_->time_base = st->time_base;
    if (st->avg_frame_rate.num > 0 && st->avg_frame_rate.den > 0) {
        ff_->default_frame_sec = av_q2d(av_inv_q(st->avg_frame_rate));
    } else if (st->r_frame_rate.num > 0 && st->r_frame_rate.den > 0) {
        ff_->default_frame_sec = av_q2d(av_inv_q(st->r_frame_rate));
    }

    ff_->dec = avcodec_alloc_context3(codec);
    if (!ff_->dec || avcodec_parameters_to_context(ff_->dec, st->codecpar) < 0 ||
        avcodec_open2(ff_->dec, codec, nullptr) < 0) {
        ff_->reset();
        return false;
    }

    ff_->w = ff_->dec->width;
    ff_->h = ff_->dec->height;
    if (ff_->w <= 0 || ff_->h <= 0) {
        ff_->reset();
        return false;
    }
    ff_->sws = sws_getContext(ff_->w, ff_->h, ff_->dec->pix_fmt,
                              ff_->w, ff_->h, AV_PIX_FMT_RGBA,
                              SWS_BILINEAR, nullptr, nullptr, nullptr);
    ff_->pkt = av_packet_alloc();
    ff_->frame = av_frame_alloc();
    if (!ff_->sws || !ff_->pkt || !ff_->frame) {
        ff_->reset();
        return false;
    }

    width_.store(ff_->w, std::memory_order_release);
    height_.store(ff_->h, std::memory_order_release);
    stop_.store(false, std::memory_order_release);
    playing_.store(false, std::memory_order_release);
    consumed_serial_ = 0;
    frame_serial_ = 0;

    // Decode first frame immediately on worker launch via seek_req_ms_ = 0 or initial decode.
    {
        std::lock_guard<std::mutex> lk(mu_);
        has_seek_req_ = true;
        seek_req_ms_ = 0;
    }
    thread_ = std::thread(&VideoStream::worker_loop, this);
    return true;
}

void VideoStream::close() {
    stop_.store(true, std::memory_order_release);
    cv_.notify_all();
    if (thread_.joinable()) {
        thread_.join();
    }
    ff_->reset();
}

void VideoStream::play(bool loop) {
    loop_.store(loop, std::memory_order_release);
    playing_.store(true, std::memory_order_release);
    {
        std::lock_guard<std::mutex> lk(mu_);
        playback_state_changed_ = true;
    }
    cv_.notify_all();
}

void VideoStream::pause() {
    playing_.store(false, std::memory_order_release);
    {
        std::lock_guard<std::mutex> lk(mu_);
        playback_state_changed_ = true;
    }
    cv_.notify_all();
}

void VideoStream::seek_ms(std::uint32_t ms) {
    {
        std::lock_guard<std::mutex> lk(mu_);
        has_seek_req_ = true;
        seek_req_ms_ = static_cast<std::int64_t>(ms);
    }
    cv_.notify_all();
}

bool VideoStream::consume_frame(std::vector<std::uint8_t>& out_rgba, int& w, int& h) {
    std::lock_guard<std::mutex> lk(mu_);
    if (frame_serial_ == consumed_serial_ || front_rgba_.empty()) return false;
    consumed_serial_ = frame_serial_;
    w = width_.load(std::memory_order_relaxed);
    h = height_.load(std::memory_order_relaxed);
    out_rgba = front_rgba_;
    return true;
}

void VideoStream::worker_loop() {
    using Clock = std::chrono::steady_clock;
    std::vector<std::uint8_t> staging(static_cast<std::size_t>(ff_->w) * static_cast<std::size_t>(ff_->h) * 4u);

    auto publish_frame = [&](AVFrame* fr) {
        uint8_t* dst_slices[4] = { staging.data(), nullptr, nullptr, nullptr };
        int dst_strides[4] = { ff_->w * 4, 0, 0, 0 };
        sws_scale(ff_->sws, fr->data, fr->linesize, 0, ff_->h, dst_slices, dst_strides);
        std::lock_guard<std::mutex> lk(mu_);
        front_rgba_ = staging;
        ++frame_serial_;
    };

    auto decode_one_frame = [&](double& out_pts_sec, bool& reached_eof) -> bool {
        reached_eof = false;
        while (!stop_.load(std::memory_order_acquire)) {
            int ret = avcodec_receive_frame(ff_->dec, ff_->frame);
            if (ret == 0) {
                std::int64_t ts = ff_->frame->best_effort_timestamp;
                if (ts == AV_NOPTS_VALUE) ts = ff_->frame->pts;
                out_pts_sec = (ts != AV_NOPTS_VALUE) ? (static_cast<double>(ts) * av_q2d(ff_->time_base)) : -1.0;
                return true;
            }
            if (ret == AVERROR_EOF) {
                reached_eof = true;
                return false;
            }
            if (ret != AVERROR(EAGAIN)) {
                return false;
            }
            int r = av_read_frame(ff_->fmt, ff_->pkt);
            if (r < 0) {
                avcodec_send_packet(ff_->dec, nullptr); // flush decoder
                continue;
            }
            if (ff_->pkt->stream_index == ff_->video_stream) {
                avcodec_send_packet(ff_->dec, ff_->pkt);
            }
            av_packet_unref(ff_->pkt);
        }
        return false;
    };

    double base_pts_sec = -1.0;
    Clock::time_point base_wall = Clock::now();
    double last_pts_sec = 0.0;

    while (!stop_.load(std::memory_order_acquire)) {
        bool do_seek = false;
        std::int64_t target_ms = 0;
        bool state_changed = false;
        {
            std::unique_lock<std::mutex> lk(mu_);
            if (!has_seek_req_ && !playing_.load(std::memory_order_acquire)) {
                cv_.wait(lk, [&] {
                    return stop_.load(std::memory_order_acquire) ||
                           has_seek_req_ ||
                           playing_.load(std::memory_order_acquire);
                });
                if (stop_.load(std::memory_order_acquire)) break;
            }
            if (has_seek_req_) {
                do_seek = true;
                target_ms = seek_req_ms_;
                has_seek_req_ = false;
            }
            state_changed = playback_state_changed_;
            playback_state_changed_ = false;
        }

        if (do_seek) {
            const std::int64_t seek_ts = av_rescale_q(target_ms, AVRational{1, 1000}, ff_->time_base);
            av_seek_frame(ff_->fmt, ff_->video_stream, seek_ts, AVSEEK_FLAG_BACKWARD);
            avcodec_flush_buffers(ff_->dec);
            base_pts_sec = -1.0;
            double pts = 0.0;
            bool eof = false;
            if (decode_one_frame(pts, eof)) {
                publish_frame(ff_->frame);
                last_pts_sec = (pts >= 0.0) ? pts : 0.0;
                base_pts_sec = last_pts_sec;
                base_wall = Clock::now();
            }
            continue;
        }

        if (state_changed) {
            base_pts_sec = -1.0;
        }

        if (!playing_.load(std::memory_order_acquire)) {
            continue;
        }

        double pts = -1.0;
        bool eof = false;
        if (!decode_one_frame(pts, eof)) {
            if (eof) {
                if (loop_.load(std::memory_order_acquire)) {
                    av_seek_frame(ff_->fmt, ff_->video_stream, 0, AVSEEK_FLAG_BACKWARD);
                    avcodec_flush_buffers(ff_->dec);
                    base_pts_sec = -1.0;
                    continue;
                } else {
                    playing_.store(false, std::memory_order_release);
                    continue;
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(8));
            continue;
        }

        if (pts < 0.0) {
            pts = last_pts_sec + ff_->default_frame_sec;
        }
        last_pts_sec = pts;

        if (base_pts_sec < 0.0 || pts < base_pts_sec) {
            base_pts_sec = pts;
            base_wall = Clock::now();
        } else {
            const double rel_sec = pts - base_pts_sec;
            const auto target_wall = base_wall + std::chrono::duration_cast<Clock::duration>(
                std::chrono::duration<double>(rel_sec));
            std::unique_lock<std::mutex> lk(mu_);
            cv_.wait_until(lk, target_wall, [&] {
                return stop_.load(std::memory_order_acquire) ||
                       has_seek_req_ ||
                       !playing_.load(std::memory_order_acquire);
            });
            if (stop_.load(std::memory_order_acquire) || has_seek_req_ || !playing_.load(std::memory_order_acquire)) {
                continue;
            }
        }

        publish_frame(ff_->frame);
    }
}

} // namespace thkkd
