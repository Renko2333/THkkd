#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include "simulation/stages/Selection.hpp"

namespace kaikeidou::stages::stage3::enemies {

inline void openingEarly(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto bits = battleBits;
    const auto c = [](double a) { return binary64(fp::bits(a)); };
    const auto q = [&](std::uint64_t a) { return binary64(a); };
    const auto put = [&](std::uint64_t& a, Number value) { a = to_binary64(value); };
    const auto pick = [&](std::array<std::uint64_t, 6> v) {
        return selectRank<std::uint64_t>(stage.difficulty, v);
    };
    const auto count = [&](std::array<std::uint32_t, 6> v) {
        return selectRank<std::uint32_t>(stage.difficulty, v);
    };
    const auto fire = [&](BulletKind kind, std::array<std::uint32_t, 3> color, std::uint32_t n,
                          std::uint64_t spacing, std::uint64_t speed, std::uint64_t angle) {
        ProjectileEmission in{
            {kind, 0, color, 0, 255, 1}, enemy.position.x, enemy.position.y, n, spacing, speed, angle, 1,
            LaunchPattern::Straight};
        emit_projectiles(projectiles, in, playerX, playerY, stage, random, battlePrecision);
    };
    const auto age = signedWord(enemy.age);
    if (behavior == EnemyBehavior::ThirdStageVolley || behavior == EnemyBehavior::ColorVolley) {
        if (age <= 17) {
            put(enemy.position.y, add(q(enemy.position.y), c(4.5), bits));
            return;
        }
        if (age >= 22 && age <= 42) {
            put(enemy.position.x, add(add(q(enemy.parameters.values[0]), q(enemy.parameters.values[0]), bits),
                                      q(enemy.position.x), bits));
            put(enemy.parameters.values[0], multiply(q(enemy.parameters.values[0]), c(0.9), bits));
            if (behavior == EnemyBehavior::ColorVolley && signedRemainder(enemy.age, enemy.parameters.counters[0]))
                return;
            const auto base = fp::real(playerY) >= fp::real(enemy.position.y) ? fp::bits(angle::halfPi)
                                                                              : fp::bits(-angle::halfPi);
            if (behavior == EnemyBehavior::ColorVolley || age % 4 == 0) {
                const auto angle = to_binary64(
                    subtract(binary64(base), multiply(q(enemy.parameters.values[0]), c(0.3), bits), bits));
                const auto speed = pick({fp::bits(1.2), fp::bits(1.4), fp::bits(1.4), fp::bits(1.4), 0, 0});
                const auto n = count(behavior == EnemyBehavior::ThirdStageVolley
                                         ? std::array<std::uint32_t, 6>{{1, 2, 2, 2, 0, 0}}
                                         : std::array<std::uint32_t, 6>{{1, 1, 3, 3, 0, 0}});
                std::array<std::uint32_t, 3> color{{96, 96, 96}};
                if (behavior == EnemyBehavior::ColorVolley) {
                    color[2] = random.integer_bits(255, battlePrecision, true);
                    color[1] = random.integer_bits(255, battlePrecision, true);
                    color[0] = random.integer_bits(255, battlePrecision, true);
                }
                fire(BulletKind::Petal, color, n, fp::bits(0.35), speed, angle);
            } else if (age % 4 == 2 && (stage.difficulty == 2 || stage.difficulty == 3)) {
                const auto angle = to_binary64(subtract(
                    binary64(base),
                    multiply(q(enemy.parameters.values[0]), c(stage.difficulty == 3 ? 0.3 : 0.25), bits), bits));
                fire(BulletKind::Petal, {{0, 0, 0}}, stage.difficulty == 3 ? 2u : 1u, fp::bits(0.35), fp::bits(1.1),
                     angle);
            }
        } else if (age >= (behavior == EnemyBehavior::ThirdStageVolley ? 320 : 160)) {
            put(enemy.position.x, add(q(enemy.position.x), q(enemy.parameters.values[1]), bits));
            put(enemy.position.y, subtract(q(enemy.position.y), c(1.7), bits));
            if (fp::real(enemy.position.y) < -20.0) enemy.active = 0;
        }
        return;
    }
    if (behavior == EnemyBehavior::CircularFormation) {
        put(enemy.position.x, add(multiply(trig::cosine(enemy.parameters.values[2]), c(100.0), bits),
                                  q(enemy.parameters.values[0]), bits));
        put(enemy.position.y, add(multiply(trig::sine(enemy.parameters.values[2]), c(100.0), bits),
                                  q(enemy.parameters.values[1]), bits));
        if (signedWord(unsigned(enemy.kind)) >= unsigned(EnemyKind::Cyan)) {
            put(enemy.parameters.values[0],
                add(q(enemy.parameters.values[0]), q(enemy.parameters.values[3]), bits));
            put(enemy.parameters.values[2], add(q(enemy.parameters.values[2]), c(0.034), bits));
            if (age >= 290 && age <= 334)
                put(enemy.parameters.values[3], subtract(q(enemy.parameters.values[3]), c(0.08), bits));
            else if (age >= 470 && age <= 559)
                put(enemy.parameters.values[3], add(q(enemy.parameters.values[3]), c(0.046), bits));
        } else {
            put(enemy.parameters.values[0], add(q(enemy.parameters.values[0]), c(2.5), bits));
            put(enemy.parameters.values[2], add(q(enemy.parameters.values[2]), c(0.025), bits));
        }
        if (!signedRemainder(enemy.age, enemy.parameters.counters[0])) {
            const auto angle = fp::real(playerY) >= fp::real(enemy.position.y) ? fp::bits(1.3707963267949002)
                                                                               : fp::bits(-1.3707963267949002);
            const auto type = enemy.kind;
            if (type <= EnemyKind::Orange) {
                const auto speed = (type == EnemyKind::Cyan || type == EnemyKind::Orange)
                                       ? pick({fp::bits(1.5), fp::bits(1.8), fp::bits(2.0), fp::bits(2.2), 0, 0})
                                       : pick({fp::bits(1.3), fp::bits(1.5), fp::bits(1.6), fp::bits(1.7), 0, 0});
                const std::array<std::array<std::uint32_t, 3>, 5> colors{
                    {{{220, 0, 0}}, {{40, 40, 255}}, {{0, 180, 0}}, {{0, 240, 240}}, {{240, 150, 0}}}};
                const auto kind = type == EnemyKind::Cyan ? BulletKind::Stud
                                  : ((type == EnemyKind::Blue || type == EnemyKind::Orange) && stage.difficulty)
                                      ? BulletKind::Round
                                      : BulletKind::Pellet;
                fire(kind, colors[unsigned(type)], 1, 0, speed, angle);
            }
        }
        if (fp::real(enemy.parameters.values[0]) > 640.0) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::ThirdStageGuard) {
        if (age <= 29) {
            put(enemy.position.y, add(q(enemy.position.y), q(enemy.velocity.y), bits));
            put(enemy.velocity.y, multiply(q(enemy.velocity.y), c(0.95), bits));
        } else if (age >= 300) {
            put(enemy.position.x, subtract(q(enemy.position.x), c(1.0), bits));
            put(enemy.position.y, subtract(q(enemy.position.y), c(2.5), bits));
            if (fp::real(enemy.position.y) < -30.0) enemy.active = 0;
        } else if (age >= signedWord(enemy.parameters.counters[3])) {
            if (!signedRemainder(enemy.age, enemy.parameters.counters[0])) {
                fire(BulletKind::Rice, {{255, enemy.parameters.counters[1], 0}}, enemy.parameters.counters[2],
                     enemy.parameters.values[1], enemy.parameters.values[2], enemy.parameters.values[0]);
                put(enemy.parameters.values[0], add(multiply(q(enemy.parameters.values[1]), c(1.5), bits),
                                                    q(enemy.parameters.values[0]), bits));
            }
            if (signedWord(enemy.parameters.counters[1]) < 255)
                enemy.parameters.counters[1] = enemy.parameters.counters[1] + 1u;
        }
        return;
    }
}

inline void openingLate(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto bits = battleBits;
    const auto c = [](double value) { return binary64(fp::bits(value)); };
    const auto r = [&](std::uint64_t offset) { return binary64(offset); };
    const auto w = [&](std::uint64_t& offset, Number value) { offset = to_binary64(value); };
    const auto pick = [&](std::array<std::uint64_t, 6> values) {
        return selectRank<std::uint64_t>(stage.difficulty, values);
    };
    const auto count = [&](std::array<std::uint32_t, 6> values) {
        return selectRank<std::uint32_t>(stage.difficulty, values);
    };
    const auto fire = [&](BulletKind kind, std::int32_t group, std::array<std::uint32_t, 3> color,
                          std::uint32_t blend, std::uint32_t n, std::uint64_t spacing, std::uint64_t speed,
                          std::uint64_t angle, std::uint32_t absolute, LaunchPattern pattern) {
        emit_projectiles(projectiles,
                         {{kind, group, color, blend, 255, 1},
                          enemy.position.x,
                          enemy.position.y,
                          n,
                          spacing,
                          speed,
                          angle,
                          absolute,
                          pattern},
                         playerX, playerY, stage, random, battlePrecision);
    };
    const auto age = signedWord(enemy.age);
    if (behavior == EnemyBehavior::RisingWave) {
        if (age <= 220)
            w(enemy.position.y, subtract(r(enemy.position.y), c(2.0), bits));
        else {
            w(enemy.position.x, add(r(enemy.position.x), r(enemy.velocity.x), bits));
            if (fp::real(enemy.position.x) < -20. || fp::real(enemy.position.x) > 404.) enemy.active = 0;
        }
        if (age >= 100 &&
            signedRemainder(enemy.age, enemy.parameters.counters[0]) == signedWord(enemy.parameters.counters[1])) {
            const bool positive = fp::real(enemy.velocity.x) > 0.;
            const auto speed = pick({fp::bits(1.7), fp::bits(2.0), fp::bits(2.5), fp::bits(3.0), 0, 0});
            const auto spacing = pick({fp::bits(0.5), fp::bits(0.5), fp::bits(0.4), fp::bits(0.4), 0, 0});
            const auto n = count({3, 3, 5, 5, 0, 0});
            fire(BulletKind::Round, 0,
                 positive ? std::array<std::uint32_t, 3>{{255, 0, 64}} : std::array<std::uint32_t, 3>{{64, 0, 255}},
                 2, n, spacing, speed, 0, 0, LaunchPattern::Ramp);
        }
        return;
    }
    if (behavior == EnemyBehavior::DriftingWave) {
        w(enemy.position.x, add(r(enemy.position.x), r(enemy.velocity.x), bits));
        w(enemy.position.y, add(r(enemy.position.y), r(enemy.velocity.y), bits));
        w(enemy.velocity.y, multiply(r(enemy.velocity.y), c(0.98), bits));
        const auto d = signedWord(stage.difficulty);
        const bool periodic = age >= 170 && d > 1 && age % 80 == 10;
        if (age == 10 || age == 90 || (age == 170 && d <= 1) || periodic) {
            const auto angle =
                fp::bits(fp::real(playerY) >= fp::real(enemy.position.y) ? angle::halfPi : -angle::halfPi);
            auto speed = pick({fp::bits(1.4), fp::bits(2.0), fp::bits(2.5), fp::bits(3.0), 0, 0});
            if (age != 10) speed = to_binary64(multiply(binary64(speed), c(age == 90 ? 1.1 : 1.2), bits));
            const auto color = age == 10   ? std::array<std::uint32_t, 3>{{255, 0, 0}}
                               : age == 90 ? std::array<std::uint32_t, 3>{{0, 255, 0}}
                                           : std::array<std::uint32_t, 3>{{0, 0, 255}};
            fire(BulletKind::Orb, 0, color, 2, 1, 0, speed, angle, 1, LaunchPattern::Straight);
            if ((age == 10 && stage.difficulty == 3) || (age == 90 && d >= 1) || age >= 170)
                fire(BulletKind::Pellet, 0, {{255, 0, 255}}, 0, 1, 0, fp::bits(periodic ? 2.5 : 2.0), 0, 0,
                     LaunchPattern::Straight);
        }
        if (fp::real(enemy.position.x) < -20. || fp::real(enemy.position.y) > 468.0) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::GroupDescent) {
        if (age <= 50) {
            w(enemy.position.y, add(r(enemy.position.y), r(enemy.velocity.y), bits));
            w(enemy.velocity.y, multiply(r(enemy.velocity.y), c(0.98), bits));
            return;
        }
        if (age <= 450) {
            if (age <= 150) {
                w(enemy.position.x, add(add(r(enemy.parameters.values[0]), r(enemy.parameters.values[0]), bits),
                                        r(enemy.position.x), bits));
                w(enemy.parameters.values[0], multiply(r(enemy.parameters.values[0]), c(0.91), bits));
            }
            if (enemy.kind == EnemyKind::Large) {
                if (signedWord(stage.difficulty) >= 1 &&
                    signedRemainder(enemy.age, count({160, 90, 56, 40, 0, 0})) == 0) {
                    const auto speed = pick({fp::bits(1.4), fp::bits(2.1), fp::bits(2.5), fp::bits(2.9), 0, 0});
                    fire(BulletKind::Orb, 1, {{255, 0, 255}}, 2, 1, 0, speed, 0, 0, LaunchPattern::Straight);
                }
            } else {
                if (signedRemainder(enemy.age, stage.integers[0]) == signedWord(enemy.parameters.counters[0])) {
                    const auto angle = enemy.parameters.values[2];
                    const auto speed = pick({fp::bits(1.2), fp::bits(1.6), fp::bits(2.0), fp::bits(2.4), 0, 0});
                    fire(BulletKind::Petal, 2,
                         {{enemy.parameters.counters[3], enemy.parameters.counters[4],
                           enemy.parameters.counters[5]}},
                         0, 1, fp::bits(0.5), speed, angle, 1, LaunchPattern::Straight);
                }
                w(enemy.parameters.values[2], subtract(r(enemy.parameters.values[2]), c(0.55), bits));
            }
            return;
        }
        if (age >= 500) {
            w(enemy.position.x, subtract(r(enemy.position.x), r(enemy.parameters.values[1]), bits));
            w(enemy.parameters.values[1], multiply(r(enemy.parameters.values[1]), c(0.978), bits));
            w(enemy.position.y, subtract(r(enemy.position.y), c(1.1), bits));
            if (fp::real(enemy.position.y) < -20.) enemy.active = 0;
        }
        return;
    }
    if (behavior == EnemyBehavior::ThirdStageSentinel) {
        if (age <= 50) {
            enemy.position.x = easeToward(enemy.position.x, fp::bits(192.0), fp::bits(20.0), bits);
            enemy.position.y = easeToward(enemy.position.y, fp::bits(224.0), fp::bits(20.0), bits);
            return;
        }
        if (age <= 650) {
            if (signedRemainder(enemy.age, enemy.parameters.counters[0]) == 0) {
                fire(BulletKind::Petal, 0, {{0, enemy.parameters.counters[1], enemy.parameters.counters[1]}}, 0,
                     enemy.parameters.counters[2], enemy.parameters.values[0], enemy.parameters.values[1],
                     enemy.parameters.values[2], 1, LaunchPattern::Straight);
                if (signedWord(enemy.parameters.counters[1]) > 3)
                    enemy.parameters.counters[1] = enemy.parameters.counters[1] - 3u;
                w(enemy.parameters.values[2],
                  add(r(enemy.parameters.values[2]), r(enemy.parameters.values[3]), bits));
                w(enemy.parameters.values[3], add(r(enemy.parameters.values[3]), c(0.027), bits));
            }
            return;
        }
        if (age >= 700) {
            w(enemy.position.x, subtract(r(enemy.position.x), c(2.0), bits));
            w(enemy.position.y, subtract(r(enemy.position.y), c(1.3), bits));
            if (fp::real(enemy.position.y) < -30.0) enemy.active = 0;
        }
        return;
    }
}

inline void midboss(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    (void)playerY;
    (void)random;
    const auto bits = battleBits;
    const auto c = [](double a) { return binary64(fp::bits(a)); };
    const auto q = [&](std::uint64_t o) { return binary64(o); };
    const auto spawn = [&](BulletKind kind, std::int32_t group, std::array<std::uint32_t, 3> color,
                           std::uint32_t blend, std::uint32_t delayed) {
        return allocate_projectile(projectiles, {kind, group, color, blend, 255, delayed});
    };
    if (behavior == EnemyBehavior::LadleRings) {
        enemy.position.x = easeToward(enemy.position.x, enemy.parameters.values[0], fp::bits(15.0), bits);
        if (signedRemainder(enemy.age, stage.integers[2]) == 40) {
            const auto slot = spawn(BulletKind::Orb, 0,
                                    enemy.parameters.counters[0] ? std::array<std::uint32_t, 3>{{255, 0, 0}}
                                                                 : std::array<std::uint32_t, 3>{{0, 255, 0}},
                                    2, 1);
            if (slot != -1) {
                auto& bullet = projectiles.bullets[slot];
                bullet.behavior = ProjectileBehavior::LadleRing;
                bullet.values[0] =
                    to_binary64(divide(subtract(binary64(playerX), q(enemy.position.x), bits), c(80.0), bits));
                bullet.values[1] = fp::bits(-5.0);
                bullet.position.x = enemy.position.x;
                bullet.position.y = enemy.position.y;
                bullet.counters[0] = enemy.parameters.counters[0];
                enemy.parameters.counters[0] = 1u - enemy.parameters.counters[0];
            }
        }
        if (static_cast<std::uint32_t>(signedRemainder(enemy.age, stage.integers[2])) == stage.integers[2] - 1u)
            enemy.parameters.values[0] =
                to_binary64(divide(add(binary64(playerX), q(enemy.position.x), bits), c(2.0), bits));
        return;
    }
    const auto age = signedWord(enemy.age);
    if (age <= 39) {
        enemy.position.x = easeToward(enemy.position.x, enemy.parameters.values[0], fp::bits(12.0), bits);
        return;
    }
    const auto ring = [&](std::uint32_t delay, double right, double left, std::int32_t group) {
        const auto slot = spawn(BulletKind::Round, group, {{200, 100, 0}}, 0, 0);
        if (slot == -1) return;
        auto& b = projectiles.bullets[slot];
        b.behavior = ProjectileBehavior::LadleWait;
        b.position.x = enemy.position.x;
        b.position.y = enemy.position.y;
        b.counters[0] = delay - enemy.age;
        b.values[4] = enemy.parameters.counters[0] == 1 ? fp::bits(right) : fp::bits(left);
        b.values[0] = to_binary64(multiply(trig::cosine(b.values[4]), c(12.0), bits));
        b.values[1] = to_binary64(multiply(trig::sine(b.values[4]), c(12.0), bits));
        b.values[2] =
            to_binary64(add(multiply(trig::cosine(b.values[4]), c(184.0), bits), q(enemy.position.x), bits));
        b.values[3] =
            to_binary64(add(multiply(trig::sine(b.values[4]), c(184.0), bits), q(enemy.position.y), bits));
        b.values[4] = to_binary64(add(binary64(b.values[4]), c(angle::pi), bits));
    };
    const auto aimed = [&](bool circle) {
        const auto slot = spawn(BulletKind::Orb, 2, {{255, 0, 0}}, 2, 1);
        if (slot == -1) return;
        auto& b = projectiles.bullets[slot];
        b.behavior = ProjectileBehavior::LadleRelease;
        if (!circle) {
            b.position.x = to_binary64(add(integer(enemy.parameters.counters[0] * 45u), q(enemy.position.x), bits));
            b.position.y = enemy.position.y;
        } else {
            const bool right = enemy.parameters.counters[0] == 1;
            const auto base = to_binary64(right ? subtract(q(enemy.position.x), c(184.0), bits)
                                                : add(q(enemy.position.x), c(184.0), bits));
            auto angle = multiply(integer(enemy.age - 40u), c(angle::quarterPi), bits);
            if (!right) angle = add(angle, c(angle::pi), bits);
            b.position.x =
                to_binary64(add(multiply(trig::cosine(to_binary64(angle)), c(32.0), bits), binary64(base), bits));
            angle = multiply(integer(enemy.age - 40u), c(angle::quarterPi), bits);
            if (!right) angle = add(angle, c(angle::pi), bits);
            b.position.y = to_binary64(
                add(multiply(trig::sine(to_binary64(angle)), c(32.0), bits), q(enemy.position.y), bits));
        }
        b.values[0] = fp::bits(7.3);
        b.values[1] = fp::bits(0.93);
        b.values[2] = fp::bits(2.0);
        b.age = circle ? (47u - enemy.age) * 4u - 90u : 0xffffff92u;
    };
    switch (stage.difficulty) {
    case 0:
        if (age >= 80 && age <= 129) ring(160, angle::pi, 0.0, 0);
        break;
    case 1:
        if (age >= 40 && age <= 79) ring(110, 2.8415926535898004, 0.3, 0);
        if (age >= 80 && age <= 129) ring(160, 3.3715926535898, -0.23, 0);
        break;
    case 2:
        if (age >= 40 && age <= 74) {
            if (age == 40) aimed(false);
            ring(105, 2.5415926535898, 0.6, 0);
        }
        if (age >= 70 && age <= 104) ring(135, 3.0415926535898, -0.1, 0);
        if (age >= 100 && age <= 134) ring(165, 3.5415926535898, -0.4, 0);
        break;
    case 3:
        if (age >= 40 && age <= 134) {
            if (age <= 47) aimed(true);
            const auto end = age >= 85 ? 1u : 0u;
            for (std::uint32_t i = 0; i <= end; ++i)
                ring(165, angle::pi, 0.0, 1);
        }
        break;
    default: break;
    }
    if (enemy.age == enemy.parameters.counters[1]) {
        enemy.parameters.counters[0] = 0u - enemy.parameters.counters[0];
        enemy.parameters.values[0] = to_binary64(integer(enemy.parameters.counters[0] * 120u + 192u));
        enemy.age = 0xffffffffu;
    }
}

inline void secondHalf(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto bits = battleBits;
    const auto c = [](double a) { return binary64(fp::bits(a)); };
    const auto pick = [&](std::array<std::uint64_t, 6> values) {
        return selectRank<std::uint64_t>(stage.difficulty, values);
    };
    const auto count = [&](std::array<std::uint32_t, 6> values) {
        return selectRank<std::uint32_t>(stage.difficulty, values);
    };
    const auto age = [&]() { return signedWord(enemy.age); };
    const auto cull = [&]() {
        const auto x = fp::real(enemy.position.x);
        if (x < -20. || x > 404.) enemy.active = 0;
    };
    if (behavior == EnemyBehavior::PausedFan) {
        if (age() >= 20 && age() <= 100) {
            if (!signedRemainder(enemy.age, count({{50, 30, 22, 14, 0, 0}}))) {
                const auto speed = pick({{fp::bits(1.3), fp::bits(1.8), fp::bits(2.0), fp::bits(2.3), 0, 0}});
                const auto spacing = pick({{fp::bits(0.5), fp::bits(0.4), fp::bits(0.2), fp::bits(0.2), 0, 0}});
                const auto n = count({{3, 5, 7, 7, 0, 0}});
                emit_projectiles(projectiles,
                                 {{BulletKind::Oval, 0, {{96, 64, 255}}, 0, 255, 1},
                                  enemy.position.x,
                                  enemy.position.y,
                                  n,
                                  spacing,
                                  speed,
                                  0,
                                  0,
                                  LaunchPattern::Straight},
                                 playerX, playerY, stage, random, battlePrecision);
            }
        } else {
            enemy.position.x =
                to_binary64(add(binary64(enemy.position.x), binary64(enemy.parameters.values[0]), bits));
            enemy.parameters.values[0] =
                to_binary64(add(binary64(enemy.parameters.values[0]), binary64(enemy.parameters.values[1]), bits));
            enemy.position.y = to_binary64(add(binary64(enemy.position.y), c(4.0), bits));
            cull();
        }
        return;
    }
    if (age() <= 50) {
        enemy.position.y = to_binary64(add(binary64(enemy.position.y), binary64(enemy.parameters.values[0]), bits));
        return;
    }
    if (age() > 90) {
        enemy.position.x = to_binary64(add(binary64(enemy.position.x), binary64(enemy.parameters.values[1]), bits));
        cull();
        return;
    }
    const auto angle = fp::bits(fp::real(enemy.position.y) > fp::real(playerY) ? -angle::halfPi : angle::halfPi);
    const auto fire = [&](BulletKind kind, std::uint32_t green, std::uint32_t blue, std::uint64_t x,
                          std::uint64_t speed) {
        emit_projectiles(projectiles,
                         {{kind, 0, {{255, green, blue}}, 0, 255, 1},
                          x,
                          enemy.position.y,
                          1,
                          0,
                          speed,
                          angle,
                          1,
                          LaunchPattern::Ramp},
                         playerX, playerY, stage, random, battlePrecision);
    };
    const auto speed = [&](double multiplier) {
        const auto base = pick({{fp::bits(1.4), fp::bits(1.6), fp::bits(2.0), fp::bits(2.4), 0, 0}});
        return multiplier ? to_binary64(multiply(binary64(base), c(multiplier), bits)) : base;
    };
    if (enemy.age == 60 && signedWord(stage.difficulty) >= 2) {
        stage.integers[0] = 12;
        stage.integers[1] = 18;
        const auto v = speed(1.25);
        fire(BulletKind::Stud, 0, 0, enemy.position.x, v);
        if (stage.difficulty == 3) fire(BulletKind::Pellet, 0, 255, enemy.position.x, fp::bits(1.75));
        return;
    }
    std::uint32_t level = 0, green = 0;
    double offset{}, multiplier{};
    if (enemy.age == 62) {
        level = 10;
        offset = 16.0;
        multiplier = 1.2;
        green = 16;
    } else if (enemy.age == 64 && signedWord(stage.difficulty) >= 1) {
        level = 8;
        offset = 48.0;
        multiplier = 1.15;
        green = 48;
    } else if (enemy.age == 66) {
        level = 6;
        offset = 96.0;
        multiplier = 1.1;
        green = 96;
    } else if (enemy.age == 68) {
        level = 4;
        offset = 160.0;
        multiplier = 1.05;
        green = 160;
    } else if (enemy.age == 70 && signedWord(stage.difficulty) >= 2) {
        level = 2;
        offset = 240.0;
        green = 240;
    } else
        return;
    stage.integers[0] = level;
    stage.integers[1] = level + 6;
    const auto first_speed = speed(multiplier);
    const auto right = to_binary64(add(binary64(enemy.position.x), c(offset), bits));
    fire(BulletKind::Stud, 0, green, right, first_speed);
    const auto second_speed = speed(multiplier);
    const auto left = to_binary64(subtract(binary64(enemy.position.x), c(offset), bits));
    fire(BulletKind::Stud, 0, green, left, second_speed);
}

inline void earlyBoss(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto bits = battleBits;
    const auto c = [](double a) { return binary64(fp::bits(a)); };
    const auto q = [&](std::uint64_t o) { return binary64(o); };
    const auto pose = [&]() {
        enemy.animation = 3;
        enemy.animationTicks = 0;
        enemy.animationFrame = 0;
    };
    const auto move = [&]() {
        enemy.position.x = to_binary64(add(q(enemy.position.x), q(enemy.parameters.values[0]), bits));
        enemy.position.y = to_binary64(add(q(enemy.position.y), q(enemy.parameters.values[1]), bits));
    };
    const auto reset = [&]() {
        enemy.age = 0xffffffffu;
        const auto rx = random.real_number(fp::bits(120.0), battlePrecision);
        enemy.parameters.values[0] =
            to_binary64(divide(subtract(add(rx, c(132.0), bits), q(enemy.position.x), bits), c(40.0), bits));
        const auto ry = random.real_number(fp::bits(40.0), battlePrecision);
        enemy.parameters.values[1] =
            to_binary64(divide(subtract(add(ry, c(70.0), bits), q(enemy.position.y), bits), c(40.0), bits));
    };
    const auto spawn = [&]() {
        return allocate_projectile(projectiles, {BulletKind::Orb, 1, {{64, 64, 64}}, 2, 255, 1});
    };
    const auto velocity = [&](Projectile& b, std::uint64_t angle) {
        b.velocity.x = to_binary64(multiply(trig::cosine(angle), c(2.5), bits));
        b.velocity.y = to_binary64(multiply(trig::sine(angle), c(2.5), bits));
        b.values[0] = 0;
        b.values[1] = enemy.parameters.values[2];
        b.values[2] = angle;
        b.clearProtected = 1;
    };
    if (behavior == EnemyBehavior::SwallowEntrance) {
        move();
        return;
    }
    if (behavior == EnemyBehavior::SwallowThirdNonspell && enemy.age == 10) pose();
    if (signedWord(enemy.age) <= 39) move();
    if (behavior == EnemyBehavior::SwallowFirstNonspell) {
        if (enemy.age == 26) pose();
        if (enemy.age == 56) {
            const auto dx = to_binary64(subtract(binary64(playerX), q(enemy.position.x), bits)),
                       dy = to_binary64(subtract(binary64(playerY), q(enemy.position.y), bits));
            auto angle = to_binary64(trig::atan2(dy, dx));
            for (unsigned i = 0; i <= 3; ++i) {
                const auto slot = spawn();
                if (slot != -1) {
                    auto& b = projectiles.bullets[slot];
                    b.behavior = ProjectileBehavior::SwallowFirstFan;
                    b.position.x = enemy.position.x;
                    b.position.y = enemy.position.y;
                    velocity(b, angle);
                }
                angle = to_binary64(add(binary64(angle), c(angle::halfPi), bits));
            }
        } else if (enemy.age == enemy.parameters.counters[0])
            reset();
        return;
    }
    if (behavior == EnemyBehavior::SwallowSecondNonspell) {
        const auto rem = signedRemainder(stage.frame, 60);
        if (rem == 0 || rem == 30) {
            const auto slot = spawn();
            if (slot != -1) {
                auto& b = projectiles.bullets[slot];
                b.behavior = ProjectileBehavior::SwallowSecondFan;
                const auto angle = to_binary64(
                    rem ? subtract(c(0.4),
                                   multiply(random.real_number(fp::bits(800.0), battlePrecision), c(0.001), bits),
                                   bits)
                        : add(multiply(random.real_number(fp::bits(800.0), battlePrecision), c(0.001), bits),
                              c(2.7415926535898003), bits));
                b.position.x = fp::bits(rem ? -16.0 : 400.0);
                b.position.y =
                    to_binary64(add(random.real_number(fp::bits(40.0), battlePrecision), c(130.0), bits));
                velocity(b, angle);
            }
        } else if (enemy.age == enemy.parameters.counters[0])
            reset();
        return;
    }
    if (enemy.age == 40) {
        const auto count = selectRank<std::uint32_t>(stage.difficulty, {{3, 4, 6, 7, 0, 0}});
        auto position = to_binary64(add(random.real_number(fp::bits(32.0), battlePrecision), Number{}, bits));
        const auto stride = count ? to_binary64(divide(c(352.0), integer(count), bits)) : fp::infinity;
        for (std::uint32_t i = 0; i <= count; ++i) {
            const auto slot = spawn();
            if (slot != -1) {
                auto& b = projectiles.bullets[slot];
                b.behavior = ProjectileBehavior::SwallowThirdFan;
                b.position.x = position;
                b.position.y = fp::bits(-10.0);
                b.velocity.y = 0;
                const auto distance =
                    magnitudeBits(to_binary64(subtract(q(enemy.position.x), binary64(b.position.x), bits)));
                b.values[0] = to_binary64(add(multiply(binary64(distance), c(0.0008), bits), c(0.06), bits));
                b.clearProtected = 1;
            }
            position = count ? to_binary64(add(binary64(position), binary64(stride), bits)) : stride;
        }
    } else if (enemy.age == 220)
        reset();
}

inline void finalBoss(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    auto& effects = world.effects;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto age = [&]() { return signedWord(enemy.age); };
    const auto set_real = [&](unsigned i, std::uint64_t value) { stage.reals[i] = value; };
    const auto fire = [&](std::uint32_t count, double spacing, std::uint64_t angle) {
        emit_projectiles(projectiles,
                         {{BulletKind::Petal, 0, {{0, 0, 180}}, 0, 255, 1},
                          stage.reals[1],
                          fp::bits(448.0),
                          count,
                          fp::bits(spacing),
                          fp::bits(1.2),
                          angle,
                          1,
                          LaunchPattern::Straight},
                         playerX, playerY, stage, random, battlePrecision);
    };
    if (age() <= 69) {
        enemy.position.x = m.store(m.add(m.load(enemy.position.x), m.load(enemy.parameters.values[0])));
        enemy.position.y = m.store(m.add(m.load(enemy.position.y), m.load(enemy.parameters.values[1])));
        if (enemy.age == 62) {
            stage.reals[1] = m.store(m.integer(!(fp::real(stage.reals[1]) <= 192.) ? 0u : 384u));
            const auto x = stage.reals[1];
            const auto color = packedColor(0, 0, 255);
            allocate_effect(effects, projectiles.sounds, {EffectKind::Charge, color, x, fp::bits(448.0)});
        }
    } else if (enemy.age == 100) {
        const auto dx = m.store(m.sub(m.load(playerX), m.load(stage.reals[1]))),
                   dy = m.store(m.sub(m.load(playerY), m.constant(448.0)));
        enemy.parameters.values[2] = m.store(trig::atan2(dy, dx));
        fire(1, 0.05, enemy.parameters.values[2]);
    } else if (enemy.age == 110)
        fire(2, 0.05, enemy.parameters.values[2]);
    else if (enemy.age == 120)
        fire(2, 0.04, enemy.parameters.values[2]);
    else if (enemy.age == 130)
        fire(1, 0.03, enemy.parameters.values[2]);
    else if (enemy.age == 140) {
        fire(4, 0.04, enemy.parameters.values[2]);
        if (signedWord(stage.difficulty) >= 2) {
            stage.integers[0] = 1;
            const std::array<double, 4> subtracts{{20.0, 40.0, 60.0, 80.0}}, maxima{{40.0, 80.0, 120.0, 160.0}};
            for (unsigned i = 0; i < 4; ++i) {
                const auto offset = m.store(m.sub(m.load(enemy.position.x), m.constant(subtracts[i])));
                const auto value = random.real_number(fp::bits(maxima[i]), battlePrecision);
                set_real(10 + i, m.store(m.add(value, m.load(offset))));
            }
            const std::array<double, 3> subtracts2{{100.0, 120.0, 140.0}}, maxima2{{200.0, 240.0, 280.0}};
            for (unsigned i = 0; i < 3; ++i) {
                const auto offset =
                    m.store(m.sub(m.div(m.add(m.load(enemy.position.x), m.constant(192.0)), m.constant(2.0)),
                                  m.constant(subtracts2[i])));
                const auto value = random.real_number(fp::bits(maxima2[i]), battlePrecision);
                set_real(14 + i, m.store(m.add(value, m.load(offset))));
            }
            const std::array<double, 3> offsets{{92.0, 72.0, 52.0}};
            for (unsigned i = 0; i < 3; ++i) {
                const auto value = random.real_number(fp::bits(maxima2[i]), battlePrecision);
                set_real(17 + i, m.store(m.add(value, m.constant(offsets[i]))));
            }
            const std::array<double, 10> y_offsets{
                {-60.0, 30.0, 120.0, 210.0, 300.0, 390.0, 480.0, 300.0, 390.0, 480.0}};
            for (unsigned i = 0; i < 10; ++i) {
                const auto value = random.real_number(fp::bits(40.0), battlePrecision);
                set_real(20 + i, m.store(m.add(value, m.constant(y_offsets[i]))));
            }
        }
    } else if (enemy.age == 150)
        fire(6, 0.045, enemy.parameters.values[2]);
    else if (enemy.age == 160)
        fire(8, 0.05, enemy.parameters.values[2]);
    else if (enemy.age == 170 || enemy.age == 180 || enemy.age == 190) {
        const auto n = enemy.age == 170 ? 3u : enemy.age == 180 ? 2u : 1u;
        const auto spacing = enemy.age == 170 ? 0.04 : 0.03;
        const auto offset = enemy.age == 170 ? 0.18 : enemy.age == 180 ? 0.23 : 0.28;
        fire(n, spacing, enemy.parameters.values[2]);
        fire(n, spacing, m.store(m.sub(m.load(enemy.parameters.values[2]), m.constant(offset))));
        fire(n, spacing, m.store(m.add(m.load(enemy.parameters.values[2]), m.constant(offset))));
    } else if (enemy.age == 200)
        fire(2, 0.05, enemy.parameters.values[2]);
    else if (enemy.age == 210)
        fire(2, 0.09, enemy.parameters.values[2]);
    else if (enemy.age == 220)
        fire(2, 0.12, enemy.parameters.values[2]);
    else if (enemy.age == enemy.parameters.counters[0]) {
        enemy.age = 0xffffffffu;
        const bool left = fp::real(enemy.position.x) <= 192.;
        const auto value = random.real_number(fp::bits(60.0), battlePrecision);
        const auto target = left ? m.sub(m.constant(312.0), value) : m.add(value, m.constant(72.0));
        enemy.parameters.values[0] = m.store(m.div(m.sub(target, m.load(enemy.position.x)), m.constant(70.0)));
        const auto y = random.real_number(fp::bits(30.0), battlePrecision);
        enemy.parameters.values[1] =
            m.store(m.div(m.sub(m.add(y, m.constant(140.0)), m.load(enemy.position.y)), m.constant(70.0)));
    }
    if (!signedRemainder(stage.frame, enemy.parameters.counters[1])) {
        for (unsigned side = 0; side < 2; ++side) {
            const auto height_bits =
                random.integer_bits(side ? 30u : 60u, battlePrecision, true) + (side ? 15u : 0u);
            const auto height = m.store(m.integer(height_bits));
            const auto shade = 250u - truncateBits(height) * 4u;
            const auto slot =
                allocate_projectile(projectiles, {BulletKind::Disc, 2, {{shade, shade, shade}}, 0, 255, 0});
            if (slot == -1) continue;
            auto& b = projectiles.bullets[static_cast<std::size_t>(slot)];
            b.behavior = ProjectileBehavior::SwallowForecast;
            const auto offset = m.store(m.sub(m.load(enemy.position.x), m.constant(side ? 40.0 : 80.0)));
            const auto x = random.real_number(fp::bits(side ? 80.0 : 160.0), battlePrecision);
            b.position.x = m.store(m.add(x, m.load(offset)));
            b.position.y = height;
            const auto degrees = m.store(random.real_number(fp::bits(359.0), battlePrecision));
            const auto angle = radians(degrees, m.precision);
            const auto cosine = trig::cosine(angle);
            b.velocity.x = m.store(m.mul(cosine, m.constant(side ? 0.3 : 0.5)));
            const auto sine = trig::sine(angle);
            b.velocity.y = m.store(m.mul(sine, m.constant(side ? 0.1 : 0.14)));
        }
    }
    stage.reals[0] = m.store(m.add(m.load(stage.reals[0]), m.constant(0.051)));
    if (signedWord(stage.difficulty) < 2) return;
    const auto trails = [&](ProjectileBehavior behavior, bool visible) {
        const std::array<std::uint64_t, 3> offsets{{0, fp::bits(0.333), fp::bits(0.666)}};
        for (unsigned i = 0; i < (visible ? 6u : 3u); ++i) {
            const auto slot = allocate_projectile(
                projectiles, {visible ? (i < 3 ? BulletKind::Orb : BulletKind::Round) : BulletKind::Pellet,
                              visible || i == 0 ? 1 : 0,
                              {{255, 255, 200}},
                              2,
                              visible ? 255u : 128u,
                              0});
            if (slot == -1) continue;
            auto& b = projectiles.bullets[static_cast<std::size_t>(slot)];
            b.behavior = behavior;
            b.values[0] = offsets[i % 3];
            if (!visible) b.contactDisabled = 1;
        }
    };
    if (age() >= 180 && age() <= 209 && age() % 2 == 0)
        trails(ProjectileBehavior::ShortTrail, false);
    else if (stage.difficulty == 3 && age() >= 220 && age() <= 249 && age() % 2 == 0)
        trails(ProjectileBehavior::LongTrail, false);
    else if (stage.integers[0] == 1 && age() >= 30 && age() <= 49 && age() % 2 == 0) {
        if (enemy.age == 30) {
            enemy.animation = 3;
            enemy.animationTicks = 0;
            enemy.animationFrame = 0;
        }
        trails(ProjectileBehavior::ShortTrail, true);
    } else if (stage.difficulty == 3 && stage.integers[0] == 1 && age() >= 70 && age() <= 89 && age() % 2 == 0) {
        if (enemy.age == 70) {
            enemy.animation = 3;
            enemy.animationTicks = 0;
            enemy.animationFrame = 0;
        }
        trails(ProjectileBehavior::LongTrail, true);
    }
}
}
