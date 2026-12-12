#include "TouchInput.hpp"
#include "Bridge.hpp"
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>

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

int sdl_scancode_to_dxlib(SDL_Scancode sc) {
    switch (sc) {
    case SDL_SCANCODE_ESCAPE:
    case SDL_SCANCODE_AC_BACK: return kScanEsc;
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

double clamp_d(double v, double lo, double hi) {
    return std::min(hi, std::max(lo, v));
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
    std::ifstream in(config_path_);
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
    std::ofstream out(temp);
    out << "keys\n";
    for (const auto& p : layout_.positions) out << p.across << ' ' << p.along << '\n';
    out.close();
    return out.good() && std::rename(temp.c_str(), config_path_.c_str()) == 0;
}

void TouchInput::configure(const bridge::GameOptions& options) noexcept {
    touch_enabled_ = options.touch;
    hold_fire_ = options.hold_fire;
    slow_toggle_mode_ = options.slow_toggle;
    movement_mode_ = static_cast<Movement>(options.mode);
    sensitivity_ = options.sensitivity / 100.0f;
    double_tap_bomb_ = options.double_tap_bomb;
    if (!touch_enabled_ || hold_fire_) fire_toggled_ = false;
    if (!touch_enabled_ || !slow_toggle_mode_) slow_toggled_ = false;
}

Rect TouchInput::viewport() const noexcept {
    if (touch_enabled_) return layout_.game;
    const int unit = std::min(screen_w_ / 4, screen_h_ / 3);
    return {std::floor((screen_w_ - 4 * unit) / 2.f), std::floor((screen_h_ - 3 * unit) / 2.f),
            unit * 4.f, unit * 3.f};
}

void TouchInput::set_edit_mode(bool on) noexcept {
    edit_mode_ = on;
    clear_transient();
    if (!on) save_config();
}

void TouchInput::reset_layout() {
    layout_.positions = TouchLayout::defaults;
    layout_.resize(screen_w_, screen_h_);
    pointers_.clear();
}

bool TouchInput::hit_button(float nx, float ny, BtnId& id, Rect* out_btn) const {
    const int count = edit_mode_ ? 7 : 5;
    for (int i = 0; i < count; ++i) {
        const auto& rect = layout_.keys[i];
        if (rect.contains(nx * screen_w_, ny * screen_h_)) {
            id = static_cast<BtnId>(i);
            if (out_btn) *out_btn = rect;
            return true;
        }
    }
    return false;
}

void TouchInput::pulse(int scan, int ticks) {
    pulses_[scan] = ticks;
}

void TouchInput::clear_transient() noexcept {
    pointers_.clear();
    hw_keys_.fill(0);
    pulses_.clear();
    has_target_ = false;
    has_last_tap_ = false;
    menu_back_sent_ = false;
    slow_held_ = false;
    reanchor_touch_ = true;
}

void TouchInput::handle_event(const SDL_Event& ev) {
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
    if (ev.type == SDL_EVENT_KEY_DOWN || ev.type == SDL_EVENT_KEY_UP) {
        const bool down = (ev.type == SDL_EVENT_KEY_DOWN);
        const int scan = sdl_scancode_to_dxlib(ev.key.scancode);
        if (scan >= 0 && scan < 256) {
            hw_keys_[scan] = down ? 1u : 0u;
        }
        return;
    }

    if (ev.type != SDL_EVENT_FINGER_DOWN &&
        ev.type != SDL_EVENT_FINGER_MOTION &&
        ev.type != SDL_EVENT_FINGER_UP &&
        ev.type != SDL_EVENT_FINGER_CANCELED) {
        return;
    }

    const std::int64_t fid = static_cast<std::int64_t>(ev.tfinger.fingerID);
    // Keep raw unclamped coordinates for playfield relative dragging so moving beyond
    // screen edges never clamps delta or creates a reverse-drag deadzone.
    const float nx = ev.tfinger.x;
    const float ny = ev.tfinger.y;
    const float cnx = std::clamp(nx, 0.0f, 1.0f);
    const float cny = std::clamp(ny, 0.0f, 1.0f);
    const std::uint64_t now_ms = SDL_GetTicks();

    if (!touch_enabled_) {
        if (ev.type == SDL_EVENT_FINGER_DOWN &&
            layout_.keys[int(BtnId::Settings)].contains(cnx * screen_w_, cny * screen_h_)) {
            menu_sheet_requested_ = true;
        }
        return;
    }

    if (edit_mode_) {
        if (ev.type == SDL_EVENT_FINGER_DOWN) {
            BtnId bid{};
            Rect btn{};
            if (hit_button(cnx, cny, bid, &btn)) {
                if (bid == BtnId::EditDone) {
                    set_edit_mode(false);
                    return;
                }
                if (bid == BtnId::EditReset) {
                    reset_layout();
                    return;
                }
                PointerState ps;
                ps.x = cnx; ps.y = cny; ps.start_x = cnx; ps.start_y = cny;
                ps.time_ms = now_ms;
                ps.is_button = true;
                ps.btn_id = bid;
                ps.drag_off_x = cnx * screen_w_ - btn.x - btn.w * .5f;
                ps.drag_off_y = cny * screen_h_ - btn.y - btn.h * .5f;
                pointers_[fid] = ps;
            }
        } else if (ev.type == SDL_EVENT_FINGER_MOTION) {
            auto it = pointers_.find(fid);
            if (it != pointers_.end() && it->second.is_button) {
                const int idx = static_cast<int>(it->second.btn_id);
                if (idx >= 0 && idx < 5) {
                    layout_.move(idx, cnx * screen_w_ - it->second.drag_off_x, cny * screen_h_ - it->second.drag_off_y);
                    layout_.resize(screen_w_, screen_h_);
                }
            }
        } else if (ev.type == SDL_EVENT_FINGER_UP || ev.type == SDL_EVENT_FINGER_CANCELED) {
            auto it = pointers_.find(fid);
            if (it != pointers_.end()) {
                pointers_.erase(it);
            }
        }
        return;
    }

    if (ev.type == SDL_EVENT_FINGER_DOWN) {
        BtnId bid{};
        if (hit_button(cnx, cny, bid)) {
            PointerState ps;
            ps.x = nx; ps.y = ny; ps.start_x = nx; ps.start_y = ny;
            ps.time_ms = now_ms;
            ps.is_button = true;
            ps.btn_id = bid;
            const bool first = std::none_of(pointers_.begin(), pointers_.end(), [bid](const auto& entry) {
                return entry.second.is_button && entry.second.btn_id == bid;
            });
            ps.fire_press = bid == BtnId::Fire && is_gameplay_;
            pointers_[fid] = ps;
            if (bid == BtnId::Fire) {
                if (!is_gameplay_) pulse(kScanZ, 2);
                else if (!hold_fire_ && first) fire_toggled_ = !fire_toggled_;
            } else if (bid == BtnId::Slow && slow_toggle_mode_ && !is_replaying_ && first) slow_toggled_ = !slow_toggled_;
            else if (bid == BtnId::Bomb) pulse(kScanX, 3);
            else if (bid == BtnId::Pause) pulse(kScanEsc, 3);
            else if (bid == BtnId::Settings) menu_sheet_requested_ = true;
            return;
        }

        int non_btn_count = 0;
        for (const auto& [id, p] : pointers_) {
            (void)id;
            if (!p.is_button) ++non_btn_count;
        }
        if (non_btn_count == 0) menu_back_sent_ = false;

        PointerState ps;
        ps.x = nx; ps.y = ny; ps.start_x = nx; ps.start_y = ny;
        ps.time_ms = now_ms;
        ps.tap_candidate = is_gameplay_ && double_tap_bomb_ && non_btn_count == 0;
        if (ps.tap_candidate && has_last_tap_ && (now_ms - last_tap_ms_ < 280) &&
            game_dist(nx - last_tap_x_, ny - last_tap_y_) < 38.4f) {
            pulse(kScanX, 3);
            ps.tap_candidate = false;
        }
        has_last_tap_ = false;
        pointers_[fid] = ps;

        if (non_btn_count >= 1) {
            for (auto& [id, p] : pointers_) {
                (void)id;
                if (!p.is_button) p.multi = true;
            }
        }
        if (movement_mode_ != Movement::Joystick && moves_player_ && non_btn_count == 0 && has_player_) {
            has_target_ = true;
            target_x_ = clamp_d(player_x_, 8.0, 376.0);
            target_y_ = clamp_d(player_y_, 16.0, 432.0);
        }
    } else if (ev.type == SDL_EVENT_FINGER_MOTION) {
        auto it = pointers_.find(fid);
        if (it == pointers_.end()) return;
        auto& old = it->second;
        if (old.is_button) {
            old.x = nx; old.y = ny;
            return;
        }
        if (game_dist(nx - old.start_x, ny - old.start_y) > 8.0f) {
            old.moved = true;
        }
        if (moves_player_ && movement_mode_ == Movement::Joystick) {
            old.x = nx; old.y = ny;
            return;
        }
        std::int64_t primary_fid = fid;
        std::uint64_t earliest = UINT64_MAX;
        for (const auto& [id, p] : pointers_) {
            if (!p.is_button && p.time_ms < earliest) {
                earliest = p.time_ms;
                primary_fid = id;
            }
        }
        if (moves_player_ && primary_fid == fid && has_player_) {
            if (!has_target_ || reanchor_touch_) {
                target_x_ = clamp_d(player_x_, 8.0, 376.0);
                target_y_ = clamp_d(player_y_, 16.0, 432.0);
                has_target_ = true;
                reanchor_touch_ = false;
            }
            const double sw = static_cast<double>(std::max(1, screen_w_));
            const double sh = static_cast<double>(std::max(1, screen_h_));
            const double scale_px = touch_scale_px();
            int playfield_fingers = 0;
            bool slow_btn_held = false;
            for (const auto& [pid, ps] : pointers_) {
                (void)pid;
                if (ps.is_button) {
                    if (ps.btn_id == BtnId::Slow) slow_btn_held = true;
                } else {
                    ++playfield_fingers;
                }
            }
            const bool slow_active = (slow_toggle_mode_ ? slow_toggled_ : slow_btn_held)
                || playfield_fingers >= 2
                || (hw_keys_[kScanShift] != 0)
                || ((pad_bits_ & (1u << 2)) != 0);
            const double slow_scale = (movement_mode_ == Movement::Limited && slow_active && fast_speed_ > 0.0 && slow_speed_ > 0.0)
                ? (slow_speed_ / fast_speed_)
                : 1.0;
            const double gain = static_cast<double>(sensitivity_) * slow_scale;
            target_x_ = clamp_d(target_x_ + static_cast<double>(nx - old.x) * sw * scale_px * gain, 8.0, 376.0);
            target_y_ = clamp_d(target_y_ + static_cast<double>(ny - old.y) * sh * scale_px * gain, 16.0, 432.0);
        } else if (!moves_player_ && !old.multi) {
            const double sw = static_cast<double>(std::max(1, screen_w_));
            const double sh = static_cast<double>(std::max(1, screen_h_));
            const double scale_px = touch_scale_px();
            const float dx = static_cast<float>(static_cast<double>(nx - old.start_x) * sw * scale_px);
            const float dy = static_cast<float>(static_cast<double>(ny - old.start_y) * sh * scale_px);
            if (std::hypot(dx, dy) > 31.2f) {
                if (now_ms >= old.last_gesture_ms + 90) {
                    if (std::abs(dx) > std::abs(dy)) pulse(dx > 0 ? kScanRight : kScanLeft, 2);
                    else pulse(dy > 0 ? kScanDown : kScanUp, 2);
                    old.last_gesture_ms = now_ms;
                }
                old.gesture = true;
                old.moved = true;
                old.start_x = nx;
                old.start_y = ny;
            }
        }
        old.x = nx;
        old.y = ny;
    } else if (ev.type == SDL_EVENT_FINGER_CANCELED) {
        pointers_.erase(fid);
        bool any_playfield = false;
        for (const auto& [id, p] : pointers_) {
            (void)id;
            if (!p.is_button) { any_playfield = true; break; }
        }
        if (!any_playfield) {
            has_target_ = false;
            has_last_tap_ = false;
            menu_back_sent_ = false;
        }
    } else if (ev.type == SDL_EVENT_FINGER_UP) {
        auto it = pointers_.find(fid);
        if (it == pointers_.end()) return;
        const PointerState old = it->second;
        pointers_.erase(it);
        if (old.is_button) return;

        if (!is_gameplay_ && !old.moved && !old.gesture && game_dist(nx - old.start_x, ny - old.start_y) <= 8.0f) {
            if (old.multi) {
                if (!moves_player_ && !menu_back_sent_) {
                    pulse(kScanX, 2);
                    menu_back_sent_ = true;
                }
            } else {
                pulse(kScanZ, 2);
            }
        }
        if (old.tap_candidate && is_gameplay_ && !old.multi && !old.moved && !old.gesture && (now_ms - old.time_ms < 280) &&
            game_dist(nx - old.start_x, ny - old.start_y) <= 8.0f) {
            has_last_tap_ = true;
            last_tap_x_ = nx;
            last_tap_y_ = ny;
            last_tap_ms_ = now_ms;
        } else {
            has_last_tap_ = false;
        }

        bool any_playfield = false;
        for (const auto& [id, p] : pointers_) {
            (void)id;
            if (!p.is_button) { any_playfield = true; break; }
        }
        if (!any_playfield) has_target_ = false;
    }
}

void TouchInput::sync_to_core(kaikeidou::DirectInputBuffer& buf,
                              bool is_gameplay,
                              bool is_dialogue,
                              bool is_replaying) {
    set_scene_flags(is_gameplay, is_dialogue, is_replaying);
    if (buf.player_x != 0.0 || buf.player_y != 0.0 || has_player_) {
        player_x_ = buf.player_x;
        player_y_ = buf.player_y;
        has_player_ = true;
    }
    if (buf.fast_speed > 0.0 && buf.slow_speed > 0.0) {
        fast_speed_ = buf.fast_speed;
        slow_speed_ = buf.slow_speed;
    }
    if (buf.reanchor_touch) {
        reanchor_touch_ = true;
        buf.reanchor_touch = 0;
    }

    std::memcpy(buf.keys.data(), hw_keys_.data(), 256);

    if (edit_mode_) {
        pulses_.clear();
        buf.pad_state = 0;
        buf.touch_enabled = 0;
        buf.pointer_active = 0;
        return;
    }

    slow_held_ = false;
    bool fire_held = false;
    const PointerState* stick = nullptr;
    int playfield_fingers = 0;
    const std::uint64_t now_ms = SDL_GetTicks();
    bool long_press_skip = false;
    for (const auto& [id, p] : pointers_) {
        (void)id;
        if (p.is_button) {
            if (p.btn_id == BtnId::Slow) slow_held_ = true;
            if (p.fire_press) fire_held = true;
        } else {
            if (movement_mode_ == Movement::Joystick && (!stick || p.time_ms < stick->time_ms)) stick = &p;
            ++playfield_fingers;
            if ((!is_gameplay || is_replaying) && !p.gesture && !p.moved && !p.multi && (now_ms - p.time_ms > 350)) {
                long_press_skip = true;
            }
        }
    }

    if (!is_replaying) {
        if (is_gameplay && (hold_fire_ ? fire_held : fire_toggled_)) buf.keys[kScanZ] = 1;
        const bool slow_active = slow_toggle_mode_ ? slow_toggled_ : slow_held_;
        if (slow_active || playfield_fingers >= 2) buf.keys[kScanShift] = 1;
    }
    if (long_press_skip) buf.keys[kScanCtrl] = 1;

    // Poll gamepads
    std::uint32_t pad = 0;
    for (const auto& entry : gamepads_) {
        auto* gp = entry.second;
        const float lx = SDL_GetGamepadAxis(gp, SDL_GAMEPAD_AXIS_LEFTX) / 32767.0f;
        const float ly = SDL_GetGamepadAxis(gp, SDL_GAMEPAD_AXIS_LEFTY) / 32767.0f;
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_SOUTH)) pad |= (1u << 0);
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_EAST)) pad |= (1u << 1);
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)) pad |= (1u << 2);
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_START)) pad |= (1u << 3);
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_UP) || ly < -0.35f) pad |= (1u << 4);
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_DOWN) || ly > 0.35f) pad |= (1u << 5);
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_LEFT) || lx < -0.35f) pad |= (1u << 6);
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) || lx > 0.35f) pad |= (1u << 7);
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)) pad |= (1u << 8);
    }
    pad_bits_ = pad;

    static constexpr int kDefaultBindings[9] = {1, 2, 3, 0, 5, 4, 11, 13, 6};
    static constexpr int kPadIndices[9] = {4, 5, 6, 7, 2, 3, 0, 1, 8};
    std::uint32_t bitmap = 0;
    for (int i = 0; i < 9; ++i) {
        if (pad & (1u << i)) bitmap |= (1u << kDefaultBindings[kPadIndices[i]]);
    }

    if ((!is_gameplay || is_replaying) && buf.keys[kScanEnter]) buf.keys[kScanZ] = 1;

    // Always drain pulses cleanly (including during replay pause/end screens!) so clicks work and never queue up.
    confirm_release_ = false;
    const bool treat_as_menu = !is_gameplay || is_replaying;
    for (auto it = pulses_.begin(); it != pulses_.end(); ) {
        const int scan = it->first;
        if (scan == kScanZ && treat_as_menu) {
            if (it->second == 2) {
                buf.keys[scan] = 0;
                confirm_release_ = true;
                --it->second;
                ++it;
                continue;
            }
        }
        buf.keys[scan] = 1;
        if (it->second <= 1) it = pulses_.erase(it);
        else { --it->second; ++it; }
    }
    if (confirm_release_) bitmap &= ~(1u << kDefaultBindings[4]);

    if (is_replaying) {
        // Keep replay end/pause menu confirm & cancel working via pad/keyboard, while blocking live ship touch override.
        buf.pad_state = (buf.keys[kScanZ] || (pad & 1u)) ? bitmap : 0u;
        dialogue_routing_ = false;
        buf.touch_enabled = 0;
        buf.pointer_active = 0;
        buf.target_x = 0.0;
        buf.target_y = 0.0;
        return;
    }

    const bool confirm = (buf.keys[kScanZ] != 0) || (!confirm_release_ && (pad & 1u));
    dialogue_routing_ = is_dialogue;
    if (dialogue_routing_) {
        const bool skip = (buf.keys[kScanCtrl] != 0) || ((pad & (1u << 8)) != 0);
        buf.keys[kScanCtrl] = 0;
        dialogue_advance_ = (confirm && !confirm_held_) || (skip && !dialogue_advance_);
        bitmap &= ~(1u << kDefaultBindings[8]);
        if (dialogue_advance_) bitmap |= (1u << kDefaultBindings[8]);
    } else {
        dialogue_advance_ = false;
    }
    confirm_held_ = confirm;

    buf.pad_state = bitmap;
    buf.touch_enabled = touch_enabled_;
    buf.touch_mode = static_cast<std::uint8_t>(movement_mode_);
    buf.pointer_active = (playfield_fingers > 0 && has_target_) ? 1u : 0u;
    buf.target_x = has_target_ ? target_x_ : 0.0;
    buf.target_y = has_target_ ? target_y_ : 0.0;
    if (stick && moves_player_) {
        const double scale = 1.0 / (layout_.game.h * .12);
        buf.joystick_x = clamp_d((stick->x - stick->start_x) * screen_w_ * scale, -1, 1);
        buf.joystick_y = clamp_d((stick->y - stick->start_y) * screen_h_ * scale, -1, 1);
    } else {
        buf.joystick_x = buf.joystick_y = 0.0;
    }
}

const std::vector<VirtualButtonVisual>& TouchInput::overlay_visuals() {
    auto& out = visuals_;
    out.clear();
    for (int i = touch_enabled_ ? 0 : int(BtnId::Settings); i < (edit_mode_ ? 7 : 5); ++i) {
        const Rect& b = layout_.keys[i];
        const auto id = static_cast<BtnId>(i);
        VirtualButtonVisual v;
        v.x = b.x / screen_w_; v.y = b.y / screen_h_;
        v.w = b.w / screen_w_; v.h = b.h / screen_h_;
        switch (id) {
        case BtnId::Fire:
            v.label = "开火";
            v.key = "Z";
            v.active = fire_toggled_ && is_gameplay_ && !edit_mode_;
            break;
        case BtnId::Bomb:
            v.label = "符卡";
            v.key = "X";
            break;
        case BtnId::Pause:
            v.label = "ESC";
            break;
        case BtnId::Slow:
            v.label = "低速";
            v.key = "Shift";
            v.active = !edit_mode_ && !is_replaying_ && (slow_toggle_mode_ ? slow_toggled_ : slow_held_);
            break;
        case BtnId::Settings:
            v.label = "设置";
            break;
        case BtnId::EditDone:
            v.label = "完成";
            v.active = true;
            break;
        case BtnId::EditReset:
            v.label = "重置";
            break;
        }
        for (const auto& entry : pointers_) {
            if (entry.second.is_button && entry.second.btn_id == id) { v.active = true; break; }
        }
        v.editable = edit_mode_ && i < 5;
        out.push_back(v);
    }
    return out;
}

} // namespace thkkd
