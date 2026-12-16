#pragma once
#include "simulation/effects/Sound.hpp"
#include "core/shared/EffectPool.hpp"
#include "simulation/Color.hpp"

namespace kaikeidou {
inline std::int32_t spawnColoredEffect(EffectPool& effects, Effect& overflow,
                                       SoundRequests& sounds, std::uint32_t color,
                                       std::uint32_t hp, std::uint32_t behavior, std::uint64_t x, std::uint64_t y) {
    constexpr std::array colors{packedColor(255, 0, 0),   packedColor(0, 0, 255),   packedColor(0, 255, 0),
                                packedColor(0, 128, 128), packedColor(128, 128, 0), packedColor(128, 0, 128)};
    const auto index = allocate_effect(effects, sounds, {14, colors[color], x, y});
    auto& effect = index == -1 ? overflow : effects.effects[index];
    effect.enemyKind = color + 100u;
    effect.enemyHp = hp;
    effect.enemyBehavior = behavior;
    return index;
}
}
