// 恢复0x60ea60：符卡圆环跟随Boss，再更新入场演出；逐条保留x87写回顺序。
#pragma once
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
            easeToward(ring.x, enemies.enemies.at(phase.enemyIndex).position.x, 0x4034000000000000ull, precision);
        ring.y =
            easeToward(ring.y, enemies.enemies.at(phase.enemyIndex).position.y, 0x4034000000000000ull, precision);
        if (phase.ringPhase == 2) {
            auto speed = binary64(ring.decay);
            speed.negative = !speed.negative;
            ring.scale = to_binary64(add(binary64(ring.scale), speed, precision));
        } else {
            ring.scale = easeToward(ring.scale, 0x3ff028f5c28f5c29ull, 0x4038000000000000ull, precision);
            if (crt_sse2::real(ring.scale) >= 1.) {
                phase.ringPhase = 2;
                ring.scale = 0x3ff0000000000000ull;
            }
        }
    }
    if (presentation.entryState == 2 || presentation.entryState == 4) {
        add_to(entry.angle, 0xc018000000000000ull);
        add_to(entry.pulse, 0x3faa9fbe76c8b439ull);
    } else if (presentation.entryState == 1) {
        add_to(entry.size, 0x4000000000000000ull);
        auto speed = binary64(entry.speed);
        speed.negative = !speed.negative;
        entry.angle = to_binary64(add(binary64(entry.angle), speed, precision));
        entry.speed = to_binary64(multiply(binary64(entry.speed), binary64(entry.damping), precision));
        add_to(entry.damping, 0xbf60624dd2f1a9fcull);
        if (crt_sse2::real(entry.size) >= 100.) {
            presentation.entryState = 2;
            entry.size = 0x4059000000000000ull;
            entry.pulse = 0x3ff921fb54442d28ull;
        }
    } else if (presentation.entryState == 3) {
        entry.size = easeToward(entry.size, 0, 0x4044000000000000ull, precision);
        add_to(entry.angle, 0xc018000000000000ull);
        add_to(entry.pulse, 0x3faa9fbe76c8b439ull);
    }
}
}
