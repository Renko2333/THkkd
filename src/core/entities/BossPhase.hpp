#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/EnemyDeath.hpp"

namespace kaikeidou {
inline void advance_boss_phase(std::uint32_t mode, EnemyPool& enemies, PlayerState& player, ItemPool& items,
                               EffectPool& effects, EffectShake& shake, ProjectilePools& projectiles,
                               StageState& stage, BossPhaseContext& context, Random& random, RandomPrecision precision, BattleActions& actions) {
    if (stage.boss_state == 2) actions.output.controlMovies(false);
    ++stage.subphase;
    stage.frame = 0;
    enemies.enemies[context.boss_index].behavior = 0;
    enemies.enemies[context.boss_index].contactDisabled = 1;
    enemies.enemies[context.boss_index].animation = 0;
    if (stage.boss_state == 2) --context.spell_remaining;
    const auto drop = [&]() {
        drop_enemy_items(items, enemies, context.boss_index, player, stage, random, precision);
    };
    const auto clear = [&]() {
        if (stage.index == 6 && stage.part == 1 && stage.subphase == 2) {
            clear_projectiles(projectiles, 0);
            for (auto& bullet : projectiles.bullets)
                if (bullet.kind == 18) {
                    bullet.behavior = 25;
                    break;
                }
        } else {
            clear_projectiles(projectiles, 100);
            clear_projectiles(projectiles, 101);
        }
    };
    if (mode == 0) {
        if (stage.boss_state == 2) {
            context.result_timer = 160;
            if (!stage.hit_flag && !context.bomb_flag) {
                context.result = 1;
                player.score = player.score + context.bonus;
            } else
                context.result = 0;
            actions.output.recordSpell(mode == 1, context.result != 0);
        }
        if (!stage.hit_flag) drop();
        const auto y = enemies.enemies[context.boss_index].position.y;
        const auto x = enemies.enemies[context.boss_index].position.x;
        const auto color = packedColor(255, 255, 255);
        allocate_effect(effects, projectiles.sound_triggers, {2, color, x, y});
        clear();
    } else if (mode == 1) {
        if (stage.boss_state == 2) {
            if (!enemies.enemies[context.boss_index].maxHp) {
                context.result_timer = 160;
                if (!stage.hit_flag && !context.bomb_flag) {
                    context.result = 1;
                    player.score = player.score + context.bonus;
                } else
                    context.result = 0;
                if (!stage.hit_flag) drop();
            } else {
                context.result_timer = 160;
                context.result = 0;
            }
            actions.output.recordSpell(mode == 1, context.result != 0);
        }
        clear();
    }
    stage.boss_state = 0;
    context.spell_overlay = 0;
    for (std::uint32_t index = 0; index < 80; ++index) {
        auto& enemy = enemies.enemies[index];
        if (enemy.active != 1) continue;
        const auto kind = signedWord(enemy.kind);
        if (kind >= 10 && kind < 100) continue;
        enemy.hp = 0;
        enemy.drops = 0;
        resolve_enemy_death(enemies, index, items, effects, shake, projectiles, player, stage, random,
                            precision, actions);
    }
}
}
