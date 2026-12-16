// 恢复 0x0065b830..0x0065b8d4，保持声音、保护判断、扣血、加分与死亡检查的顺序。
#pragma once
#include "simulation/boss/BossState.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/enemy/EnemyPool.hpp"

namespace kaikeidou {
inline void apply_enemy_damage(EnemyPool& enemies, PlayerState& player, SoundRequests& sounds,
                               const BossClock& context, std::uint32_t slot, std::uint32_t damage,
                               BattleActions& actions) {
    sounds.raise(SoundCue::EnemyHit);
    auto& enemy = enemies.enemies[slot];
    const auto kind = enemy.kind;
    const auto elapsed = context.duration - context.secondsRemaining;
    if (kind >= 10 && kind <= 99 &&
        (signedWord(elapsed) <= signedWord(context.graceSeconds) || context.guard != BossGuard::Off)) {
        if (context.guard != BossGuard::IgnoreHits) player.score = player.score + 10u;
        return;
    }
    enemy.hp = enemy.hp - damage;
    player.score = player.score + 10u;
    actions.defeatEnemy(slot);
}
}
