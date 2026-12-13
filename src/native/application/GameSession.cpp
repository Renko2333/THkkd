#include "native/application/GameSession.hpp"
#include <algorithm>
#include <cstdio>

namespace thkkd {
GameSession::GameSession(SDL_Window* window, std::string assets, std::string saves)
    : window_(window), saves_(std::move(saves)), assets_(std::move(assets)),
      backend_(core_, assets_, renderer_, text_, audio_) {}

GameSession::~GameSession() {
    backend_.clear_runtime_resources();
    core_.stop();
    renderer_.shutdown();
    audio_.shutdown();
    if (context_) SDL_GL_DestroyContext(context_);
}

bool GameSession::initialize(const GameOptions& options, const std::vector<const char*>& fonts,
                             std::vector<std::uint8_t> fallback) {
    context_ = SDL_GL_CreateContext(window_);
    if (!context_ || !SDL_GL_MakeCurrent(window_, context_)) return false;
    SDL_GL_SetSwapInterval(1);
    if (!text_.load_fonts(fonts, std::move(fallback)) || !renderer_.init(&text_)) return false;
    audio_.init();
    input_.set_config_path(saves_ + "/touch_layout.cfg");
    input_.load_config();
    resize();
    configure(options);
    return true;
}

void GameSession::configure(const GameOptions& options) {
    core_.set_high_refresh(options.high_refresh);
    core_.set_always_hitbox(options.hitbox);
    if (audio_.music_enabled() != options.music) audio_.set_music_enabled(options.music);
    input_.configure(options);
    renderer_.set_screen_size(width_, height_, input_.viewport());
}

void GameSession::resize() {
    SDL_GetWindowSizeInPixels(window_, &width_, &height_);
    input_.set_screen_size(width_, height_);
    renderer_.set_screen_size(width_, height_, input_.viewport());
}

void GameSession::reset_clock() {
    accumulator_ = 0;
    fps_time_ = previous_ = SDL_GetTicksNS();
    fps_[0] = '\0';
    frames_ = 0;
}

bool GameSession::start() {
    if (!assets_.load_index()) return false;
    backend_.clear_runtime_resources();
    input_.clear_transient();
    renderer_.invalidate_serial();
    running_ = core_.start(saves_, &backend_) == 0;
    if (!running_) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", core_.last_error().c_str());
        return false;
    }
    input_.set_scene(core_.input_scene());
    reset_clock();
    return true;
}

bool GameSession::restore() {
    if (!renderer_.init(&text_) || !backend_.restore_textures()) return false;
    resize();
    return true;
}

bool GameSession::event(const SDL_Event& event) {
    switch (event.type) {
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        resize();
        break;
    case SDL_EVENT_RENDER_DEVICE_RESET:
        if (auto current = SDL_GL_GetCurrentContext()) context_ = current;
        return restore();
    default:
        input_.handle_event(event, core_.direct_input());
    }
    return true;
}

bool GameSession::suspend(bool suspended) {
    if (suspended == suspended_) return true;
    input_.clear_transient();
    core_.reset_input();
    if (suspended) {
        backend_.suspend_media();
    } else {
        if (auto current = SDL_GL_GetCurrentContext()) {
            if (context_ != current) {
                context_ = current;
                if (!restore()) return false;
            }
        } else if (!SDL_GL_MakeCurrent(window_, context_)) return false;
        SDL_GL_SetSwapInterval(1);
        renderer_.invalidate_serial();
        backend_.resume_media();
        reset_clock();
    }
    suspended_ = suspended;
    return true;
}

bool GameSession::open_replay(const std::string& path) {
    if (core_.open_replay(path) != 0) return false;
    input_.clear_transient();
    input_.set_scene(core_.input_scene());
    renderer_.invalidate_serial();
    reset_clock();
    return true;
}

bool GameSession::restart() {
    if (!core_.restart_stage()) return false;
    renderer_.invalidate_serial();
    return true;
}

void GameSession::draw(float extra) {
    renderer_.present(core_.render_queue(), extra,
        [&](std::uint32_t h, int ds) { return backend_.resolve_font(h, ds); },
        input_.overlay_visuals(), core_.render_header().fps_shown && fps_[0] ? fps_ : nullptr);
    SDL_GL_SwapWindow(window_);
}

void GameSession::present_still() {
    if (running_) {
        draw(0);
        return;
    }
    glScissor(0, 0, width_, height_);
    glClearColor(0.05f, 0.06f, 0.09f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    SDL_GL_SwapWindow(window_);
}

int GameSession::frame() {
    constexpr Uint64 unit = SDL_NS_PER_SECOND;
    const Uint64 now = SDL_GetTicksNS();
    accumulator_ = std::min<Uint64>(accumulator_ + (now - previous_) * 60, 4 * unit);
    previous_ = now;
    const bool high = core_.high_refresh();
    if (!high && accumulator_ < unit) {
        SDL_DelayNS((unit - accumulator_) / 60);
        return 0;
    }
    while (accumulator_ >= unit) {
        accumulator_ -= unit;
        input_.sync_to_core(core_);
        const int result = core_.step();
        if (result) {
            running_ = false;
            if (result < 0) {
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", core_.last_error().c_str());
                suspend(true);
            }
            return result;
        }
        input_.set_scene(core_.input_scene());
    }
    backend_.sync_videos();
    draw(high ? static_cast<float>(double(accumulator_) / unit) : 0.f);
    if (core_.render_header().fps_shown) {
        ++frames_;
        if (now - fps_time_ >= unit / 4) {
            std::snprintf(fps_, sizeof(fps_), "%.1fFPS", double(frames_) * unit / (now - fps_time_));
            fps_time_ = now;
            frames_ = 0;
        }
    }
    return 0;
}
}
