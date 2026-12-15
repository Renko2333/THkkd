#pragma once
#include <array>
#include <cstdint>
#include "core/entities/EnemyPool.hpp"

namespace kaikeidou {
struct BossStageContext {
    std::array<std::uint8_t, 64> spell_name{}; // A7EAB8..A7EAF8。
    Enemy enemy_prefix; // A87EF0..A87FE8，保留Boss分配失败后对-1槽的原写入。
};
inline Enemy& stageEnemy(EnemyPool& enemies, BossStageContext& stage, std::uint32_t index) {
    return index == 0xffffffffu ? stage.enemy_prefix : enemies.enemies[index];
}

struct BossStageServices {
    virtual ~BossStageServices() = default;
    virtual std::int32_t allocate_boss(std::uint32_t kind) = 0;
    virtual void configure_phase(std::uint32_t spell, std::uint32_t seconds,
        std::uint32_t hp, std::uint32_t spell_index) = 0;
    virtual void begin_boss_effect() = 0;
    virtual void retire_boss(std::uint32_t mode) = 0;
    virtual std::uint32_t color(std::uint32_t red, std::uint32_t green, std::uint32_t blue) = 0;
};
}
