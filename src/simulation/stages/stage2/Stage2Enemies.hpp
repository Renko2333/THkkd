#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/CeilToInt32.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/stages/stage2/Stage2BossTarget.hpp"

namespace kaikeidou::stages::stage2::enemies {

inline void opening(BattleWorld& world, Enemy& enemy) {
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
    const auto fire = [&](BulletKind kind, std::int32_t group, std::array<std::uint32_t, 3> color, std::uint32_t n,
                          std::uint64_t spacing, std::uint64_t speed, std::uint64_t angle, std::uint32_t absolute,
                          LaunchPattern pattern) {
        ProjectileEmission input{{kind, group, color, 0, 255, 1},
                                 enemy.position.x,
                                 enemy.position.y,
                                 n,
                                 spacing,
                                 speed,
                                 angle,
                                 absolute,
                                 pattern};
        emit_projectiles(projectiles, input, playerX, playerY, stage, random, battlePrecision);
    };
    switch (behavior) {
    case EnemyBehavior::SecondStageDescent: {
        enemy.position.y = to_binary64(add(binary64(enemy.position.y), binary64(enemy.velocity.y), bits));
        enemy.velocity.y = to_binary64(subtract(binary64(enemy.velocity.y), c(0.03), bits));
        if (fp::real(enemy.position.y) <= -20.) enemy.active = 0;
        if (enemy.age != 100u - stage.difficulty * 10u) return;
        enemy.velocity.y = fp::bits(-3.0);
        if (signedWord(stage.difficulty) < 1 && (enemy.parameters.counters[1] & 1u) == 0) return;
        const bool odd = enemy.parameters.counters[0] != 0;
        const auto speed = pick({fp::bits(1.5), fp::bits(1.8), fp::bits(2.0), fp::bits(2.0), 0, 0});
        const auto spacing = pick({fp::bits(0.52), fp::bits(0.32), fp::bits(0.22), fp::bits(0.18), 0, 0});
        const auto n = count(odd ? std::array<std::uint32_t, 6>{{5, 7, 9, 11, 0, 0}}
                                 : std::array<std::uint32_t, 6>{{6, 8, 10, 12, 0, 0}});
        fire(BulletKind::Pellet, 0,
             odd ? std::array<std::uint32_t, 3>{{255, 96, 32}} : std::array<std::uint32_t, 3>{{240, 140, 0}}, n,
             spacing, speed, 0, 0, LaunchPattern::Straight);
        return;
    }
    case EnemyBehavior::WideSway: {
        enemy.position.x =
            to_binary64(add(multiply(trig::sine(enemy.parameters.values[0]), c(128.0), bits), c(192.0), bits));
        enemy.position.y = to_binary64(add(binary64(enemy.position.y), c(1.5), bits));
        enemy.parameters.values[0] = to_binary64(add(binary64(enemy.parameters.values[0]), c(0.03), bits));
        if (fp::real(enemy.position.y) >= 460.) enemy.active = 0;
        if (enemy.age == 20) {
            const auto spacing = pick({fp::bits(0.68), fp::bits(0.34), fp::bits(0.15), fp::bits(0.12), 0, 0});
            const auto n = count({2, 5, 7, 9, 0, 0});
            fire(BulletKind::Oval, 1, {{255, 0, 0}}, n, spacing, fp::bits(1.5), 0, 0, LaunchPattern::Straight);
        } else if (enemy.age == 60 && signedWord(stage.difficulty) >= 2) {
            const auto spacing = pick({fp::bits(0.5), fp::bits(0.34), fp::bits(0.32), fp::bits(0.25), 0, 0});
            const auto n = count({1, 3, 11, 13, 0, 0});
            fire(BulletKind::Rice, 2, {{255, 0, 255}}, n, spacing, fp::bits(2.0), fp::bits(angle::halfPi), 1,
                 LaunchPattern::Straight);
        }
        return;
    }
    case EnemyBehavior::RisingArc:
    case EnemyBehavior::SideArc: {
        enemy.parameters.values[0] =
            to_binary64(add(binary64(enemy.parameters.values[0]), binary64(enemy.parameters.values[1]), bits));
        const auto angle = radians(enemy.parameters.values[0], bits);
        const auto cosine = trig::cosine(angle);
        enemy.position.x =
            to_binary64(add(multiply(cosine, c(128.0), bits), binary64(enemy.parameters.values[2]), bits));
        enemy.position.y = to_binary64(add(multiply(trig::sine(angle), c(128.0), bits), c(-10.0), bits));
        if (enemy.age == (behavior == EnemyBehavior::RisingArc ? 28u : 68u) ||
            (signedWord(stage.difficulty) >= 2 &&
             enemy.age == (behavior == EnemyBehavior::RisingArc ? 56u : 120u))) {
            for (std::uint32_t i = 0; signedWord(i) <= signedWord(count({0, 2, 3, 4, 0, 0})); ++i) {
                stage.integers[0] = 0;
                stage.integers[1] = 10;
                std::array<std::uint64_t, 6> values{};
                values[3] = to_binary64(subtract(c(2.4), multiply(integer(i), c(0.5), bits), bits));
                values[2] = to_binary64(subtract(c(2.2), multiply(integer(i), c(0.6), bits), bits));
                values[1] = to_binary64(subtract(c(2.0), multiply(integer(i), c(0.5), bits), bits));
                values[0] = to_binary64(subtract(c(1.3), multiply(integer(i), c(0.4), bits), bits));
                const auto speed = pick(values);
                fire(BulletKind::Rice, 0,
                     behavior == EnemyBehavior::RisingArc
                         ? std::array<std::uint32_t, 3>{{0, i << 6, 255u - (i << 5)}}
                         : std::array<std::uint32_t, 3>{{i << 6, 255u - (i << 5), 0}},
                     3, fp::bits(0.25), speed, 0, 0, LaunchPattern::Ramp);
            }
        }
        if (behavior == EnemyBehavior::RisingArc) {
            if (fp::real(enemy.position.y) <= -20.) enemy.active = 0;
        } else if (fp::real(enemy.position.x) < -20. || fp::real(enemy.position.x) > 404.)
            enemy.active = 0;
        return;
    }
    case EnemyBehavior::SecondStageGuard: {
        if (signedWord(enemy.age) <= 100) {
            enemy.position.y =
                to_binary64(add(binary64(enemy.position.y), binary64(enemy.parameters.values[0]), bits));
            enemy.parameters.values[0] = to_binary64(multiply(binary64(enemy.parameters.values[0]), c(0.95), bits));
            if (enemy.age == 100) {
                const auto hp = to_binary64(multiply(integer(enemy.hp), c(0.01), bits));
                enemy.hp = ceil_to_int32(hp);
            }
            return;
        }
        const auto age = signedWord(enemy.age);
        if ((age >= 128 && age <= 158) || (age >= 224 && age <= 256)) {
            if (age % 8 == 0) {
                const auto speed = to_binary64(
                    add(binary64(pick({fp::bits(1.3), fp::bits(1.8), fp::bits(2.0), fp::bits(2.0), 0, 0})), c(1.0),
                        bits));
                const auto spacing = pick({fp::bits(0.3), fp::bits(0.18), fp::bits(0.14), fp::bits(0.14), 0, 0});
                const auto n = count({5, 9, 11, 11, 0, 0});
                fire(BulletKind::Oval, 0, {{0, 0, 255}}, n, spacing, speed, fp::bits(angle::halfPi), 1,
                     LaunchPattern::Straight);
            }
        } else if ((age >= 180 && age <= 200) || (age >= 260 && age <= 280)) {
            if (age % 5 == 0) {
                const auto speed = to_binary64(
                    add(binary64(pick({fp::bits(1.3), fp::bits(1.8), fp::bits(2.0), fp::bits(2.0), 0, 0})), c(2.0),
                        bits));
                const auto spacing = pick({fp::bits(0.3), fp::bits(0.14), fp::bits(0.12), fp::bits(0.12), 0, 0});
                const auto n = count({6, 10, 12, 12, 0, 0});
                fire(BulletKind::Oval, 0, {{255, 128, 0}}, n, spacing, speed, fp::bits(angle::halfPi), 1,
                     LaunchPattern::Straight);
            }
        } else if (age >= 430) {
            enemy.position.x = to_binary64(add(binary64(enemy.position.x), c(1.0), bits));
            enemy.position.y = to_binary64(subtract(binary64(enemy.position.y), c(1.5), bits));
            if (fp::real(enemy.position.y) <= -20.) enemy.active = 0;
        }
        return;
    }
    }
}

inline void midboss(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto bits = battleBits;
    const auto c = [](double a) { return binary64(fp::bits(a)); };
    enemy.position.x =
        to_binary64(add(multiply(trig::cosine(enemy.parameters.values[0]), c(50.0), bits), c(192.0), bits));
    enemy.parameters.values[0] = to_binary64(add(binary64(enemy.parameters.values[0]), c(0.017), bits));
    enemy.position.y = easeToward(enemy.position.y, fp::bits(160.0), fp::bits(10.0), bits);
    if (enemy.parameters.counters[0] != 1 || signedRemainder(enemy.age, stage.integers[1]) != 0) return;
    constexpr std::array<std::array<std::uint32_t, 3>, 6> colors{
        {{{0, 0, 255}}, {{255, 0, 255}}, {{255, 0, 0}}, {{255, 255, 0}}, {{0, 255, 0}}, {{0, 255, 255}}}};
    const auto fire = [&](unsigned color, std::uint64_t angle, std::uint64_t speed, bool first) {
        ProjectileEmission input{{first ? BulletKind::Oval : BulletKind::Round, first ? 2 : 1, colors[color],
                                  first ? 2u : 0u, 255, first ? 0u : 1u},
                                 enemy.position.x,
                                 enemy.position.y,
                                 1,
                                 0,
                                 speed,
                                 angle,
                                 first ? 1u : 0u,
                                 first ? LaunchPattern::MagneticWhirlpool : LaunchPattern::Straight};
        emit_projectiles(projectiles, input, playerX, playerY, stage, random, battlePrecision);
    };
    for (std::uint32_t ring = 0; ring <= 4; ++ring) {
        stage.integers[0] = 0u - ring * 4u;
        for (unsigned color = 0; color <= 5; ++color) {
            const auto angle = to_binary64(add(multiply(integer(color), c(1.0471975511966), bits),
                                               binary64(enemy.parameters.values[1]), bits));
            fire(color, angle, stage.reals[3], true);
        }
    }
    enemy.parameters.counters[1] = enemy.parameters.counters[1] + 1u;
    const auto threshold = selectRank<std::uint32_t>(stage.difficulty, {{4, 4, 5, 5, 0, 0}});
    if (enemy.parameters.counters[1] == threshold) {
        enemy.parameters.counters[1] = 0;
        enemy.parameters.counters[2] = enemy.parameters.counters[2] + 1u;
        const auto end = selectRank<std::uint32_t>(stage.difficulty, {{0, 0, 3, 4, 0, 0}});
        auto ring = selectRank<std::uint32_t>(stage.difficulty, {{0, 0, 0xfffffffeu, 0xfffffffdu, 0, 0}});
        for (; signedWord(ring) <= signedWord(end); ++ring) {
            for (unsigned color = 0; color <= 5; ++color) {
                const auto angle = to_binary64(
                    add(multiply(integer(color + enemy.parameters.counters[2]), c(1.0471975511966), bits),
                        multiply(integer(ring), c(0.12), bits), bits));
                const auto base = selectRank<std::uint64_t>(
                    stage.difficulty, {{fp::bits(1.7), fp::bits(2.0), fp::bits(2.3), fp::bits(2.5), 0, 0}});
                const auto speed = to_binary64(add(binary64(base), multiply(integer(ring), c(0.3), bits), bits));
                fire(color, angle, speed, false);
            }
        }
    }
    enemy.parameters.values[1] =
        to_binary64(add(binary64(enemy.parameters.values[1]), binary64(stage.reals[2]), bits));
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
    const auto pick = [&](std::array<std::uint64_t, 6> v) {
        return selectRank<std::uint64_t>(stage.difficulty, v);
    };
    const auto count = [&](std::array<std::uint32_t, 6> v) {
        return selectRank<std::uint32_t>(stage.difficulty, v);
    };
    const auto fire = [&](BulletKind kind, std::array<std::uint32_t, 3> color, std::uint32_t n,
                          std::uint64_t spacing, std::uint64_t speed, std::uint32_t absolute) {
        ProjectileEmission in{
            {kind, 0, color, 0, 255, 1}, enemy.position.x, enemy.position.y,       n, spacing, speed,
            enemy.parameters.values[1],  absolute,         LaunchPattern::Straight};
        emit_projectiles(projectiles, in, playerX, playerY, stage, random, battlePrecision);
    };
    const auto reduce_hp = [&]() {
        const auto value = to_binary64(multiply(integer(enemy.hp), c(0.01), bits));
        enemy.maxHp = ceil_to_int32(value);
        enemy.hp = enemy.maxHp;
    };
    if (behavior == EnemyBehavior::AccelerateRight || behavior == EnemyBehavior::AccelerateLeft) {
        enemy.position.x = to_binary64(add(binary64(enemy.position.x), binary64(enemy.parameters.values[0]), bits));
        enemy.parameters.values[0] =
            to_binary64(behavior == EnemyBehavior::AccelerateRight
                            ? add(binary64(enemy.parameters.values[0]), c(0.03), bits)
                            : subtract(binary64(enemy.parameters.values[0]), c(0.03), bits));
        if (behavior == EnemyBehavior::AccelerateRight) {
            if (fp::real(enemy.position.x) > 414.) enemy.active = 0;
            if (!(fp::real(enemy.position.x) < 384.)) return;
        } else {
            if (fp::real(enemy.position.x) < -30.) enemy.active = 0;
            if (!(fp::real(enemy.position.x) > 0.)) return;
        }
        if (signedRemainder(enemy.age, count({60, 38, 30, 20, 0, 0}))) return;
        if (behavior == EnemyBehavior::AccelerateRight) {
            const auto speed = pick({fp::bits(2.0), fp::bits(2.0), fp::bits(2.0), fp::bits(2.0), 0, 0});
            const auto spacing = to_binary64(divide(c(angle::twoPi), integer(count({1, 2, 3, 4, 0, 0})), bits));
            const auto n = count({1, 2, 3, 4, 0, 0});
            fire(BulletKind::Round, {{255, 0, 0}}, n, spacing, speed, 0);
            enemy.parameters.values[1] = to_binary64(add(binary64(enemy.parameters.values[1]), c(0.3), bits));
        } else {
            for (std::uint32_t i = 0; signedWord(i) <= signedWord(count({1, 2, 3, 3, 0, 0})); ++i) {
                const auto base = pick({fp::bits(2.4), fp::bits(2.8), fp::bits(3.2), fp::bits(3.6), 0, 0});
                const auto speed = to_binary64(
                    multiply(binary64(base), add(multiply(integer(i), c(0.4), bits), c(0.4), bits), bits));
                fire(BulletKind::Round, {{0, 0, 255}}, 1, 0, speed, 0);
            }
            enemy.parameters.values[1] = to_binary64(subtract(binary64(enemy.parameters.values[1]), c(0.3), bits));
        }
        return;
    }
    if (behavior == EnemyBehavior::DownwardBurst) {
        enemy.position.y = to_binary64(
            add(add(integer(1), binary64(enemy.parameters.values[0]), bits), binary64(enemy.position.y), bits));
        enemy.parameters.values[0] = to_binary64(multiply(binary64(enemy.parameters.values[0]), c(0.965), bits));
        if (fp::real(enemy.position.y) > 478.) enemy.active = 0;
        const auto age = signedWord(enemy.age);
        if (age >= 61 && age < 448 && signedRemainder(enemy.age, count({95, 54, 38, 26, 0, 0})) == 0) {
            const auto speed = pick({fp::bits(1.0), fp::bits(1.7), fp::bits(2.1), fp::bits(2.3), 0, 0});
            fire(BulletKind::Oval, {{0, 255, 0}}, 3, fp::bits(2.0943951023932), speed, 1);
        }
        enemy.parameters.values[1] = to_binary64(add(binary64(enemy.parameters.values[1]), c(0.5), bits));
        return;
    }
    enemy.position.y = to_binary64(add(binary64(enemy.position.y), binary64(enemy.parameters.values[0]), bits));
    enemy.parameters.values[0] = to_binary64(multiply(
        binary64(enemy.parameters.values[0]), c(behavior == EnemyBehavior::SpiralEntrance ? 0.88 : 0.9), bits));
    const auto age = signedWord(enemy.age);
    if (age >= 300) {
        enemy.position.y = to_binary64(subtract(binary64(enemy.position.y), c(3.0), bits));
        if (fp::real(enemy.position.y) < -30.) enemy.active = 0;
        return;
    }
    if (age < (behavior == EnemyBehavior::FanEntrance ? 70 : 90) ||
        age > (behavior == EnemyBehavior::AimedEntrance    ? 195
               : behavior == EnemyBehavior::SpiralEntrance ? 240
                                                           : 260))
        return;
    const auto period =
        behavior == EnemyBehavior::FanEntrance
            ? enemy.parameters.counters[0]
            : count(behavior == EnemyBehavior::AimedEntrance ? std::array<std::uint32_t, 6>{{30, 15, 15, 15, 0, 0}}
                                                             : std::array<std::uint32_t, 6>{{16, 8, 8, 8, 0, 0}});
    if (signedRemainder(enemy.age, period)) return;
    if (behavior == EnemyBehavior::AimedEntrance && age == 90) {
        reduce_hp();
        const auto dx = to_binary64(subtract(binary64(playerX), binary64(enemy.position.x), bits));
        const auto dy = to_binary64(subtract(binary64(playerY), binary64(enemy.position.y), bits));
        enemy.parameters.values[1] = to_binary64(trig::atan2(dy, dx));
        enemy.parameters.values[2] = fp::bits(5.0);
        enemy.parameters.values[3] = pick({fp::bits(1.2), fp::bits(1.7), fp::bits(2.0), fp::bits(2.3), 0, 0});
    } else if (behavior == EnemyBehavior::SpiralEntrance && enemy.parameters.counters[0] == 0) {
        enemy.parameters.counters[0] = 1;
        reduce_hp();
        enemy.parameters.values[1] = fp::bits(angle::halfPi);
    } else if (behavior == EnemyBehavior::FanEntrance && enemy.parameters.counters[1] == 0) {
        enemy.parameters.counters[1] = 1;
        reduce_hp();
    }
    const auto angle =
        to_binary64(divide(random.real_number(fp::bits(392.699081698725), battlePrecision), c(1000.0), bits));
    const auto n =
        count(behavior == EnemyBehavior::AimedEntrance    ? std::array<std::uint32_t, 6>{{16, 24, 32, 40, 0, 0}}
              : behavior == EnemyBehavior::SpiralEntrance ? std::array<std::uint32_t, 6>{{8, 10, 16, 22, 0, 0}}
                                                          : std::array<std::uint32_t, 6>{{9, 15, 19, 23, 0, 0}});
    for (unsigned ring = 0; ring < (behavior == EnemyBehavior::FanEntrance ? 2u : 1u); ++ring)
        for (std::uint32_t i = 0; signedWord(i) < signedWord(n); ++i) {
            const std::array<std::uint32_t, 3> color =
                behavior == EnemyBehavior::AimedEntrance    ? std::array<std::uint32_t, 3>{{0, 255, 255}}
                : behavior == EnemyBehavior::SpiralEntrance ? std::array<std::uint32_t, 3>{{255, 255, 0}}
                : ring                                      ? std::array<std::uint32_t, 3>{{0, 0, 255}}
                                                            : std::array<std::uint32_t, 3>{{255, 0, 0}};
            const auto slot = allocate_projectile(projectiles, {BulletKind::Pearl, 0, color, 2, 255, 1});
            if (slot == -1) continue;
            auto& bullet = projectiles.bullets[slot];
            if (behavior == EnemyBehavior::SpiralEntrance) {
                bullet.position.x =
                    to_binary64(add(multiply(trig::cosine(enemy.parameters.values[1]), c(96.0), bits),
                                    binary64(enemy.position.x), bits));
                const auto y = to_binary64(subtract(binary64(enemy.position.y), c(96.0), bits));
                bullet.position.y = to_binary64(
                    add(multiply(trig::sine(enemy.parameters.values[1]), c(96.0), bits), binary64(y), bits));
            } else {
                bullet.position.x = enemy.position.x;
                bullet.position.y = enemy.position.y;
            }
            bullet.age = 0;
            bullet.behavior = behavior == EnemyBehavior::AimedEntrance    ? ProjectileBehavior::AimedTurn
                              : behavior == EnemyBehavior::SpiralEntrance ? ProjectileBehavior::SpiralTurn
                                                                          : ProjectileBehavior::WideTurn;
            if (behavior == EnemyBehavior::AimedEntrance) {
                bullet.values[0] = enemy.parameters.values[1];
                bullet.values[1] = enemy.parameters.values[2];
            }
            const auto direction = to_binary64(
                add(multiply(divide(c(angle::twoPi), integer(n), bits), integer(i), bits), binary64(angle), bits));
            bullet.values[behavior == EnemyBehavior::AimedEntrance ? 2 : 0] = direction;
            if (behavior == EnemyBehavior::AimedEntrance)
                bullet.values[3] = enemy.parameters.values[3];
            else
                bullet.values[1] = enemy.parameters.values[behavior == EnemyBehavior::SpiralEntrance ? 2 : 1];
            if (behavior == EnemyBehavior::FanEntrance) bullet.values[2] = ring ? fp::bits(0.008) : 0;
        }
    if (behavior == EnemyBehavior::AimedEntrance)
        enemy.parameters.values[1] = to_binary64(add(binary64(enemy.parameters.values[1]), c(angle::halfPi), bits));
    else if (behavior == EnemyBehavior::SpiralEntrance)
        enemy.parameters.values[1] =
            to_binary64(subtract(binary64(enemy.parameters.values[1]),
                                 c(signedWord(stage.difficulty) >= 1 ? 0.33510322 : 0.67020644), bits));
}

inline void boss(BattleWorld& world, Enemy& enemy, std::uint32_t index) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    auto& effects = world.effects;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    const auto destination = Stage2BossTarget::after(index, world.enemies, world.player);
    using namespace binary_float;
    const auto bits = battleBits;
    const auto c = [](double a) { return binary64(fp::bits(a)); };

    const auto r = [&](std::uint64_t off) { return binary64(off); };
    const auto w = [&](std::uint64_t& off, Number value) { off = to_binary64(value); };
    const auto emit = [&](ProjectileAllocation allocation, std::uint64_t x, std::uint64_t y, std::uint32_t count,
                          std::uint64_t spacing, std::uint64_t speed, std::uint64_t angle, std::uint32_t absolute,
                          LaunchPattern pattern) {
        emit_projectiles(projectiles, {allocation, x, y, count, spacing, speed, angle, absolute, pattern}, playerX,
                         playerY, stage, random, battlePrecision);
    };
    constexpr std::array<std::array<std::uint32_t, 3>, 12> spectrum{{{{0, 0, 255}},
                                                                     {{128, 0, 255}},
                                                                     {{255, 0, 255}},
                                                                     {{255, 0, 128}},
                                                                     {{255, 0, 0}},
                                                                     {{255, 128, 0}},
                                                                     {{255, 255, 0}},
                                                                     {{128, 255, 0}},
                                                                     {{0, 255, 0}},
                                                                     {{0, 255, 128}},
                                                                     {{0, 255, 255}},
                                                                     {{0, 128, 255}}}};
    if (behavior == EnemyBehavior::Ammonite) {
        if (enemy.parameters.counters[0] == 0) {
            enemy.position.x = easeToward(enemy.position.x, enemy.parameters.values[0], fp::bits(20.0), bits);
            enemy.position.y = easeToward(enemy.position.y, enemy.parameters.values[1], fp::bits(20.0), bits);
            if (enemy.age == 40) {
                enemy.parameters.counters[0] = 1;
                enemy.age = 0;
                stage.reals[0] = 0;
                enemy.animation = 3;
                enemy.animationTicks = 0;
                enemy.animationFrame = 0;
            }
            return;
        }
        if (enemy.parameters.counters[0] != 1 || stage.difficulty > 3) return;
        const auto d = stage.difficulty;
        const std::uint32_t threshold = d == 0 ? 50 : d == 1 ? 65 : d == 2 ? 60 : 70;
        bool reset = false;
        if (signedWord(enemy.age) <= threshold) {
            stage.integers[0] = threshold - enemy.age;
            stage.integers[1] = stage.integers[0] + 40;
            for (unsigned ring = 0; ring <= 1; ++ring) {
                const bool flip = enemy.parameters.counters[1] != 0;
                if (d <= 1) {
                    const auto angle = stage.reals[2];
                    auto value = trig::sine(stage.reals[1]);
                    const auto y = to_binary64(
                        add(multiply(value, binary64(stage.reals[0]), bits), r(enemy.position.y), bits));
                    value = trig::cosine(stage.reals[1]);
                    const auto x = to_binary64(
                        add(multiply(value, binary64(stage.reals[0]), bits), r(enemy.position.x), bits));
                    emit({BulletKind::Rice, 2,
                          flip ? std::array<std::uint32_t, 3>{{0, 255, 96}}
                               : std::array<std::uint32_t, 3>{{255, 96, 0}},
                          d == 1 && !flip ? 1u : 0u, 255, 1},
                         x, y, 1, 0, fp::bits(d ? 1.7 : 1.1), angle, 1, LaunchPattern::Ramp);
                    stage.reals[1] =
                        to_binary64(flip ? subtract(binary64(stage.reals[1]), c(d ? 0.122 : 0.1586), bits)
                                         : add(binary64(stage.reals[1]), c(d ? 0.122 : 0.1586), bits));
                    stage.reals[2] = to_binary64(subtract(binary64(stage.reals[2]),
                                                          c(flip ? 0.2
                                                            : d  ? 0.112
                                                                 : 0.1456),
                                                          bits));
                    stage.reals[0] = to_binary64(add(binary64(stage.reals[0]), c(d ? 0.8 : 1.04), bits));
                } else {
                    for (unsigned side = 0; side < 2; ++side) {
                        const auto angle =
                            side ? to_binary64(add(binary64(stage.reals[2]), binary64(stage.reals[3]), bits))
                                 : stage.reals[2];
                        const auto y = to_binary64(add(c(-10.0), binary64(stage.reals[0]), bits));
                        const auto value = multiply(trig::cosine(stage.reals[1]), c(64.0), bits);
                        const auto x = to_binary64(side ? subtract(r(enemy.position.x), value, bits)
                                                        : add(value, r(enemy.position.x), bits));
                        const auto color = flip ? (side ? std::array<std::uint32_t, 3>{{0, 0, 255}}
                                                        : std::array<std::uint32_t, 3>{{255, 255, 0}})
                                                : (side ? std::array<std::uint32_t, 3>{{0, 255, 0}}
                                                        : std::array<std::uint32_t, 3>{{255, 0, 0}});
                        emit({BulletKind::Rice, 2, color, 1, 255, 1}, x, y, 1, 0, fp::bits(2.0), angle, 1,
                             LaunchPattern::Ramp);
                    }
                    stage.reals[0] = to_binary64(add(binary64(stage.reals[0]), c(2.45), bits));
                    stage.reals[1] = to_binary64(add(binary64(stage.reals[1]), c(0.122), bits));
                    stage.reals[2] = to_binary64(subtract(binary64(stage.reals[2]), c(0.15), bits));
                    stage.reals[3] = to_binary64(add(binary64(stage.reals[3]), c(0.04), bits));
                }
            }
            if (enemy.age == threshold) enemy.animation = 0;
        }
        if (enemy.age == (d == 0 ? 160u : d == 1 ? 100u : 110u)) {
            reset = true;
            if (d <= 1) stage.reals[1] = to_binary64(add(binary64(stage.reals[1]), c(1.21), bits));
        }
        if (reset) {
            enemy.parameters.counters[0] = 0;
            enemy.age = 0;
            enemy.parameters.counters[1] = 1u - enemy.parameters.counters[1];
            w(enemy.parameters.values[0],
              add(random.real_number(fp::bits(120.0), battlePrecision), c(132.0), bits));
            const auto y =
                signedWord(stage.difficulty) <= 1
                    ? fp::bits(180.0)
                    : to_binary64(add(random.real_number(fp::bits(40.0), battlePrecision), c(100.0), bits));
            enemy.parameters.values[1] = y;
        }
        return;
    }
    if (behavior == EnemyBehavior::WhirlpoolOrbit) {
        w(enemy.position.x, add(multiply(trig::cosine(enemy.parameters.values[0]), c(50.0), bits), c(192.0), bits));
        w(enemy.parameters.values[0], add(r(enemy.parameters.values[0]), c(0.017), bits));
        if (signedRemainder(enemy.age, stage.integers[1]) == 0) {
            auto angle = to_binary64(multiply(random.real_number(fp::bits(314.0), battlePrecision), c(0.01), bits));
            for (std::uint32_t i = 0; i < spectrum.size(); ++i) {
                stage.integers[0] = i;
                const auto& color = spectrum[(i + enemy.parameters.counters[3]) % spectrum.size()];
                const auto speed = stage.reals[3];
                const auto spacing =
                    enemy.parameters.counters[6]
                        ? to_binary64(divide(c(angle::twoPi), integer(enemy.parameters.counters[6]), bits))
                        : fp::infinity;
                const auto n = enemy.parameters.counters[6];
                emit({BulletKind::Pellet, 0, color, 0, 255, 0}, enemy.position.x, enemy.position.y, n, spacing,
                     speed, angle, 1, LaunchPattern::SpiralPulse);
                angle = to_binary64(subtract(
                    binary64(angle), multiply(integer(stage.integers[2]), binary64(stage.reals[4]), bits), bits));
            }
            enemy.parameters.counters[3] = enemy.parameters.counters[3] + 1u;
            stage.integers[2] = 0u - stage.integers[2];
        }
        if (signedRemainder(enemy.age, enemy.parameters.counters[4]) == 99) {
            enemy.parameters.counters[5] = enemy.parameters.counters[5] + 1u;
            for (std::uint32_t i = 0; i <= 11; ++i) {
                const auto angle =
                    to_binary64(multiply(integer(i + enemy.parameters.counters[5]), c(0.5235987755983), bits));
                emit({BulletKind::Round, 0, spectrum[i], 2, 255, 1}, enemy.position.x, enemy.position.y, 1, 0,
                     fp::bits(1.8), angle, 0, LaunchPattern::Straight);
                if (signedWord(stage.difficulty) >= 2) {
                    const auto second =
                        to_binary64(multiply(integer(i + enemy.parameters.counters[5]), c(0.5235987755983), bits));
                    emit({BulletKind::Round, 0, spectrum[i], 2, 255, 1}, enemy.position.x, enemy.position.y, 1, 0,
                         fp::bits(2.5), second, 0, LaunchPattern::Straight);
                }
            }
        }
        return;
    }
    const auto effect = [&](std::uint32_t red, std::uint32_t green, std::uint32_t blue) {
        const auto y = enemy.position.y, x = enemy.position.x;
        const auto color = packedColor(red, green, blue);
        allocate_effect(effects, projectiles.sounds, {EffectKind::BossCharge, color, x, y});
    };
    if (behavior == EnemyBehavior::BubbleRing) {
        if (enemy.parameters.counters[0] == 0) {
            enemy.position.x = easeToward(enemy.position.x, destination.x(), fp::bits(20.0), bits);
            enemy.position.y = easeToward(enemy.position.y, destination.y(), fp::bits(20.0), bits);
            if (enemy.age == 20)
                effect(0, 255, 255);
            else if (enemy.age == 59) {
                enemy.parameters.counters[0] = 1;
                enemy.age = 0xffffffffu;
                enemy.animation = 3;
                enemy.animationTicks = 0;
                enemy.animationFrame = 0;
            }
            return;
        }
        if (enemy.parameters.counters[0] == 1) {
            const bool easy = stage.difficulty == 0;
            for (unsigned side = 0; side < (easy ? 1u : 2u); ++side) {
                const bool first = !easy && side == 0;
                const auto slot =
                    allocate_projectile(projectiles, {BulletKind::Pearl, 0,
                                                      first ? std::array<std::uint32_t, 3>{{0, 255, 96}}
                                                            : std::array<std::uint32_t, 3>{{0, 96, 255}},
                                                      2, 255, 1});
                if (slot == -1) continue;
                auto& bullet = projectiles.bullets[slot];
                if (easy && fp::real(enemy.position.x) < 192.)
                    final_projectile_recolor(projectiles, slot, 0, 255, 96);
                auto angle = first ? to_binary64(add(r(enemy.parameters.values[0]), c(angle::pi), bits))
                                   : enemy.parameters.values[0];
                auto value = multiply(trig::cosine(angle), c(first ? 64.0 : 128.0), bits);
                bullet.position.x = to_binary64(first ? subtract(r(enemy.position.x), value, bits)
                                                      : add(value, r(enemy.position.x), bits));
                angle = first ? to_binary64(add(r(enemy.parameters.values[0]), c(angle::pi), bits))
                              : enemy.parameters.values[0];
                value = multiply(trig::sine(angle), c(first ? 64.0 : 128.0), bits);
                bullet.position.y = to_binary64(first ? subtract(r(enemy.position.y), value, bits)
                                                      : add(value, r(enemy.position.y), bits));
                bullet.age = enemy.age - (easy ? 32u : 42u);
                bullet.behavior = ProjectileBehavior::WhirlpoolX;
                bullet.values[5] = enemy.position.x;
                bullet.values[6] = enemy.position.y;
                bullet.values[0] = first ? to_binary64(add(r(enemy.parameters.values[0]), c(angle::pi), bits))
                                         : enemy.parameters.values[0];
                const bool odd = (enemy.age & 1) != 0;
                if (first) {
                    bullet.values[1] = fp::bits(odd ? 0.02 : -0.02);
                    bullet.values[4] = fp::bits(odd ? 0.0015 : -0.0015);
                } else {
                    const bool variant = easy ? !odd : odd;
                    bullet.values[1] = fp::bits(variant ? 0.028 : -0.028);
                    bullet.values[4] = fp::bits(variant ? 0.002 : -0.002);
                }
                bullet.values[2] = fp::bits(first ? -64.0 : 128.0);
                bullet.values[3] = fp::bits(first ? -0.95 : -1.9);
                bullet.counters[first ? 0 : 1] = first ? 0 : 1;
            }
            w(enemy.parameters.values[0],
              add(r(enemy.parameters.values[0]), c(easy ? 0.1963495408493625 : 0.14959965017094287), bits));
            if (enemy.age == (easy ? 31u : 41u)) {
                enemy.parameters.counters[0] = 2;
                enemy.age = 0xffffffffu;
                enemy.animation = 0;
            }
            return;
        }
        if (enemy.parameters.counters[0] == 2 && enemy.age == enemy.parameters.counters[1]) {
            enemy.parameters.counters[0] = 0;
            enemy.age = 0xffffffffu;
            w(enemy.parameters.values[0],
              multiply(random.real_number(fp::bits(6283.0), battlePrecision), c(0.001), bits));
            destination.setX(to_binary64(integer(fp::real(destination.x()) < 192. ? 242 : 142)));
            destination.setX(
                to_binary64(add(add(random.real_number(fp::bits(20.0), battlePrecision), c(-10.0), bits),
                                binary64(destination.x()), bits)));
            destination.setY(to_binary64(add(random.real_number(fp::bits(40.0), battlePrecision), c(120.0), bits)));
        }
        return;
    }
    if (behavior == EnemyBehavior::BubbleRingHard) {
        if (enemy.parameters.counters[0] == 0) {
            enemy.position.x = easeToward(enemy.position.x, fp::bits(192.0), fp::bits(20.0), bits);
            enemy.position.y = easeToward(enemy.position.y, fp::bits(35.0), fp::bits(20.0), bits);
            const auto age = enemy.age;
            if (age == 20)
                effect(255, 128, 0);
            else if (signedWord(age) >= 60 && signedWord(age) <= 174) {
                if (age == 60) {
                    enemy.animation = 3;
                    enemy.animationTicks = 0;
                    enemy.animationFrame = 0;
                } else if (age == 174)
                    enemy.animation = 0;
                if (signedRemainder(age, 6) == 0)
                    for (std::uint32_t i = 0; i <= 4; ++i)
                        for (unsigned side = 0; side < 2; ++side) {
                            const auto slot = allocate_projectile(
                                projectiles, {BulletKind::Round, 1, {{255, 128, 0}}, 0, 255, 1});
                            if (slot == -1) continue;
                            auto& bullet = projectiles.bullets[slot];
                            bullet.behavior = ProjectileBehavior::WhirlpoolY;
                            bullet.values[0] = 0;
                            bullet.values[1] = 0;
                            const auto value = multiply(integer(i), c(31.2), bits);
                            bullet.values[2] =
                                to_binary64(side ? add(value, c(256.0), bits) : subtract(c(128.0), value, bits));
                            bullet.position.x = bullet.values[2];
                            bullet.position.y = to_binary64(
                                add(multiply(integer(age - 66u), c(4.14), bits), integer(i * 5u), bits));
                            bullet.age = (0u - (age - 60u)) * 3u - 120u;
                            bullet.clearProtected = 1;
                        }
            } else if (age == 210)
                effect(0, 255, 255);
            else if (age == 249) {
                enemy.parameters.counters[0] = 1;
                enemy.age = 0xffffffffu;
            }
            return;
        }
        w(enemy.position.x, add(multiply(trig::sine(enemy.parameters.values[0]), c(150.0), bits), c(192.0), bits));
        w(enemy.parameters.values[0], add(r(enemy.parameters.values[0]), r(enemy.parameters.values[1]), bits));
        if (fp::real(enemy.parameters.values[1]) <= 0.0132)
            w(enemy.parameters.values[1], add(r(enemy.parameters.values[1]), c(0.005), bits));
        if (signedRemainder(enemy.age, 10) != 0) return;
        const auto angle =
            to_binary64(multiply(random.real_number(fp::bits(6283.0), battlePrecision), c(0.001), bits));
        const auto radius = to_binary64(random.real_number(fp::bits(64.0), battlePrecision));
        const auto firing =
            to_binary64(add(multiply(random.real_number(fp::bits(280.0), battlePrecision), c(0.001), bits),
                            c(1.4307963267949), bits));
        const auto base = to_binary64(subtract(r(enemy.position.y), c(8.0), bits));
        const auto y = to_binary64(add(multiply(trig::sine(angle), binary64(radius), bits), binary64(base), bits));
        const auto x =
            to_binary64(add(multiply(trig::cosine(angle), binary64(radius), bits), r(enemy.position.x), bits));
        emit({BulletKind::Bead, 2, {{0, 255, 255}}, 0, 255, 1}, x, y, 1, 0, fp::bits(1.1), firing, 1,
             LaunchPattern::Straight);
        return;
    }
    if (behavior == EnemyBehavior::BubbleRingLunatic) {
        if (enemy.parameters.counters[0] == 0) {
            enemy.position.x = easeToward(enemy.position.x, fp::bits(192.0), fp::bits(20.0), bits);
            enemy.position.y = easeToward(enemy.position.y, fp::bits(428.0), fp::bits(20.0), bits);
            if (enemy.age == 40) effect(0, 255, 255);
            if (enemy.age == 79) {
                enemy.position.x = fp::bits(192.0);
                enemy.position.y = fp::bits(428.0);
                enemy.parameters.counters[0] = 1;
                enemy.age = 0xffffffffu;
            }
            return;
        }
        enemy.position.y = easeToward(enemy.position.y, fp::bits(40.0), fp::bits(400.0), bits);
        w(enemy.position.x, add(multiply(trig::sine(enemy.parameters.values[0]), c(96.0), bits), c(192.0), bits));
        w(enemy.parameters.values[0], add(r(enemy.parameters.values[0]), c(0.02), bits));
        const auto residue = signedRemainder(enemy.age, 10);
        if (residue != 0 && residue != 5) return;
        const bool second = residue == 5;
        const auto slot = allocate_projectile(projectiles, {BulletKind::Bead, 0,
                                                            second ? std::array<std::uint32_t, 3>{{0, 255, 96}}
                                                                   : std::array<std::uint32_t, 3>{{0, 96, 255}},
                                                            0, 255, 1});
        if (slot == -1) return;
        auto& bullet = projectiles.bullets[slot];
        bullet.behavior = ProjectileBehavior::BubbleSeed;
        bullet.counters[0] = 0;
        bullet.values[0] = to_binary64(multiply(r(enemy.parameters.values[0]), c(4.0), bits));
        bullet.values[1] = fp::bits(second ? -0.97 : -0.72);
        bullet.values[2] = to_binary64(
            add(multiply(random.real_number(fp::bits(20.0), battlePrecision), c(0.01), bits), c(-0.1), bits));
        bullet.values[3] = to_binary64(
            add(multiply(random.real_number(fp::bits(second ? 300.0 : 200.0), battlePrecision), c(0.001), bits),
                c(second ? 1.1 : 0.9), bits));
        bullet.values[4] = fp::bits(0.0065);
        bullet.position.x =
            to_binary64(add(multiply(trig::sine(bullet.values[0]), c(190.0), bits), c(192.0), bits));
        bullet.position.y = to_binary64(
            subtract(c(456.0), multiply(random.real_number(fp::bits(240.0), battlePrecision), c(0.1), bits), bits));
        return;
    }
    if (behavior == EnemyBehavior::NarutoWhirlpool) {
        if (enemy.age == 40) {
            const auto angle =
                to_binary64(multiply(random.real_number(fp::bits(314.0), battlePrecision), c(0.01), bits));
            const bool easy = stage.difficulty == 0;
            emit({BulletKind::Round, 0, {{0, 255, 255}}, 0, 255, 1}, enemy.position.x, enemy.position.y,
                 easy ? 6 : 8, fp::bits(easy ? 1.0471975511966 : angle::quarterPi), fp::bits(1.5), angle, 1,
                 LaunchPattern::BubbleOrbit);
            enemy.animation = 3;
            enemy.animationTicks = 0;
            enemy.animationFrame = 0;
        }
        if (signedWord(stage.difficulty) >= 2 && signedWord(enemy.age) >= 680) {
            if (enemy.age == 680) effect(255, 0, 0);
            if (signedRemainder(enemy.age, 180) == 179) {
                const auto angle =
                    to_binary64(multiply(random.real_number(fp::bits(314.0), battlePrecision), c(0.01), bits));
                for (std::uint32_t i = 0; i <= 3; ++i) {
                    stage.integers[1] = i;
                    const auto spacing =
                        enemy.parameters.counters[0]
                            ? to_binary64(divide(c(angle::twoPi), integer(enemy.parameters.counters[0]), bits))
                            : fp::infinity;
                    emit({BulletKind::Oval, 0, {{255, 0, 0}}, 2, 255, 1}, enemy.position.x, enemy.position.y,
                         enemy.parameters.counters[0], spacing, fp::bits(3.0), angle, 1,
                         LaunchPattern::NarutoWhirlpool);
                }
            }
        }
        stage.reals[0] = to_binary64(add(binary64(stage.reals[0]), c(0.0001), bits));
        return;
    }
    enemy.position.x =
        to_binary64(add(multiply(trig::cosine(enemy.parameters.values[0]), c(50.0), bits), c(192.0), bits));
    enemy.parameters.values[0] = to_binary64(add(binary64(enemy.parameters.values[0]), c(0.017), bits));
    enemy.position.y = easeToward(enemy.position.y, fp::bits(80.0), fp::bits(10.0), bits);
    if (enemy.parameters.counters[0] != 1 || signedRemainder(enemy.age, stage.integers[1])) return;
    constexpr std::array<std::array<std::uint32_t, 3>, 12> colors{{{{0, 0, 255}},
                                                                   {{128, 0, 255}},
                                                                   {{255, 0, 255}},
                                                                   {{255, 0, 128}},
                                                                   {{255, 0, 0}},
                                                                   {{255, 128, 0}},
                                                                   {{255, 255, 0}},
                                                                   {{128, 255, 0}},
                                                                   {{0, 255, 0}},
                                                                   {{0, 255, 128}},
                                                                   {{0, 255, 255}},
                                                                   {{0, 128, 255}}}};
    for (std::uint32_t ring = 0; signedWord(ring) <= signedWord(stage.integers[2]); ++ring) {
        stage.integers[0] = ring;
        for (std::uint32_t color = 0; color <= 11; ++color) {
            const auto angle = to_binary64(add(multiply(integer(color), c(0.5235987755983), bits),
                                               binary64(enemy.parameters.values[1]), bits));
            ProjectileEmission input{{BulletKind::Oval, 0, colors[color], 2, 255, 0},
                                     enemy.position.x,
                                     enemy.position.y,
                                     1,
                                     0,
                                     stage.reals[3],
                                     angle,
                                     1,
                                     LaunchPattern::Ammonite};
            emit_projectiles(projectiles, input, playerX, playerY, stage, random, battlePrecision);
        }
    }
    enemy.parameters.values[1] =
        to_binary64(add(binary64(enemy.parameters.values[1]), binary64(stage.reals[2]), bits));
}
}
