#pragma once
#include "simulation/boss/BossId.hpp"
#include <cstdint>

namespace kaikeidou {
enum class EnemyKind : std::uint32_t {
    Red,
    Blue,
    Green,
    Cyan,
    Orange,
    Large,
    FirstBoss = 10,
    SummonedRed = 100,
    SummonedBlue,
    SummonedGreen,
    SummonedCyan,
    SummonedOrange,
    SummonedLarge
};

enum class EnemyFacing : std::uint32_t { Still, Left, Right };

constexpr EnemyKind bossKind(BossId id) {
    return static_cast<EnemyKind>(unsigned(EnemyKind::FirstBoss) + unsigned(id));
}
constexpr EnemyKind summonedKind(unsigned color) {
    return static_cast<EnemyKind>(unsigned(EnemyKind::SummonedRed) + color);
}
constexpr unsigned summonedColor(EnemyKind kind) {
    return unsigned(kind) - unsigned(EnemyKind::SummonedRed);
}
}
