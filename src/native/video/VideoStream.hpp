#pragma once
#include "resources/video/WmvDecoder.hpp"
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace thkkd {
class VideoStream {
public:
    ~VideoStream();
    bool open(const ArchiveSlice& source);
    void play(bool loop);
    void pause();
    void suspend(bool suspended);
    void seek_ms(std::uint32_t ms);
    bool is_playing() const noexcept { return playing_.load(std::memory_order_relaxed); }
    bool consume();
    const std::uint8_t* pixels() const noexcept { return current_.data(); }
    int width() const noexcept { return width_; }
    int height() const noexcept { return height_; }

private:
    void run();
    WmvDecoder decoder_;
    std::thread thread_;
    std::mutex mutex_;
    std::condition_variable wake_;
    std::atomic<bool> playing_{false}, updated_{false};
    bool stop_ = false, suspended_ = false, loop_ = false, reset_clock_ = true;
    std::int64_t seek_ = -1;
    int width_ = 0, height_ = 0;
    std::vector<std::uint8_t> current_, ready_;
};
}
