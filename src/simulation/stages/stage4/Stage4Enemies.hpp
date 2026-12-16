#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/stages/stage4/Palette.hpp"

namespace kaikeidou::stages::stage4::enemies {

inline void opening(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto put = [&](std::uint64_t& o, binary_float::Number n) { o = m.store(n); };
    const auto age = [&]() { return signedWord(enemy.age); };
    const auto num = [&](std::array<std::uint32_t, 6> v) { return selectRank<std::uint32_t>(stage.difficulty, v); };
    const auto real = [&](std::array<std::uint64_t, 6> v) {
        return selectRank<std::uint64_t>(stage.difficulty, v);
    };
    const auto emit = [&](BulletKind kind, std::int32_t group, std::array<std::uint32_t, 3> color,
                          std::uint32_t blend, std::uint32_t count, std::uint64_t spacing, std::uint64_t speed,
                          std::uint64_t angle, std::uint32_t absolute, LaunchPattern pattern) {
        emit_projectiles(projectiles,
                         {{kind, group, color, blend, 255, 1},
                          enemy.position.x,
                          enemy.position.y,
                          count,
                          spacing,
                          speed,
                          angle,
                          absolute,
                          pattern},
                         playerX, playerY, stage, random, battlePrecision);
    };
    const auto cull_x = [&]() {
        const auto x = fp::real(enemy.position.x);
        if (x < -30. || x > 414.) enemy.active = 0;
    };
    if (behavior == EnemyBehavior::FourthStageFormation) {
        put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
        put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[1])));
        if (!signedRemainder(enemy.age, stage.integers[0])) {
            emit(BulletKind::Stud, 0, {{255, 0, 255}}, 0, 3, fp::bits(2.0943951023932), stage.reals[2],
                 enemy.parameters.values[2], 1, LaunchPattern::Accelerating);
            put(enemy.parameters.values[2], m.add(q(enemy.parameters.values[2]), m.constant(0.35)));
        }
        cull_x();
        return;
    }
    if (behavior == EnemyBehavior::OrbitGuard) {
        const auto cosine = m.store(trig::cosine(enemy.parameters.values[2]));
        const auto sx = trig::sine(enemy.parameters.values[3]);
        put(enemy.position.x,
            m.add(m.mul(m.mul(sx, m.load(cosine)), m.constant(128.0)), q(enemy.parameters.values[0])));
        const auto sine = m.store(trig::sine(enemy.parameters.values[2]));
        const auto sy = trig::sine(enemy.parameters.values[3]);
        put(enemy.position.y,
            m.add(m.mul(m.mul(sy, m.load(sine)), m.constant(128.0)), q(enemy.parameters.values[1])));
        enemy.parameters.values[0] = easeToward(enemy.parameters.values[0], playerX, fp::bits(60.0), m.precision);
        const auto distance = magnitudeBits(m.store(m.sub(q(enemy.parameters.values[0]), m.load(playerX))));
        put(enemy.parameters.values[2], m.add(m.mul(m.sub(m.constant(384.0), m.load(distance)), m.constant(0.0001)),
                                              q(enemy.parameters.values[2])));
        put(enemy.parameters.values[3], m.add(q(enemy.parameters.values[3]), m.constant(0.009)));
        if (fp::real(enemy.parameters.values[0]) > 0. && !signedRemainder(enemy.age, enemy.parameters.counters[0]))
            emit(BulletKind::Orb, 0, {{210, 16, 230}}, 2, 1, 0, fp::bits(1.2), fp::bits(angle::halfPi), 1,
                 LaunchPattern::Straight);
        if (signedWord(stage.frame) >= 3600) {
            put(enemy.parameters.values[1], m.sub(q(enemy.parameters.values[1]), m.constant(2.0)));
            if (fp::real(enemy.parameters.values[1]) < -170.) enemy.active = 0;
        } else if (fp::real(enemy.parameters.values[1]) < 60.)
            put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), m.constant(2.0)));
        return;
    }
    if (behavior == EnemyBehavior::SineDescent) {
        const auto sine = trig::sine(enemy.parameters.values[1]);
        put(enemy.position.x, m.add(m.mul(sine, m.constant(9.0)), q(enemy.parameters.values[0])));
        put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(1.6)));
        put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), m.constant(0.05)));
        if (!signedRemainder(enemy.age, stage.integers[0])) {
            emit(BulletKind::Round, 0, {{255, 0, 0}}, 0, 4, fp::bits(angle::pi), stage.reals[2],
                 enemy.parameters.values[2], 1, LaunchPattern::Accelerating);
            put(enemy.parameters.values[2], m.add(q(enemy.parameters.values[2]), m.constant(0.3)));
        }
        if (fp::real(enemy.position.x) > 424.) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::StraightDescent) {
        put(enemy.position.y, m.add(q(enemy.position.y), m.constant(2.0)));
        if (!signedRemainder(enemy.age, stage.integers[0]) && fp::real(enemy.position.y) < 268.) {
            const auto count = num({{3, 5, 7, 7, 0, 0}});
            emit(BulletKind::Rice, 0, {{16, 16, 255}}, 0, count, fp::bits(0.35), stage.reals[0], 0, 0,
                 LaunchPattern::Straight);
        }
        if (fp::real(enemy.position.y) > 478.) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::DiagonalVolley) {
        put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
        put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[1])));
        put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), q(enemy.parameters.values[2])));
        if (!signedRemainder(enemy.age, stage.integers[2]) && fp::real(enemy.position.y) < 328.) {
            const auto angle = real({{0, 0, fp::bits(angle::quarterPi), fp::bits(angle::quarterPi), 0, 0}});
            const auto speed = stage.reals[0];
            const auto spacing = real({{fp::bits(angle::pi), fp::bits(angle::pi), fp::bits(angle::halfPi),
                                        fp::bits(angle::halfPi), 0, 0}});
            const auto count = num({{2, 2, 4, 4, 0, 0}});
            emit(BulletKind::Tile, 0, {{100, 200, 0}}, 0, count, spacing, speed, angle, 1, LaunchPattern::Ramp);
        }
        cull_x();
        return;
    }
    if (behavior == EnemyBehavior::SideGuard) {
        if (age() <= 50) {
            put(enemy.position.x, m.sub(q(enemy.position.x), q(enemy.parameters.values[0])));
            put(enemy.position.y, m.add(q(enemy.position.y), m.constant(2.5)));
        } else if (age() <= 200) {
            if (enemy.age == 100) {
                enemy.maxHp = 40;
                enemy.hp = 40;
            }
            if (age() >= 100 && !signedRemainder(enemy.age, num({{60, 50, 35, 20, 0, 0}}))) {
                const auto blue = truncateTowardZero(enemy.parameters.values[4]),
                           green = truncateTowardZero(enemy.parameters.values[3]),
                           red = truncateTowardZero(enemy.parameters.values[2]);
                emit(BulletKind::Oval, 0, {{red, green, blue}}, 0, 5, fp::bits(0.32), fp::bits(1.1), 0, 0,
                     LaunchPattern::Ramp);
            }
        } else {
            put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
            put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[1])));
            const auto x = fp::real(enemy.position.x), y = fp::real(enemy.position.y);
            if (x < -30. || x > 414. || y < -30.) enemy.active = 0;
        }
        return;
    }
    if (behavior == EnemyBehavior::DownwardGuard) {
        if (age() <= 50)
            put(enemy.position.y, m.add(q(enemy.position.y), m.constant(3.0)));
        else if (age() <= 990) {
            if (age() >= 100) {
                if (!signedRemainder(enemy.age, enemy.parameters.counters[0])) {
                    const auto angle = enemy.parameters.values[0];
                    const auto speed = real({{fp::bits(2.4), fp::bits(2.7), fp::bits(3.0), fp::bits(3.3), 0, 0}});
                    emit(BulletKind::Round, 1, {{255, 0, 0}}, 0, 5, fp::bits(1.2566370614359201), speed, angle, 1,
                         LaunchPattern::Straight);
                    const auto second_angle =
                        m.store(m.add(q(enemy.parameters.values[0]), q(enemy.parameters.values[0])));
                    const auto second_speed =
                        real({{fp::bits(2.1), fp::bits(2.4), fp::bits(2.7), fp::bits(3.0), 0, 0}});
                    emit(BulletKind::Pellet, 3, {{0, 255, 255}}, 0, 5, fp::bits(1.2566370614359201), second_speed,
                         second_angle, 1, LaunchPattern::Straight);
                    put(enemy.parameters.values[0], m.sub(q(enemy.parameters.values[0]), m.constant(0.15)));
                }
                if (!signedRemainder(enemy.age, enemy.parameters.counters[1])) {
                    const auto speed = real({{fp::bits(3.1), fp::bits(3.4), fp::bits(3.7), fp::bits(4.0), 0, 0}});
                    emit(BulletKind::Oval, 2, {{170, 0, 255}}, 0, 1, 0, speed, 0, 0, LaunchPattern::Straight);
                }
            }
        } else {
            put(enemy.position.x, m.sub(q(enemy.position.x), m.constant(2.0)));
            put(enemy.position.y, m.add(q(enemy.position.y), m.constant(0.8)));
            if (fp::real(enemy.position.x) < -30.) enemy.active = 0;
        }
        return;
    }
    if (behavior == EnemyBehavior::CenterGuard) {
        if (age() <= 99) {
            enemy.position.x = easeToward(enemy.position.x, fp::bits(192.0), fp::bits(20.0), m.precision);
            enemy.position.y = easeToward(enemy.position.y, fp::bits(80.0), fp::bits(30.0), m.precision);
        } else if (age() <= 1200) {
            enemy.position.x = easeToward(enemy.position.x, playerX, fp::bits(40.0), m.precision);
            if (age() >= 100 && !signedRemainder(enemy.age, enemy.parameters.counters[0])) {
                emit(BulletKind::Stud, 0, {{128, 0, 0}}, 0, 5, fp::bits(1.2566370614359201), fp::bits(1.5),
                     enemy.parameters.values[0], 0, LaunchPattern::FourthStageWave);
                put(enemy.parameters.values[0], m.sub(q(enemy.parameters.values[0]), m.constant(0.3)));
            }
        } else if (age() >= 1350) {
            enemy.position.x = easeToward(enemy.position.x, fp::bits(434.0), fp::bits(50.0), m.precision);
            enemy.position.y = easeToward(enemy.position.y, fp::bits(10.0), fp::bits(20.0), m.precision);
            put(enemy.position.x, m.add(q(enemy.position.x), m.constant(0.2)));
            if (fp::real(enemy.position.x) > 414.) enemy.active = 0;
        }
        return;
    }
}

inline void midboss(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto sx = trig::sine(enemy.parameters.values[0]);
    const auto first_x = m.store(m.add(m.mul(sx, m.constant(60.0)), m.constant(192.0)));
    const auto tx = trig::sine(m.store(m.mul(q(enemy.parameters.values[1]), m.constant(0.3))));
    const auto x = m.store(m.add(m.mul(tx, m.constant(30.0)), m.load(first_x)));
    enemy.position.x = easeToward(enemy.position.x, x, fp::bits(50.0), m.precision);
    const auto sy = trig::sine(m.store(m.mul(q(enemy.parameters.values[0]), m.constant(0.2))));
    const auto first_y = m.store(m.add(m.mul(sy, m.constant(20.0)), m.constant(80.0)));
    const auto ty = trig::sine(enemy.parameters.values[1]);
    const auto y = m.store(m.add(m.mul(ty, m.constant(20.0)), m.load(first_y)));
    enemy.position.y = easeToward(enemy.position.y, y, fp::bits(20.0), m.precision);
    enemy.parameters.values[0] = m.store(m.add(q(enemy.parameters.values[0]), m.constant(0.01)));
    enemy.parameters.values[1] = m.store(m.add(q(enemy.parameters.values[1]), m.constant(0.006)));
    const auto emit = [&](const std::uint32_t* color, std::uint32_t group) {
        const auto index =
            allocate_projectile(projectiles, {BulletKind::Core, 0, {{color[0], color[1], color[2]}}, 0, 255, 1});
        if (index < 0) return;
        auto& b = projectiles.bullets[static_cast<std::size_t>(index)];
        const auto r = random.real_number(fp::bits(3840.0), battlePrecision);
        b.position.x = m.store(m.mul(r, m.constant(0.1)));
        b.position.y = enemy.position.y;
        b.velocity.x = 0;
        b.velocity.y = fp::real(enemy.position.y) <= fp::real(playerY) ? fp::bits(1.2) : fp::bits(-1.2);
        b.behavior = ProjectileBehavior::ColorGate;
        b.counters[0] = group;
    };
    if (signedRemainder(enemy.age, 120) <= signedWord(enemy.parameters.counters[0])) {
        if (!signedRemainder(enemy.age, enemy.parameters.counters[1])) {
            emit(stage.integers.data() + 10, 0);
            emit(stage.integers.data() + 20, 1);
        }
        if (signedRemainder(enemy.age, enemy.parameters.counters[2]) == 1) {
            emit(stage.integers.data() + 10, 0);
            emit(stage.integers.data() + 20, 1);
        }
    }
    if (!signedRemainder(stage.frame, 100)) {
        stage.integers[3] = 1 - stage.integers[3];
        projectiles.sounds.raise(SoundCue::Switch);
    }
}

inline void secondHalf(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t offset) { return m.load(offset); };
    const auto put = [&](std::uint64_t& offset, binary_float::Number value) { offset = m.store(value); };
    const auto age = [&]() { return signedWord(enemy.age); };
    const auto emit = [&](BulletKind kind, std::array<std::uint32_t, 3> color, std::uint32_t blend, std::uint64_t x,
                          std::uint64_t y, std::uint32_t count, std::uint64_t spacing, std::uint64_t speed,
                          std::uint64_t angle, std::uint32_t absolute, LaunchPattern pattern) {
        emit_projectiles(projectiles,
                         {{kind, 0, color, blend, 255, 1}, x, y, count, spacing, speed, angle, absolute, pattern},
                         playerX, playerY, stage, random, battlePrecision);
    };
    if (behavior == EnemyBehavior::RotatingVolley) {
        if (!signedRemainder(enemy.age, enemy.parameters.counters[0])) {
            const auto angle = enemy.parameters.values[0];
            const auto spacing = selectRank<std::uint64_t>(
                stage.difficulty,
                {{0, fp::bits(angle::halfPi), fp::bits(angle::quarterPi), fp::bits(angle::quarterPi), 0, 0}});
            const auto count = selectRank<std::uint32_t>(stage.difficulty, {{1, 3, 5, 5, 0, 0}});
            emit(BulletKind::Orb, {{210, 16, 230}}, 2, enemy.position.x, enemy.position.y, count, spacing,
                 fp::bits(1.2), angle, 1, LaunchPattern::Straight);
        }
        if (signedWord(stage.frame) >= 3300) {
            if (fp::real(enemy.position.x) < 192.) {
                put(enemy.position.x, m.sub(q(enemy.position.x), m.constant(0.5)));
                if (fp::real(enemy.position.x) < -30.) enemy.active = 0;
            } else {
                put(enemy.position.x, m.add(q(enemy.position.x), m.constant(0.5)));
                if (fp::real(enemy.position.x) > 414.) enemy.active = 0;
            }
        } else
            enemy.position.y = easeToward(enemy.position.y, playerY, fp::bits(100.0), m.precision);
        return;
    }
    if (behavior == EnemyBehavior::BurstCycle) {
        const auto cycle = signedRemainder(enemy.age, enemy.parameters.counters[0]);
        if (cycle <= 30) {
            if (cycle % 10 == 0 && enemy.parameters.counters[1] == 1)
                emit(BulletKind::Rice, {{255, 255, 0}}, 0, enemy.position.x, enemy.position.y, 1, 0,
                     enemy.parameters.values[2], 0, 0, LaunchPattern::Straight);
        } else {
            put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
            put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[1])));
        }
        if (fp::real(enemy.position.x) < -30. || fp::real(enemy.position.x) > 414.) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::DivingWave) {
        put(enemy.position.y,
            m.add(m.add(m.load(fp::bits(1.)), q(enemy.parameters.values[0])), q(enemy.position.y)));
        put(enemy.parameters.values[0], m.mul(q(enemy.parameters.values[0]), m.constant(0.97)));
        if (!signedRemainder(enemy.age, enemy.parameters.counters[0]) && age() < 418) {
            const auto count = selectRank<std::uint32_t>(stage.difficulty, {{1, 2, 3, 3, 0, 0}});
            emit(BulletKind::Pellet, {{255, 0, 0}}, 0, enemy.position.x, enemy.position.y, count, fp::bits(0.32),
                 fp::bits(2.0), fp::bits(angle::pi), 0, LaunchPattern::FourthStageWave);
        }
        if (fp::real(enemy.position.y) > 478.) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::SidePair) {
        if (age() <= 100) {
            put(enemy.position.x,
                m.add(m.mul(q(enemy.parameters.values[1]), m.constant(50.0)), q(enemy.position.x)));
            put(enemy.position.y, m.add(q(enemy.position.y), m.constant(1.4)));
        } else if (age() >= 160 && age() <= 1200) {
            if (!signedRemainder(enemy.age, enemy.parameters.counters[0])) {
                for (unsigned side = 0; side < 2; ++side) {
                    const auto angle = [&]() {
                        return side ? m.store(m.add(q(enemy.parameters.values[0]), m.constant(angle::pi)))
                                    : enemy.parameters.values[0];
                    };
                    const auto sine = trig::sine(angle());
                    const auto y = m.store(m.add(m.mul(sine, m.constant(64.0)), q(enemy.position.y)));
                    const auto cosine = trig::cosine(angle());
                    const auto x = m.store(m.add(m.mul(cosine, m.constant(64.0)), q(enemy.position.x)));
                    const auto blue = enemy.parameters.counters[1] == 0xffffffffu ? 255u : 0u;
                    const auto red = enemy.parameters.counters[1] == 0xffffffffu ? 0u : 255u;
                    emit(BulletKind::Round, {{red, 255, blue}}, 0, x, y, 1, 0, fp::bits(1.2), 0, 0,
                         LaunchPattern::SecondaryRamp);
                }
            }
            put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), q(enemy.parameters.values[1])));
        } else if (age() >= 1300) {
            put(enemy.position.x,
                m.add(m.mul(q(enemy.parameters.values[1]), m.constant(25.0)), q(enemy.position.x)));
            put(enemy.position.y, m.sub(q(enemy.position.y), m.constant(1.2)));
            if (fp::real(enemy.position.y) < -30.) enemy.active = 0;
        }
        return;
    }
}

inline void earlyBoss(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& actor = world.boss.actor;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto put = [&](std::uint64_t& o, binary_float::Number v) { o = m.store(v); };
    const auto make = [&](std::uint32_t group) {
        return allocate_projectile(projectiles,
                                   {BulletKind::Core, 0, stage4::patternColor(stage, group), 0, 255, 1});
    };
    const auto vertical = [&](std::uint64_t speed) {
        return fp::real(enemy.position.y) <= fp::real(playerY) ? speed : speed ^ fp::signMask;
    };
    if (behavior == EnemyBehavior::FourthBossEntrance) {
        const auto sine = trig::sine(enemy.parameters.values[0]);
        put(enemy.position.x, m.add(m.mul(sine, q(enemy.parameters.values[2])), m.constant(192.0)));
        enemy.position.y =
            easeAllowZero(enemy.position.y, enemy.parameters.values[1], enemy.parameters.values[3], m.precision);
        put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(0.06)));
        put(enemy.parameters.values[2], m.mul(q(enemy.parameters.values[2]), m.constant(0.98)));
        if (signedWord(actor.opacity) <= 254) {
            actor.opacity += 2;
            if (signedWord(actor.opacity) >= 256) actor.opacity = 255;
        }
        return;
    }
    if (behavior == EnemyBehavior::MirageFirstNonspell || behavior == EnemyBehavior::MirageSecondNonspell) {
        const auto sx = trig::sine(enemy.parameters.values[0]);
        const auto scale = m.mul(sx, m.constant(behavior == EnemyBehavior::MirageFirstNonspell ? 90.0 : 60.0));
        const auto first_x =
            m.store(behavior == EnemyBehavior::MirageFirstNonspell ? m.add(scale, m.constant(192.0))
                                                                   : m.sub(m.constant(192.0), scale));
        const auto tx = trig::sine(m.store(m.mul(q(enemy.parameters.values[1]), m.constant(0.3))));
        const auto x = m.store(m.add(m.mul(tx, m.constant(30.0)), m.load(first_x)));
        enemy.position.x = easeAllowZero(enemy.position.x, x, fp::bits(50.0), m.precision);
        const auto sy = trig::sine(m.store(m.mul(q(enemy.parameters.values[0]), m.constant(0.2))));
        const auto yscale = m.mul(sy, m.constant(20.0));
        const auto first_y =
            m.store(behavior == EnemyBehavior::MirageFirstNonspell ? m.sub(m.constant(100.0), yscale)
                                                                   : m.add(yscale, m.constant(100.0)));
        const auto ty = trig::sine(enemy.parameters.values[1]);
        const auto y = m.store(m.add(m.mul(ty, m.constant(20.0)), m.load(first_y)));
        enemy.position.y = easeAllowZero(enemy.position.y, y, fp::bits(20.0), m.precision);
        put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(0.01)));
        put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), m.constant(0.006)));
    }
    if (behavior == EnemyBehavior::MirageFirstNonspell) {
        if (!signedRemainder(enemy.age, enemy.parameters.counters[0])) {
            auto group = random.integer_bits(1, battlePrecision, true);
            auto start = m.mul(random.real_number(fp::bits(160.0), battlePrecision), m.constant(0.1));
            start.negative = !start.negative;
            auto x = m.store(start);
            const auto emit = [&]() {
                const auto index = make(group);
                if (index < 0) return;
                auto& b = projectiles.bullets[static_cast<std::size_t>(index)];
                b.position.x = x;
                b.position.y = enemy.position.y;
                b.velocity.x = 0;
                b.velocity.y = vertical(fp::bits(1.2));
                b.behavior = ProjectileBehavior::ColorGate;
                b.counters[0] = group;
            };
            while (fp::real(x) <= 400.) {
                if (signedWord(stage.difficulty) <= 1) {
                    emit();
                    x = m.store(m.add(m.load(x), q(enemy.parameters.values[2])));
                    emit();
                    group = 1 - group;
                } else {
                    emit();
                    group = 1 - group;
                }
                x = m.store(m.add(m.load(x), q(enemy.parameters.values[2])));
            }
        }
    } else if (behavior == EnemyBehavior::MirageSecondNonspell) {
        if (signedWord(enemy.age) >= 100 && !signedRemainder(enemy.age, enemy.parameters.counters[0])) {
            const auto index = make(0);
            if (index >= 0) {
                auto& b = projectiles.bullets[static_cast<std::size_t>(index)];
                b.position.x = playerX;
                b.position.y = enemy.position.y;
                b.velocity.x = 0;
                b.velocity.y = vertical(enemy.parameters.values[2]);
                b.behavior = ProjectileBehavior::ColorGate;
                b.counters[0] = 0;
            }
        }
        for (const auto period : {enemy.parameters.counters[1], enemy.parameters.counters[2]})
            if (!signedRemainder(enemy.age, period)) {
                const auto index = make(1);
                if (index >= 0) {
                    auto& b = projectiles.bullets[static_cast<std::size_t>(index)];
                    const auto x = random.real_number(fp::bits(4000.0), battlePrecision);
                    b.position.x = m.store(m.add(m.mul(x, m.constant(0.1)), m.constant(-8.0)));
                    b.position.y = enemy.position.y;
                    const auto vx = random.real_number(fp::bits(200.0), battlePrecision);
                    b.velocity.x = m.store(m.add(m.mul(vx, m.constant(0.001)), m.constant(-0.1)));
                    b.velocity.y = vertical(enemy.parameters.values[3]);
                    b.behavior = ProjectileBehavior::ColorGate;
                    b.counters[0] = 1;
                }
            }
    } else if (behavior == EnemyBehavior::MirageThirdNonspell) {
        const auto first = signedRemainder(enemy.age, enemy.parameters.counters[0]);
        const bool second = first != 0 && signedRemainder(enemy.age, enemy.parameters.counters[0]) == 6;
        if (!first || second) {
            std::uint64_t angle = 0;
            for (std::uint32_t i = 0; signedWord(i) <= signedWord(enemy.parameters.counters[1]); ++i) {
                const auto index = make(second ? 1u : 0u);
                if (index >= 0) {
                    auto& b = projectiles.bullets[static_cast<std::size_t>(index)];
                    b.position.x = fp::bits(192.0);
                    b.position.y = fp::bits(224.0);
                    b.behavior = ProjectileBehavior::MirageVolley;
                    b.values[0] = m.store(second ? m.sub(q(enemy.parameters.values[1]), m.load(angle))
                                                 : m.add(q(enemy.parameters.values[0]), m.load(angle)));
                    b.values[1] = stage.reals[second ? 1 : 0];
                    b.values[2] = 0;
                    b.values[3] = stage.reals[2];
                    b.counters[0] = second ? 1u : 0u;
                }
                angle = m.store(m.add(m.load(angle), q(enemy.parameters.values[2])));
            }
            auto& angleOrigin = enemy.parameters.values[second ? 1 : 0];
            angleOrigin = m.store(m.add(m.load(angleOrigin), m.load(enemy.parameters.values[second ? 4 : 3])));
        }
    }
    if (!signedRemainder(stage.frame, 100)) {
        stage.integers[3] = 1 - stage.integers[3];
        projectiles.sounds.raise(SoundCue::Switch);
    }
}

inline void finalBoss(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    const auto playerX = world.player.position.x;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    enemy.position.x = easeToward(enemy.position.x, enemy.parameters.values[0],
                                  fp::bits(behavior == EnemyBehavior::Mirage ? 40.0 : 60.0), m.precision);
    enemy.position.y = easeToward(enemy.position.y, enemy.parameters.values[1], fp::bits(20.0), m.precision);
    if (behavior == EnemyBehavior::Mirage) {
        if (signedRemainder(enemy.age, 200) == 199) {
            const auto x = random.real_number(fp::bits(60.0), battlePrecision);
            enemy.parameters.values[0] =
                m.store(fp::real(playerX) >= 192. ? m.add(x, m.constant(212.0)) : m.sub(m.constant(172.0), x));
            enemy.parameters.values[1] =
                m.store(m.add(random.real_number(fp::bits(30.0), battlePrecision), m.constant(60.0)));
        }
    } else if (signedRemainder(enemy.age, 282) == 281) {
        enemy.parameters.values[0] =
            m.store(m.add(random.real_number(fp::bits(160.0), battlePrecision), m.constant(112.0)));
        enemy.parameters.values[1] =
            m.store(m.add(random.real_number(fp::bits(40.0), battlePrecision), m.constant(40.0)));
    }
}
}
