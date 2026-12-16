#pragma once
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/effects/EffectKind.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/Position.hpp"
#include <array>

namespace kaikeidou {
struct EffectShake {
    std::uint32_t active = 0, ticks = 0, magnitude = 0;
    std::uint64_t y = 0, x = 0;
};
struct Effect {
    struct Summon {
        EnemyKind kind = EnemyKind::Red;
        std::uint32_t hp = 0;
        EnemyBehavior behavior = EnemyBehavior::Idle;
        void apply(Enemy& enemy) const {
            enemy.kind = kind;
            enemy.maxHp = hp;
            enemy.hp = enemy.maxHp;
            enemy.behavior = behavior;
        }
    };
    std::uint32_t active = 0, age = 0, color = 0;
    EffectKind kind = EffectKind::EnemyBurst;
    Summon summon;
    Position position;

    void spawnEnemy(Enemy& enemy) const {
        summon.apply(enemy);
        enemy.position = position;
    }
};
struct EffectPool {
    std::array<Effect, 50> effects{};
    Effect overflow;
    Effect& slot(std::uint32_t index) { return index == UINT32_MAX ? overflow : effects[index]; }
};
struct EffectAllocation {
    EffectKind kind = EffectKind::EnemyBurst;
    std::uint32_t color = 0;
    std::uint64_t x = 0, y = 0;
};
inline std::int32_t allocate_effect(EffectPool& pool, SoundRequests& sounds, const EffectAllocation& input) {
    for (std::size_t index = 0; index < pool.effects.size(); ++index) {
        auto& effect = pool.effects[index];
        if (effect.active != 0) continue;
        effect.active = 1;
        effect.age = 0;
        effect.position.x = input.x;
        effect.position.y = input.y;
        effect.kind = input.kind;
        effect.color = input.color;
        if (input.kind == EffectKind::EnemyBurst)
            sounds.raise(SoundCue::EnemyDeath);
        else if (input.kind == EffectKind::BossBurst)
            sounds.raise(SoundCue::BossDeath);
        else if (chargeEffect(input.kind))
            sounds.raise(SoundCue::Charge);
        return static_cast<std::int32_t>(index);
    }
    return -1;
}
}
