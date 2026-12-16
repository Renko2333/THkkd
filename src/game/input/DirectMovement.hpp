#pragma once
#include "simulation/BattleInput.hpp"
#include "game/input/Movement.hpp"
#include "game/input/DirectInput.hpp"
namespace kaikeidou {
void move_player(DirectMotionState& motion, PlayerState& player, std::array<std::uint32_t, 16>& counters,
                 const std::array<std::uint32_t, 9>& bindings, BattleInput& controls,
                 const std::vector<std::uint8_t>& samples, std::uint32_t cursor, bool playback);
}
