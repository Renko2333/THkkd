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
        const auto handle = world_.resources.handles[0];
        if (!backend_.moviePlaying(handle)) {
            movie_seek(handle, 0);
            movie_play(handle, 1, 0);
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
        movies_[i] = ticks == MediaPosition::inactive ? VideoClock{} : VideoClock{step - ticks, true};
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
    if (world_.resources.stage <= 2) {
        const auto position = this->position();
        for (unsigned i = 0; i < movies_.size(); ++i) {
            if ((world_.resources.stage == 1) != (i != 0)) continue;
            const auto handle = world_.resources.handles[MediaPosition::slots[i]];
            const auto ticks = position.movies[i];
            if (ticks == MediaPosition::inactive) {
                backend_.pauseMovie(handle);
            } else {
                backend_.seekMovie(handle, ms(ticks));
                backend_.playMovie(handle, 1);
            }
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

int GameHost::delete_graph(U graph, U) {
    for (unsigned i = 0; i < movies_.size(); ++i)
        if (world_.resources.handles[MediaPosition::slots[i]] == graph) movies_[i] = {};
    backend_.releaseGraph(graph);
    return 0;
}

int GameHost::movie_seek(U handle, U position) {
    for (unsigned i = 0; i < movies_.size(); ++i) {
        if (world_.resources.handles[MediaPosition::slots[i]] != handle) continue;
        movies_[i].origin = world_.replay.cursor - U(std::uint64_t(position) * 60 / 1000);
        break;
    }
    if (!silent) backend_.seekMovie(handle, position);
    return 0;
}
int GameHost::movie_play(U handle, U mode, U) {
    for (unsigned i = 0; i < movies_.size(); ++i) {
        if (world_.resources.handles[MediaPosition::slots[i]] != handle) continue;
        movies_[i].playing = true;
        break;
    }
    if (!silent) backend_.playMovie(handle, mode);
    return 0;
}
int GameHost::movie_pause(U handle, U) {
    for (unsigned i = 0; i < movies_.size(); ++i) {
        if (world_.resources.handles[MediaPosition::slots[i]] != handle) continue;
        movies_[i].playing = false;
        break;
    }
    if (!silent) backend_.pauseMovie(handle);
    return 0;
}
int GameHost::set_viewport_matrix(const std::array<U, 16>& matrix) {
    float values[16];
    std::memcpy(values, matrix.data(), sizeof(values));
    render_queue.set_viewport(values);
    return 0;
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
