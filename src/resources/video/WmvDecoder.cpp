#include "resources/video/WmvDecoder.hpp"
#include <algorithm>
#include <utility>
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libswscale/swscale.h>
}

namespace thkkd {
struct WmvDecoder::State {
    AVFormatContext* file = nullptr;
    AVCodecContext* codec = nullptr;
    SwsContext* scale = nullptr;
    AVPacket* packet = nullptr;
    AVFrame* frame = nullptr;
    int stream = -1;
    AVRational time_base{};
    double frame_ms = 1000.0 / 30;
    double next_ms = 0;
    std::uint32_t duration = 0, target = 0;
    double decode();

    ~State() {
        sws_freeContext(scale);
        av_frame_free(&frame);
        av_packet_free(&packet);
        avcodec_free_context(&codec);
        avformat_close_input(&file);
    }
};

WmvDecoder::WmvDecoder() = default;
WmvDecoder::~WmvDecoder() = default;

bool WmvDecoder::open(const char* path) {
    av_log_set_level(AV_LOG_ERROR);
    auto s = std::make_unique<State>();
    if (avformat_open_input(&s->file, path, nullptr, nullptr) < 0 ||
        avformat_find_stream_info(s->file, nullptr) < 0) return false;

    const AVCodec* decoder = nullptr;
    s->stream = av_find_best_stream(s->file, AVMEDIA_TYPE_VIDEO, -1, -1, &decoder, 0);
    if (s->stream < 0) return false;
    AVStream* stream = s->file->streams[s->stream];
    s->time_base = stream->time_base;
    if (stream->duration > 0) s->duration = av_rescale_q(stream->duration,s->time_base,AVRational{1,1000});
    const auto rate = av_guess_frame_rate(s->file, stream, nullptr);
    if (rate.num > 0 && rate.den > 0) s->frame_ms = 1000.0 * rate.den / rate.num;
    s->codec = avcodec_alloc_context3(decoder);
    if (!s->codec || avcodec_parameters_to_context(s->codec, stream->codecpar) < 0 ||
        avcodec_open2(s->codec, decoder, nullptr) < 0) return false;

    const int w = s->codec->width, h = s->codec->height;
    if (w <= 0 || h <= 0 || w > 4096 || h > 4096) return false;
    s->scale = sws_getContext(w, h, s->codec->pix_fmt, w, h, AV_PIX_FMT_RGBA, SWS_BILINEAR, nullptr, nullptr, nullptr);
    s->packet = av_packet_alloc();
    s->frame = av_frame_alloc();
    if (!s->scale || !s->packet || !s->frame) return false;
    state_ = std::move(s);
    return true;
}

int WmvDecoder::width() const noexcept { return state_->codec->width; }
int WmvDecoder::height() const noexcept { return state_->codec->height; }
std::size_t WmvDecoder::frame_size() const noexcept { return std::size_t(width()) * height() * 4; }

bool WmvDecoder::seek(std::uint32_t ms) {
    auto& s = *state_;
    const auto target = s.duration ? std::min(ms,s.duration-1) : ms;
    const auto timestamp = av_rescale_q(target, AVRational{1, 1000}, s.time_base);
    if (av_seek_frame(s.file, s.stream, timestamp, AVSEEK_FLAG_BACKWARD) < 0) return false;
    avcodec_flush_buffers(s.codec);
    s.next_ms = s.target = target;
    return true;
}

double WmvDecoder::State::decode() {
    auto& s = *this;
    for (;;) {
        const int result = avcodec_receive_frame(s.codec, s.frame);
        if (result == 0) {
            const auto pts = s.frame->best_effort_timestamp;
            const double ms = pts == AV_NOPTS_VALUE ? s.next_ms : pts * (1000.0 * s.time_base.num / s.time_base.den);
            s.next_ms = ms + s.frame_ms;
            return ms < 0 ? 0 : ms;
        }
        if (result != AVERROR(EAGAIN)) return -1;
        if (av_read_frame(s.file, s.packet) < 0) {
            if (avcodec_send_packet(s.codec, nullptr) < 0) return -1;
        } else {
            if (s.packet->stream_index == s.stream) avcodec_send_packet(s.codec, s.packet);
            av_packet_unref(s.packet);
        }
    }
}

double WmvDecoder::next() {
    auto& s = *state_;
    if (!s.target) return s.decode();
    const auto target = std::exchange(s.target,0);
    AVFrame* previous = av_frame_alloc();
    if (!previous) return -1;
    double last = -1;
    for (;;) {
        const auto pts = s.decode();
        if (pts < 0) {
            if (last >= 0) av_frame_move_ref(s.frame,previous);
            break;
        }
        last = pts;
        if (pts >= target) break;
        av_frame_unref(previous);
        av_frame_move_ref(previous,s.frame);
    }
    av_frame_free(&previous);
    return last;
}

void WmvDecoder::render(std::uint8_t* rgba) {
    auto& s = *state_;
    std::uint8_t* output[] = {rgba, nullptr, nullptr, nullptr};
    int pitch[] = {width() * 4, 0, 0, 0};
    sws_scale(s.scale, s.frame->data, s.frame->linesize, 0, height(), output, pitch);
}
}
