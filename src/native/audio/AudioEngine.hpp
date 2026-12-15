#pragma once
#include <SDL3/SDL_audio.h>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace thkkd {

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();

    bool init();
    void shutdown();

    void suspend();
    void resume();
    void seek_music(std::uint32_t handle, std::uint32_t ms);
    void set_music_enabled(bool enabled);
    bool music_enabled() const noexcept { return music_enabled_; }

    std::uint32_t load_sound(std::vector<std::uint8_t> data, bool is_bgm);
    void delete_sound(std::uint32_t handle);
    void set_volume(std::uint32_t handle, std::uint32_t vol_0_255);
    void play_sound(std::uint32_t handle, std::uint32_t mode, std::uint32_t top_pos);
    void stop_sound(std::uint32_t handle);
    bool is_playing(std::uint32_t handle);

    void mix(float* out_stereo, int frame_count);

private:
    struct SoundEntry;
    static void SDLCALL sdl_audio_cb(void* userdata, SDL_AudioStream* stream, int additional_amount, int total_amount);

    SDL_AudioStream* stream_ = nullptr;
    std::mutex mu_;
    std::unordered_map<std::uint32_t, std::shared_ptr<SoundEntry>> sounds_;
    std::uint32_t next_handle_ = 1;
    bool music_enabled_ = true;
    std::vector<float> mix_scratch_;
};

} // namespace thkkd
