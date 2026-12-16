#pragma once
#include "simulation/BattleInput.hpp"
#include "simulation/player/PlayerMovement.hpp"

namespace kaikeidou {
inline MovementInput replay_movement(std::uint32_t buttons) {
    return {{{(buttons >> 1) & 1u, (buttons >> 2) & 1u, (buttons >> 3) & 1u, buttons & 1u}}, (buttons >> 7) & 1u};
}

inline MovementInput live_movement(const std::array<std::uint32_t, 16>& counters,
                                   const std::array<std::uint32_t, 9>& bindings, std::uint32_t& buttons) {
    MovementInput result;
    for (unsigned i = 0; i < 4; ++i)
        result.directions[i] = counters[bindings[i]] != 0;
    result.slow = counters[bindings[6]] != 0;
    const auto& d = result.directions;
    buttons = d[3] | (d[0] << 1) | (d[1] << 2) | (d[2] << 3) | (result.slow << 7);
    return result;
}

inline void sampleActions(BattleInput& input, const std::array<std::uint32_t, 16>& counters,
                          const std::array<std::uint32_t, 9>& bindings) {
    input.buttons = input.recorded;
    if (counters[bindings[4]]) input.buttons |= static_cast<std::uint32_t>(BattleKey::Shoot);
    if (counters[bindings[5]]) input.buttons |= static_cast<std::uint32_t>(BattleKey::Bomb);
    if (counters[bindings[8]] == 1) input.buttons |= static_cast<std::uint32_t>(BattleKey::Advance);
}
}
