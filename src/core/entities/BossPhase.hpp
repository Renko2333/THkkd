#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/entities/BossPhaseContext.hpp"
#include "core/entities/EnemyDeath.hpp"

namespace kaikeidou {
inline void advance_boss_phase(std::uint32_t mode, EnemyPool& enemies, PlayerState& player,
    ItemPool& items, EffectPool& effects, EffectShake& shake, ProjectilePools& projectiles, SaveData& savedata,
    PatternParameters& parameters, EnemyDeathContext& death, BossPhaseContext& context,
    Random& random, GameMath& math, RandomPrecision precision, BossPhaseServices& services) {
    if (death.boss_state == 2) services.restore_stage_music(0);
    ++death.subphase; parameters.game_frame = 0;
    enemies.enemies[context.boss_index].behavior = 0;
    enemies.enemies[context.boss_index].contactDisabled = 1;
    enemies.enemies[context.boss_index].animation = 0;
    if (death.boss_state == 2) --context.spell_remaining;
    const auto increment_record = [&](std::uint32_t pair) {
        const bool fifth = parameters.difficulty == 5;
        auto& history=spellRecord(savedata,death.character*3u+context.weapon,context.spell_index,fifth);
        auto& record=pair ? history.captures : history.attempts;
        const auto value = record + 1u;
        if (!(context.replay_variant && context.replay_mode == 1 && (mode == 0 || fifth))) record = value;
    };
    const auto drop = [&]() { drop_enemy_items(items, enemies, context.boss_index, player, parameters, death, random, math, precision); };
    const auto clear = [&]() {
        if (death.stage == 6 && death.part == 1 && death.subphase == 2) {
            clear_projectiles(projectiles, 0);
            for (auto& bullet : projectiles.bullets) if (bullet.kind == 18) { bullet.behavior = 25; break; }
        } else { clear_projectiles(projectiles, 100); clear_projectiles(projectiles, 101); }
    };
    if (mode == 0) {
        if (death.boss_state == 2) {
            increment_record(0); context.result_timer = 160;
            if (!context.hit_flag && !context.bomb_flag) {
                context.result = 1; increment_record(1); player.score = player.score + context.bonus;
            } else context.result = 0;
            services.persist_spell_records(savedata);
        }
        if (!context.hit_flag) drop();
        const auto y = enemies.enemies[context.boss_index].position.y;
        const auto x = enemies.enemies[context.boss_index].position.x;
        const auto color = services.color(255, 255, 255);
        allocate_effect(effects, projectiles.sound_triggers, {2, color, x, y});
        clear();
    } else if (mode == 1) {
        if (death.boss_state == 2) {
            increment_record(0);
            if (!enemies.enemies[context.boss_index].maxHp) {
                context.result_timer = 160;
                if (!context.hit_flag && !context.bomb_flag) {
                    context.result = 1; player.score = player.score + context.bonus; increment_record(1);
                } else context.result = 0;
                if (!context.hit_flag) drop();
            } else { context.result_timer = 160; context.result = 0; }
            services.persist_spell_records(savedata);
        }
        clear();
    }
    death.boss_state = 0; context.spell_overlay = 0;
    for (std::uint32_t index = 0; index < 80; ++index) {
        auto& enemy = enemies.enemies[index];
        if (enemy.active != 1) continue;
        const auto kind = enemy_death_detail::signed_word(enemy.kind);
        if (kind >= 10 && kind < 100) continue;
        enemy.hp = 0; enemy.drops = 0;
        resolve_enemy_death(enemies, index, items, effects, shake, projectiles, player, parameters, death, random, math, precision, services);
    }
}
}
