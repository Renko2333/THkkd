#pragma once
#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace thkkd {

class VideoStream {
public:
    VideoStream();
    ~VideoStream();

    bool open(const std::string& path);
    void close();

    void play(bool loop);
    void pause();
    void seek_ms(std::uint32_t ms);
    bool is_playing() const noexcept { return playing_.load(std::memory_order_acquire); }

    // Copies the latest decoded RGBA frame into out_rgba if a new frame is available.
    // Returns true if out_rgba was updated (dimensions in w, h).
    bool consume_frame(std::vector<std::uint8_t>& out_rgba, int& w, int& h);
    int width() const noexcept { return width_.load(std::memory_order_acquire); }
    int height() const noexcept { return height_.load(std::memory_order_acquire); }

private:
    void worker_loop();

    struct FfmpegCtx;
    std::unique_ptr<FfmpegCtx> ff_;

    std::string path_;
    std::thread thread_;
    std::mutex mu_;
    std::condition_variable cv_;

    std::atomic<bool> stop_{false};
    std::atomic<bool> playing_{false};
    std::atomic<bool> loop_{true};
    std::atomic<int> width_{0};
    std::atomic<int> height_{0};

    bool has_seek_req_ = false;
    std::int64_t seek_req_ms_ = 0;
    bool playback_state_changed_ = false;

    std::vector<std::uint8_t> front_rgba_;
    std::uint64_t frame_serial_ = 0;
    std::uint64_t consumed_serial_ = 0;
};

} // namespace thkkd
