// 恢复完整 0x00643840..0x00643aa5，仅写原分配器指定字段，满池原样返回 -1。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/enemy/EnemyDamage.hpp"
#include "simulation/enemy/EnemyPool.hpp"

namespace kaikeidou {
inline std::uint32_t allocate_boss(EnemyPool& pool, BossActor& allocation, BossAttack& phase, StageState& death,
                                   BossClock& damage, BossId id) {
    for (std::size_t index = 0; index < pool.enemies.size(); ++index) {
        auto& enemy = pool.enemies[index];
        if (enemy.active != 0) continue;
        enemy.active = 1;
        enemy.kind = unsigned(id) + 10u;
        enemy.age = 0;
        allocation.active = 1;
        phase.enemyIndex = static_cast<std::uint32_t>(index);
        allocation.showMarker = 1;
        allocation.opacity = 255;
        phase.kind = AttackKind::Inactive;
        damage.guard = BossGuard::Off;
        allocation.id = id;
        enemy.id = 1000;
        enemy.contactDisabled = 1;
        enemy.animation = 0;
        enemy.animationTicks = 0;
        enemy.animationFrame = 0;
        switch (death.index) {
        case 0: phase.remainingSpells = death.part == 1 ? 0u : 1u; break;
        case 1:
        case 2: phase.remainingSpells = death.part == 1 ? 0u : 2u; break;
        case 3:
        case 4: phase.remainingSpells = death.part == 1 ? 0u : 3u; break;
        case 5: phase.remainingSpells = death.part == 1 ? 0u : 4u; break;
        case 6: phase.remainingSpells = death.part == 1 ? 2u : (death.subphase == 0 ? 9u : 0u); break;
        case 7: phase.remainingSpells = 0; break;
        default: break;
        }
        return static_cast<std::uint32_t>(index);
    }
    return UINT32_MAX;
}
}
