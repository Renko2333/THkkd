#pragma once
#include "simulation/BattleInput.hpp"
#include <array>

namespace kaikeidou {
enum class Control : unsigned { Left, Right, Up, Down, Confirm, Cancel, Focus, Pause, Advance, Retry, Count };

using KeyBindings = std::array<unsigned, unsigned(Control::Count)>;
inline constexpr KeyBindings defaultKeys{203, 205, 200, 208, 44, 45, 42, 1, 29, 19};
inline constexpr KeyBindings defaultButtons{6, 7, 4, 5, 0, 1, 2, 3, 8, 9};
constexpr unsigned scan(Control c) {
    return defaultKeys[unsigned(c)];
}
constexpr unsigned padBit(Control c) {
    return 1u << defaultButtons[unsigned(c)];
}
constexpr unsigned controlBit(Control c) {
    return 1u << unsigned(c);
}

struct InputState {
    unsigned held = 0, edges = 0;
    void sample(unsigned buttons) {
        edges = buttons & ~held;
        held = buttons;
    }
    bool down(Control c) const { return (held & controlBit(c)) != 0; }
    bool pressed(Control c) const { return (edges & controlBit(c)) != 0; }
    BattleInput battle() const {
        BattleInput input;
        if (down(Control::Left)) input.move(BattleKey::Left);
        if (down(Control::Right)) input.move(BattleKey::Right);
        if (down(Control::Up)) input.move(BattleKey::Up);
        if (down(Control::Down)) input.move(BattleKey::Down);
        if (down(Control::Focus)) input.move(BattleKey::Focus);
        if (down(Control::Confirm)) input.buttons |= unsigned(BattleKey::Shoot);
        if (down(Control::Cancel)) input.buttons |= unsigned(BattleKey::Bomb);
        if (pressed(Control::Advance)) input.buttons |= unsigned(BattleKey::Advance);
        return input;
    }
};
}
