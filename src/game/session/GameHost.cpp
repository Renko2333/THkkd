#include "game/session/GameHost.hpp"
#include "presentation/render/GameplayRenderer.hpp"
#include "core/runtime/GameStartEntryMemory.hpp"
#include "core/shared/ThrowGuard.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>

namespace kaikeidou {

GameHost::GameHost(GameState& state, std::string save_root, IPlatformBackend& backend, RenderQueue& queue,
                   DirectMotionState& input)
    : world_(state), save_root_(std::move(save_root)), backend_(backend), render_queue(queue), direct_motion(input),
      music(state.music, *this, state.savedata.options[1], state.menu.outer_scene, state.lifecycle.scene) {
}

namespace {
using U = std::uint32_t;
}

bool GameHost::try_data_path(std::string_view name, std::string& out_path) const {
    if (name.empty() || save_root_.empty()) return false;
    std::string normalized(name);
    std::replace(normalized.begin(), normalized.end(), '\\', '/');
    auto p = std::filesystem::u8path(normalized).lexically_normal();
    if (p.is_absolute()) return false;
    for (const auto& part : p)
        if (part == "..") return false;
    auto resolved = std::filesystem::u8path(save_root_);
    for (const auto& part : p) {
        if (part.empty() || part == ".") continue;
        auto next = resolved / part;
        std::error_code ec;
        if (!std::filesystem::exists(next, ec) && std::filesystem::is_directory(resolved, ec)) {
            auto folded = [](std::string text) {
                for (auto& c : text)
                    if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
                return text;
            };
            const auto wanted = folded(part.u8string());
            for (const auto& entry : std::filesystem::directory_iterator(resolved, ec)) {
                if (folded(entry.path().filename().u8string()) == wanted) {
                    next = entry.path();
                    break;
                }
            }
        }
        resolved = next;
    }
    out_path = resolved.u8string();
    return true;
}

void GameHost::present_gameplay() {
    if (skip_pixels) return;
    memory->reconcile();
    const auto& life = world_.lifecycle;
    if (life.stage == 2 && life.boss_state != 2 && !life.scene && world_.savedata.options[3]) {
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
    if (always_hitbox && world_.menu.outer_scene == 100u && world_.lifecycle.scene == 0u &&
        world_.player.state != 1u && !(world_.lifecycle.scene == 1u && world_.lifecycle.practice == 0u)) {
        const U slow_bind = world_.gameplay.slow_binding;
        const std::int32_t slow_val = slow_bind < world_.scene.logical_input.size()
                                          ? static_cast<std::int32_t>(world_.scene.logical_input[slow_bind])
                                          : 0;
        if (slow_val <= 0) {
            const double px = crt_sse2::real(world_.player.position.x);
            const double py = crt_sse2::real(world_.player.position.y);
            const double sx = crt_sse2::real(world_.shake.x);
            const double sy = crt_sse2::real(world_.shake.y);
            const int om = render_queue.mode, oa = render_queue.alpha;
            const auto br = render_queue.bright_r, bg = render_queue.bright_g, bb = render_queue.bright_b;
            const int x1 = render_queue.area_x1, y1 = render_queue.area_y1, x2 = render_queue.area_x2,
                      y2 = render_queue.area_y2;
            render_queue.set_blend(1, 255);
            render_queue.set_bright(255, 255, 255);
            render_queue.set_area(32, 16, 416, 464);
            render_queue.set_motion(0.0f, 0.0f);
            if (high_refresh && motion_.player.valid) {
                render_queue.set_motion(static_cast<float>(px - motion_.player.x),
                                        static_cast<float>(py - motion_.player.y));
            }
            render_queue.draw_rota_graph_f(static_cast<float>(px + 32.0 + sx), static_cast<float>(py + 16.0 + sy),
                                           1.0, 0.0, world_.gameplay.slow_graph, 1, 0);
            render_queue.clear_motion();
            render_queue.set_blend(om, oa);
            render_queue.set_bright(br, bg, bb);
            render_queue.set_area(x1, y1, x2, y2);
        }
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

std::uint32_t GameHost::draw_line(U x1, U y1, U x2, U y2, U color, U width) {
    if (!skip_pixels) render_queue.draw_line(x1, y1, x2, y2, color, width);
    return 0;
}
std::uint32_t GameHost::draw_circle(U x, U y, U radius, U color, U fill) {
    if (!skip_pixels) render_queue.draw_circle(x, y, radius, color, fill != 0);
    return 0;
}

bool GameHost::open(std::string_view name, bool writing) {
    if (writing && isolated) return false;
    close();
    std::string path;
    if (!try_data_path(name, path)) return false;
    std::error_code ec;
    if (!writing && !std::filesystem::exists(std::filesystem::u8path(path), ec)) return false;
    if (writing) std::filesystem::create_directories(std::filesystem::u8path(path).parent_path(), ec);
    auto mode = writing ? (std::ios::out | std::ios::binary | std::ios::trunc) : (std::ios::in | std::ios::binary);
    save_file_.open(std::filesystem::u8path(path), mode);
    save_write_path_ = writing ? path : std::string();
    return save_file_.is_open();
}

std::size_t GameHost::read(std::uint8_t* dst, std::size_t size) {
    save_file_.read(reinterpret_cast<char*>(dst), std::streamsize(size));
    return std::size_t(save_file_.gcount());
}

void GameHost::write(const std::uint8_t* src, std::size_t size) {
    save_file_.write(reinterpret_cast<const char*>(src), std::streamsize(size));
}

void GameHost::close() {
    if (save_file_.is_open()) save_file_.close();
    save_file_.clear();
    if (!save_write_path_.empty()) {
        backend_.on_file_saved(save_write_path_.c_str());
        save_write_path_.clear();
    }
}

} // namespace kaikeidou
