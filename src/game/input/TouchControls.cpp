#include "game/input/TouchControls.hpp"
#include <algorithm>
#include <cmath>

namespace thkkd {
namespace {
using Button = TouchLayout::Button;
constexpr unsigned bit(Button key) {
    return 1u << static_cast<unsigned>(key);
}
using kaikeidou::Control;
using kaikeidou::scan;
constexpr int fire = scan(Control::Confirm), bomb = scan(Control::Cancel);
constexpr int pause_key = scan(Control::Pause), focus = scan(Control::Focus);
constexpr int limited = 0, joystick = 2;
constexpr double tap_radius = 8, double_tap_radius = 38.4, swipe = 31.2;
constexpr unsigned double_tap_ms = 280, repeat_ms = 90, hold_ms = 350;
}

TouchControls::TouchControls() {
    contacts_.reserve(8);
    keys_.reserve(6);
    pulses_.reserve(7);
}

void TouchControls::configure(TouchOptions options) {
    options_ = options;
    gain_ = options.sensitivity / 100.0;
    if (!options.enabled || options.hold_fire) fire_latch_ = false;
    if (!options.enabled || !options.slow_toggle) slow_latch_ = false;
    clear();
}

void TouchControls::set_scene(unsigned scene) noexcept {
    scene_ = scene;
}

void TouchControls::clear() noexcept {
    contacts_.clear();
    keys_.clear();
    pulses_.clear();
    held_ = pad_ = 0;
    held_fire_ = menu_back_ = target_ = false;
    tap_time_ = 0;
}

void TouchControls::pulse(int scan, int ticks) {
    if (scan == fire && !gameplay()) ticks = -ticks;
    for (auto& p : pulses_) {
        if (p.scan == scan) {
            p.ticks = ticks;
            return;
        }
    }
    pulses_.push_back({scan, ticks});
}

void TouchControls::press(Finger id, Button button) {
    const bool first = !(held_ & bit(button));
    keys_.push_back({id, button, gameplay()});
    held_ |= bit(button);
    switch (button) {
    case Button::Fire:
        if (!gameplay())
            pulse(fire);
        else if (options_.hold_fire)
            held_fire_ = true;
        else if (first)
            fire_latch_ = !fire_latch_;
        break;
    case Button::Slow:
        if (first && options_.slow_toggle && !(scene_ & kaikeidou::GameRunner::Replay)) slow_latch_ = !slow_latch_;
        break;
    case Button::Bomb: pulse(bomb, 3); break;
    case Button::Pause: pulse(pause_key, 3); break;
    default: break;
    }
}

void TouchControls::anchor(const kaikeidou::DirectInputBuffer& input) {
    target_x_ = std::clamp(input.motion.playerX, 8., 376.);
    target_y_ = std::clamp(input.motion.playerY, 16., 432.);
    target_ = input.motion.playerX != 0 || input.motion.playerY != 0;
}

void TouchControls::down(Finger id, double x, double y, Time now, const kaikeidou::DirectInputBuffer& input) {
    const bool first = contacts_.empty();
    if (first) {
        menu_back_ = false;
        if (moving() && options_.mode != joystick) anchor(input);
    } else {
        for (auto& finger : contacts_)
            finger.multi = true;
    }
    Contact contact{id, x, y, x, y, now};
    contact.multi = !first;
    contact.tap = first && gameplay() && options_.double_tap_bomb;
    if (contact.tap && tap_time_ && now - tap_time_ < double_tap_ms &&
        std::hypot(x - tap_x_, y - tap_y_) < double_tap_radius) {
        pulse(bomb, 3);
        contact.tap = false;
    }
    tap_time_ = 0;
    contacts_.push_back(contact);
}

bool TouchControls::slow() const {
    return contacts_.size() >= 2 || (options_.slow_toggle ? slow_latch_ : (held_ & bit(Button::Slow)));
}

void TouchControls::move(Finger id, double x, double y, Time now, kaikeidou::DirectInputBuffer& input, bool shift) {
    auto it = std::find_if(contacts_.begin(), contacts_.end(), [id](const Contact& p) { return p.id == id; });
    if (it == contacts_.end()) return;
    auto& p = *it;
    const double dx = x - p.start_x, dy = y - p.start_y;
    p.moved |= dx * dx + dy * dy > tap_radius * tap_radius;
    if (moving()) {
        if (it == contacts_.begin() && options_.mode != joystick) {
            if (!target_ || input.motion.reanchor) {
                anchor(input);
                input.motion.reanchor = false;
            }
            double scale = gain_;
            if (options_.mode == limited && (slow() || shift || (pad_ & padBit(Control::Focus))) &&
                input.motion.fastSpeed > 0 && input.motion.slowSpeed > 0)
                scale *= input.motion.slowSpeed / input.motion.fastSpeed;
            target_x_ = std::clamp(target_x_ + (x - p.x) * scale, 8., 376.);
            target_y_ = std::clamp(target_y_ + (y - p.y) * scale, 16., 432.);
        }
    } else if (!p.multi && dx * dx + dy * dy > swipe * swipe) {
        if (!p.last_swipe || now - p.last_swipe >= repeat_ms) {
            pulse(std::abs(dx) > std::abs(dy) ? scan(dx > 0 ? Control::Right : Control::Left)
                                              : scan(dy > 0 ? Control::Down : Control::Up));
            p.last_swipe = now;
        }
        p.start_x = x;
        p.start_y = y;
    }
    p.x = x;
    p.y = y;
}

void TouchControls::release(Finger id, double x, double y, Time now, bool cancel) {
    auto key = std::find_if(keys_.begin(), keys_.end(), [id](const Key& k) { return k.id == id; });
    if (key != keys_.end()) {
        keys_.erase(key);
        held_ = 0;
        held_fire_ = false;
        for (const auto& held : keys_) {
            held_ |= bit(held.button);
            if (held.button == Button::Fire && held.gameplay) held_fire_ = true;
        }
        return;
    }
    auto it = std::find_if(contacts_.begin(), contacts_.end(), [id](const Contact& p) { return p.id == id; });
    if (it == contacts_.end()) return;
    const auto p = *it;
    contacts_.erase(it);
    if (contacts_.empty()) target_ = false;
    tap_time_ = 0;
    if (cancel || p.moved || std::hypot(x - p.start_x, y - p.start_y) > tap_radius) return;
    if (!gameplay()) {
        if (!p.multi)
            pulse(fire);
        else if (!moving() && !menu_back_) {
            menu_back_ = true;
            pulse(bomb);
        }
    } else if (p.tap && !p.multi && now - p.start < double_tap_ms) {
        tap_x_ = x;
        tap_y_ = y;
        tap_time_ = now;
    }
}

unsigned TouchControls::active_buttons() const noexcept {
    unsigned mask = held_;
    if (gameplay() && fire_latch_) mask |= bit(Button::Fire);
    if (!(scene_ & kaikeidou::GameRunner::Replay) && slow()) mask |= bit(Button::Slow);
    return mask;
}

unsigned TouchControls::sample(kaikeidou::GameRunner& game, unsigned pad, Time now) {
    game.map_input(pad);
    auto& input = game.direct_input();
    auto& keys = input.keys;
    pad_ = pad;
    if ((scene_ & kaikeidou::GameRunner::Replay) && (held_ & bit(Button::Fast))) keys[scan(Control::Advance)] = 1;
    const bool enabled = options_.enabled && !(scene_ & kaikeidou::GameRunner::Replay);
    input.touchEnabled = enabled;
    input.motion.mode = static_cast<kaikeidou::AnalogMotion::Mode>(options_.mode);
    input.motion.pointer = enabled && moving() && target_;
    if (input.motion.pointer) {
        input.motion.targetX = target_x_;
        input.motion.targetY = target_y_;
    }
    if (options_.mode == joystick) {
        if (enabled && moving() && !contacts_.empty()) {
            const auto& stick = contacts_.front();
            input.motion.joystickX = std::clamp((stick.x - stick.start_x) / 57.6, -1., 1.);
            input.motion.joystickY = std::clamp((stick.y - stick.start_y) / 57.6, -1., 1.);
        } else
            input.motion.joystickX = input.motion.joystickY = 0;
    }
    if (enabled) {
        if (gameplay() && (options_.hold_fire ? held_fire_ : fire_latch_)) keys[fire] = 1;
        if (slow()) keys[focus] = 1;
    }
    if (!gameplay() && contacts_.size() == 1) {
        const auto& p = contacts_.front();
        if (!p.moved && !p.multi && now - p.start > hold_ms) keys[scan(Control::Advance)] = 1;
    }
    bool release_confirm = false;
    for (auto it = pulses_.begin(); it != pulses_.end();) {
        if (it->ticks < 0) {
            keys[it->scan] = 0;
            release_confirm = true;
            it->ticks = -it->ticks;
            ++it;
        } else {
            keys[it->scan] = 1;
            if (--it->ticks == 0)
                it = pulses_.erase(it);
            else
                ++it;
        }
    }
    game.route_input(pad, release_confirm, scene_);
    return active_buttons();
}
}
