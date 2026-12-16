#pragma once
#include "simulation/Position.hpp"
#include <array>

namespace kaikeidou {
struct PlayerBomb {
    std::uint32_t active = 0, strength = 0, row = 0;
    Position position;
    std::uint64_t scale = 0, radius = 0, phase = 0, rotation = 0;
    std::uint64_t intensity = 0, spin = 0, orbScale = 0;
    Position center;
    auto& column() { return strength; }
    const auto& column() const { return strength; }
};
struct PlayerBombPool {
    std::array<PlayerBomb, 30> bombs{};
};
inline constexpr std::array<std::uint32_t, 9> player_bomb_durations{{320, 280, 280, 280, 280, 300, 360, 340, 340}};
}
