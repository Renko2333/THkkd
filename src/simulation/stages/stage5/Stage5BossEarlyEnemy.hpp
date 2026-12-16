// 原敌90..93；93的状态表保留四次趋近、切换字段及成功分配后随机的原顺序。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/stages/stage5/Stage5BossEarlyEnemyPhases.hpp"
#include "simulation/enemy/EnemyPool.hpp"
namespace kaikeidou {
inline void update_stage5_boss_early_enemy(EnemyBehavior behavior, Enemy& e, ProjectilePools& pool,
                                           const PlayerState&, StageState& p, Random& random,
                                           RandomPrecision precision) {
    using namespace stage5_boss_early_detail;
    const PreciseMath m{static_cast<unsigned>(precision)};
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto put = [&](std::uint64_t& o, binary_float::Number v) { o = m.store(v); };
    const auto approach = [&](std::uint64_t& o, std::uint64_t target, std::uint64_t divisor) {
        o = easeAllowZero(o, target, divisor, m.precision);
    };
    if (behavior == EnemyBehavior::ApproachWithDamping) {
        approach(e.position.x, e.parameters.values[0], e.parameters.values[2]);
        approach(e.position.y, e.parameters.values[1], e.parameters.values[2]);
        approach(e.parameters.values[2], fp::bits(20.0), fp::bits(30.0));
        return;
    }
    if (behavior == EnemyBehavior::SwingAroundCenter) {
        const auto first = trig::cosine(e.parameters.values[0]);
        const auto x_angle = m.store(m.add(m.mul(first, m.constant(1.5)), m.constant(-angle::halfPi)));
        const auto x_cosine = trig::cosine(x_angle);
        put(e.position.x, m.add(m.mul(x_cosine, m.constant(160.0)), m.constant(192.0)));
        const auto second = trig::cosine(e.parameters.values[0]);
        const auto y_angle = m.store(m.add(m.mul(second, m.constant(1.5)), m.constant(-angle::halfPi)));
        const auto y_sine = trig::sine(y_angle);
        put(e.position.y, m.add(m.mul(y_sine, m.constant(160.0)), m.constant(180.0)));
        put(e.parameters.values[0], m.add(q(e.parameters.values[0]), m.constant(0.02)));
        return;
    }
    if (behavior == EnemyBehavior::StepAroundCenter) {
        const auto cosine = trig::cosine(e.parameters.values[0]);
        put(e.position.x, m.add(m.mul(cosine, m.constant(160.0)), m.constant(192.0)));
        const auto sine = trig::sine(e.parameters.values[0]);
        put(e.position.y, m.add(m.mul(sine, m.constant(160.0)), m.constant(224.0)));
        approach(e.parameters.values[0], e.parameters.values[1], fp::bits(40.0));
        if (!signedRemainder(e.age, 60))
            put(e.parameters.values[1], m.sub(q(e.parameters.values[1]), m.constant(0.6283185307179601)));
        return;
    }
    if (behavior != EnemyBehavior::WaterDance) THKKD_THROW((std::out_of_range("Stage5 early enemy outside90..93")));
    const bool low = signedWord(p.difficulty) <= 1;
    const auto state = e.parameters.counters[0];
    if (state >= (low ? 4u : 8u)) return;
    const auto index = low ? state : p.difficulty == 2 ? 4u + state : 12u + state;
    const auto& phase = enemy_phases[index];
    approach(e.position.x, fp::bits(phase.x), e.parameters.values[2]);
    approach(e.position.y, fp::bits(phase.y), e.parameters.values[3]);
    approach(e.parameters.values[2], fp::bits(phase.horizontalTarget), fp::bits(phase.horizontalEasing));
    approach(e.parameters.values[3], fp::bits(phase.verticalTarget), fp::bits(phase.verticalEasing));
    if (e.age != phase.duration) return;
    e.parameters.counters[0] = phase.next;
    e.parameters.values[2] = fp::bits(phase.nextHorizontal);
    e.parameters.values[3] = fp::bits(phase.nextVertical);
    e.age = 0;
    if (phase.spawn) {
        const auto child = allocate_projectile(pool, {0, 0, {{0, 0, 0}}, 0, 255, 0, 41});
        if (child >= 0)
            initialize_phase_spawn(index, pool.bullets[static_cast<std::size_t>(child)], random, precision, m);
    }
}
}
