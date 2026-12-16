#pragma once
#include "simulation/enemy/EnemyBehavior.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/Position.hpp"
#include <array>

namespace kaikeidou {
struct EffectShake {
    std::uint32_t active = 0, ticks = 0, magnitude = 0;
    std::uint64_t y = 0, x = 0;
};
struct Effect {
    std::uint32_t active = 0, age = 0, color = 0, kind = 0;
    std::uint32_t enemyKind = 0, enemyHp = 0;
    EnemyBehavior enemyBehavior = EnemyBehavior::Idle;
    std::array<std::uint32_t, 17> parameters{};
    Position position;
};
struct EffectPool {
    std::array<Effect, 50> effects{};
    Effect overflow;
    Effect& slot(std::uint32_t index) { return index == UINT32_MAX ? overflow : effects[index]; }
};
struct EffectAllocation {
    std::uint32_t kind = 0, color = 0;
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
        if (input.kind == 0)
            sounds.raise(SoundCue::EnemyDeath);
        else if (input.kind == 1)
            sounds.raise(SoundCue::BossDeath);
        else if (input.kind == 10 || input.kind == 12 || input.kind == 13 || input.kind == 15)
            sounds.raise(SoundCue::Charge);
        return static_cast<std::int32_t>(index);
    }
    return -1;
}
}
