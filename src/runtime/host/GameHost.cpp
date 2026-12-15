#include "runtime/host/GameHost.hpp"
#include "core/frontend/MenuReplayFormat.hpp"
#include "core/shared/ThrowGuard.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>

namespace kaikeidou {

RenderQueue& shared_render_queue() {
    static RenderQueue q;
    return q;
}

GameHost::GameHost(GameState& state, std::string save_root, IPlatformBackend* backend)
    : GamePlatformServices(state, 24, true),
      save_root_(std::move(save_root)),
      backend_(backend),
      render_queue(shared_render_queue()),
      direct_motion(direct_motion_state) {
    native_ctx_.queue = &render_queue;
    native_ctx_.host_platform = this;
    native_ctx_.precision = 24;
}

void sync_direct_speeds(std::uint64_t fast_bits, std::uint64_t slow_bits) {
    double fast = 0.0, slow = 0.0;
    std::memcpy(&fast, &fast_bits, 8);
    std::memcpy(&slow, &slow_bits, 8);
    if (std::isfinite(fast) && fast > 0.0) direct_motion_state.buf.fast_speed = fast;
    if (std::isfinite(slow) && slow > 0.0) direct_motion_state.buf.slow_speed = slow;
}

bool apply_direct_movement(std::uint64_t& x, std::uint64_t& y, std::uint64_t old_x, std::uint64_t old_y,
                        std::uint64_t speed, std::uint32_t state, std::uint32_t cursor, bool replay) {
    auto real = [](std::uint64_t bits) {
        double value;
        std::memcpy(&value, &bits, 8);
        return value;
    };
    double rx = 0.0, ry = 0.0;
    if (!direct_motion_state.compute_motion(
            real(x), real(y), real(old_x), real(old_y), real(speed),
            state, cursor, replay, rx, ry)) {
        return false;
    }
    for (unsigned i = 0; i < 2; ++i) {
        std::uint64_t bits;
        const double src = (i == 0) ? rx : ry;
        std::memcpy(&bits, &src, 8);
        auto value = binary_float::binary64(bits);
        value = binary_float::rounded(value, 0, 24);
        const auto rounded = binary_float::to_binary64(value);
        if (i == 0) x = rounded;
        else y = rounded;
    }
    direct_motion_state.record_motion(real(x), real(y), cursor, replay);
    return true;
}

namespace {
using U = std::uint32_t;
using Bytes = std::vector<std::uint8_t>;

Bytes word(U n) {
    Bytes b(4);
    std::memcpy(b.data(), &n, 4);
    return b;
}

bool drawing(U n) {
    switch (n) {
    case 0x404830: case 0x4048a0: case 0x40dd90: case 0x41bb70:
    case 0x41c3c0: case 0x41c910: case 0x41dd00: case 0x41e460:
    case 0x41e5b0: case 0x41e7b0: case 0x421700: case 0x421760:
    case 0x42d190: case 0x437c90: case 0x437f00: return true;
    default: return false;
    }
}

double decode_f64(U lo, U hi) noexcept {
    const std::uint64_t bits = std::uint64_t(lo) | (std::uint64_t(hi) << 32);
    double v;
    std::memcpy(&v, &bits, 8);
    return v;
}

float decode_f32(U bits) noexcept {
    float v;
    std::memcpy(&v, &bits, 4);
    return v;
}

std::int32_t decode_i32(U v) noexcept { return static_cast<std::int32_t>(v); }
} // namespace

std::int32_t GameHost::call_backend(const MenuSceneRequest& r) const {
    if (!backend_) return 0;
    return backend_->platform_call(
        U(r.api),
        r.words.data(), U(r.words.size()),
        r.texts.data(), U(r.texts.size()),
        r.bytes.data(), U(r.bytes.size()));
}

bool GameHost::try_data_path(std::string_view name, std::string& out_path) const {
    if (name.empty() || save_root_.empty()) return false;
    std::string normalized(name);
    std::replace(normalized.begin(), normalized.end(), '\\', '/');
    auto p = std::filesystem::u8path(normalized).lexically_normal();
    if (p.is_absolute()) return false;
    for (const auto& part : p) if (part == "..") return false;
    auto resolved = std::filesystem::u8path(save_root_);
    for (const auto& part : p) {
        if (part.empty() || part == ".") continue;
        auto next = resolved / part;
        std::error_code ec;
        if (!std::filesystem::exists(next, ec) && std::filesystem::is_directory(resolved, ec)) {
            auto folded = [](std::string text) {
                for (auto& c : text) if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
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

bool GameHost::try_memory_string(U address, std::string& text) const {
    text.clear();
    if (!memory) return false;
    for (U i = 0; i < 16384; ++i) {
        std::uint8_t c = 0;
        if (!memory->try_byte(address + i, c)) return false;
        if (!c) return true;
        text.push_back(char(c));
    }
    return false;
}

void GameHost::ensure_ctx_bound() {
    if (!ctx_bound_ && memory) {
        native_ctx_.rebind(*memory);
        ctx_bound_ = true;
    }
}

void GameHost::draw_scene(U entry) {
    if (skip_pixels) return;
    ensure_ctx_bound();
    if (memory) memory->reconcile();
    const bool old_suppress = suppress_drawing_;
    rendering_snapshot_ = true;
    suppress_drawing_ = false;

    if (entry == 0x61d690u) {
        native_present_gameplay(native_ctx_, world_, render_queue, motion_, high_refresh);
    } else {
        native_ctx_.begin_frame();
        native_ctx_.push(0);
        switch (entry) {
        case 0x611db0u: native_display_611db0(native_ctx_); break;
        case 0x6128f0u: native_display_6128f0(native_ctx_); break;
        case 0x618c30u: native_display_618c30(native_ctx_); break;
        case 0x61d0f0u: native_draw_items(native_ctx_, world_, render_queue, motion_, false); break;
        case 0x619b80u: native_display_619b80(native_ctx_); break;
        case 0x65cd00u: native_display_65cd00(native_ctx_); break;
        case 0x619a80u: native_display_619a80(native_ctx_); break;
        case 0x61d450u: native_draw_bullets_smooth(native_ctx_, world_, render_queue, motion_, false); break;
        case 0x612480u: native_display_612480(native_ctx_); break;
        case 0x644bb0u: if (world_.fire.fire_lock != 0u) native_display_644bb0(native_ctx_); break;
        case 0x613560u: native_display_613560(native_ctx_); break;
        case 0x65cc50u: native_display_65cc50(native_ctx_); break;
        case 0x613250u: native_display_613250(native_ctx_); break;
        case 0x61d180u: native_display_61d180(native_ctx_); break;
        case 0x611ff0u: native_display_611ff0(native_ctx_); break;
        case 0x65c6d0u: native_display_65c6d0(native_ctx_); break;
        default: break;
        }
    }
    rendering_snapshot_ = false;
    suppress_drawing_ = old_suppress;
}

MediaPosition GameHost::position() const {
    MediaPosition result;
    const U step = world_.replay.cursor;
    result.music = step - music_start_;
    for (unsigned i=0; i<movies_.size(); ++i)
        result.movies[i] = movies_[i].playing ? step - movies_[i].origin : MediaPosition::inactive;
    return result;
}

void GameHost::position(const MediaPosition& value) {
    const U step = world_.replay.cursor;
    music_start_ = step - value.music;
    for (unsigned i=0; i<movies_.size(); ++i) {
        const U ticks = value.movies[i];
        movies_[i] = ticks == MediaPosition::inactive ? VideoClock{} : VideoClock{step - ticks,true};
    }
}

void GameHost::conversion_audio(bool enabled) {
    converting_ = enabled;
    if (enabled) {
        menu_music_ = world_.music;
        world_.music = {};
    } else {
        world_.music = menu_music_;
    }
}

void GameHost::sync_media(bool restore) {
    if (!backend_) return;
    if (silent || !restore) {
        backend_->transport(silent,0,0);
        return;
    }
    auto ms = [](U ticks) { return U(std::uint64_t(ticks) * 1000 / 60); };
    if (world_.resources.stage <= 2) {
        const auto position = this->position();
        for (unsigned i=0; i<movies_.size(); ++i) {
            if ((world_.resources.stage == 1) != (i != 0)) continue;
            const auto handle = world_.resources.handles[MediaPosition::slots[i]];
            const auto ticks = position.movies[i];
            if (ticks == MediaPosition::inactive) {
                call_backend({MenuSceneApi(0x406700),{handle,0},{},{}});
            } else {
                call_backend({MenuSceneApi::movie_seek,{handle,ms(ticks)},{},{}});
                call_backend({MenuSceneApi::movie_play,{handle,1,0},{},{}});
            }
        }
    }
    backend_->transport(false,world_.music.audio_handle,ms(world_.replay.cursor - music_start_));
}

void GameHost::begin_gameplay() {
    draw_scene(0x61d690u);
    suppress_drawing_ = true;
}

void GameHost::present_gameplay() {
    draw_scene(0x61d690u);
}

MenuScenePlatformResult GameHost::invoke(const MenuSceneRequest& r, MenuReplayFormatMemory* local) {
    U api = U(r.api);
    const auto& a = r.words;
    auto arg = [&](unsigned i) { return i < a.size() ? a[i] : 0u; };
    MenuScenePlatformResult out{0, world_.frame.registers.ecx, world_.frame.registers.edx, {}, {}};
    if ((suppress_drawing_ || skip_pixels) && drawing(api)) return out;
    if (rendering_snapshot_ && (api == 0x43e010 || api == 0x43e0d0 || api == 0x43fd40 ||
                                api == 0x440240 || api == 0x4425f0 || api == 0x4434d0)) return out;
    switch (api) {
    case 0x4425f0:
        if (arg(1) & 2u) {
            if (arg(2)) music_start_ = world_.replay.cursor;
        } else if (silent) break;
        [[fallthrough]];
    case 0x43e010:
    case 0x43e0d0:
    case 0x43fd40:
    case 0x440240:
    case 0x4434d0:
        if (!converting_) out.eax = U(call_backend(r));
        break;
    case 0x441b20:
        if (!silent) out.eax = U(call_backend(r));
        break;
    case 0x403e20:
        for (unsigned i=0; i<movies_.size(); ++i)
            if (world_.resources.handles[MediaPosition::slots[i]] == arg(0)) movies_[i] = {};
        out.eax = U(call_backend(r));
        break;
    case 0x406770:
    case 0x406690:
    case 0x406700:
        for (unsigned i=0; i<movies_.size(); ++i) {
            if (world_.resources.handles[MediaPosition::slots[i]] != arg(0)) continue;
            if (api == 0x406770) movies_[i].origin = world_.replay.cursor - U(std::uint64_t(arg(1))*60/1000);
            else movies_[i].playing = api == 0x406690;
            break;
        }
        if (!silent) out.eax = U(call_backend(r));
        break;
    case 0x466760: {
        platform_seed ^= platform_seed << 13;
        platform_seed ^= platform_seed >> 17;
        platform_seed ^= platform_seed << 5;
        const auto limit = arg(0) + 1u;
        out.eax = limit ? platform_seed % limit : 0;
        break;
    }
    case 0x443e20: out.eax = exiting ? U(-1) : 0; break;
    case 0x443db0: break;
    case 0x41b8e0:
        suppress_drawing_ = false;
        if (!skip_pixels) render_queue.begin_frame();
        out.eax = 0;
        break;
    case 0x40e6b0:
        if (skip_pixels) { ++frames; return out; }
        if (always_hitbox && world_.menu.outer_scene == 100u && world_.lifecycle.scene == 0u &&
            world_.player.word(0) != 1u && !(world_.lifecycle.scene == 1u && world_.lifecycle.practice == 0u)) {
            const U slow_bind = world_.gameplay.slow_binding;
            const std::int32_t slow_val = slow_bind < world_.scene.logical_input.size()
                ? static_cast<std::int32_t>(world_.scene.logical_input[slow_bind]) : 0;
            if (slow_val <= 0) {
                const double px = MotionTracker::read_f64(world_.player.data.data() + 0x90);
                const double py = MotionTracker::read_f64(world_.player.data.data() + 0x98);
                const double sx = MotionTracker::read_f64(world_.shake.data.data() + 0x18);
                const double sy = MotionTracker::read_f64(world_.shake.data.data() + 0x10);
                const int om = render_queue.mode, oa = render_queue.alpha;
                const auto br = render_queue.bright_r, bg = render_queue.bright_g, bb = render_queue.bright_b;
                const int x1 = render_queue.area_x1, y1 = render_queue.area_y1, x2 = render_queue.area_x2, y2 = render_queue.area_y2;
                render_queue.set_blend(1, 255);
                render_queue.set_bright(255, 255, 255);
                render_queue.set_area(32, 16, 416, 464);
                render_queue.set_motion(0.0f, 0.0f);
                if (high_refresh && motion_.player.valid) {
                    render_queue.set_motion(
                        static_cast<float>(px - motion_.player.x),
                        static_cast<float>(py - motion_.player.y));
                }
                render_queue.draw_rota_graph_f(static_cast<float>(px + 32.0 + sx),
                                               static_cast<float>(py + 16.0 + sy),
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
        out.eax = 0;
        break;
    case 0x404830: render_queue.set_blend(decode_i32(arg(0)), decode_i32(arg(1))); break;
    case 0x4048a0: render_queue.set_bright(decode_i32(arg(0)), decode_i32(arg(1)), decode_i32(arg(2))); break;
    case 0x40dd90: render_queue.set_area(decode_i32(arg(0)), decode_i32(arg(1)), decode_i32(arg(2)), decode_i32(arg(3))); break;
    case 0x40a9a0: {
        float m[16]{};
        for (unsigned i = 0; i < 16 && i < a.size(); ++i) m[i] = decode_f32(arg(i));
        render_queue.set_viewport(m);
        break;
    }
    case 0x41bb70: render_queue.draw_graph(decode_i32(arg(0)), decode_i32(arg(1)), arg(2), decode_i32(arg(3))); break;
    case 0x41c3c0: render_queue.draw_rota_graph(decode_i32(arg(0)), decode_i32(arg(1)), decode_f64(arg(2), arg(3)), decode_f64(arg(4), arg(5)), arg(6), decode_i32(arg(7)), decode_i32(arg(8))); break;
    case 0x41c910: render_queue.draw_rota_graph_f(decode_f32(arg(0)), decode_f32(arg(1)), decode_f64(arg(2), arg(3)), decode_f64(arg(4), arg(5)), arg(6), decode_i32(arg(7)), decode_i32(arg(8))); break;
    case 0x421700: render_queue.draw_modi_graph_f(decode_f32(arg(0)), decode_f32(arg(1)), decode_f32(arg(2)), decode_f32(arg(3)), decode_f32(arg(4)), decode_f32(arg(5)), decode_f32(arg(6)), decode_f32(arg(7)), arg(8), decode_i32(arg(9))); break;
    case 0x421760: render_queue.draw_box(decode_i32(arg(0)), decode_i32(arg(1)), decode_i32(arg(2)), decode_i32(arg(3)), arg(4), decode_i32(arg(5))); break;
    case 0x41e7b0: render_queue.draw_pixel(decode_i32(arg(0)), decode_i32(arg(1)), arg(2)); break;
    case 0x41e460: render_queue.draw_circle(decode_i32(arg(0)), decode_i32(arg(1)), decode_i32(arg(2)), arg(3), a.size() < 5 || arg(4) != 0); break;
    case 0x41e5b0: render_queue.draw_triangle(decode_i32(arg(0)), decode_i32(arg(1)), decode_i32(arg(2)), decode_i32(arg(3)), decode_i32(arg(4)), decode_i32(arg(5)), arg(6), decode_i32(arg(7))); break;
    case 0x42d190: render_queue.draw_line(decode_i32(arg(0)), decode_i32(arg(1)), decode_i32(arg(2)), decode_i32(arg(3)), arg(4), arg(5) ? decode_i32(arg(5)) : 1); break;
    case 0x41dd00: render_queue.draw_polygon_3d(r.bytes.data(), arg(1), arg(2), decode_i32(arg(3))); break;
    case 0x437c90:
        if (!r.texts.empty()) {
            render_queue.draw_string(decode_i32(arg(0)), decode_i32(arg(1)),
                                     r.texts[0].data(), r.texts[0].size(),
                                     arg(2), arg(3), arg(4), arg(5));
        }
        break;
    case 0x43d9f0:
        out.bytes.resize(256);
        std::memcpy(out.bytes.data(), direct_motion.buf.keys.data(), 256);
        break;
    case 0x43da40:
        out.eax = direct_motion.buf.pad_state;
        break;
    case 0x437fd0: out.eax = U(std::uint64_t(frames) * 1000 / 60); break;
    case 0x69722c: break;
    case 0x443d40: out.eax = 1; break;
    case 0x4049a0: out.eax = (arg(0) << 16) | (arg(1) << 8) | arg(2); break;
    case 0x43c2c0: {
        out.eax = U(call_backend(r));
        std::vector<U> handles(arg(0));
        if (backend_ && !handles.empty()) {
            backend_->read_div_handles(handles.data(), U(handles.size()));
        }
        Bytes bytes(handles.size() * 4);
        std::memcpy(bytes.data(), handles.data(), bytes.size());
        out.writes.push_back({arg(5), std::move(bytes)});
        break;
    }
    case 0x432c20:
        out.eax = U(call_backend(r));
        out.writes.push_back({0x8b63f4, word(out.eax)});
        break;
    case 0x4331b0:
        render_queue.set_default_font_size(decode_i32(arg(0)));
        out.eax = U(call_backend(r));
        break;
    case 0x437f00: {
        std::string formatted;
        if (!r.texts.empty()) {
            const auto format = r.texts[0];
            unsigned argument = 3, text_argument = 1;
            for (std::size_t i = 0; i < format.size(); ++i) {
                if (format[i] != '%') { formatted += format[i]; continue; }
                if (i + 1 < format.size() && format[i + 1] == '%') { formatted += '%'; ++i; continue; }
                const auto start = i;
                while (++i < format.size() && std::string_view("diuxXofFeEgGsc").find(format[i]) == std::string_view::npos) {}
                if (i == format.size()) break;
                const std::string spec(format.substr(start, i - start + 1));
                char buf[4096]{};
                if (format[i] == 's') {
                    std::string value;
                    if (text_argument < r.texts.size()) {
                        value = std::string(r.texts[text_argument++]);
                        if (argument < a.size()) ++argument;
                    } else if (argument < a.size()) {
                        try_memory_string(arg(argument++), value);
                    }
                    std::snprintf(buf, sizeof(buf), spec.c_str(), value.c_str());
                } else if (std::string_view("fFeEgG").find(format[i]) != std::string_view::npos) {
                    const U lo = argument < a.size() ? arg(argument++) : 0;
                    const U hi = argument < a.size() ? arg(argument++) : 0;
                    std::snprintf(buf, sizeof(buf), spec.c_str(), decode_f64(lo, hi));
                } else {
                    const U v = argument < a.size() ? arg(argument++) : 0;
                    std::snprintf(buf, sizeof(buf), spec.c_str(), v);
                }
                formatted += buf;
            }
        }
        render_queue.draw_string(decode_i32(arg(0)), decode_i32(arg(1)),
                                 formatted.data(), formatted.size(),
                                 arg(2), world_.scene.default_font, 0, 0);
        out.eax = 0;
        break;
    }
    case 0x455740: {
        if (!local) return out;
        out.eax = format_menu_replay_integer(*local, {arg(0), arg(1), arg(2), arg(3)});
        break;
    }
    case 0x656c70: out.eax = U(input_count(arg(0))); break;
    case 0x438f70: break;
    case 0x4f4572: {
        std::string path;
        if (r.texts.size() < 2 || !try_data_path(r.texts[0], path)) { out.eax = 0; break; }
        const bool writing = r.texts[1].find('w') != std::string::npos;
        if (writing) {
            std::error_code ec;
            std::filesystem::create_directories(std::filesystem::u8path(path).parent_path(), ec);
        }
        auto mode = writing ? (std::ios::out | std::ios::binary | std::ios::trunc) : (std::ios::in | std::ios::binary);
        std::fstream file(std::filesystem::u8path(path), mode);
        if (!file.is_open()) { out.eax = 0; break; }
        out.eax = ++next_handle_;
        config_files_.emplace(out.eax, ConfigFile{std::move(file), writing ? std::move(path) : std::string{}});
        break;
    }
    case 0x4f4366: {
        auto it = config_files_.find(a[2]);
        if (it == config_files_.end()) break;
        Bytes bytes;
        char c;
        while (bytes.size() + 1 < a[1] && it->second.stream.get(c)) {
            bytes.push_back(std::uint8_t(c));
            if (c == '\n') break;
        }
        if (bytes.empty()) break;
        bytes.push_back(0);
        out.writes.push_back({a[0], std::move(bytes)});
        out.eax = a[0];
        break;
    }
    case 0x4f4257: {
        auto it = config_files_.find(a[1]);
        if (it != config_files_.end() && !r.texts.empty()) it->second.stream << r.texts[0];
        break;
    }
    case 0x4f4600: {
        close_config(a[0]);
        out.eax = 0;
        break;
    }
    default:
        if (api >= 0x600000 && api < 0x690000) draw_scene(api);
        else out.eax = U(call_backend(r));
        break;
    }
    return out;
}

void GameHost::close_config(U handle) {
    auto it = config_files_.find(handle);
    if (it == config_files_.end()) return;
    auto path = std::move(it->second.write_path);
    config_files_.erase(it);
    if (!path.empty()) saved(path);
}

ApplicationStartupPlatformResult GameHost::invoke(const ApplicationStartupRequest& r) {
    std::vector<std::string_view> views(r.texts.begin(), r.texts.end());
    MenuScenePlatformResult m = invoke(MenuSceneRequest{static_cast<MenuSceneApi>(r.api), r.words, std::move(views), {}}, nullptr);
    ApplicationStartupPlatformResult out{m.eax, {}};
    for (auto& w : m.writes) out.writes.push_back({w.address, std::move(w.bytes)});
    return out;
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
        if (backend_) backend_->on_file_saved(save_write_path_.c_str());
        save_write_path_.clear();
    }
}

} // namespace kaikeidou
