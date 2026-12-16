#include "storage/Preferences.hpp"
#include "native/application/NativeSession.hpp"
#include "native/application/Installation.hpp"
#include <algorithm>
#include <cstdio>

namespace thkkd {
NativeSession::NativeSession(SDL_Window* window, std::string assets, std::string saves)
    : window_(window), saves_(std::move(saves)), assets_dir_(std::move(assets)),
      backend_(core_, assets_, renderer_, text_, audio_) {
    Installation::recover(std::filesystem::u8path(assets_dir_));
}

NativeSession::~NativeSession() {
    unload();
    renderer_.shutdown();
    audio_.shutdown();
    if (context_) SDL_GL_DestroyContext(context_);
}

bool NativeSession::initialize(const std::vector<const char*>& fonts,
                             std::vector<std::uint8_t> fallback) {
    context_ = SDL_GL_CreateContext(window_);
    if (!context_ || !SDL_GL_MakeCurrent(window_, context_)) return false;
    set_refresh();
    if (!text_.load_fonts(fonts, std::move(fallback)) || !renderer_.init(&text_)) return false;
    audio_.init();
    input_.set_config_path(saves_ + "/" + kaikeidou::preferences::layoutFile);
    input_.load_config();
    resize();
    return true;
}

void NativeSession::configure() {
    using S = kaikeidou::Setting;
    const auto& options = settings();
    revision_ = core_.settings_revision();
    core_.set_high_refresh(options[S::Smooth] != 0);
    core_.set_always_hitbox(options[S::Hitbox] != 0);
    audio_.setMusicEnabled(options[S::Music] != 0);
    input_.configure(options);
    renderer_.set_screen_size(width_, height_, input_.viewport());
}

void NativeSession::resize() {
    SDL_GetWindowSizeInPixels(window_, &width_, &height_);
    input_.set_screen_size(width_, height_);
    renderer_.set_screen_size(width_, height_, input_.viewport());
}

void NativeSession::set_refresh() {
    const auto* mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window_));
    const double hz = mode ? mode->refresh_rate : 0;
    refresh_period_ = Uint64(SDL_NS_PER_SECOND / (hz > 0 ? hz : 60.));
#ifdef _WIN32
    SDL_GL_SetSwapInterval(accelerating_ ? 0 : 1);
    frame_period_ = refresh_period_;
#else
    const bool synced = SDL_GL_SetSwapInterval(accelerating_ ? 0 : 1);
    frame_period_ = synced && hz > 0 ? 0 : refresh_period_;
#endif
    next_frame_ = 0;
}

void NativeSession::reset_clock() {
    accumulator_ = next_frame_ = 0;
    fps_time_ = previous_ = SDL_GetTicksNS();
    fps_[0] = '\0';
    frames_ = 0;
}

void NativeSession::unload() {
    running_ = false;
    backend_.clear_runtime_resources();
    core_.stop();
    assets_.close();
}

bool NativeSession::start() {
    if (running_) unload();
    std::string error;
    bool mounted = assets_.mount(assets_dir_, error);
#ifdef _WIN32
    if (!mounted) {
        const char* base = SDL_GetBasePath();
        if (base) mounted = assets_.mount(base, error);
    }
#endif
    if (!mounted) {
        kaikeidou::RuntimeSettings saved;
        kaikeidou::preferences::loadControls(saves_, saved);
        input_.configure(saved);
        return false;
    }
    input_.clear_transient();
    renderer_.invalidate_serial();
    running_ = core_.start(saves_, backend_) == 0;
    if (!running_) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", core_.last_error().c_str());
        return false;
    }
    configure();
    input_.set_scene(core_.input_scene());
    reset_clock();
    return true;
}

bool NativeSession::restore() {
    if (!renderer_.init(&text_) || !backend_.restore_textures()) return false;
    resize();
    return true;
}

bool NativeSession::event(const SDL_Event& event) {
    switch (event.type) {
    case SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED:
        if (event.display.displayID == SDL_GetDisplayForWindow(window_)) set_refresh();
        break;
    case SDL_EVENT_WINDOW_ENTER_FULLSCREEN:
    case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN:
    case SDL_EVENT_WINDOW_DISPLAY_CHANGED:
        set_refresh();
        break;
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        resize();
        break;
    case SDL_EVENT_RENDER_DEVICE_RESET:
        if (auto current = SDL_GL_GetCurrentContext()) context_ = current;
        return restore();
    default:
        const bool editing = input_.edit_mode();
        input_.handle_event(event, core_.direct_input());
        if (editing && !input_.edit_mode()) {
            resize();
            complete();
        }
    }
    return true;
}

bool NativeSession::suspend(bool suspended) {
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
        set_refresh();
        renderer_.invalidate_serial();
        backend_.resume_media();
        reset_clock();
    }
    suspended_ = suspended;
    return true;
}

kaikeidou::HostAction NativeSession::take_action(std::string& path) {
    auto action = core_.take_action(path);
    if (action == kaikeidou::HostAction::EditLayout) {
        input_.set_edit_mode(true);
        resize();
        return kaikeidou::HostAction::None;
    }
    return action;
}

void NativeSession::complete(std::string message, std::string replay) {
    input_.clear_transient();
    core_.complete_action(std::move(message), std::move(replay));
    input_.set_scene(core_.input_scene());
    renderer_.invalidate_serial();
    reset_clock();
}

void NativeSession::draw(float extra) {
    renderer_.present(core_.render_queue(), extra,
        [&](std::uint32_t h, int ds) { return backend_.resolve_font(h, ds); },
        input_.overlay_visuals(), core_.render_header().fps_shown && fps_[0] ? fps_ : nullptr);
}

void NativeSession::present_still(const Overlay* overlay) {
    if (running_) draw(0);
    else {
        glScissor(0, 0, width_, height_);
        glClearColor(0.025f, 0.052f, 0.092f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }
    if (overlay) renderer_.present_overlay(*overlay);
    SDL_GL_SwapWindow(window_);
}

int NativeSession::update() {
    const int result = core_.step();
    if (result) {
        running_ = false;
        if (result < 0) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", core_.last_error().c_str());
            suspend(true);
        }
        return result;
    }
    const auto scene = core_.input_scene();
    input_.set_scene(scene);
    if (!scene && revision_ != core_.settings_revision()) configure();
    return 0;
}

int NativeSession::frame() {
    constexpr Uint64 unit = SDL_NS_PER_SECOND;
    const Uint64 now = SDL_GetTicksNS();
    const bool high = core_.high_refresh();
    if (accelerating_) {
        input_.sync_to_core(core_);
        if (core_.advancing() || core_.fast_forward()) {
            if (now < next_frame_) {
                const auto budget = std::min<Uint64>(4000, (next_frame_ - now) / 1000);
                const auto result = core_.advance(unsigned(budget));
                input_.set_scene(core_.input_scene());
                return result;
            }
            next_frame_ = now + (high ? refresh_period_ : unit / 60);
        } else {
            accelerating_ = false;
            set_refresh();
            reset_clock();
        }
        if (int result = update()) return result;
    } else {
        accumulator_ = std::min<Uint64>(accumulator_ + (now - previous_) * 60, 4 * unit);
        previous_ = now;
        if (high && frame_period_) {
            if (now < next_frame_) {
                SDL_DelayNS(next_frame_ - now);
                return 0;
            }
            if (now - next_frame_ > frame_period_) next_frame_ = now;
            next_frame_ += frame_period_;
        }
        if (!high && accumulator_ < unit) {
            SDL_DelayNS((unit - accumulator_) / 60);
            return 0;
        }
        while (accumulator_ >= unit) {
            accumulator_ -= unit;
            input_.sync_to_core(core_);
            if (int result = update()) return result;
            if (core_.advancing() || core_.fast_forward()) {
                accelerating_ = true;
                set_refresh();
                accumulator_ = 0;
                next_frame_ = now + (high ? refresh_period_ : unit / 60);
                break;
            }
        }
    }
    backend_.sync_videos();
    draw(high ? static_cast<float>(double(accumulator_) / unit) : 0.f);
    SDL_GL_SwapWindow(window_);
    if (core_.render_header().fps_shown) {
        ++frames_;
        if (now >= fps_time_ + unit / 4) {
            std::snprintf(fps_, sizeof(fps_), "%.1fFPS", double(frames_) * unit / (now - fps_time_));
            fps_time_ = now;
            frames_ = 0;
        }
    }
    return 0;
}
}
