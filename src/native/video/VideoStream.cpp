#include "native/video/VideoStream.hpp"
#include <chrono>

namespace thkkd {
VideoStream::~VideoStream() {
    if (!thread_.joinable()) return;
    {
        std::lock_guard lock(mutex_);
        stop_ = true;
    }
    wake_.notify_one();
    thread_.join();
}

bool VideoStream::open(const std::string& path) {
    if (!decoder_.open(path.c_str())) return false;
    width_ = decoder_.width();
    height_ = decoder_.height();
    current_.resize(decoder_.frame_size());
    ready_.resize(current_.size());
    thread_ = std::thread(&VideoStream::run, this);
    return true;
}

void VideoStream::play(bool loop) {
    std::lock_guard lock(mutex_);
    loop_ = loop;
    playing_ = true;
    reset_clock_ = true;
    wake_.notify_one();
}

void VideoStream::pause() {
    std::lock_guard lock(mutex_);
    playing_ = false;
    wake_.notify_one();
}

void VideoStream::suspend(bool suspended) {
    std::lock_guard lock(mutex_);
    suspended_ = suspended;
    reset_clock_ = true;
    wake_.notify_one();
}

void VideoStream::seek_ms(std::uint32_t ms) {
    std::lock_guard lock(mutex_);
    seek_ = ms;
    wake_.notify_one();
}

bool VideoStream::consume() {
    if (!updated_.load(std::memory_order_acquire)) return false;
    std::lock_guard lock(mutex_);
    current_.swap(ready_);
    updated_.store(false, std::memory_order_relaxed);
    return true;
}

void VideoStream::run() {
    using Clock = std::chrono::steady_clock;
    using Milliseconds = std::chrono::duration<double, std::milli>;
    std::vector<std::uint8_t> frame(decoder_.frame_size());
    Clock::time_point start;
    double base = 0;
    bool first = true;
    std::unique_lock lock(mutex_);
    while (!stop_) {
        wake_.wait(lock, [&] { return stop_ || (!suspended_ && (first || seek_ >= 0 || playing_)); });
        if (stop_) return;
        const auto seek = seek_;
        seek_ = -1;
        const bool preview = first || seek >= 0;
        first = false;
        lock.unlock();
        const double pts = (seek < 0 || decoder_.seek(static_cast<std::uint32_t>(seek))) ? decoder_.next() : -1;
        if (pts >= 0) decoder_.render(frame.data());
        lock.lock();
        if (stop_ || seek_ >= 0) continue;
        if (pts < 0) {
            if (loop_ && !preview) seek_ = 0;
            else playing_ = false;
            continue;
        }
        if (preview || reset_clock_ || pts < base) {
            start = Clock::now();
            base = pts;
            reset_clock_ = false;
        } else {
            wake_.wait_until(lock, start + Milliseconds(pts - base), [&] {
                return stop_ || seek_ >= 0 || suspended_ || !playing_ || reset_clock_;
            });
            if (stop_ || seek_ >= 0) continue;
            if (suspended_ || !playing_) {
                wake_.wait(lock, [&] { return stop_ || seek_ >= 0 || (!suspended_ && playing_); });
                if (stop_ || seek_ >= 0) continue;
            }
            if (reset_clock_) {
                start = Clock::now();
                base = pts;
                reset_clock_ = false;
            }
        }
        ready_.swap(frame);
        updated_.store(true, std::memory_order_release);
    }
}
}
