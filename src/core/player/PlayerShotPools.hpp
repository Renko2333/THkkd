#pragma once
#include "simulation/Position.hpp"
#include <array>

namespace kaikeidou {
struct PrimaryShot {
    std::uint32_t active = 0, damage = 0;
    Position position;
};

struct WeaponShot {
    std::uint32_t active = 0, damage = 0, phase = 0, reserved = 0;
    Position position;
    std::uint64_t speed = 0, angle = 0, scale = 0;
};

struct PlayerShotPools {
    std::array<PrimaryShot, 20> common{};
    std::array<WeaponShot, 80> weapon{};
};

static_assert(sizeof(PrimaryShot) == 24);
static_assert(sizeof(WeaponShot) == 56);
}
