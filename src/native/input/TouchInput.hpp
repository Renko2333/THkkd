#pragma once
#include "native/graphics/GlRenderer.hpp"
#include "runtime/input/TouchControls.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gamepad.h>
#include <array>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace thkkd {

enum class MenuPress { None, Confirm, Back };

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
    MenuPress menu_press(const SDL_Event& event) const;
    void sync_to_core(kaikeidou::GameRunner& core);
    void configure(const kaikeidou::RuntimeSettings& options) noexcept;

    void set_edit_mode(bool on, bool save = true) noexcept;
    bool edit_mode() const noexcept { return edit_mode_; }
    void reset_layout();
    void set_scene(unsigned scene) noexcept {
        controls_.set_scene(scene);
        menu_ = !(scene & (kaikeidou::GameRunner::Gameplay | kaikeidou::GameRunner::Dialogue));
        replay_ = !menu_ && (scene & kaikeidou::GameRunner::Replay);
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
    TouchLayout::Positions before_edit_{};
    TouchControls controls_;
    std::unordered_map<std::int64_t, Drag> drags_;
    std::array<std::uint8_t, 256> hw_keys_{};
    bool touch_enabled_ = false, replay_ = false, menu_ = true;
    kaikeidou::RuntimeSettings::Keys keyboard_ = kaikeidou::RuntimeSettings::keys;
    kaikeidou::RuntimeSettings::Keys pad_ = kaikeidou::RuntimeSettings::buttons;
    std::array<std::string,5> labels_;
    bool edit_mode_ = false;
    int screen_w_ = 1280;
    int screen_h_ = 720;
    bool visible(BtnId id) const { return edit_mode_ || !replay_ || id == BtnId::Pause || id == BtnId::Fast; }
    int button_count() const { return edit_mode_ ? 7 : replay_ ? 5 : 4; }
};
}
