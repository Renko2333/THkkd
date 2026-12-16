#pragma once
#include "simulation/player/PlayerState.hpp"
namespace kaikeidou {
inline void awardClearBonus(PlayerState& player, std::uint32_t stage) {
    player.clearBonus = (stage + player.lives + 1u) * 1000000u;
    player.score += player.clearBonus;
    player.clearTicks = 180;
}
}
