#pragma once
#include "simulation/Position.hpp"

namespace kaikeidou {
struct PlayerState {
    std::uint32_t state = 0, stateTicks = 0;
    std::uint32_t power = 0, bossTargetYHigh = 0, score = 0;
    std::uint32_t lives = 0, bombs = 0, oxygen = 0, hydrogen = 0;
    std::uint32_t continues = 0, invincibility = 0, bombTicks = 0;
    Position bombCaption;
    std::uint64_t shotFallbackY = 0;
    std::uint32_t sprite = 0;
    Position position;
    std::uint32_t shotTicks = 0, animationTicks = 0;
    std::uint32_t graze = 0;
    std::uint64_t fastSpeed = 0, fastDiagonal = 0, slowSpeed = 0, slowDiagonal = 0;
    std::uint64_t attractionRadius = 0, hitRadius = 0;
    std::uint32_t grazePerOxygen = 0, startingHydrogen = 0;
    std::uint32_t clearTicks = 0, clearBonus = 0;
};
}
