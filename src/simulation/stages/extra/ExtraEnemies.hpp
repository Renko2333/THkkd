#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/Rules.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"

namespace kaikeidou::stages::extra::enemies {
inline void opening(BattleActions& actions, Enemy& enemy, std::uint32_t index) {
    auto& world = actions.world;
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto put = [&](std::uint64_t& o, binary_float::Number v) { o = m.store(v); };
    const auto age = [&]() { return signedWord(enemy.age); };
    const auto value = [&](std::uint64_t o) { return fp::real(o); };
    const auto c = [](double a) { return a; };
    const auto emit_at = [&](BulletKind kind, std::int32_t group, std::array<std::uint32_t, 3> rgb,
                             std::uint32_t blend, std::uint64_t x, std::uint64_t y, std::uint32_t count,
                             std::uint64_t spacing, std::uint64_t speed, std::uint64_t angle,
                             std::uint32_t absolute, LaunchPattern pattern) {
        emit_projectiles(projectiles,
                         {{kind, group, rgb, blend, 255, 1}, x, y, count, spacing, speed, angle, absolute, pattern},
                         player, stage, random, battlePrecision);
    };
    const auto emit = [&](BulletKind kind, std::int32_t group, std::array<std::uint32_t, 3> rgb,
                          std::uint32_t blend, std::uint32_t count, std::uint64_t spacing, std::uint64_t speed,
                          std::uint64_t angle, std::uint32_t absolute, LaunchPattern pattern) {
        const auto y = enemy.position.y, x = enemy.position.x;
        emit_at(kind, group, rgb, blend, x, y, count, spacing, speed, angle, absolute, pattern);
    };
    if (behavior == EnemyBehavior::ExtraFormation) {
        if (age() <= 90) {
            enemy.position.x = easeToward(enemy.position.x, enemy.velocity.x, fp::bits(16.0), m.precision);
            enemy.position.y = easeToward(enemy.position.y, enemy.velocity.y, fp::bits(16.0), m.precision);
        } else if (age() <= 1350) {
            if (signedRemainder(enemy.age, 60) == 0) {
                auto angle =
                    m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
                const auto dx = m.store(m.sub(m.load(player.position.x), q(enemy.position.x))),
                           dy = m.store(m.sub(m.load(player.position.y), q(enemy.position.y)));
                const auto target = m.store(trig::atan2(dy, dx));
                const bool large = enemy.kind == 4;
                stage.integers[0] = 20;
                stage.integers[1] = large ? 60u : 40u;
                for (unsigned i = 0; i < (large ? 32u : 24u); ++i) {
                    auto v = trig::sine(angle);
                    const auto y = m.store(m.add(m.mul(v, m.constant(large ? 60.0 : 35.0)), q(enemy.position.y)));
                    v = trig::cosine(angle);
                    const auto x = m.store(m.add(m.mul(v, m.constant(large ? 60.0 : 35.0)), q(enemy.position.x)));
                    emit_at(BulletKind::Pearl, 0,
                            large ? std::array<std::uint32_t, 3>{{255, 180, 0}}
                                  : std::array<std::uint32_t, 3>{{0, 255, 180}},
                            2, x, y, 1, 0, fp::bits(large ? 1.8 : 2.0), target, 1, LaunchPattern::Ramp);
                    angle =
                        m.store(m.add(m.load(angle), m.constant(large ? 0.1963495408493625 : 0.26179938779915)));
                }
            }
        } else if (enemy.age == 1500) {
            enemy.hp = 0;
            actions.defeatEnemy(index);
        }
        return;
    }
    if (behavior == EnemyBehavior::ExtraDescent) {
        if (age() <= 60) {
            enemy.position.y = easeToward(enemy.position.y, fp::bits(30.0), fp::bits(20.0), m.precision);
            return;
        }
        if (signedRemainder(enemy.age, 4) == 0 && value(enemy.parameters.values[0]) < c(440.0)) {
            const bool red = enemy.kind == 4;
            const auto green =
                truncateAt53(m.mul(m.div(q(enemy.parameters.values[0]), m.constant(450.0)), m.constant(255.0)));
            const auto slot = allocate_projectile(
                projectiles, {BulletKind::Bead, 0, {{red ? 255u : 0u, green, red ? 0u : 255u}}, 0, 255, 1});
            if (slot != -1) {
                auto& b = projectiles.bullets[slot];
                b.position.x = enemy.position.x;
                b.position.y = enemy.parameters.values[0];
                b.behavior = ProjectileBehavior::ExtraOpening;
                b.speed = 0;
                b.values[0] = fp::bits(2.1);
                b.angle = enemy.parameters.values[1];
            }
            put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), q(enemy.parameters.values[2])));
            put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(20.0)));
        }
        put(enemy.position.y, m.sub(q(enemy.position.y), m.constant(0.25)));
        if (value(enemy.position.y) < c(-20.0)) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::ExtraCurveLeft || behavior == EnemyBehavior::ExtraCurveRight) {
        const bool right = behavior == EnemyBehavior::ExtraCurveRight;
        put(enemy.position.x, right ? m.sub(q(enemy.position.x), q(enemy.parameters.values[1]))
                                    : m.add(q(enemy.position.x), q(enemy.parameters.values[1])));
        put(enemy.position.y, m.add(m.add(m.constant(0.5), q(enemy.parameters.values[0])), q(enemy.position.y)));
        put(enemy.parameters.values[0], m.mul(q(enemy.parameters.values[0]), m.constant(0.91)));
        if (age() <= 80)
            put(enemy.parameters.values[1], m.sub(q(enemy.parameters.values[1]), m.constant(0.012)));
        else if (age() <= 244) {
            put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), m.constant(0.043)));
            put(enemy.parameters.values[0], m.sub(q(enemy.parameters.values[0]), m.constant(0.025)));
        } else {
            put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), q(enemy.parameters.values[2])));
            put(enemy.parameters.values[2], m.mul(q(enemy.parameters.values[2]), m.constant(0.995)));
            put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(0.02)));
        }
        if (age() < (right ? 18 : 16)) return;
        if (right)
            put(enemy.parameters.values[3], m.add(q(enemy.parameters.values[3]), q(enemy.parameters.values[4])));
        const auto rem = signedRemainder(enemy.age, enemy.parameters.counters[0]);
        if (rem == (right ? 0 : 17) &&
            (right ? value(enemy.position.x) <= c(374.0) : value(enemy.position.x) >= c(10.0))) {
            const auto color =
                truncateAt53(m.mul(m.div(q(enemy.position.x), m.constant(384.0)), m.constant(255.0)));
            if (right) {
                const auto v = trig::sine(enemy.parameters.values[3]);
                const auto angle = m.store(m.mul(v, q(enemy.parameters.values[5])));
                emit(BulletKind::Stud, 0, {{255u - color, 0, color}}, 0, 5, fp::bits(1.2566370614359201),
                     fp::bits(2.8), angle, 1, LaunchPattern::Accelerating);
            } else
                emit(BulletKind::Rice, 0, {{color, 0, 255u - color}}, 0, 13, fp::bits(0.15), fp::bits(2.4), 0, 0,
                     LaunchPattern::Accelerating);
        }
        if (right ? value(enemy.position.x) > c(404.0) : value(enemy.position.x) < c(-20.0)) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::ExtraOrbit) {
        auto v = trig::cosine(enemy.parameters.values[0]);
        put(enemy.position.x, m.add(m.mul(v, q(enemy.parameters.values[2])), q(enemy.parameters.values[3])));
        v = trig::sine(enemy.parameters.values[0]);
        put(enemy.position.y, m.add(m.mul(v, q(enemy.parameters.values[2])), q(enemy.parameters.values[4])));
        put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), q(enemy.parameters.values[1])));
        if (signedRemainder(enemy.age, 40) == 0 && value(enemy.position.x) > 0. &&
            value(enemy.position.x) < c(384.0) && value(enemy.position.y) > 0. &&
            value(enemy.position.y) < c(448.0)) {
            stage.integers[0] = 0;
            const bool type2 = enemy.kind == 2;
            for (unsigned j = 0; j < 3; ++j) {
                stage.integers[1] = j * 10u + 1;
                emit(BulletKind::Tile, 0,
                     type2 ? std::array<std::uint32_t, 3>{{j * 60u, 180, 0}}
                           : std::array<std::uint32_t, 3>{{180, j * 60u, 0}},
                     0, 3, fp::bits(0.6), fp::bits(3.0), 0, 0, LaunchPattern::Ramp);
            }
        }
        if (age() > signedWord(enemy.parameters.counters[0])) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::ExtraOrbitGuard) {
        const auto v = trig::cosine(enemy.parameters.values[0]);
        put(enemy.position.x, m.add(m.mul(v, m.constant(80.0)), m.constant(192.0)));
        put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(0.032)));
        if (age() <= 80)
            enemy.position.y = easeToward(enemy.position.y, fp::bits(150.0), fp::bits(80.0), m.precision);
        else if (age() <= 720) {
            enemy.position.y = easeToward(enemy.position.y, fp::bits(190.0), fp::bits(80.0), m.precision);
            if (signedRemainder(enemy.age, 35) == 0) {
                emit(BulletKind::Orb, 1, {{90, 0, 255}}, 2, 3, fp::bits(1.0471975511966), fp::bits(3.6),
                     enemy.parameters.values[1], 1, LaunchPattern::Straight);
                const auto angle = m.store(m.add(q(enemy.parameters.values[1]), m.constant(angle::pi)));
                emit(BulletKind::Orb, 1, {{255, 0, 90}}, 2, 3, fp::bits(1.0471975511966), fp::bits(3.6), angle, 1,
                     LaunchPattern::Straight);
                put(enemy.parameters.values[1],
                    m.sub(q(enemy.parameters.values[1]), m.constant(0.31415926535898003)));
            }
        } else {
            put(enemy.position.y, m.add(q(enemy.position.y), m.constant(4.0)));
            if (value(enemy.position.y) > c(478.0)) enemy.active = 0;
        }
        return;
    }
    if (behavior == EnemyBehavior::ExtraDrift) {
        put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
        put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), q(enemy.parameters.values[1])));
        enemy.position.y = easeToward(enemy.position.y, fp::bits(230.0), fp::bits(20.0), m.precision);
        if (value(enemy.position.x) > 0. && value(enemy.position.x) < c(384.0)) {
            const auto rem = signedRemainder(enemy.age, 20);
            if (rem == 0 || rem == 3 || rem == 6)
                emit(BulletKind::Pellet, 2, {{0, 255, 0}}, 0, 1, 0, fp::bits(2.8),
                     fp::bits(value(enemy.position.y) <= fp::real(player.position.y) ? angle::halfPi
                                                                                     : -angle::halfPi),
                     1, LaunchPattern::Straight);
        }
        if (value(enemy.position.x) < c(-30.0) || value(enemy.position.x) > c(414.0)) enemy.active = 0;
        return;
    }
}

inline void secondHalf(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    auto& effects = world.effects;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto put = [&](std::uint64_t& o, binary_float::Number n) { o = m.store(n); };
    const auto v = [&](std::uint64_t o) { return fp::real(o); };
    const auto c = [](double a) { return a; };
    const auto age = [&]() { return signedWord(enemy.age); };
    const auto emit = [&](BulletKind kind, std::int32_t group, std::array<std::uint32_t, 3> color,
                          std::uint32_t blend, std::uint32_t count, std::uint64_t spacing, std::uint64_t speed,
                          std::uint64_t angle, std::uint32_t absolute, LaunchPattern pattern) {
        const auto y = enemy.position.y, x = enemy.position.x;
        emit_projectiles(
            projectiles,
            {{kind, group, color, blend, 255, 1}, x, y, count, spacing, speed, angle, absolute, pattern}, player,
            stage, random, battlePrecision);
    };
    if (behavior == EnemyBehavior::ExtraSweeper) {
        if (!enemy.parameters.counters[0]) {
            put(enemy.position.x, m.add(q(enemy.position.x), m.constant(4.0)));
            if (v(enemy.position.x) >= c(364.0)) enemy.parameters.counters[0] = 1;
        } else {
            put(enemy.position.x, m.sub(q(enemy.position.x), m.constant(4.0)));
            if (v(enemy.position.x) <= c(20.0)) enemy.parameters.counters[0] = 0;
        }
        if (age() >= 550) {
            put(enemy.position.y, m.sub(q(enemy.position.y), m.constant(3.0)));
            if (v(enemy.position.y) < c(-30.0)) {
                enemy.active = 0;
                return;
            }
        }
        if (age() <= 500 && signedRemainder(enemy.age, 30) == 10) {
            auto angle = enemy.parameters.values[0];
            for (unsigned j = 0; j < 18; ++j) {
                angle = m.store(m.add(m.load(angle), m.constant(0.3490658503988667)));
                if (j % 6 == 0) continue;
                const std::array<std::uint32_t, 3> rgb = j < 6    ? std::array<std::uint32_t, 3>{{255, 255, 0}}
                                                         : j < 12 ? std::array<std::uint32_t, 3>{{0, 255, 255}}
                                                                  : std::array<std::uint32_t, 3>{{255, 0, 255}};
                const auto slot = allocate_projectile(projectiles, {BulletKind::Stud, 0, rgb, 0, 255, 1});
                if (slot == -1) continue;
                auto& b = projectiles.bullets[slot];
                b.position.x = enemy.position.x;
                b.position.y = enemy.position.y;
                b.behavior = ProjectileBehavior::ExtraStream;
                auto value = trig::cosine(angle);
                b.values[0] = m.store(m.mul(value, m.constant(3.2)));
                value = trig::sine(angle);
                b.values[1] = m.store(m.mul(value, m.constant(3.2)));
            }
            put(enemy.parameters.values[0], m.sub(q(enemy.parameters.values[0]), m.constant(0.8)));
        }
        return;
    }
    if (behavior == EnemyBehavior::ExtraFlyby) {
        put(enemy.position.x, m.sub(q(enemy.position.x), m.constant(5.0)));
        if (signedRemainder(stage.frame, 10) == 0 && v(enemy.position.x) > 0. && v(enemy.position.x) < c(384.0))
            emit(BulletKind::Rice, 2, {{255, enemy.parameters.counters[0], 0}}, 0, 1, 0, fp::bits(1.5),
                 fp::bits(-angle::halfPi), 1, LaunchPattern::Straight);
        if (v(enemy.position.x) < c(-20.0)) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::ExtraPairedVolley) {
        if (age() >= 120 && age() < 500) {
            if (signedRemainder(stage.frame, 70) == 40 || signedRemainder(stage.frame, 70) == 60)
                emit(BulletKind::Orb, 1, {{0, 64, 255}}, 2, 1, 0, fp::bits(1.3), 0, 0, LaunchPattern::Straight);
        } else {
            put(enemy.position.x, m.add(q(enemy.position.x), m.constant(2.0)));
            put(enemy.position.y, m.add(q(enemy.position.y), m.constant(0.5)));
        }
        if (v(enemy.position.x) > c(414.0)) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::ExtraRectangle) {
        const auto branch = enemy.parameters.counters[3];
        if (branch < 4) {
            const bool horizontal = branch % 2 == 0;
            easeInPlace(horizontal ? enemy.position.x : enemy.position.y,
                        fp::bits(branch == 0 || branch == 3 ? 10.0
                                 : branch == 1              ? 438.0
                                                            : 374.0),
                        fp::bits(horizontal ? 40.0 : 35.0), m.precision);
            const auto angle_slot = [&]() -> std::uint64_t& { return stage.reals[branch]; };
            if (signedRemainder(stage.frame, 4) == 0) {
                if (signedRemainder(enemy.age, 120) == 0) {
                    const auto dx = m.store(m.sub(m.load(player.position.x), horizontal    ? q(enemy.position.x)
                                                                             : branch == 1 ? m.constant(0.0)
                                                                                           : m.constant(384.0)));
                    const auto dy = m.store(m.sub(m.load(player.position.y),
                                                  horizontal ? (branch == 0 ? m.constant(0.0) : m.constant(448.0))
                                                             : q(enemy.position.y)));
                    angle_slot() = m.store(trig::atan2(dy, dx));
                }
                const auto blue = enemy.parameters.counters[2], green = enemy.parameters.counters[1],
                           red = enemy.parameters.counters[0];
                const auto slot =
                    allocate_projectile(projectiles, {BulletKind::Oval, 0, {{red, green, blue}}, 0, 255, 1});
                if (slot != -1) {
                    auto& b = projectiles.bullets[slot];
                    b.position.x = horizontal ? enemy.position.x : branch == 1 ? 0 : fp::bits(384.0);
                    b.position.y = horizontal ? (branch == 0 ? 0 : fp::bits(448.0)) : enemy.position.y;
                    b.behavior = ProjectileBehavior::ExtraArc;
                    b.angle = angle_slot();
                    auto value = trig::cosine(angle_slot());
                    b.values[0] = m.store(m.mul(value, m.constant(2.5)));
                    value = trig::sine(angle_slot());
                    b.values[1] = m.store(m.mul(value, m.constant(2.5)));
                    b.age = static_cast<std::uint32_t>(signedRemainder(enemy.age, 120));
                }
            }
        } else if (branch >= 10 && branch <= 13) {
            easeInPlace(branch % 2 ? enemy.position.x : enemy.position.y,
                        fp::bits(branch < 12    ? -40.0
                                 : branch == 12 ? 488.0
                                                : 424.0),
                        fp::bits(40.0), m.precision);
        }
        if (signedRemainder(enemy.age, 120) == 119) {
            if (signedWord(stage.frame) <= 3400) {
                const auto old = enemy.parameters.counters[3];
                enemy.parameters.counters[3] = enemy.parameters.counters[3] + 1;
                if (old == 3) enemy.parameters.counters[3] = 0;
            } else if (signedWord(enemy.parameters.counters[3]) <= 3)
                enemy.parameters.counters[3] = enemy.parameters.counters[3] + 10;
            else
                enemy.active = 0;
        }
        return;
    }
    if (behavior >= EnemyBehavior::ExtraArcRight && behavior <= EnemyBehavior::ExtraSlowingArc) {
        put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
        put(enemy.position.y,
            m.add(q(enemy.position.y), m.constant(behavior == EnemyBehavior::ExtraArcRight  ? 3.3
                                                  : behavior == EnemyBehavior::ExtraArcLeft ? 2.0
                                                                                            : 3.8)));
        put(enemy.parameters.values[0],
            behavior == EnemyBehavior::ExtraArcRight  ? m.add(q(enemy.parameters.values[0]), m.constant(0.05))
            : behavior == EnemyBehavior::ExtraArcLeft ? m.sub(q(enemy.parameters.values[0]), m.constant(0.05))
                                                      : m.mul(q(enemy.parameters.values[0]), m.constant(0.97)));
        if (behavior == EnemyBehavior::ExtraArcLeft ? v(enemy.position.x) < c(-20.0)
                                                    : v(enemy.position.y) > c(468.0))
            enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::ExtraDiagonal) {
        put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
        put(enemy.position.y, m.add(q(enemy.position.y), m.constant(2.0)));
        put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), q(enemy.parameters.values[1])));
        if (enemy.age == 30 || enemy.age == 80 || enemy.age == 180) {
            const auto which = enemy.age == 30 ? 0u : enemy.age == 80 ? 1u : 2u;
            const auto angle = m.store(m.sub(
                m.mul(random.real_number(fp::bits(100.0), battlePrecision), m.constant(0.001)), m.constant(0.05)));
            emit(BulletKind::Rice, 0,
                 which == 0   ? std::array<std::uint32_t, 3>{{0, 200, 255}}
                 : which == 1 ? std::array<std::uint32_t, 3>{{255, 255, 0}}
                              : std::array<std::uint32_t, 3>{{255, 0, 0}},
                 0, which * 2u + 1u, fp::bits(0.17),
                 fp::bits(which == 0   ? 2.6
                          : which == 1 ? 2.9
                                       : 3.2),
                 angle, 0, LaunchPattern::Straight);
        }
        if (v(enemy.position.y) > c(468.0)) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::ExtraWaveGuard) {
        if (age() <= 80) {
            put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[0])));
            put(enemy.parameters.values[0], m.mul(q(enemy.parameters.values[0]), m.constant(0.97)));
        } else if (age() >= 600) {
            put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[0])));
            put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(0.1)));
            if (v(enemy.position.y) > c(478.0)) enemy.active = 0;
        } else if (signedRemainder(enemy.age, 10) == 0) {
            const bool aimed = signedRemainder(enemy.age, 60) == 0;
            emit(BulletKind::Oval, 0, {{aimed ? 255u : 0u, 255, 0}}, 0, 13, fp::bits(0.23), fp::bits(3.0), 0, 0,
                 aimed ? LaunchPattern::ExtraSpiral : LaunchPattern::Straight);
        }
        return;
    }
    if (behavior == EnemyBehavior::ExtraFinalGuard) {
        if (age() <= 120) {
            put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[0])));
            put(enemy.parameters.values[0], m.mul(q(enemy.parameters.values[0]), m.constant(0.982)));
            return;
        }
        if (age() >= 1700) {
            put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[0])));
            put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(0.1)));
            if (v(enemy.position.y) > c(478.0)) enemy.active = 0;
            return;
        }
        if (enemy.age == 130) {
            const auto y = enemy.position.y, x = fp::bits(192.0);
            const auto color = packedColor(255, 255, 255);
            allocate_effect(effects, projectiles.sounds, {EffectKind::Charge, color, x, y});
        } else if (enemy.age == 170) {
            auto angle = fp::bits(0.5235987755983);
            for (unsigned j = 0; j < 3; ++j) {
                if (j) angle = m.store(m.sub(m.load(angle), m.constant(2.0943951023932)));
                const std::array<std::uint32_t, 3> rgb = j == 0   ? std::array<std::uint32_t, 3>{{0, 0, 255}}
                                                         : j == 1 ? std::array<std::uint32_t, 3>{{0, 255, 0}}
                                                                  : std::array<std::uint32_t, 3>{{255, 0, 0}};
                const auto slot = allocate_projectile(projectiles, {BulletKind::LargeOrb, 0, rgb, 2, 255, 1});
                if (slot == -1) continue;
                auto& b = projectiles.bullets[slot];
                b.position.x = enemy.position.x;
                b.position.y = enemy.position.y;
                b.behavior = ProjectileBehavior::ExtraSpawner;
                b.clearProtected = 1;
                auto value = trig::cosine(angle);
                b.values[0] = m.store(m.mul(value, m.constant(3.0)));
                value = trig::sine(angle);
                b.values[1] = m.store(m.mul(value, m.constant(3.0)));
                b.values[2] = fp::bits(200.0);
                b.values[3] = enemy.position.y;
                b.values[4] = angle;
                b.values[5] = 0;
                b.values[6] = fp::bits(0.002);
                b.counters[0] = j == 0 ? 1u : j == 1 ? 2u : 0u;
                b.counters[1] = rgb[0];
                b.counters[2] = rgb[1];
                b.counters[3] = rgb[2];
            }
        }
        return;
    }
    if (behavior == EnemyBehavior::ExtraTrajectory) {
        put(enemy.position.x,
            m.add(m.mul(m.sub(m.constant(1.0), q(enemy.parameters.values[2])), q(enemy.parameters.values[0])),
                  q(enemy.position.x)));
        put(enemy.position.y,
            m.add(m.mul(m.sub(m.constant(1.0), q(enemy.parameters.values[2])), q(enemy.parameters.values[1])),
                  q(enemy.position.y)));
        put(enemy.parameters.values[2], m.mul(q(enemy.parameters.values[2]), m.constant(0.99)));
        if (v(enemy.position.x) < c(-20.0) || v(enemy.position.x) > c(404.0) || v(enemy.position.y) < c(-20.0) ||
            v(enemy.position.y) > c(468.0))
            enemy.active = 0;
        return;
    }
}

inline void summons(BattleActions& actions, Enemy& enemy, std::uint32_t index) {
    auto& world = actions.world;
    const auto behavior = enemy.behavior;
    auto& enemies = world.enemies;
    auto& projectiles = world.projectiles;
    auto& player = world.player;
    auto& stage = world.stage;
    const auto& clock = world.boss.clock;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    auto& e = enemies.enemies[index];
    if (behavior == EnemyBehavior::ColdEquations) {
        auto& center = projectiles.bubbles[0];
        const auto dx = m.store(m.sub(m.load(center.position.x), m.load(e.position.x)));
        const auto dy = m.store(m.sub(m.load(center.position.y), m.load(e.position.y)));
        const auto angle = m.store(trig::atan2(dy, dx));
        const auto squared = m.store(m.add(m.mul(m.load(dx), m.load(dx)), m.mul(m.load(dy), m.load(dy))));
        const auto distance = m.store(finite_square_root(squared, m.precision));
        const auto speed = m.store(m.mul(m.load(distance), m.load(stage.reals[0])));
        auto value = trig::cosine(angle);
        e.position.x = m.store(m.add(m.mul(value, m.load(speed)), m.load(e.position.x)));
        value = trig::sine(angle);
        e.position.y = m.store(m.add(m.mul(value, m.load(speed)), m.load(e.position.y)));
        if (compare(m.add(m.load(center.radius), m.constant(4.0)), m.load(distance)) < 0) {
            e.hp = 0;
            player.score = player.score + 10u;
            actions.defeatEnemy(index);
            stage.integers[2] = 140;
            stage.reals[0] = fp::bits(0.005);
            stage.reals[1] = 0;
            center.targetRadius = fp::bits(160.0);
            projectiles.sounds.raise(SoundCue::Bubble);
            return;
        }
        if (signedWord(e.age) < 30) return;
        e.parameters.counters[0] = e.parameters.counters[0] - 1u;
        if (e.parameters.counters[0]) return;
        stage.integers[0] = 0;
        stage.integers[1] = 120;
        emit_projectiles(projectiles,
                         {{BulletKind::Pearl, 0, {{0, 0, 255}}, 2, 255, 1},
                          e.position.x,
                          e.position.y,
                          11,
                          fp::bits(0.5711986642890546),
                          fp::bits(2.6),
                          e.parameters.values[0],
                          0,
                          LaunchPattern::Ramp},
                         player, stage, random, battlePrecision);
        stage.integers[0] = 0;
        stage.integers[1] = 40;
        emit_projectiles(projectiles,
                         {{BulletKind::Pearl, 0, {{255, 0, 0}}, 2, 255, 1},
                          e.position.x,
                          e.position.y,
                          8,
                          fp::bits(angle::quarterPi),
                          fp::bits(1.5),
                          e.parameters.values[1],
                          0,
                          LaunchPattern::Ramp},
                         player, stage, random, battlePrecision);
        e.parameters.counters[0] = e.parameters.counters[1];
        if (signedWord(e.parameters.counters[1]) > 20) e.parameters.counters[1] = e.parameters.counters[1] - 4u;
        e.parameters.values[0] = m.store(m.add(m.load(e.parameters.values[0]), m.constant(0.2855993321445273)));
        e.parameters.values[1] = m.store(m.add(m.load(e.parameters.values[1]), m.constant(0.392699081698725)));
        return;
    }
    if (behavior == EnemyBehavior::SpaceTime) {
        if (e.parameters.counters[1] || signedRemainder(e.age, 120) != 0) return;
        auto angle = m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
        const bool early = signedWord(clock.secondsRemaining) >= 30;
        for (unsigned j = 0; j < (early ? 42u : 72u); ++j) {
            const auto slot = allocate_projectile(
                projectiles, early ? ProjectileAllocation{BulletKind::Round, 2, {{255, 0, 0}}, 2, 255, 0}
                                   : ProjectileAllocation{BulletKind::InvertedRound, 2, {{0, 0, 0}}, 0, 255, 0});
            if (slot != -1) {
                auto& b = projectiles.bullets[static_cast<std::uint32_t>(slot)];
                b.position.x = e.position.x;
                b.position.y = e.position.y;
                b.values[0] = angle;
                b.values[1] = fp::bits(early ? 2.1 : 3.5);
                b.values[2] = m.store(m.mul(m.integer(e.parameters.counters[2]), m.constant(0.024)));
                b.behavior = ProjectileBehavior::SpaceTimeLink;
                if (early && e.parameters.counters[0] == 1)
                    projectiles.bullets[slot].color = {0, 0, 255};
                else if (early && e.parameters.counters[0] == 2)
                    projectiles.bullets[slot].color = {0, 255, 0};
            }
            angle = m.store(m.add(m.load(angle), m.constant(early ? 0.14959965017094287 : 0.08726646259971667)));
        }
        e.parameters.counters[2] = 0u - e.parameters.counters[2];
        return;
    }
}
}
