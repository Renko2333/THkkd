#pragma once
#include "simulation/Position.hpp"
#include "simulation/math/Integer.hpp"

namespace kaikeidou {
enum class PlayerLife : std::uint32_t { Active, Hit, Respawning };

struct PlayerState {
    PlayerLife life = PlayerLife::Active;
    std::uint32_t stateTicks = 0;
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

    bool vulnerable() const { return life == PlayerLife::Active && invincibility == 0; }
    bool entering() const { return life == PlayerLife::Respawning && signedWord(stateTicks) < 40; }
    bool canBomb() const {
        return bombs && !bombTicks &&
               (life == PlayerLife::Active || life == PlayerLife::Hit ||
                (life == PlayerLife::Respawning && signedWord(stateTicks) >= 40));
    }
};
}
