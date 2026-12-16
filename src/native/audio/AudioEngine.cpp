#include "native/audio/AudioEngine.hpp"

#define STB_VORBIS_HEADER_ONLY
#include "stb_vorbis.c"

#define MA_NO_DEVICE_IO
#define MA_NO_ENGINE
#define MA_NO_NODE_GRAPH
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_GENERATION
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#undef STB_VORBIS_HEADER_ONLY
#include "stb_vorbis.c"

#include "resources/archive/DxaArchive.hpp"
#include <algorithm>
#include <array>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <thread>

namespace thkkd {
namespace {
constexpr unsigned sampleRate = 48000;
constexpr unsigned channels = 2;
constexpr unsigned blockFrames = 1024;
using Block = std::array<float, blockFrames * channels>;

struct Decoder {
    ma_decoder decoder{};
    const AssetEntry* song = nullptr;
    std::vector<std::uint8_t> bytes;

    void close() {
        if (song) ma_decoder_uninit(&decoder);
        song = nullptr;
    }
    ~Decoder() { close(); }

    bool prepare(AssetStore& store, const AssetEntry& source, unsigned milliseconds) {
        const bool same = song == &source;
        if (!same) {
            close();
            std::string error;
            if (!store.read(source, bytes, error)) return false;
            auto config = ma_decoder_config_init(ma_format_f32, channels, sampleRate);
            if (ma_decoder_init_memory(bytes.data(), bytes.size(), &config, &decoder) != MA_SUCCESS) return false;
            song = &source;
        }
        if (!same && !milliseconds) return true;
        ma_uint64 frame = ma_uint64(milliseconds) * sampleRate / 1000;
        if (frame) {
            ma_uint64 length = 0;
            if (ma_decoder_get_length_in_pcm_frames(&decoder, &length) == MA_SUCCESS && length) frame %= length;
        }
        return ma_decoder_seek_to_pcm_frame(&decoder, frame) == MA_SUCCESS;
    }

    bool decode(Block& block) {
        ma_uint64 filled = 0;
        bool rewound = false;
        while (filled < blockFrames) {
            ma_uint64 count = 0;
            const auto result = ma_decoder_read_pcm_frames(&decoder, block.data() + filled * channels,
                                                           blockFrames - filled, &count);
            if (result != MA_SUCCESS && result != MA_AT_END) return false;
            filled += count;
            if (count) rewound = false;
            if (!count || result == MA_AT_END) {
                if (rewound || ma_decoder_seek_to_pcm_frame(&decoder, 0) != MA_SUCCESS) return false;
                rewound = true;
            }
        }
        return true;
    }
};

struct Clip {
    const AssetEntry* song = nullptr;
    std::vector<float> samples;
    std::size_t cursor = 0;
    float volume = 1;
};

struct MusicBuffer {
    std::array<Block, 4> blocks;
    unsigned next = 0, count = 0, offset = 0;

    void clear() { next = count = offset = 0; }
    bool full() const { return count == blocks.size(); }
    void push(const Block& data) {
        blocks[(next + count) % blocks.size()] = data;
        ++count;
    }
    bool mix(float* output, unsigned samples, float gain) {
        bool consumed = false;
        while (count && samples) {
            const auto& block = blocks[next];
            const auto n = std::min(samples, static_cast<unsigned>(block.size()) - offset);
            for (unsigned i = 0; i < n; ++i)
                output[i] += block[offset + i] * gain;
            offset += n;
            samples -= n;
            output += n;
            if (offset == block.size()) {
                offset = 0;
                next = (next + 1) % blocks.size();
                --count;
                consumed = true;
            }
        }
        return consumed;
    }
};
}

struct AudioEngine::Mixer {
    std::vector<Clip> clips{1};
    std::vector<unsigned> effects;
    std::mutex mutex;
    std::condition_variable ready;
    std::thread worker;
    bool closing = false, suspended = false, enabled = true, playing = false;
    std::uint32_t track = 0, position = 0;
    std::uint64_t generation = 0;
    MusicBuffer music;

    void seek(unsigned ms) {
        ++generation;
        position = ms;
        music.clear();
    }

    void stream(AssetStore& store) {
        Decoder decoder;
        Block data;
        std::uint64_t current = 0;
        std::unique_lock lock(mutex);
        for (;;) {
            ready.wait(lock, [&] { return closing || (playing && enabled && !suspended && !music.full()); });
            if (closing) return;
            const auto requested = generation;
            const auto* source = clips[track].song;
            const auto ms = position;
            lock.unlock();
            const bool loaded = current == requested || decoder.prepare(store, *source, ms);
            const bool valid = loaded && decoder.decode(data);
            current = valid ? requested : 0;
            lock.lock();
            if (generation != requested) continue;
            if (valid)
                music.push(data);
            else
                playing = false;
        }
    }

    void mix(float* output, unsigned samples) {
        std::fill_n(output, samples, 0.0f);
        bool wake = false;
        {
            std::lock_guard lock(mutex);
            if (playing && enabled) wake = music.mix(output, samples, clips[track].volume);
            for (auto index : effects) {
                auto& clip = clips[index];
                if (clip.cursor == clip.samples.size()) continue;
                const auto n = std::min<std::size_t>(samples, clip.samples.size() - clip.cursor);
                for (std::size_t i = 0; i < n; ++i)
                    output[i] += clip.samples[clip.cursor + i] * clip.volume;
                clip.cursor += n;
            }
        }
        if (wake) ready.notify_one();
        for (unsigned i = 0; i < samples; ++i)
            output[i] = std::clamp(output[i], -1.0f, 1.0f);
    }
};

AudioEngine::AudioEngine() : mixer_(std::make_unique<Mixer>()) {
}
AudioEngine::~AudioEngine() {
    shutdown();
}

bool AudioEngine::init() {
    if (stream_) return true;
    SDL_AudioSpec spec{};
    spec.format = SDL_AUDIO_F32;
    spec.channels = channels;
    spec.freq = sampleRate;
    stream_ =
        SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, &AudioEngine::supply, mixer_.get());
    if (!stream_) return false;
    SDL_ResumeAudioStreamDevice(stream_);
    return true;
}

void AudioEngine::shutdown() {
    if (stream_) {
        SDL_DestroyAudioStream(stream_);
        stream_ = nullptr;
    }
    clear();
}

void AudioEngine::clear() {
    auto& m = *mixer_;
    if (m.worker.joinable()) {
        {
            std::lock_guard lock(m.mutex);
            m.closing = true;
        }
        m.ready.notify_one();
        m.worker.join();
    }
    std::vector<Clip> old(1);
    std::lock_guard lock(m.mutex);
    m.clips.swap(old);
    m.track = 0;
    m.effects.clear();
    m.playing = m.closing = false;
    m.seek(0);
}

void AudioEngine::suspend() {
    if (stream_) SDL_PauseAudioStreamDevice(stream_);
    std::lock_guard lock(mixer_->mutex);
    mixer_->suspended = true;
}

void AudioEngine::resume() {
    {
        std::lock_guard lock(mixer_->mutex);
        mixer_->suspended = false;
    }
    mixer_->ready.notify_one();
    if (stream_) SDL_ResumeAudioStreamDevice(stream_);
}

void AudioEngine::setMusicEnabled(bool enabled) {
    {
        std::lock_guard lock(mixer_->mutex);
        mixer_->enabled = enabled;
    }
    if (enabled) mixer_->ready.notify_one();
}

void AudioEngine::seekMusic(std::uint32_t handle, std::uint32_t ms) {
    if (stream_) SDL_ClearAudioStream(stream_);
    auto& m = *mixer_;
    std::lock_guard lock(m.mutex);
    for (auto& clip : m.clips)
        clip.cursor = clip.samples.size();
    if (handle && handle == m.track) {
        m.seek(ms);
        m.ready.notify_one();
    }
}

std::uint32_t AudioEngine::addMusic(AssetStore& store, const AssetEntry& entry) {
    if (!stream_) return 0;
    auto& m = *mixer_;
    if (!m.worker.joinable()) m.worker = std::thread(&Mixer::stream, &m, std::ref(store));
    std::lock_guard lock(m.mutex);
    m.clips.emplace_back().song = &entry;
    return static_cast<std::uint32_t>(m.clips.size() - 1);
}

std::uint32_t AudioEngine::addEffect(const std::vector<std::uint8_t>& bytes) {
    if (!stream_) return 0;
    auto config = ma_decoder_config_init(ma_format_f32, channels, sampleRate);
    ma_uint64 frames = 0;
    void* data = nullptr;
    if (ma_decode_memory(bytes.data(), bytes.size(), &config, &frames, &data) != MA_SUCCESS || !data) {
        if (data) ma_free(data, nullptr);
        return 0;
    }
    Clip clip;
    const auto* samples = static_cast<const float*>(data);
    clip.samples.assign(samples, samples + frames * channels);
    clip.cursor = clip.samples.size();
    ma_free(data, nullptr);
    std::lock_guard lock(mixer_->mutex);
    mixer_->clips.push_back(std::move(clip));
    mixer_->effects.push_back(static_cast<unsigned>(mixer_->clips.size() - 1));
    return static_cast<std::uint32_t>(mixer_->clips.size() - 1);
}

void AudioEngine::setVolume(std::uint32_t handle, unsigned level) {
    std::lock_guard lock(mixer_->mutex);
    mixer_->clips[handle].volume = static_cast<float>(level) / 255.0f;
}

void AudioEngine::play(std::uint32_t handle, bool restart) {
    auto& m = *mixer_;
    std::lock_guard lock(m.mutex);
    auto& clip = m.clips[handle];
    if (!clip.song) {
        clip.cursor = 0;
        return;
    }
    if (restart || m.track != handle) m.seek(0);
    m.track = handle;
    m.playing = true;
    m.ready.notify_one();
}

void AudioEngine::stop(std::uint32_t handle) {
    auto& m = *mixer_;
    std::lock_guard lock(m.mutex);
    if (handle == m.track)
        m.playing = false;
    else
        m.clips[handle].cursor = m.clips[handle].samples.size();
}

void SDLCALL AudioEngine::supply(void* userdata, SDL_AudioStream* stream, int additional, int) {
    auto& mixer = *static_cast<Mixer*>(userdata);
    Block data;
    constexpr int frameBytes = sizeof(float) * channels;
    for (int frames = additional / frameBytes; frames > 0;) {
        const auto n = std::min(frames, static_cast<int>(blockFrames));
        mixer.mix(data.data(), n * channels);
        SDL_PutAudioStreamData(stream, data.data(), n * frameBytes);
        frames -= n;
    }
}
}
