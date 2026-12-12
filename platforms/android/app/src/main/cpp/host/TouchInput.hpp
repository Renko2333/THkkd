#pragma once
#include "native/graphics/GlesRenderer.hpp"
#include "runtime/input/DirectInput.hpp"
#include "runtime/input/TouchLayout.hpp"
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
    void handle_event(const SDL_Event& ev);
    void sync_to_core(kaikeidou::DirectInputBuffer& buf,
                      bool is_gameplay,
                      bool is_dialogue,
                      bool is_replaying);

    void set_touch_sensitivity(float percent) noexcept { sensitivity_ = percent / 100.0f; }
    void set_double_tap_bomb(bool on) noexcept { double_tap_bomb_ = on; }
    void set_slow_toggle_mode(bool on) noexcept;
    bool slow_toggle_mode() const noexcept { return slow_toggle_mode_; }
    void set_unlimited_touch(bool on) noexcept { unlimited_touch_ = on; }
    bool unlimited_touch() const noexcept { return unlimited_touch_; }

    void set_edit_mode(bool on) noexcept;
    bool edit_mode() const noexcept { return edit_mode_; }
    void reset_layout();
    void set_scene_flags(bool is_gameplay, bool is_dialogue, bool is_replaying) noexcept {
        is_gameplay_ = is_gameplay && !is_replaying;
        moves_player_ = (is_gameplay || is_dialogue) && !is_replaying;
    }

    bool consume_menu_sheet_request() noexcept {
        bool v = menu_sheet_requested_;
        menu_sheet_requested_ = false;
        return v;
    }

    const Rect& viewport() const { return layout_.game; }
    void set_screen_size(int w, int h) noexcept {
        screen_w_ = std::max(1, w);
        screen_h_ = std::max(1, h);
        layout_.resize(screen_w_, screen_h_);
        clear_transient();
    }

    const std::vector<VirtualButtonVisual>& overlay_visuals(bool is_gameplay);

private:
    using BtnId = TouchLayout::Button;

    struct PointerState {
        float x = 0, y = 0;
        float start_x = 0, start_y = 0;
        std::uint64_t time_ms = 0;
        bool moved = false;
        bool gesture = false;
        bool multi = false;
        bool tap_candidate = false;
        bool is_button = false;
        BtnId btn_id = BtnId::FireToggle;
        float drag_off_x = 0, drag_off_y = 0;
        std::uint64_t last_gesture_ms = 0;
    };

    double touch_scale_px() const noexcept { return 480.0 / layout_.game.h; }
    float game_dist(float dx, float dy) const noexcept {
        const double s = touch_scale_px();
        const double sw = static_cast<double>(std::max(1, screen_w_));
        const double sh = static_cast<double>(std::max(1, screen_h_));
        return static_cast<float>(std::hypot(static_cast<double>(dx) * sw * s, static_cast<double>(dy) * sh * s));
    }
    bool hit_button(float nx, float ny, BtnId& out_id, Rect* out_btn = nullptr) const;
    void pulse(int scan, int ticks = 2);

    std::vector<VirtualButtonVisual> visuals_;
    std::unordered_map<SDL_JoystickID, SDL_Gamepad*> gamepads_;
    std::string config_path_;
    TouchLayout layout_;
    std::unordered_map<std::int64_t, PointerState> pointers_;
    std::array<std::uint8_t, 256> hw_keys_{};
    std::unordered_map<int, int> pulses_;

    bool fire_toggled_ = true;
    bool slow_toggle_mode_ = true;
    bool slow_toggled_ = false;
    bool slow_held_ = false;
    bool unlimited_touch_ = true;
    bool edit_mode_ = false;
    bool is_gameplay_ = false;
    bool moves_player_ = false;
    bool double_tap_bomb_ = true;
    float sensitivity_ = 1.0f;
    int screen_w_ = 1280;
    int screen_h_ = 720;

    bool has_player_ = false;
    double player_x_ = 0.0, player_y_ = 0.0;
    double fast_speed_ = 0.0, slow_speed_ = 0.0;
    bool has_target_ = false;
    double target_x_ = 0.0, target_y_ = 0.0;
    bool reanchor_touch_ = false;

    bool menu_back_sent_ = false;
    bool has_last_tap_ = false;
    float last_tap_x_ = 0, last_tap_y_ = 0;
    std::uint64_t last_tap_ms_ = 0;

    bool confirm_held_ = false;
    bool confirm_release_ = false;
    bool dialogue_advance_ = false;
    bool dialogue_routing_ = false;
    std::uint32_t pad_bits_ = 0;
    bool menu_sheet_requested_ = false;
};

} // namespace thkkd
