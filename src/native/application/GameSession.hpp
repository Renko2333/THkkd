#pragma once
#include "native/NativeBackend.hpp"
#include "native/application/Options.hpp"
#include "native/input/TouchInput.hpp"
#include <SDL3/SDL.h>

namespace thkkd {
class GameSession {
public:
    GameSession(SDL_Window* window, std::string assets, std::string saves);
    ~GameSession();

    bool initialize(const GameOptions& options, const std::vector<const char*>& fonts,
                    std::vector<std::uint8_t> fallback);
    void unload();
    bool start();
    bool running() const noexcept { return running_; }
    bool event(const SDL_Event& event);
    void configure(const GameOptions& options);
    bool suspend(bool suspended);
    bool open_replay(const std::string& path);
    bool restart();
    int frame();
    void present_still(const Overlay* overlay = nullptr);
    TextAtlas& text() noexcept { return text_; }
    void stop_editing() { input_.set_edit_mode(false); }
    bool wants_settings() { return input_.consume_menu_sheet_request(); }
    void edit_layout() { input_.set_edit_mode(true); }
    bool editing() const noexcept { return input_.edit_mode(); }

private:
    void resize();
    bool restore();
    void set_refresh();
    void reset_clock();
    void draw(float extra);

    SDL_Window* window_;
    SDL_GLContext context_ = nullptr;
    std::string saves_;
    AssetStore assets_;
    kaikeidou::GameRunner core_;
    AudioEngine audio_;
    TextAtlas text_;
    GlRenderer renderer_;
    NativeBackend backend_;
    TouchInput input_;
    int width_ = 0, height_ = 0;
    bool suspended_ = false, running_ = false;
    Uint64 frame_period_ = 0, next_frame_ = 0;
    Uint64 previous_ = 0, accumulator_ = 0, fps_time_ = 0;
    unsigned frames_ = 0;
    char fps_[32]{};
};
}
