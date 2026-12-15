#pragma once
#include "native/NativeBackend.hpp"
#include "native/input/TouchInput.hpp"
#include <SDL3/SDL.h>

namespace thkkd {
class NativeSession {
public:
    NativeSession(SDL_Window* window, std::string assets, std::string saves);
    ~NativeSession();

    bool initialize(const std::vector<const char*>& fonts,
                    std::vector<std::uint8_t> fallback);
    void unload();
    bool start();
    bool running() const noexcept { return running_; }
    bool event(const SDL_Event& event);
    kaikeidou::RuntimeSettings& settings() { return core_.settings(); }
    kaikeidou::DisplayOptions& display() { return core_.display(); }
    kaikeidou::HostAction take_action(std::string& path);
    void restored(std::vector<std::string> legacy) { core_.restored(std::move(legacy)); }
    void complete(std::string message = {}, std::string replay = {});
    bool suspend(bool suspended);
    int frame();
    void present_still(const Overlay* overlay = nullptr);
    void present_import(const std::string& message, int progress = -1, bool cancellable = false);
    MenuPress import_press(const SDL_Event& event, bool cancel = false) const;
    bool can_import() const { return core_.can_import(); }
    bool editing() const noexcept { return input_.edit_mode(); }

private:
    void configure();
    void resize();
    int update();
    bool restore();
    void set_refresh();
    void reset_clock();
    void draw(float extra);

    SDL_Window* window_;
    SDL_GLContext context_ = nullptr;
    std::string saves_, assets_dir_;
    AssetStore assets_;
    kaikeidou::GameRunner core_;
    AudioEngine audio_;
    TextAtlas text_;
    GlRenderer renderer_;
    NativeBackend backend_;
    TouchInput input_;
    int width_ = 0, height_ = 0;
    bool suspended_ = false, running_ = false;
    unsigned revision_ = 0;
    bool accelerating_ = false;
    Uint64 frame_period_ = 0, next_frame_ = 0, refresh_period_ = 0;
    Uint64 previous_ = 0, accumulator_ = 0, fps_time_ = 0;
    unsigned frames_ = 0;
    char fps_[32]{};
};
}
