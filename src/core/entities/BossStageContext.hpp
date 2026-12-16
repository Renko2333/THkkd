#pragma once
#include "simulation/boss/SpellCard.hpp"
#include <array>
#include <cstdint>
#include "core/entities/EnemyPool.hpp"

namespace kaikeidou {
struct BossStageContext {
    Enemy enemy_prefix; // A87EF0..A87FE8，保留Boss分配失败后对-1槽的原写入。
};
inline Enemy& stageEnemy(EnemyPool& enemies, BossStageContext& stage, std::uint32_t index) {
    return index == 0xffffffffu ? stage.enemy_prefix : enemies.enemies[index];
}

}
