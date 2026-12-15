#pragma once
#include "simulation/Position.hpp"
#include <array>

namespace kaikeidou {
struct ShotTrail {
    std::array<std::uint64_t, 20> x{}, y{}, angle{};
};

struct PlayerOption {
    std::uint64_t reserved = 0;
    Position position, normal, focused, offset;
    std::uint32_t target = 0, targetId = 0;
    ShotTrail trail;

    const Position& formation(bool slow) const { return slow ? focused : normal; }
};

struct OptionsPool { std::array<PlayerOption, 4> options{}; };
struct OptionsContext { std::uint32_t character = 0, weapon = 0; };
static_assert(sizeof(PlayerOption) == 560);
}
