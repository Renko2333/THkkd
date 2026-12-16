#pragma once
#include "game/session/GameRunner.hpp"
#include "game/input/TouchLayout.hpp"
#include <cstdint>
#include <vector>

namespace thkkd {
struct TouchOptions {
    bool enabled;
    int mode;
    bool hold_fire, slow_toggle, double_tap_bomb;
    int sensitivity;
};

class TouchControls {
public:
    using Button = TouchLayout::Button;
    using Finger = std::int64_t;
    using Time = std::uint64_t;

    TouchControls();
    void configure(TouchOptions options);
    void set_scene(unsigned scene) noexcept;
    void clear() noexcept;
    void press(Finger id, Button button);
    void down(Finger id, double x, double y, Time now, const kaikeidou::DirectInputBuffer& input);
    void move(Finger id, double x, double y, Time now, kaikeidou::DirectInputBuffer& input, bool shift);
    void release(Finger id, double x, double y, Time now, bool cancel);
    unsigned sample(kaikeidou::GameRunner& game, const kaikeidou::KeyboardState& keys, unsigned pad, Time now);
    unsigned active_buttons() const noexcept;

private:
    struct Contact {
        Finger id;
        double x, y, start_x, start_y;
        Time start, last_swipe = 0;
        bool moved = false, multi = false, tap = false;
    };
    struct Key {
        Finger id;
        Button button;
        bool gameplay;
    };
    struct Pulse {
        kaikeidou::Control action;
        int ticks;
    };

    void pulse(kaikeidou::Control action, int ticks = 2);
    void anchor(const kaikeidou::DirectInputBuffer& input);
    bool slow() const;
    bool gameplay() const { return scene_ == kaikeidou::GameRunner::Gameplay; }
    bool moving() const { return gameplay() || scene_ == kaikeidou::GameRunner::Dialogue; }

    TouchOptions options_{};
    unsigned scene_ = 0, held_ = 0;
    bool padFocus_ = false;
    bool fire_latch_ = false, slow_latch_ = false, held_fire_ = false;
    bool menu_back_ = false, target_ = false;
    double target_x_ = 0, target_y_ = 0, gain_ = 1;
    Time tap_time_ = 0;
    double tap_x_ = 0, tap_y_ = 0;
    std::vector<Contact> contacts_;
    std::vector<Key> keys_;
    std::vector<Pulse> pulses_;
};
}
