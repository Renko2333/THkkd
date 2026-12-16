#pragma once
#include "simulation/effects/EffectPool.hpp"
#include "simulation/math/Random.hpp"
#include "simulation/math/FiniteDivide.hpp"

namespace kaikeidou {
inline void set_effect_screen_shake(EffectShake& shake, std::uint32_t magnitude, std::uint32_t timer) {
    shake.active = 1;
    shake.ticks = timer;
    shake.magnitude = magnitude;
}
inline void update_effects(EffectPool& pool) {
    for (auto& effect : pool.effects) {
        if (effect.active != 1) continue;
        if (effect.age++ == effectDuration(effect.kind)) effect.active = 0;
    }
}
inline void update_effect_screen_shake(EffectShake& shake, Random& random, RandomPrecision precision) {
    if (shake.active != 1) return;
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);
    const auto magnitude = shake.magnitude;
    const auto maximum = to_binary64(integer(magnitude * 20u));
    auto subtract = integer(magnitude);
    subtract.negative = !subtract.negative;
    const auto offset = [&] {
        const auto value = divide(random.real_number(maximum, precision), integer(10), working);
        return to_binary64(add(value, subtract, working));
    };
    shake.y = offset();
    shake.x = offset();
    const auto timer = shake.ticks;
    shake.ticks = timer - 1u;
    if (timer == 0) {
        shake.ticks = 0;
        shake.active = 0;
        shake.y = 0;
        shake.x = 0;
    }
}
inline void update_effect_frame(EffectPool& pool, EffectShake& shake, Random& random, RandomPrecision precision) {
    update_effect_screen_shake(shake, random, precision);
    update_effects(pool);
}
}
