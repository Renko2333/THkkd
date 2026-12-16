// 恢复0x60ea60：符卡圆环跟随Boss，再更新入场演出；逐条保留x87写回顺序。
#pragma once
#include "simulation/math/Angles.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/player/OptionsMotion.hpp"
namespace kaikeidou {
inline void update_boss_visuals(const EnemyPool& enemies, BossAttack& phase, BossAnimation& presentation,
                                unsigned precision) {
    using namespace binary_float;
    auto& ring = presentation.ring;
    auto& entry = presentation.entrance;
    const auto add_to = [&](std::uint64_t& field, std::uint64_t value) {
        field = to_binary64(add(binary64(field), binary64(value), precision));
    };
    if (phase.ringPhase == 2 || phase.ringPhase == 1) {
        ring.x =
            easeToward(ring.x, enemies.enemies.at(phase.enemyIndex).position.x, fp::bits(20.0), precision);
        ring.y =
            easeToward(ring.y, enemies.enemies.at(phase.enemyIndex).position.y, fp::bits(20.0), precision);
        if (phase.ringPhase == 2) {
            auto speed = binary64(ring.decay);
            speed.negative = !speed.negative;
            ring.scale = to_binary64(add(binary64(ring.scale), speed, precision));
        } else {
            ring.scale = easeToward(ring.scale, fp::bits(1.01), fp::bits(24.0), precision);
            if (fp::real(ring.scale) >= 1.) {
                phase.ringPhase = 2;
                ring.scale = fp::bits(1.0);
            }
        }
    }
    if (presentation.entryState == 2 || presentation.entryState == 4) {
        add_to(entry.angle, fp::bits(-6.0));
        add_to(entry.pulse, fp::bits(0.052));
    } else if (presentation.entryState == 1) {
        add_to(entry.size, fp::bits(2.0));
        auto speed = binary64(entry.speed);
        speed.negative = !speed.negative;
        entry.angle = to_binary64(add(binary64(entry.angle), speed, precision));
        entry.speed = to_binary64(multiply(binary64(entry.speed), binary64(entry.damping), precision));
        add_to(entry.damping, fp::bits(-0.002));
        if (fp::real(entry.size) >= 100.) {
            presentation.entryState = 2;
            entry.size = fp::bits(100.0);
            entry.pulse = fp::bits(angle::halfPi);
        }
    } else if (presentation.entryState == 3) {
        entry.size = easeToward(entry.size, 0, fp::bits(40.0), precision);
        add_to(entry.angle, fp::bits(-6.0));
        add_to(entry.pulse, fp::bits(0.052));
    }
}
}
