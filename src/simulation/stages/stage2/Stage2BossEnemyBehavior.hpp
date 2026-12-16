// 原二面关底敌行为入口，复用既有发射、效果和颜色服务。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/Color.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/stages/stage2/Stage2BossTarget.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/effects/EffectPool.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/player/OptionsMotion.hpp"
namespace kaikeidou {
inline void update_stage2_boss_enemy(EnemyBehavior behavior, Enemy& enemy, ProjectilePools& projectiles,
                                     EffectPool& effects, std::uint64_t player_x, std::uint64_t player_y,
                                     StageState& parameters, Random& random, RandomPrecision precision,
                                     const Stage2BossTarget& destination) {
    using namespace binary_float;
    const auto bits = static_cast<unsigned>(precision);
    const auto c = [](double a) { return binary64(fp::bits(a)); };

    const auto r = [&](std::uint64_t off) { return binary64(off); };
    const auto w = [&](std::uint64_t& off, Number value) { off = to_binary64(value); };
    const auto emit = [&](ProjectileAllocation allocation, std::uint64_t x, std::uint64_t y, std::uint32_t count,
                          std::uint64_t spacing, std::uint64_t speed, std::uint64_t angle, std::uint32_t absolute,
                          LaunchPattern pattern) {
        emit_projectiles(projectiles, {allocation, x, y, count, spacing, speed, angle, absolute, pattern},
                         player_x, player_y, parameters, random, precision);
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
                parameters.reals[0] = 0;
                enemy.animation = 3;
                enemy.animationTicks = 0;
                enemy.animationFrame = 0;
            }
            return;
        }
        if (enemy.parameters.counters[0] != 1 || parameters.difficulty > 3) return;
        const auto d = parameters.difficulty;
        const std::uint32_t threshold = d == 0 ? 50 : d == 1 ? 65 : d == 2 ? 60 : 70;
        bool reset = false;
        if (signedWord(enemy.age) <= threshold) {
            parameters.integers[0] = threshold - enemy.age;
            parameters.integers[1] = parameters.integers[0] + 40;
            for (unsigned ring = 0; ring <= 1; ++ring) {
                const bool flip = enemy.parameters.counters[1] != 0;
                if (d <= 1) {
                    const auto angle = parameters.reals[2];
                    auto value = trig::sine(parameters.reals[1]);
                    const auto y = to_binary64(
                        add(multiply(value, binary64(parameters.reals[0]), bits), r(enemy.position.y), bits));
                    value = trig::cosine(parameters.reals[1]);
                    const auto x = to_binary64(
                        add(multiply(value, binary64(parameters.reals[0]), bits), r(enemy.position.x), bits));
                    emit({10, 2,
                          flip ? std::array<std::uint32_t, 3>{{0, 255, 96}}
                               : std::array<std::uint32_t, 3>{{255, 96, 0}},
                          d == 1 && !flip ? 1u : 0u, 255, 1, 41},
                         x, y, 1, 0, fp::bits(d ? 1.7 : 1.1), angle, 1, LaunchPattern::Ramp);
                    parameters.reals[1] =
                        to_binary64(flip ? subtract(binary64(parameters.reals[1]), c(d ? 0.122 : 0.1586), bits)
                                         : add(binary64(parameters.reals[1]), c(d ? 0.122 : 0.1586), bits));
                    parameters.reals[2] = to_binary64(subtract(binary64(parameters.reals[2]),
                                                               c(flip ? 0.2
                                                                 : d  ? 0.112
                                                                      : 0.1456),
                                                               bits));
                    parameters.reals[0] = to_binary64(add(binary64(parameters.reals[0]), c(d ? 0.8 : 1.04), bits));
                } else {
                    for (unsigned side = 0; side < 2; ++side) {
                        const auto angle = side ? to_binary64(add(binary64(parameters.reals[2]),
                                                                  binary64(parameters.reals[3]), bits))
                                                : parameters.reals[2];
                        const auto y = to_binary64(add(c(-10.0), binary64(parameters.reals[0]), bits));
                        const auto value = multiply(trig::cosine(parameters.reals[1]), c(64.0), bits);
                        const auto x = to_binary64(side ? subtract(r(enemy.position.x), value, bits)
                                                        : add(value, r(enemy.position.x), bits));
                        const auto color = flip ? (side ? std::array<std::uint32_t, 3>{{0, 0, 255}}
                                                        : std::array<std::uint32_t, 3>{{255, 255, 0}})
                                                : (side ? std::array<std::uint32_t, 3>{{0, 255, 0}}
                                                        : std::array<std::uint32_t, 3>{{255, 0, 0}});
                        emit({10, 2, color, 1, 255, 1, 41}, x, y, 1, 0, fp::bits(2.0), angle, 1, LaunchPattern::Ramp);
                    }
                    parameters.reals[0] = to_binary64(add(binary64(parameters.reals[0]), c(2.45), bits));
                    parameters.reals[1] = to_binary64(add(binary64(parameters.reals[1]), c(0.122), bits));
                    parameters.reals[2] = to_binary64(subtract(binary64(parameters.reals[2]), c(0.15), bits));
                    parameters.reals[3] = to_binary64(add(binary64(parameters.reals[3]), c(0.04), bits));
                }
            }
            if (enemy.age == threshold) enemy.animation = 0;
        }
        if (enemy.age == (d == 0 ? 160u : d == 1 ? 100u : 110u)) {
            reset = true;
            if (d <= 1) parameters.reals[1] = to_binary64(add(binary64(parameters.reals[1]), c(1.21), bits));
        }
        if (reset) {
            enemy.parameters.counters[0] = 0;
            enemy.age = 0;
            enemy.parameters.counters[1] = 1u - enemy.parameters.counters[1];
            w(enemy.parameters.values[0],
              add(random.real_number(fp::bits(120.0), precision), c(132.0), bits));
            const auto y =
                signedWord(parameters.difficulty) <= 1
                    ? fp::bits(180.0)
                    : to_binary64(add(random.real_number(fp::bits(40.0), precision), c(100.0), bits));
            enemy.parameters.values[1] = y;
        }
        return;
    }
    if (behavior == EnemyBehavior::WhirlpoolOrbit) {
        w(enemy.position.x, add(multiply(trig::cosine(enemy.parameters.values[0]), c(50.0), bits), c(192.0), bits));
        w(enemy.parameters.values[0], add(r(enemy.parameters.values[0]), c(0.017), bits));
        if (signedRemainder(enemy.age, parameters.integers[1]) == 0) {
            auto angle = to_binary64(multiply(random.real_number(fp::bits(314.0), precision), c(0.01), bits));
            for (std::uint32_t i = 0; i < spectrum.size(); ++i) {
                parameters.integers[0] = i;
                const auto& color = spectrum[(i + enemy.parameters.counters[3]) % spectrum.size()];
                const auto speed = parameters.reals[3];
                const auto spacing =
                    enemy.parameters.counters[6]
                        ? to_binary64(divide(c(angle::twoPi), integer(enemy.parameters.counters[6]), bits))
                        : fp::infinity;
                const auto n = enemy.parameters.counters[6];
                emit({0, 0, color, 0, 255, 0, 41}, enemy.position.x, enemy.position.y, n, spacing, speed, angle, 1,
                     LaunchPattern::SpiralPulse);
                angle = to_binary64(
                    subtract(binary64(angle),
                             multiply(integer(parameters.integers[2]), binary64(parameters.reals[4]), bits), bits));
            }
            enemy.parameters.counters[3] = enemy.parameters.counters[3] + 1u;
            parameters.integers[2] = 0u - parameters.integers[2];
        }
        if (signedRemainder(enemy.age, enemy.parameters.counters[4]) == 99) {
            enemy.parameters.counters[5] = enemy.parameters.counters[5] + 1u;
            for (std::uint32_t i = 0; i <= 11; ++i) {
                const auto angle =
                    to_binary64(multiply(integer(i + enemy.parameters.counters[5]), c(0.5235987755983), bits));
                emit({1, 0, spectrum[i], 2, 255, 1, 41}, enemy.position.x, enemy.position.y, 1, 0,
                     fp::bits(1.8), angle, 0, LaunchPattern::Straight);
                if (signedWord(parameters.difficulty) >= 2) {
                    const auto second =
                        to_binary64(multiply(integer(i + enemy.parameters.counters[5]), c(0.5235987755983), bits));
                    emit({1, 0, spectrum[i], 2, 255, 1, 41}, enemy.position.x, enemy.position.y, 1, 0,
                         fp::bits(2.5), second, 0, LaunchPattern::Straight);
                }
            }
        }
        return;
    }
    const auto effect = [&](std::uint32_t red, std::uint32_t green, std::uint32_t blue) {
        const auto y = enemy.position.y, x = enemy.position.x;
        const auto color = packedColor(red, green, blue);
        allocate_effect(effects, projectiles.sounds, {12, color, x, y});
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
            const bool easy = parameters.difficulty == 0;
            for (unsigned side = 0; side < (easy ? 1u : 2u); ++side) {
                const bool first = !easy && side == 0;
                const auto slot =
                    allocate_projectile(projectiles, {9, 0,
                                                      first ? std::array<std::uint32_t, 3>{{0, 255, 96}}
                                                            : std::array<std::uint32_t, 3>{{0, 96, 255}},
                                                      2, 255, 1, 41});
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
              multiply(random.real_number(fp::bits(6283.0), precision), c(0.001), bits));
            destination.setX(to_binary64(integer(fp::real(destination.x()) < 192. ? 242 : 142)));
            destination.setX(
                to_binary64(add(add(random.real_number(fp::bits(20.0), precision), c(-10.0), bits),
                                binary64(destination.x()), bits)));
            destination.setY(
                to_binary64(add(random.real_number(fp::bits(40.0), precision), c(120.0), bits)));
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
                            const auto slot =
                                allocate_projectile(projectiles, {1, 1, {{255, 128, 0}}, 0, 255, 1, 41});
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
            to_binary64(multiply(random.real_number(fp::bits(6283.0), precision), c(0.001), bits));
        const auto radius = to_binary64(random.real_number(fp::bits(64.0), precision));
        const auto firing =
            to_binary64(add(multiply(random.real_number(fp::bits(280.0), precision), c(0.001), bits),
                            c(1.4307963267949), bits));
        const auto base = to_binary64(subtract(r(enemy.position.y), c(8.0), bits));
        const auto y = to_binary64(add(multiply(trig::sine(angle), binary64(radius), bits), binary64(base), bits));
        const auto x =
            to_binary64(add(multiply(trig::cosine(angle), binary64(radius), bits), r(enemy.position.x), bits));
        emit({4, 2, {{0, 255, 255}}, 0, 255, 1, 41}, x, y, 1, 0, fp::bits(1.1), firing, 1, LaunchPattern::Straight);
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
        const auto slot = allocate_projectile(
            projectiles,
            {4, 0, second ? std::array<std::uint32_t, 3>{{0, 255, 96}} : std::array<std::uint32_t, 3>{{0, 96, 255}},
             0, 255, 1, 41});
        if (slot == -1) return;
        auto& bullet = projectiles.bullets[slot];
        bullet.behavior = ProjectileBehavior::BubbleSeed;
        bullet.counters[0] = 0;
        bullet.values[0] = to_binary64(multiply(r(enemy.parameters.values[0]), c(4.0), bits));
        bullet.values[1] = fp::bits(second ? -0.97 : -0.72);
        bullet.values[2] = to_binary64(
            add(multiply(random.real_number(fp::bits(20.0), precision), c(0.01), bits), c(-0.1), bits));
        bullet.values[3] = to_binary64(
            add(multiply(random.real_number(fp::bits(second ? 300.0 : 200.0), precision), c(0.001), bits),
                c(second ? 1.1 : 0.9), bits));
        bullet.values[4] = fp::bits(0.0065);
        bullet.position.x = to_binary64(add(multiply(trig::sine(bullet.values[0]), c(190.0), bits), c(192.0), bits));
        bullet.position.y = to_binary64(
            subtract(c(456.0), multiply(random.real_number(fp::bits(240.0), precision), c(0.1), bits), bits));
        return;
    }
    if (behavior == EnemyBehavior::NarutoWhirlpool) {
        if (enemy.age == 40) {
            const auto angle =
                to_binary64(multiply(random.real_number(fp::bits(314.0), precision), c(0.01), bits));
            const bool easy = parameters.difficulty == 0;
            emit({1, 0, {{0, 255, 255}}, 0, 255, 1, 41}, enemy.position.x, enemy.position.y, easy ? 6 : 8,
                 fp::bits(easy ? 1.0471975511966 : angle::quarterPi), fp::bits(1.5), angle, 1, LaunchPattern::BubbleOrbit);
            enemy.animation = 3;
            enemy.animationTicks = 0;
            enemy.animationFrame = 0;
        }
        if (signedWord(parameters.difficulty) >= 2 && signedWord(enemy.age) >= 680) {
            if (enemy.age == 680) effect(255, 0, 0);
            if (signedRemainder(enemy.age, 180) == 179) {
                const auto angle =
                    to_binary64(multiply(random.real_number(fp::bits(314.0), precision), c(0.01), bits));
                for (std::uint32_t i = 0; i <= 3; ++i) {
                    parameters.integers[1] = i;
                    const auto spacing =
                        enemy.parameters.counters[0]
                            ? to_binary64(divide(c(angle::twoPi), integer(enemy.parameters.counters[0]), bits))
                            : fp::infinity;
                    emit({11, 0, {{255, 0, 0}}, 2, 255, 1, 41}, enemy.position.x, enemy.position.y,
                         enemy.parameters.counters[0], spacing, fp::bits(3.0), angle, 1, LaunchPattern::NarutoWhirlpool);
                }
            }
        }
        parameters.reals[0] = to_binary64(add(binary64(parameters.reals[0]), c(0.0001), bits));
        return;
    }
    if (behavior != EnemyBehavior::SecondBossEntrance) THKKD_THROW((std::out_of_range("Stage2 boss enemy not implemented")));
    enemy.position.x =
        to_binary64(add(multiply(trig::cosine(enemy.parameters.values[0]), c(50.0), bits), c(192.0), bits));
    enemy.parameters.values[0] = to_binary64(add(binary64(enemy.parameters.values[0]), c(0.017), bits));
    enemy.position.y = easeToward(enemy.position.y, fp::bits(80.0), fp::bits(10.0), bits);
    if (enemy.parameters.counters[0] != 1 || signedRemainder(enemy.age, parameters.integers[1])) return;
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
    for (std::uint32_t ring = 0; signedWord(ring) <= signedWord(parameters.integers[2]); ++ring) {
        parameters.integers[0] = ring;
        for (std::uint32_t color = 0; color <= 11; ++color) {
            const auto angle = to_binary64(add(multiply(integer(color), c(0.5235987755983), bits),
                                               binary64(enemy.parameters.values[1]), bits));
            ProjectileEmission input{{11, 0, colors[color], 2, 255, 0, 41},
                                     enemy.position.x,
                                     enemy.position.y,
                                     1,
                                     0,
                                     parameters.reals[3],
                                     angle,
                                     1,
                                     LaunchPattern::Ammonite};
            emit_projectiles(projectiles, input, player_x, player_y, parameters, random, precision);
        }
    }
    enemy.parameters.values[1] =
        to_binary64(add(binary64(enemy.parameters.values[1]), binary64(parameters.reals[2]), bits));
}
}
