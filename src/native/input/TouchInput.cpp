#include "TouchInput.hpp"
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <filesystem>

namespace thkkd {

namespace {
constexpr int kScanEsc = 1;
constexpr int kScanZ = 44;
constexpr int kScanX = 45;
constexpr int kScanC = 46;
constexpr int kScanCtrl = 29;
constexpr int kScanShift = 42;
constexpr int kScanEnter = 28;
constexpr int kScanSpace = 57;
constexpr int kScanUp = 200;
constexpr int kScanLeft = 203;
constexpr int kScanRight = 205;
constexpr int kScanDown = 208;
constexpr int kScanR = 19;
struct PadButton { SDL_GamepadButton button; unsigned code; };
constexpr PadButton pad_buttons[]{
    {SDL_GAMEPAD_BUTTON_SOUTH,0}, {SDL_GAMEPAD_BUTTON_EAST,1}, {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,2},
    {SDL_GAMEPAD_BUTTON_START,3}, {SDL_GAMEPAD_BUTTON_DPAD_UP,4}, {SDL_GAMEPAD_BUTTON_DPAD_DOWN,5},
    {SDL_GAMEPAD_BUTTON_DPAD_LEFT,6}, {SDL_GAMEPAD_BUTTON_DPAD_RIGHT,7}, {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,8},
    {SDL_GAMEPAD_BUTTON_NORTH,9}, {SDL_GAMEPAD_BUTTON_WEST,10}, {SDL_GAMEPAD_BUTTON_BACK,12},
    {SDL_GAMEPAD_BUTTON_LEFT_STICK,13}, {SDL_GAMEPAD_BUTTON_RIGHT_STICK,14}
};

struct PadAxis {
    SDL_GamepadAxis axis;
    int threshold;
    int low, high;
    int code(int value) const {
        return value > threshold ? high : value < -threshold ? low : -1;
    }
};
constexpr int stick_threshold = int(0.35f * SDL_JOYSTICK_AXIS_MAX);
constexpr PadAxis pad_axes[]{
    {SDL_GAMEPAD_AXIS_LEFTX,stick_threshold,6,7}, {SDL_GAMEPAD_AXIS_LEFTY,stick_threshold,4,5},
    {SDL_GAMEPAD_AXIS_LEFT_TRIGGER,16383,-1,2}, {SDL_GAMEPAD_AXIS_RIGHT_TRIGGER,16383,-1,11}
};

int sdl_scancode_to_dxlib(SDL_Scancode sc) {
    switch (sc) {
    case SDL_SCANCODE_ESCAPE: return kScanEsc;
    case SDL_SCANCODE_1: return 2;
    case SDL_SCANCODE_2: return 3;
    case SDL_SCANCODE_3: return 4;
    case SDL_SCANCODE_4: return 5;
    case SDL_SCANCODE_5: return 6;
    case SDL_SCANCODE_6: return 7;
    case SDL_SCANCODE_7: return 8;
    case SDL_SCANCODE_8: return 9;
    case SDL_SCANCODE_9: return 10;
    case SDL_SCANCODE_0: return 11;
    case SDL_SCANCODE_MINUS: return 12;
    case SDL_SCANCODE_EQUALS: return 13;
    case SDL_SCANCODE_BACKSPACE: return 14;
    case SDL_SCANCODE_TAB: return 15;
    case SDL_SCANCODE_Q: return 16;
    case SDL_SCANCODE_W: return 17;
    case SDL_SCANCODE_E: return 18;
    case SDL_SCANCODE_R: return kScanR;
    case SDL_SCANCODE_T: return 20;
    case SDL_SCANCODE_Y: return 21;
    case SDL_SCANCODE_U: return 22;
    case SDL_SCANCODE_I: return 23;
    case SDL_SCANCODE_O: return 24;
    case SDL_SCANCODE_P: return 25;
    case SDL_SCANCODE_RETURN:
    case SDL_SCANCODE_KP_ENTER: return kScanEnter;
    case SDL_SCANCODE_LCTRL:
    case SDL_SCANCODE_RCTRL: return kScanCtrl;
    case SDL_SCANCODE_A: return 30;
    case SDL_SCANCODE_S: return 31;
    case SDL_SCANCODE_D: return 32;
    case SDL_SCANCODE_F: return 33;
    case SDL_SCANCODE_G: return 34;
    case SDL_SCANCODE_H: return 35;
    case SDL_SCANCODE_J: return 36;
    case SDL_SCANCODE_K: return 37;
    case SDL_SCANCODE_L: return 38;
    case SDL_SCANCODE_LSHIFT:
    case SDL_SCANCODE_RSHIFT: return kScanShift;
    case SDL_SCANCODE_Z: return kScanZ;
    case SDL_SCANCODE_X: return kScanX;
    case SDL_SCANCODE_C: return kScanC;
    case SDL_SCANCODE_V: return 47;
    case SDL_SCANCODE_B: return 48;
    case SDL_SCANCODE_N: return 49;
    case SDL_SCANCODE_M: return 50;
    case SDL_SCANCODE_SPACE: return kScanSpace;
    case SDL_SCANCODE_UP: return kScanUp;
    case SDL_SCANCODE_LEFT: return kScanLeft;
    case SDL_SCANCODE_RIGHT: return kScanRight;
    case SDL_SCANCODE_DOWN: return kScanDown;
    default: return -1;
    }
}

} // namespace

TouchInput::TouchInput() { visuals_.reserve(7); }

TouchInput::~TouchInput() { close_gamepads(); }

void TouchInput::close_gamepads() {
    for (const auto& entry : gamepads_) SDL_CloseGamepad(entry.second);
    gamepads_.clear();
}

void TouchInput::set_config_path(std::string path) {
    config_path_ = std::move(path);
}

bool TouchInput::load_config() {
    std::ifstream in(std::filesystem::u8path(config_path_));
    std::string format;
    if (!(in >> format) || format != "keys") return false;
    TouchLayout::Positions saved;
    for (auto& anchor : saved) {
        if (!(in >> anchor.across >> anchor.along) ||
            !(anchor.across >= 0 && anchor.across <= 1 && anchor.along >= 0 && anchor.along <= 1)) return false;
    }
    layout_.positions = saved;
    layout_.resize(screen_w_, screen_h_);
    return true;
}

bool TouchInput::save_config() const {
    const auto temp = config_path_ + ".tmp";
    std::ofstream out(std::filesystem::u8path(temp));
    out << "keys\n";
    for (const auto& p : layout_.positions) out << p.across << ' ' << p.along << '\n';
    out.close();
    if (!out) return false;
    std::error_code ec;
    std::filesystem::rename(std::filesystem::u8path(temp), std::filesystem::u8path(config_path_), ec);
    return !ec;
}

void TouchInput::configure(const kaikeidou::RuntimeSettings& options) noexcept {
    using S = kaikeidou::Setting;
    touch_enabled_ = options[S::Touch] != 0;
    keyboard_ = options.keyboard;
    pad_ = options.pad;
    for (unsigned i=0; i<labels_.size(); ++i)
        labels_[i] = kaikeidou::RuntimeSettings::key_name(keyboard_[i+4]);
    controls_.configure({touch_enabled_, options[S::Mode], options[S::Hold] != 0,
        options[S::Toggle] != 0, options[S::DoubleTap] != 0, options[S::Gain]});
}

Rect TouchInput::viewport() const noexcept {
    if (touch_enabled_ || edit_mode_) return layout_.game;
    const int unit = std::min(screen_w_ / 4, screen_h_ / 3);
    return {std::floor((screen_w_ - 4 * unit) / 2.f), std::floor((screen_h_ - 3 * unit) / 2.f),
            unit * 4.f, unit * 3.f};
}

void TouchInput::set_edit_mode(bool on, bool save) noexcept {
    edit_mode_ = on;
    clear_transient();
    if (on) before_edit_ = layout_.positions;
    else if (!save || !save_config()) {
        layout_.positions = before_edit_;
        layout_.resize(screen_w_, screen_h_);
    }
}

void TouchInput::reset_layout() {
    layout_.positions = TouchLayout::defaults;
    layout_.resize(screen_w_, screen_h_);
    drags_.clear();
}

bool TouchInput::hit_button(float nx, float ny, BtnId& id, Rect* out_btn) const {
    const int count = button_count();
    for (int i = 0; i < count; ++i) {
        const auto& rect = layout_.keys[i];
        if (visible(BtnId(i)) && rect.contains(nx * screen_w_, ny * screen_h_)) {
            id = static_cast<BtnId>(i);
            if (out_btn) *out_btn = rect;
            return true;
        }
    }
    return false;
}

void TouchInput::clear_transient() noexcept {
    drags_.clear();
    hw_keys_.fill(0);
    controls_.clear();
}

MenuPress TouchInput::menu_press(const SDL_Event& event) const {
    auto action = [](const auto& map, unsigned code) {
        if (code == map[4]) return MenuPress::Confirm;
        return (code == map[5] || code == map[7]) ? MenuPress::Back : MenuPress::None;
    };
    if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        if (event.key.scancode == SDL_SCANCODE_AC_BACK) return MenuPress::Back;
        return action(keyboard_,sdl_scancode_to_dxlib(event.key.scancode));
    }
    if (event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        for (auto entry : pad_buttons)
            if (entry.button == event.gbutton.button) return action(pad_,entry.code);
    }
    if (event.type == SDL_EVENT_GAMEPAD_AXIS_MOTION) {
        for (auto axis : pad_axes)
            if (axis.axis == event.gaxis.axis) return action(pad_,axis.code(event.gaxis.value));
    }
    return MenuPress::None;
}

void TouchInput::handle_event(const SDL_Event& ev, kaikeidou::DirectInputBuffer& input) {
    if (ev.type == SDL_EVENT_GAMEPAD_ADDED) {
        const auto id = ev.gdevice.which;
        if (!gamepads_.count(id)) {
            if (auto* pad = SDL_OpenGamepad(id)) gamepads_.emplace(id, pad);
        }
        return;
    }
    if (ev.type == SDL_EVENT_GAMEPAD_REMOVED) {
        const auto it = gamepads_.find(ev.gdevice.which);
        if (it != gamepads_.end()) {
            SDL_CloseGamepad(it->second);
            gamepads_.erase(it);
        }
        return;
    }
    if (ev.type == SDL_EVENT_WINDOW_FOCUS_LOST ||
        ev.type == SDL_EVENT_WINDOW_FOCUS_GAINED ||
        ev.type == SDL_EVENT_WILL_ENTER_BACKGROUND ||
        ev.type == SDL_EVENT_DID_ENTER_FOREGROUND ||
        ev.type == SDL_EVENT_WINDOW_RESTORED) {
        clear_transient();
        return;
    }
    if (edit_mode_) {
        const auto press = menu_press(ev);
        if (press != MenuPress::None) {
            set_edit_mode(false, press == MenuPress::Confirm);
            return;
        }
    }
    if (ev.type == SDL_EVENT_KEY_DOWN || ev.type == SDL_EVENT_KEY_UP) {
        const bool down = (ev.type == SDL_EVENT_KEY_DOWN);
        if (ev.key.scancode == SDL_SCANCODE_AC_BACK) {
            hw_keys_[keyboard_[unsigned(kaikeidou::Control::Pause)]] = down;
            return;
        }
        const int scan = sdl_scancode_to_dxlib(ev.key.scancode);
        if (scan == kScanShift) hw_keys_[scan] = (ev.key.mod & SDL_KMOD_SHIFT) != 0;
        else if (scan == kScanCtrl) hw_keys_[scan] = (ev.key.mod & SDL_KMOD_CTRL) != 0;
        else if (scan >= 0) hw_keys_[scan] = down;
        return;
    }

    if (!touch_enabled_ && !edit_mode_ && !menu_) return;
    if (ev.type != SDL_EVENT_FINGER_DOWN &&
        ev.type != SDL_EVENT_FINGER_MOTION &&
        ev.type != SDL_EVENT_FINGER_UP &&
        ev.type != SDL_EVENT_FINGER_CANCELED) {
        return;
    }

    const std::int64_t fid = static_cast<std::int64_t>(ev.tfinger.fingerID);
    const float x = ev.tfinger.x * screen_w_;
    const float y = ev.tfinger.y * screen_h_;
    BtnId button{};
    Rect rect{};
    if (edit_mode_) {
        if (ev.type == SDL_EVENT_FINGER_DOWN) {
            if (!hit_button(ev.tfinger.x, ev.tfinger.y, button, &rect)) return;
            if (button == BtnId::EditDone) set_edit_mode(false);
            else if (button == BtnId::EditReset) reset_layout();
            else drags_[fid] = {button, x - rect.x - rect.w * .5f, y - rect.y - rect.h * .5f};
        } else if (ev.type == SDL_EVENT_FINGER_MOTION) {
            auto it = drags_.find(fid);
            if (it != drags_.end()) {
                const auto& drag = it->second;
                layout_.move(int(drag.button), x - drag.offset_x, y - drag.offset_y);
                layout_.resize(screen_w_, screen_h_);
            }
        } else drags_.erase(fid);
        return;
    }
    if (touch_enabled_ && ev.type == SDL_EVENT_FINGER_DOWN && hit_button(ev.tfinger.x, ev.tfinger.y, button)) {
        controls_.press(fid, button);
        return;
    }
    const double scale = 480.0 / viewport().h;
    const auto now = SDL_GetTicks();
    if (ev.type == SDL_EVENT_FINGER_DOWN) controls_.down(fid, x * scale, y * scale, now, input);
    else if (ev.type == SDL_EVENT_FINGER_MOTION) controls_.move(fid, x * scale, y * scale, now, input, hw_keys_[keyboard_[unsigned(kaikeidou::Control::Focus)]]);
    else controls_.release(fid, x * scale, y * scale, now, ev.type == SDL_EVENT_FINGER_CANCELED);
}

void TouchInput::sync_to_core(kaikeidou::GameRunner& core) {
    core.direct_input().keys = hw_keys_;
    std::uint32_t pad = 0;
    for (const auto& device : gamepads_) {
        auto* gp = device.second;
        for (auto entry : pad_buttons)
            if (SDL_GetGamepadButton(gp, entry.button)) pad |= 1u << entry.code;
        for (auto axis : pad_axes) {
            const int code = axis.code(SDL_GetGamepadAxis(gp, axis.axis));
            if (code >= 0) pad |= 1u << code;
        }
    }
    controls_.sample(core, pad, SDL_GetTicks());
}

const std::vector<VirtualButtonVisual>& TouchInput::overlay_visuals() {
    auto& out = visuals_;
    out.clear();
    if (!touch_enabled_ && !edit_mode_) return out;
    const auto active = controls_.active_buttons();
    for (int i = 0; i < button_count(); ++i) {
        const Rect& b = layout_.keys[i];
        const auto id = static_cast<BtnId>(i);
        if (!visible(id)) continue;
        VirtualButtonVisual v;
        v.x = b.x / screen_w_; v.y = b.y / screen_h_;
        v.w = b.w / screen_w_; v.h = b.h / screen_h_;
        switch (id) {
        case BtnId::Fire:
            v.label = "开火";
            v.key = labels_[0].c_str();
            break;
        case BtnId::Bomb:
            v.label = "符卡";
            v.key = labels_[1].c_str();
            break;
        case BtnId::Pause:
            v.label = "暂停";
            v.key = labels_[3].c_str();
            break;
        case BtnId::Slow:
            v.label = "低速";
            v.key = labels_[2].c_str();
            break;
        case BtnId::Fast:
            v.label = "快进";
            v.key = labels_[4].c_str();
            break;
        case BtnId::EditDone:
            v.label = "完成";
            v.active = true;
            break;
        case BtnId::EditReset:
            v.label = "重置";
            break;
        }
        if (edit_mode_) {
            for (const auto& [finger, drag] : drags_) if (drag.button == id) v.active = true;
        } else v.active = (active & (1u << i)) != 0;
        v.editable = edit_mode_ && i < 5;
        out.push_back(v);
    }
    return out;
}

} // namespace thkkd
