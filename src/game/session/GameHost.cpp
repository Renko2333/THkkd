#include "game/session/GameHost.hpp"
#include "presentation/render/GameplayRenderer.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace kaikeidou {

GameHost::GameHost(GameState& state, std::string save_root, IPlatformBackend& backend, RenderQueue& queue)
    : world_(state), progress_(save_root), backend_(backend), render_queue(queue),
      music(state.music, backend, state.savedata.options.musicVolume) {
}

namespace {
using U = std::uint32_t;
constexpr U milliseconds(U ticks) {
    return U(std::uint64_t(ticks) * 1000 / 60);
}
}

void GameHost::present_gameplay() {
    if (skip_pixels) return;
    paintGameplay(*this, world_, render_queue, motion_, high_refresh);
}

MediaPosition GameHost::position() const {
    MediaPosition result;
    const U step = world_.replay.cursor;
    result.music = step - music_start_;
    for (unsigned i = 0; i < movies_.size(); ++i)
        result.movies[i] = {movies_[i].elapsed(step), movies_[i].playing};
    return result;
}

void GameHost::position(const MediaPosition& value) {
    const U step = world_.replay.cursor;
    music_start_ = step - value.music;
    for (unsigned i = 0; i < movies_.size(); ++i)
        if (movies_[i].loaded) movies_[i].restore(step, value.movies[i]);
}

void GameHost::sync_media(bool restore) {
    if (silent || !restore) {
        backend_.transport(silent, 0, 0);
        return;
    }
    sync_video();
    backend_.transport(false, music.handle(), milliseconds(world_.replay.cursor - music_start_));
}

void GameHost::sync_video() {
    const auto position = this->position();
    for (unsigned i = 0; i < movies_.size(); ++i) {
        if (!movies_[i].loaded) continue;
        const auto slot = static_cast<MovieSlot>(i);
        const auto& movie = position.movies[i];
        backend_.seekMovie(slot, milliseconds(movie.ticks));
        backend_.setMoviePlaying(slot, movie.playing && !world_.stage.paused());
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

void GameHost::drawLine(U x1, U y1, U x2, U y2, U color, U width) {
    if (!skip_pixels) render_queue.draw_line(x1, y1, x2, y2, color, width);
}
void GameHost::drawCircle(U x, U y, U radius, U color, U fill) {
    if (!skip_pixels) render_queue.draw_circle(x, y, radius, color, fill != 0);
}

void GameHost::updateSoundLevels() {
    music.updateVolume();
    const auto level = soundVolume(world_.savedata.options.effectVolume);
    for (const auto handle : world_.assets.sounds)
        if (handle) backend_.setVolume(handle, level);
}

void GameHost::saveProgress() {
    if (isolated) return;
    progress_.save(world_.savedata);
#ifdef __EMSCRIPTEN__
    if (progress_.flush()) saved(progress_.path().u8string());
#endif
}
} // namespace kaikeidou
