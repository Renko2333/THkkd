#pragma once
#include "simulation/BattleInput.hpp"

namespace kaikeidou {
inline BattleInput liveInput(const std::array<std::uint32_t, 16>& counts,
                             const std::array<std::uint32_t, 9>& bindings) {
    BattleInput input;
    const auto held = [&](unsigned action) { return counts[bindings[action]] != 0; };
    if (held(0)) input.move(BattleKey::Left);
    if (held(1)) input.move(BattleKey::Right);
    if (held(2)) input.move(BattleKey::Up);
    if (held(3)) input.move(BattleKey::Down);
    if (held(6)) input.move(BattleKey::Focus);
    if (held(4)) input.buttons |= static_cast<unsigned>(BattleKey::Shoot);
    if (held(5)) input.buttons |= static_cast<unsigned>(BattleKey::Bomb);
    if (counts[bindings[8]] == 1) input.buttons |= static_cast<unsigned>(BattleKey::Advance);
    return input;
}
}
