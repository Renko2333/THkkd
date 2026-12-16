#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/enemy/EnemyDeath.hpp"

namespace kaikeidou {
inline void advance_boss_phase(AttackEnd reason, EnemyPool& enemies, PlayerState& player, ItemPool& items,
                               EffectPool& effects, ProjectilePools& projectiles, StageState& stage,
                               BossAttack& context, Random& random, RandomPrecision precision,
                               BattleActions& actions) {
    if (context.casting()) actions.output.controlMovies(false);
    stage.advancePhase();
    enemies.enemies[context.enemyIndex].behavior = EnemyBehavior::Idle;
    enemies.enemies[context.enemyIndex].contactDisabled = 1;
    enemies.enemies[context.enemyIndex].animation = 0;
    if (context.casting()) --context.remainingSpells;
    const auto drop = [&]() {
        drop_enemy_items(items, enemies, context.enemyIndex, player, stage, random, precision);
    };
    const auto clear = [&]() {
        if (stage.index == 6 && stage.part == 1 && stage.phase<ExtraMidboss>() == ExtraMidboss::LowTide) {
            projectiles.clearBullets(BulletClear::RespectProtection);
            for (auto& bullet : projectiles.bullets)
                if (bullet.kind == 18) {
                    bullet.behavior = ProjectileBehavior::Stationary;
                    break;
                }
        } else {
            projectiles.clearBullets(BulletClear::All);
            projectiles.clearBubbles();
        }
    };
    if (reason == AttackEnd::Defeated) {
        if (context.casting()) {
            context.resultTicks = 160;
            if (!context.playerHit && !context.usedBomb) {
                context.result = 1;
                player.score = player.score + context.bonus;
            } else
                context.result = 0;
            actions.output.recordSpell(reason == AttackEnd::Timeout, context.result != 0);
        }
        if (!context.playerHit) drop();
        const auto y = enemies.enemies[context.enemyIndex].position.y;
        const auto x = enemies.enemies[context.enemyIndex].position.x;
        const auto color = packedColor(255, 255, 255);
        allocate_effect(effects, projectiles.sounds, {2, color, x, y});
        clear();
    } else if (reason == AttackEnd::Timeout) {
        if (context.casting()) {
            if (!enemies.enemies[context.enemyIndex].maxHp) {
                context.resultTicks = 160;
                if (!context.playerHit && !context.usedBomb) {
                    context.result = 1;
                    player.score = player.score + context.bonus;
                } else
                    context.result = 0;
                if (!context.playerHit) drop();
            } else {
                context.resultTicks = 160;
                context.result = 0;
            }
            actions.output.recordSpell(reason == AttackEnd::Timeout, context.result != 0);
        }
        clear();
    }
    context.kind = AttackKind::Inactive;
    context.ringPhase = 0;
    for (std::uint32_t index = 0; index < 80; ++index) {
        auto& enemy = enemies.enemies[index];
        if (enemy.active != 1) continue;
        const auto kind = signedWord(enemy.kind);
        if (kind >= 10 && kind < 100) continue;
        enemy.hp = 0;
        enemy.drops = 0;
        actions.defeatEnemy(index);
    }
}
}
