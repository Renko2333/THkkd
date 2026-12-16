// 原敌85/86，背景坐标使用BackgroundState的槽5/6，52次固定分配逐次重读原字段。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/stages/stage5/Stage5MidbossDependenciesConstants.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/effects/EffectPool.hpp"
#include "simulation/background/State.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
namespace kaikeidou {
inline void update_stage5_midboss_enemy(EnemyBehavior behavior, Enemy& e, ProjectilePools& pool,
                                        EffectPool& effects, const PlayerState& player, StageState& p,
                                        const BackgroundState& background, Random& random,
                                        RandomPrecision precision) {
    const PreciseMath m{static_cast<unsigned>(precision)};
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto put = [&](std::uint64_t& o, binary_float::Number v) { o = m.store(v); };
    if (behavior == EnemyBehavior::FollowVortex) {
        e.position.x = background.reals[5];
        e.position.y = background.reals[6];
        if (e.parameters.counters[0] != 1) return;
        if (!signedRemainder(e.age, 120))
            for (const auto& point : stages::stage5::spray) {
                const auto index = allocate_projectile(pool, {1, 1, point.color, 0, 255, 1, 41});
                if (index >= 0) {
                    auto& b = pool.bullets[static_cast<std::size_t>(index)];
                    b.position.x = e.position.x;
                    b.position.y = e.position.y;
                    b.behavior = ProjectileBehavior::ChorusSpray;
                    b.values[0] = fp::bits(point.x);
                    b.values[1] = fp::bits(point.y);
                }
            }
        if (signedWord(p.difficulty) >= 1) {
            if (!signedRemainder(e.age, e.parameters.counters[1]))
                emit_projectiles(pool,
                                 {{0, 2, {{0, 0, 0}}, 0, 255, 1, 41},
                                  e.position.x,
                                  e.position.y,
                                  5,
                                  fp::bits(1.2566370614359201),
                                  fp::bits(1.2),
                                  e.parameters.values[0],
                                  1,
                                  LaunchPattern::Straight},
                                 player.position.x, player.position.y, p, random, precision);
            if (!signedRemainder(e.age, e.parameters.counters[2]))
                emit_projectiles(pool,
                                 {{0, 2, {{200, 200, 200}}, 0, 255, 1, 41},
                                  e.position.x,
                                  e.position.y,
                                  5,
                                  fp::bits(1.2566370614359201),
                                  fp::bits(1.6),
                                  e.parameters.values[1],
                                  1,
                                  LaunchPattern::Straight},
                                 player.position.x, player.position.y, p, random, precision);
        }
        put(e.parameters.values[0], m.sub(q(e.parameters.values[0]), m.constant(0.015)));
        put(e.parameters.values[1], m.add(q(e.parameters.values[1]), m.constant(0.016)));
        return;
    }
    if (behavior != EnemyBehavior::Chorus) THKKD_THROW((std::out_of_range("Stage5 midboss enemy outside85..86")));
    e.position.x = easeToward(e.position.x, e.parameters.values[0], fp::bits(20.0), m.precision);
    e.position.y = easeToward(e.position.y, e.parameters.values[1], fp::bits(20.0), m.precision);
    if (e.age == 40) {
        const auto y = player.position.y, x = player.position.x;
        const auto color = packedColor(255, 255, 255);
        allocate_effect(effects, pool.sounds, {13, color, x, y});
        e.animation = 3;
        e.animationTicks = 0;
        e.animationFrame = 0;
        return;
    }
    if (e.age == 80) {
        const auto angle = m.store(m.mul(random.real_number(fp::bits(6283.0), precision), m.constant(0.001)));
        for (std::uint32_t i = 0; i <= 8; ++i) {
            std::array<std::uint32_t, 3> color{};
            color[i % 3] = 255;
            const auto direction =
                m.store(m.add(m.mul(m.integer(i), m.constant(0.6981317007977333)), m.load(angle)));
            const auto index = allocate_projectile(pool, {2, 1, color, 2, 255, 1, 41});
            if (index < 0) continue;
            auto& b = pool.bullets[static_cast<std::size_t>(index)];
            b.values[0] = player.position.x;
            b.values[1] = player.position.y;
            b.values[2] = direction;
            b.values[3] = fp::bits(224.0);
            b.values[4] = e.parameters.values[2];
            b.values[5] = direction;
            b.counters[0] = i * 100;
            b.counters[1] = color[0];
            b.counters[2] = color[1];
            b.counters[3] = color[2];
            const auto cosine = trig::cosine(b.values[2]);
            b.position.x = m.store(m.add(m.mul(cosine, m.load(b.values[3])), m.load(b.values[0])));
            const auto sine = trig::sine(b.values[2]);
            b.position.y = m.store(m.add(m.mul(sine, m.load(b.values[3])), m.load(b.values[1])));
            b.behavior = ProjectileBehavior::ChorusRing;
            b.clearProtected = 1;
        }
        return;
    }
    if (e.age == e.parameters.counters[0]) {
        e.age = 0;
        e.parameters.values[0] = player.position.x;
        const auto height = random.real_number(fp::bits(400.0), precision);
        put(e.parameters.values[1], m.add(m.mul(height, m.constant(0.1)), m.constant(80.0)));
        put(e.parameters.values[2], m.mul(q(e.parameters.values[2]), m.constant(-1.0)));
    }
}
}
