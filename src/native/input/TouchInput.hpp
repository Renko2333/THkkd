#pragma once
#include "native/graphics/GlRenderer.hpp"
#include "native/application/Options.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gamepad.h>
#include <array>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace thkkd {

class TouchInput {
public:
    TouchInput();
    ~TouchInput();
    void close_gamepads();

    void set_config_path(std::string path);
    bool load_config();
    bool save_config() const;

    void clear_transient() noexcept;
    void handle_event(const SDL_Event& ev, kaikeidou::DirectInputBuffer& input);
    void sync_to_core(kaikeidou::GameRunner& core);
    void configure(const GameOptions& options) noexcept;

    void set_edit_mode(bool on) noexcept;
    bool edit_mode() const noexcept { return edit_mode_; }
    void reset_layout();
    void set_scene(unsigned scene) noexcept { controls_.set_scene(scene); }

    bool consume_menu_sheet_request() noexcept {
        bool v = menu_sheet_requested_;
        menu_sheet_requested_ = false;
        return v;
    }

    Rect viewport() const noexcept;
    void set_screen_size(int w, int h) noexcept {
        screen_w_ = std::max(1, w);
        screen_h_ = std::max(1, h);
        layout_.resize(screen_w_, screen_h_);
        clear_transient();
    }

    const std::vector<VirtualButtonVisual>& overlay_visuals();

private:
    using BtnId = TouchLayout::Button;
    struct Drag {
        BtnId button;
        float offset_x, offset_y;
    };
    bool hit_button(float nx, float ny, BtnId& out_id, Rect* out_btn = nullptr) const;

    std::vector<VirtualButtonVisual> visuals_;
    std::unordered_map<SDL_JoystickID, SDL_Gamepad*> gamepads_;
    std::string config_path_;
    TouchLayout layout_;
    TouchControls controls_;
    std::unordered_map<std::int64_t, Drag> drags_;
    std::array<std::uint8_t, 256> hw_keys_{};
    bool touch_enabled_ = false, show_buttons_ = false;
    bool edit_mode_ = false;
    int screen_w_ = 1280;
    int screen_h_ = 720;
    bool menu_sheet_requested_ = false;
};
}
