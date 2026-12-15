// 原A72248起30槽炸弹对象，每槽112字节，未命名字段按原字节保留。
#pragma once
#include "simulation/Position.hpp"
#include <array>

namespace kaikeidou {
struct PlayerBomb {
    std::uint32_t active = 0, strength = 0, row = 0, reserved = 0;
    Position position;
    std::uint64_t scale = 0, radius = 0, phase = 0, rotation = 0;
    std::uint64_t intensity = 0, spin = 0, orbScale = 0;
    Position center;
    std::uint64_t tail = 0;
    auto& column() { return strength; }
    const auto& column() const { return strength; }
};
static_assert(sizeof(PlayerBomb) == 112);
struct PlayerBombPool {
    std::array<PlayerBomb, 30> bombs{};
};
inline constexpr std::array<std::uint32_t, 9> player_bomb_durations{{320, 280, 280, 280, 280, 300, 360, 340, 340}};
}
