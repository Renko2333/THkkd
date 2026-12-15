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

#include <algorithm>
#include <cstring>

namespace thkkd {

namespace {
constexpr std::uint32_t kSampleRate = 48000;
constexpr std::uint32_t kChannels = 2;
} // namespace

struct AudioEngine::SoundEntry {
    bool is_bgm = false;
    bool playing = false;
    bool loop = false;
    float gain = 1.0f;

    // Pre-decoded SFX PCM (48kHz stereo float)
    std::vector<float> sfx_pcm;
    std::size_t sfx_cursor = 0;

    // Streaming BGM decoder (48kHz stereo float)
    std::vector<std::uint8_t> encoded;
    ma_decoder decoder{};
    bool decoder_init = false;
    std::vector<float> decode_tmp;

    ~SoundEntry() {
        if (decoder_init) {
            ma_decoder_uninit(&decoder);
            decoder_init = false;
        }
    }
};

AudioEngine::AudioEngine() = default;
AudioEngine::~AudioEngine() { shutdown(); }

bool AudioEngine::init() {
    if (stream_) return true;
    SDL_AudioSpec spec{};
    spec.format = SDL_AUDIO_F32;
    spec.channels = kChannels;
    spec.freq = kSampleRate;
    stream_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, &AudioEngine::sdl_audio_cb, this);
    if (!stream_) return false;
    SDL_ResumeAudioStreamDevice(stream_);
    return true;
}

void AudioEngine::shutdown() {
    if (stream_) {
        SDL_DestroyAudioStream(stream_);
        stream_ = nullptr;
    }
    std::lock_guard<std::mutex> lk(mu_);
    sounds_.clear();
}

void AudioEngine::suspend() {
    if (stream_) SDL_PauseAudioStreamDevice(stream_);
}

void AudioEngine::resume() {
    if (stream_) SDL_ResumeAudioStreamDevice(stream_);
}

void AudioEngine::seek_music(std::uint32_t handle, std::uint32_t ms) {
    if (stream_) SDL_ClearAudioStream(stream_);
    std::lock_guard lock(mu_);
    for (auto& [id, sound] : sounds_) {
        if (!sound->is_bgm) sound->playing = false;
        else if (id == handle && sound->decoder_init) {
            ma_uint64 length = 0;
            ma_decoder_get_length_in_pcm_frames(&sound->decoder, &length);
            const ma_uint64 frame = ma_uint64(ms) * kSampleRate / 1000;
            ma_decoder_seek_to_pcm_frame(&sound->decoder, length ? frame % length : frame);
        }
    }
}

void AudioEngine::set_music_enabled(bool enabled) {
    std::lock_guard<std::mutex> lk(mu_);
    music_enabled_ = enabled;
}

std::uint32_t AudioEngine::load_sound(std::vector<std::uint8_t> data, bool is_bgm) {
    ma_decoder_config cfg = ma_decoder_config_init(ma_format_f32, kChannels, kSampleRate);
    auto entry = std::make_shared<SoundEntry>();
    entry->is_bgm = is_bgm;

    if (is_bgm) {
        entry->encoded = std::move(data);
        if (ma_decoder_init_memory(entry->encoded.data(), entry->encoded.size(), &cfg, &entry->decoder) != MA_SUCCESS) {
            return 0;
        }
        entry->decoder_init = true;
    } else {
        ma_uint64 frame_count = 0;
        void* pcm_ptr = nullptr;
        if (ma_decode_memory(data.data(), data.size(), &cfg, &frame_count, &pcm_ptr) != MA_SUCCESS || !pcm_ptr) {
            if (pcm_ptr) ma_free(pcm_ptr, nullptr);
            return 0;
        }
        const float* fptr = static_cast<const float*>(pcm_ptr);
        entry->sfx_pcm.assign(fptr, fptr + frame_count * kChannels);
        ma_free(pcm_ptr, nullptr);
    }

    std::lock_guard<std::mutex> lk(mu_);
    const std::uint32_t h = next_handle_++;
    sounds_.emplace(h, std::move(entry));
    return h;
}

void AudioEngine::delete_sound(std::uint32_t handle) {
    std::lock_guard<std::mutex> lk(mu_);
    sounds_.erase(handle);
}

void AudioEngine::set_volume(std::uint32_t handle, std::uint32_t vol_0_255) {
    std::lock_guard<std::mutex> lk(mu_);
    auto it = sounds_.find(handle);
    if (it == sounds_.end()) return;
    const float v = static_cast<float>(std::min<std::uint32_t>(255u, vol_0_255)) / 255.0f;
    it->second->gain = v;
}

void AudioEngine::play_sound(std::uint32_t handle, std::uint32_t mode, std::uint32_t top_pos) {
    std::lock_guard<std::mutex> lk(mu_);
    auto it = sounds_.find(handle);
    if (it == sounds_.end()) return;
    auto& s = *it->second;
    s.loop = (mode & 2u) != 0;
    if (s.is_bgm) {
        if (top_pos && s.decoder_init) {
            ma_decoder_seek_to_pcm_frame(&s.decoder, 0);
        }
        s.playing = true;
    } else {
        if (top_pos) s.sfx_cursor = 0;
        if (s.sfx_pcm.empty()) return;
        if (s.sfx_cursor >= s.sfx_pcm.size() / kChannels) s.sfx_cursor = 0;
        s.playing = true;
    }
}

void AudioEngine::stop_sound(std::uint32_t handle) {
    std::lock_guard<std::mutex> lk(mu_);
    auto it = sounds_.find(handle);
    if (it == sounds_.end()) return;
    it->second->playing = false;
}

bool AudioEngine::is_playing(std::uint32_t handle) {
    std::lock_guard<std::mutex> lk(mu_);
    auto it = sounds_.find(handle);
    if (it == sounds_.end()) return false;
    return it->second->playing;
}

void AudioEngine::mix(float* out_stereo, int frame_count) {
    const std::size_t sample_count = static_cast<std::size_t>(frame_count) * kChannels;
    std::memset(out_stereo, 0, sample_count * sizeof(float));

    std::lock_guard<std::mutex> lk(mu_);

    for (auto& [handle, sp] : sounds_) {
        (void)handle;
        auto& s = *sp;
        if (!s.playing) continue;
        if (s.is_bgm) {
            if (!music_enabled_ || !s.decoder_init) continue;
            s.decode_tmp.resize(sample_count);
            std::size_t filled = 0;
            while (filled < static_cast<std::size_t>(frame_count)) {
                ma_uint64 read_frames = 0;
                const ma_uint64 want = static_cast<ma_uint64>(frame_count - filled);
                ma_result res = ma_decoder_read_pcm_frames(
                    &s.decoder,
                    s.decode_tmp.data() + filled * kChannels,
                    want,
                    &read_frames);
                filled += static_cast<std::size_t>(read_frames);
                if (read_frames == 0 || res == MA_AT_END) {
                    if (s.loop) {
                        ma_decoder_seek_to_pcm_frame(&s.decoder, 0);
                        if (read_frames == 0 && res != MA_AT_END) { s.playing = false; break; }
                    } else {
                        s.playing = false;
                        break;
                    }
                }
            }
            const float g = s.gain;
            if (g > 0.0f) {
                const std::size_t samples = filled * kChannels;
                for (std::size_t i = 0; i < samples; ++i) {
                    out_stereo[i] += s.decode_tmp[i] * g;
                }
            }
        } else {
            const std::size_t total_frames = s.sfx_pcm.size() / kChannels;
            if (total_frames == 0) { s.playing = false; continue; }
            const float g = s.gain;
            std::size_t pos = s.sfx_cursor;
            for (int f = 0; f < frame_count; ++f) {
                if (pos >= total_frames) {
                    if (s.loop) {
                        pos = 0;
                    } else {
                        s.playing = false;
                        pos = 0;
                        break;
                    }
                }
                const std::size_t src_idx = pos * kChannels;
                const std::size_t dst_idx = static_cast<std::size_t>(f) * kChannels;
                out_stereo[dst_idx + 0] += s.sfx_pcm[src_idx + 0] * g;
                out_stereo[dst_idx + 1] += s.sfx_pcm[src_idx + 1] * g;
                ++pos;
            }
            s.sfx_cursor = pos;
        }
    }

    for (std::size_t i = 0; i < sample_count; ++i) {
        out_stereo[i] = std::clamp(out_stereo[i], -1.0f, 1.0f);
    }
}

void SDLCALL AudioEngine::sdl_audio_cb(void* userdata, SDL_AudioStream* stream, int additional_amount, int /*total_amount*/) {
    if (additional_amount <= 0) return;
    auto* self = static_cast<AudioEngine*>(userdata);
    const int frames = additional_amount / (sizeof(float) * kChannels);
    if (frames <= 0) return;
    self->mix_scratch_.resize(static_cast<std::size_t>(frames) * kChannels);
    self->mix(self->mix_scratch_.data(), frames);
    SDL_PutAudioStreamData(stream, self->mix_scratch_.data(), frames * sizeof(float) * kChannels);
}

} // namespace thkkd
