// 恢复完整Boss阶段配置6434F0、入场6437F0和退场643C60，保留服务前后读取时点。
#pragma once
#include "simulation/stages/StageState.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/Color.hpp"
#include "simulation/boss/SpellCard.hpp"
#include "simulation/enemy/EnemyDamage.hpp"
#include "simulation/item/ItemPool.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/player/PlayerOptions.hpp"
#include "simulation/boss/BossPhaseMath.hpp"
#include <cstring>

namespace kaikeidou {
inline void configure_boss_phase(EnemyPool& enemies, BossActor& allocation, BossAttack& phase, StageState& stage,
                                 BossClock& damage, BossAnimation& presentation, BattleActions& actions,
                                 RandomPrecision precision, std::uint32_t seconds, std::uint32_t hp,
                                 SpellCard spell) {
    const auto index = phase.enemyIndex;
    auto& enemy = enemies.enemies.at(index);
    enemy.maxHp = hp;
    enemy.hp = hp;
    enemy.age = 0;
    enemy.contactDisabled = 0;
    phase.playerHit = 0;
    phase.usedBomb = 0;
    allocation.showMarker = 1;
    damage.secondsRemaining = seconds - 1u;
    damage.frameInSecond = 0;
    damage.duration = seconds;
    damage.graceSeconds = 2;
    damage.immunity = 0;
    if (!spell.number)
        phase.kind = AttackKind::Nonspell;
    else {
        actions.output.announceSpell(spell);
        phase.kind = AttackKind::Spell;
        presentation.portraitVisible = 1;
        presentation.panel.portraitX = 0x4080000000000000ull;
        presentation.panel.portraitOpacity = 0x406fe00000000000ull;
        presentation.panel.textX = 0x4078000000000000ull;
        presentation.panel.textY = 0x407a800000000000ull;
        phase.ringPhase = 1;
        presentation.ring.scale = 0;
        presentation.ring.x = options_detail::stored_bits(enemy.position.x);
        presentation.ring.y = options_detail::stored_bits(enemy.position.y);
        presentation.ring.decay = boss_spell_ring_rate(seconds, precision);
        phase.spell = spell.number;
        phase.bonus = stage.difficulty == 5 ? 8000000u : (stage.index + 1u + stage.difficulty) * 2000000u;
        phase.bonusLoss = enemies.enemies.at(phase.enemyIndex).maxHp == 0
                              ? 0u
                              : boss_spell_bonus_decrement(phase.bonus, damage.duration, precision);
    }
    const auto kind = enemy.kind;
    constexpr const char* names[]{"Susanomori Konoha", "Uzushima Naruko", "Amazu Miyo",   "Minazuki Tubame",
                                  "Sindou Kasumi",     "Yaobi Megumi",    "Yaobi Mikoto", "Kanpukugu xxxx"};
    if (kind >= 10 && kind <= 17) {
        const auto name = names[kind - 10];
        std::memcpy(presentation.name.data(), name, std::strlen(name) + 1);
    }
}
inline void begin_boss_effect(BossAnimation& presentation) {
    presentation.entryState = 1;
    presentation.entrance.speed = 0x4030000000000000ull;
    presentation.entrance.damping = 0x3ff0000000000000ull;
    presentation.entrance.angle = 0;
    presentation.entrance.pulse = 0;
    presentation.entrance.size = 0;
    presentation.entryTimer = 0;
}
inline void retire_boss(std::uint32_t mode, EnemyPool& enemies, ItemPool& items, EffectPool& effects,
                        EffectShake& shake, SoundRequests& sounds, BossActor& allocation, const BossAttack& phase,
                        BossAnimation& presentation) {
    const auto index = phase.enemyIndex;
    if (mode == 0) {
        for (auto& item : items.items)
            if (item.active != 0 && item.homing == 0) item.homing = 1;
    } else if (mode != 1 && mode != 2)
        return;
    allocation.active = 0;
    enemies.enemies.at(index).active = 0;
    presentation.entryState = 0;
    if (mode == 2) return;
    set_effect_screen_shake(shake, 10, 8);
    const auto kind = enemies.enemies[index].kind;
    if (kind < 10 || kind > 17) return;
    constexpr std::array<std::array<std::uint32_t, 3>, 8> colors{{{{0, 221, 0}},
                                                                  {{255, 128, 0}},
                                                                  {{0, 255, 255}},
                                                                  {{128, 128, 128}},
                                                                  {{221, 0, 255}},
                                                                  {{255, 0, 0}},
                                                                  {{0, 0, 255}},
                                                                  {{0, 0, 0}}}};
    const auto y = options_detail::stored_bits(enemies.enemies[index].position.y);
    const auto x = options_detail::stored_bits(enemies.enemies[index].position.x);
    const auto& rgb = colors[kind - 10];
    const auto color = packedColor(rgb[0], rgb[1], rgb[2]);
    allocate_effect(effects, sounds, {1, color, x, y});
}
}
