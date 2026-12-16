#pragma once
#include <SDL3/SDL_audio.h>
#include <cstdint>
#include <memory>
#include <vector>

namespace thkkd {
struct AssetEntry;
class AssetStore;

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();

    bool init();
    void shutdown();
    void clear();
    void suspend();
    void resume();
    void seekMusic(std::uint32_t handle, std::uint32_t ms);
    void setMusicEnabled(bool enabled);
    std::uint32_t addMusic(AssetStore& store, const AssetEntry& entry);
    std::uint32_t addEffect(const std::vector<std::uint8_t>& bytes);
    void setVolume(std::uint32_t handle, unsigned level);
    void play(std::uint32_t handle, bool restart);
    void stop(std::uint32_t handle);

private:
    struct Mixer;
    std::unique_ptr<Mixer> mixer_;
    SDL_AudioStream* stream_ = nullptr;
    static void SDLCALL supply(void*, SDL_AudioStream*, int, int);
};
}
