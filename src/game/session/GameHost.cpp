#include "game/session/GameHost.hpp"
#include "presentation/render/GameplayRenderer.hpp"
#include "core/shared/ThrowGuard.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace kaikeidou {

GameHost::GameHost(GameState& state, std::string save_root, IPlatformBackend& backend, RenderQueue& queue,
                   DirectMotionState& input, const std::vector<std::uint8_t>& samples)
    : world_(state), samples_(samples), progress_(save_root), backend_(backend), render_queue(queue),
      direct_motion(input),
      music(state.music, *this, state.savedata.options.musicVolume, state.menu.outer_scene, state.stage.scene) {
}

namespace {
using U = std::uint32_t;
}

void GameHost::present_gameplay() {
    if (skip_pixels) return;
    const auto& life = world_.stage;
    if (life.index == 2 && life.boss_state != 2 && !life.scene && world_.savedata.options.backgrounds) {
        const auto handle = world_.layers[0];
        if (!backend_.moviePlaying(handle)) {
            playMovie(MovieSlot::Stage, true);
        }
    }
    paintGameplay(*this, world_, render_queue, motion_, high_refresh);
}

MediaPosition GameHost::position() const {
    MediaPosition result;
    const U step = world_.replay.cursor;
    result.music = step - music_start_;
    for (unsigned i = 0; i < movies_.size(); ++i)
        result.movies[i] = movies_[i].playing ? step - movies_[i].origin : MediaPosition::inactive;
    return result;
}

void GameHost::position(const MediaPosition& value) {
    const U step = world_.replay.cursor;
    music_start_ = step - value.music;
    for (unsigned i = 0; i < movies_.size(); ++i) {
        const U ticks = value.movies[i];
        movies_[i].origin = ticks == MediaPosition::inactive ? 0 : step - ticks;
        movies_[i].playing = ticks != MediaPosition::inactive;
    }
}

void GameHost::sync_media(bool restore) {
    if (silent || !restore) {
        backend_.transport(silent, 0, 0);
        return;
    }
    auto ms = [](U ticks) { return U(std::uint64_t(ticks) * 1000 / 60); };
    sync_video();
    backend_.transport(false, world_.music.audio_handle, ms(world_.replay.cursor - music_start_));
}

void GameHost::sync_video() {
    auto ms = [](U ticks) { return U(std::uint64_t(ticks) * 1000 / 60); };
    const auto position = this->position();
    for (unsigned i = 0; i < movies_.size(); ++i) {
        if (!movies_[i].loaded) continue;
        const auto handle = world_.layers[movieLayers[i]];
        const auto ticks = position.movies[i];
        if (ticks == MediaPosition::inactive) {
            backend_.pauseMovie(handle);
        } else {
            backend_.seekMovie(handle, ms(ticks));
            backend_.playMovie(handle, 1);
        }
    }
}

void GameHost::finish_frame() {
    if (skip_pixels) {
        ++frames;
        return;
    }
    render_queue.header.high_refresh = high_refresh ? 1u : 0u;
    render_queue.end_frame();
    ++frames;
}

std::uint32_t GameHost::platform_random(U maximum) {
    platform_seed ^= platform_seed << 13;
    platform_seed ^= platform_seed >> 17;
    platform_seed ^= platform_seed << 5;
    const auto limit = maximum + 1u;
    return limit ? platform_seed % limit : 0;
}

void GameHost::setViewport(const std::array<U, 16>& matrix) {
    float values[16];
    std::memcpy(values, matrix.data(), sizeof(values));
    render_queue.set_viewport(values);
}

int GameHost::play_sound(U handle, U type, U restart) {
    if (type & 2u) {
        if (restart) reset_music_clock();
    } else if (silent)
        return 0;
    backend_.playSound(handle, type, restart != 0);
    return 0;
}

void GameHost::drawLine(U x1, U y1, U x2, U y2, U color, U width) {
    if (!skip_pixels) render_queue.draw_line(x1, y1, x2, y2, color, width);
}
void GameHost::drawCircle(U x, U y, U radius, U color, U fill) {
    if (!skip_pixels) render_queue.draw_circle(x, y, radius, color, fill != 0);
}

void GameHost::saveProgress() {
    if (isolated) return;
    progress_.save(world_.savedata);
#ifdef __EMSCRIPTEN__
    if (progress_.flush()) saved(progress_.path().u8string());
#endif
}
} // namespace kaikeidou
