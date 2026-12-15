#pragma once
#include <array>
#include <cstdint>

namespace kaikeidou {
struct Position {
    std::uint64_t x = 0, y = 0;
};

struct PlayerState {
    std::uint32_t state = 0, stateTicks = 0;
    std::uint32_t power = 0, reserved = 0, score = 0;
    std::uint32_t lives = 0, bombs = 0, oxygen = 0, hydrogen = 0;
    std::uint32_t continues = 0, invincibility = 0, bombTicks = 0;
    Position bombCaption;
    std::array<char, 72> bombName{};
    std::uint32_t sprite = 0, spritePadding = 0;
    Position position;
    std::uint32_t shotTicks = 0, animationTicks = 0;
    std::uint32_t graze = 0, grazePadding = 0;
    std::uint64_t fastSpeed = 0, fastDiagonal = 0, slowSpeed = 0, slowDiagonal = 0;
    std::uint64_t attractionRadius = 0, hitRadius = 0;
    std::uint32_t grazePerOxygen = 0, startingHydrogen = 0;
    std::uint32_t clearTicks = 0, clearBonus = 0;

    std::uint8_t* bytes() { return reinterpret_cast<std::uint8_t*>(this); }
    const std::uint8_t* bytes() const { return reinterpret_cast<const std::uint8_t*>(this); }
};
static_assert(sizeof(PlayerState) == 240);
}
