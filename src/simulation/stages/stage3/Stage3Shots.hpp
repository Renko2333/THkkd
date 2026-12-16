#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FloorToInt32.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"

namespace kaikeidou::stages::stage3::shots {

inline void midboss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    const auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto bits = battleBits;
    auto& b = projectiles.bullets[index];
    const auto c = [](double a) { return binary64(fp::bits(a)); };
    const auto move = [&]() {
        b.position.x = to_binary64(add(binary64(b.position.x), binary64(b.values[0]), bits));
        b.position.y = to_binary64(add(binary64(b.position.y), binary64(b.values[1]), bits));
    };
    const auto bounce = [&](double low, double high) {
        const auto x = fp::real(b.position.x);
        if (x < low) {
            b.values[0] = to_binary64(multiply(binary64(b.values[0]), c(-1.0), bits));
            b.position.x = fp::bits(low);
        } else if (x > high) {
            b.values[0] = to_binary64(multiply(binary64(b.values[0]), c(-1.0), bits));
            b.position.x = fp::bits(high);
        }
    };
    if (behavior == ProjectileBehavior::LadleRing || behavior == ProjectileBehavior::LadleFork) {
        move();
        b.values[1] = to_binary64(
            add(binary64(b.values[1]), c(behavior == ProjectileBehavior::LadleRing ? 0.09 : 0.06), bits));
        bounce(behavior == ProjectileBehavior::LadleRing ? 14.0 : 12.0,
               behavior == ProjectileBehavior::LadleRing ? 370.0 : 372.0);
        if (b.age == 80) {
            for (std::uint32_t i = 0;
                 signedWord(i) <= signedWord(stage.integers[behavior == ProjectileBehavior::LadleRing ? 0 : 1]);
                 ++i) {
                const auto slot = allocate_projectile(
                    projectiles,
                    {behavior == ProjectileBehavior::LadleRing ? BulletKind::Round : BulletKind::Pellet, 0,
                     b.counters[0] ? std::array<std::uint32_t, 3>{{255, 0, 0}}
                                   : std::array<std::uint32_t, 3>{{0, 255, 0}},
                     0, 255, 0});
                if (slot == -1) continue;
                auto& child = projectiles.bullets[slot];
                child.behavior = behavior == ProjectileBehavior::LadleRing ? ProjectileBehavior::LadleFork
                                                                           : ProjectileBehavior::LadleSpray;
                std::uint64_t angle;
                if (behavior == ProjectileBehavior::LadleRing)
                    angle = final_projectile_degrees(
                        to_binary64(random.real_number(fp::bits(359.0), battlePrecision)), bits);
                else {
                    const auto base = to_binary64(subtract(trig::atan2(b.values[1], b.values[0]), c(0.4), bits));
                    angle = to_binary64(
                        add(multiply(random.real_number(fp::bits(80.0), battlePrecision), c(0.01), bits),
                            binary64(base), bits));
                }
                const auto speed =
                    to_binary64(multiply(random.real_number(fp::bits(200.0), battlePrecision), c(0.01), bits));
                child.values[0] = to_binary64(multiply(trig::cosine(angle), binary64(speed), bits));
                child.values[1] =
                    to_binary64(subtract(multiply(trig::sine(angle), binary64(speed), bits),
                                         c(behavior == ProjectileBehavior::LadleRing ? 1.0 : 2.0), bits));
                if (behavior == ProjectileBehavior::LadleFork) child.values[2] = fp::bits(0.06);
                child.position.x = b.position.x;
                child.position.y = b.position.y;
                if (behavior == ProjectileBehavior::LadleRing) child.counters[0] = b.counters[0];
            }
            b.phase = BulletPhase::Free;
        }
        return;
    }
    if (behavior == ProjectileBehavior::LadleSpray) {
        move();
        b.values[1] = to_binary64(add(binary64(b.values[1]), binary64(b.values[2]), bits));
        b.values[2] = to_binary64(multiply(binary64(b.values[2]), c(0.986), bits));
        bounce(8.0, 376.0);
        if (fp::real(b.position.y) > 468.0) b.phase = BulletPhase::Free;
        return;
    }
    const auto age = signedWord(b.age);
    if (behavior == ProjectileBehavior::LadleWait) {
        if (age <= 9) {
            move();
            return;
        }
        if (age <= 29) {
            b.position.x =
                to_binary64(add(multiply(trig::cosine(b.values[4]), c(64.0), bits), binary64(b.values[2]), bits));
            b.position.y =
                to_binary64(add(multiply(trig::sine(b.values[4]), c(64.0), bits), binary64(b.values[3]), bits));
            b.values[4] = to_binary64(add(binary64(b.values[4]), c(0.314), bits));
            return;
        }
        if (age <= signedWord(b.counters[0])) {
            if (age == 30) {
                final_projectile_recolor(projectiles, index, 0, 255, 255);
                b.blend = 2;
                b.kind = BulletKind::Pearl;
                const auto angle = final_projectile_degrees(
                    to_binary64(random.real_number(fp::bits(359.0), battlePrecision)), bits);
                const auto distance =
                    to_binary64(multiply(random.real_number(fp::bits(580.0), battlePrecision), c(0.1), bits));
                b.position.x = to_binary64(
                    add(multiply(trig::cosine(angle), binary64(distance), bits), binary64(b.values[2]), bits));
                b.position.y = to_binary64(
                    add(multiply(trig::sine(angle), binary64(distance), bits), binary64(b.values[3]), bits));
            } else if (b.age == b.counters[0]) {
                const bool low = signedWord(stage.difficulty) <= 2;
                const auto offset = to_binary64(add(
                    multiply(random.real_number(fp::bits(260.0), battlePrecision), c(0.01), bits), c(-1.3), bits));
                const auto dx = to_binary64(subtract(binary64(playerX), binary64(b.position.x), bits)),
                           dy = to_binary64(subtract(binary64(playerY), binary64(b.position.y), bits));
                b.values[5] = to_binary64(add(trig::atan2(dy, dx), binary64(offset), bits));
                const auto base = to_binary64(
                    add(multiply(random.real_number(fp::bits(low ? 100.0 : 230.0), battlePrecision), c(0.01), bits),
                        c(1.2), bits));
                b.values[6] = to_binary64(multiply(
                    subtract(binary64(base), multiply(binary64(magnitudeBits(offset)), c(0.25), bits), bits),
                    c(low ? 1.1 : 0.7), bits));
            }
            const auto angle =
                final_projectile_degrees(to_binary64(random.real_number(fp::bits(359.0), battlePrecision)), bits);
            b.position.x =
                to_binary64(add(multiply(trig::cosine(angle), c(1.5), bits), binary64(b.position.x), bits));
            b.position.y =
                to_binary64(add(multiply(trig::sine(angle), c(1.5), bits), binary64(b.position.y), bits));
            return;
        }
        b.position.x = to_binary64(
            add(multiply(trig::cosine(b.values[5]), binary64(b.values[6]), bits), binary64(b.position.x), bits));
        b.position.y = to_binary64(
            add(multiply(trig::sine(b.values[5]), binary64(b.values[6]), bits), binary64(b.position.y), bits));
        const auto x = fp::real(b.position.x), y = fp::real(b.position.y);
        if (x < -16. || y < -16. || x > 400. || y > 464.) b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::LadleRelease) {
        if (age < 0) return;
        if (age == 0) {
            const auto dx = to_binary64(subtract(binary64(playerX), binary64(b.position.x), bits)),
                       dy = to_binary64(subtract(binary64(playerY), binary64(b.position.y), bits));
            const auto angle = to_binary64(trig::atan2(dy, dx));
            b.velocity.x = to_binary64(multiply(trig::cosine(angle), binary64(b.values[2]), bits));
            b.velocity.y = to_binary64(multiply(trig::sine(angle), binary64(b.values[2]), bits));
            projectiles.sounds.raise(SoundCue::Shot);
        }
        b.position.x =
            to_binary64(add(multiply(add(integer(1), binary64(b.values[0]), bits), binary64(b.velocity.x), bits),
                            binary64(b.position.x), bits));
        b.position.y =
            to_binary64(add(multiply(add(integer(1), binary64(b.values[0]), bits), binary64(b.velocity.y), bits),
                            binary64(b.position.y), bits));
        b.values[0] = to_binary64(multiply(binary64(b.values[0]), binary64(b.values[1]), bits));
        const auto x = fp::real(b.position.x), y = fp::real(b.position.y);
        if (y > 480. || x < -32. || x > 416. || y < -32.) b.phase = BulletPhase::Free;
        return;
    }
}

inline void earlyBoss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    const auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto bits = battleBits;
    auto& b = projectiles.bullets[index];
    const auto c = [](double a) { return binary64(fp::bits(a)); };
    if (behavior == ProjectileBehavior::SwallowFirstFan) {
        b.position.x = to_binary64(
            add(multiply(binary64(b.velocity.x), binary64(b.values[0]), bits), binary64(b.position.x), bits));
        b.position.y = to_binary64(
            add(multiply(binary64(b.velocity.y), binary64(b.values[0]), bits), binary64(b.position.y), bits));
        b.values[0] = to_binary64(add(binary64(b.values[0]), binary64(b.values[1]), bits));
        if (signedWord(stage.difficulty) >= 2) {
            if (b.age == 40)
                b.values[1] = to_binary64(multiply(binary64(b.values[1]), c(-0.8), bits));
            else if (signedWord(b.age) >= 90)
                b.values[1] = to_binary64(multiply(binary64(b.values[1]), c(0.99), bits));
        }
    } else if (behavior == ProjectileBehavior::SwallowSecondFan) {
        b.position.x = to_binary64(add(binary64(b.position.x), binary64(b.velocity.x), bits));
        b.position.y = to_binary64(add(binary64(b.position.y), binary64(b.velocity.y), bits));
    } else if (behavior == ProjectileBehavior::SwallowThirdFan) {
        b.position.y = to_binary64(add(binary64(b.position.y), binary64(b.velocity.y), bits));
        b.velocity.y = to_binary64(add(binary64(b.velocity.y), binary64(b.values[0]), bits));
        b.values[0] = to_binary64(multiply(binary64(b.values[0]), c(0.97), bits));
    }
    if (!signedRemainder(b.age, stage.integers[2])) {
        ProjectileEmission in{{BulletKind::Petal, 2, {{128, 128, 128}}, 0, 255, 1},
                              b.position.x,
                              b.position.y,
                              2,
                              fp::bits(angle::pi),
                              stage.reals[0],
                              behavior == ProjectileBehavior::SwallowThirdFan ? fp::bits(angle::halfPi)
                                                                              : b.values[2],
                              1,
                              LaunchPattern::Ramp};
        emit_projectiles(projectiles, in, playerX, playerY, stage, random, battlePrecision);
    }
    const auto x = fp::real(b.position.x), y = fp::real(b.position.y);
    if (behavior == ProjectileBehavior::SwallowFirstFan) {
        if (y > 704. || x < -256. || x > 640. || y < -256.) b.phase = BulletPhase::Free;
    } else if (behavior == ProjectileBehavior::SwallowSecondFan) {
        if (x < -128. || x > 512.) b.phase = BulletPhase::Free;
    } else if (y > 480.)
        b.phase = BulletPhase::Free;
}

inline void finalBoss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    const auto r = [&](std::int64_t n) { return stage.reals[static_cast<std::size_t>(n)]; };
    const auto emit = [&](BulletKind kind, std::int32_t group, std::array<std::uint32_t, 3> color,
                          std::uint64_t speed, std::uint64_t angle, std::uint32_t absolute, std::uint32_t delayed) {
        emit_projectiles(projectiles,
                         {{kind, group, color, 0, 255, delayed},
                          b.position.x,
                          b.position.y,
                          1,
                          0,
                          speed,
                          angle,
                          absolute,
                          LaunchPattern::Straight},
                         playerX, playerY, stage, random, battlePrecision);
    };
    if (behavior == ProjectileBehavior::SwallowForecast || behavior == ProjectileBehavior::RandomBend) {
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
        if (behavior == ProjectileBehavior::SwallowForecast) {
            if (b.age == 80) {
                const auto base = m.store(m.sub(
                    m.add(m.mul(trig::sine(r(0)), m.constant(0.45)), m.constant(angle::halfPi)), m.constant(0.2)));
                const auto angle = m.store(m.add(
                    m.mul(random.real_number(fp::bits(400.0), battlePrecision), m.constant(0.001)), m.load(base)));
                emit(BulletKind::Rice, 0, {{0, 255, 255}}, r(2), angle, 1, 0);
                b.phase = BulletPhase::Free;
            }
            return;
        }
        const auto y = fp::real(b.position.y);
        if (y < -12. || y > 460.) {
            b.phase = BulletPhase::Free;
            return;
        }
        const auto lower = m.add(m.sub(m.constant(192.0), m.load(r(1))), m.integer(b.counters[0]));
        const auto upper = m.add(m.add(m.constant(192.0), m.load(r(1))), m.integer(b.counters[0]));
        if (compare(lower, m.load(b.position.x)) > 0 || compare(upper, m.load(b.position.x)) < 0) {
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
            const auto color = colors[random.integer_bits(11, battlePrecision, true)];
            const auto speed = m.store(m.add(
                m.mul(random.real_number(fp::bits(300.0), battlePrecision), m.constant(0.001)), m.integer(1)));
            emit(BulletKind::InsetPellet, 3, color, speed, 0, 0, 1);
            b.phase = BulletPhase::Free;
        }
        return;
    }
    if (behavior == ProjectileBehavior::ShortTrail || behavior == ProjectileBehavior::LongTrail) {
        const auto age = b.age;
        auto segment = signedWord(floor_to_int32(m.store(m.div(m.integer(age), m.constant(5.0)))));
        const auto position =
            m.store(m.add(m.integer(static_cast<std::uint32_t>(signedWord(age) % 5)), m.load(b.values[0])));
        std::int64_t next = segment + 1;
        if (behavior == ProjectileBehavior::LongTrail) {
            if (segment == 3)
                next = 7;
            else if (segment > 3) {
                segment += 3;
                next = segment + 1;
            }
        }
        const auto lerp = [&](std::int64_t start) {
            return m.store(
                m.add(m.mul(m.div(m.sub(m.load(r(start + next)), m.load(r(start + segment))), m.constant(5.0)),
                            m.load(position)),
                      m.load(r(start + segment))));
        };
        b.position.x = lerp(10);
        b.position.y = lerp(20);
        const auto dx = m.store(m.sub(m.load(r(10 + next)), m.load(r(10 + segment))));
        const auto dy = m.store(m.sub(m.load(r(20 + next)), m.load(r(20 + segment))));
        b.angle = m.store(trig::atan2(dy, dx));
        if (b.age == 29) b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::Storm) {
        const bool low = signedWord(stage.difficulty) <= 1;
        const auto angle = [&]() {
            if (low) return r(0);
            const auto a = m.mul(m.integer(b.counters[0]), m.load(r(0)));
            return m.store(m.add(a, a));
        };
        auto base = m.store(m.add(m.constant(192.0), m.load(r(2))));
        const auto cosine = trig::cosine(angle());
        auto center = m.store(m.add(m.mul(m.mul(m.integer(b.counters[0]), m.load(r(1))), cosine), m.load(base)));
        const auto outer_cosine = trig::cosine(m.store(m.add(m.load(b.values[0]), m.load(r(10)))));
        b.position.x =
            m.store(m.add(m.mul(m.add(m.load(b.values[1]), m.load(r(12))), outer_cosine), m.load(center)));
        base = m.store(m.add(m.constant(224.0), m.load(r(3))));
        const auto sine = trig::sine(angle());
        auto radius = m.mul(m.integer(b.counters[0]), m.load(r(1)));
        if (low) radius = m.mul(radius, m.constant(0.0001));
        center = m.store(m.add(m.mul(radius, sine), m.load(base)));
        const auto outer_sine = trig::sine(m.store(m.add(m.load(b.values[0]), m.load(r(10)))));
        b.position.y = m.store(m.add(m.mul(m.add(m.load(b.values[1]), m.load(r(12))), outer_sine), m.load(center)));
        return;
    }
    if (behavior == ProjectileBehavior::Biwa) {
        const auto first = m.store(m.add(m.mul(trig::sine(b.values[0]), m.load(b.values[5])), m.load(b.values[4])));
        const auto second = trig::sine(b.values[2]);
        b.position.y = m.store(m.add(m.add(m.mul(second, m.load(b.values[5])), m.load(first)), m.load(r(0))));
        b.values[0] = m.store(m.add(m.load(b.values[0]), m.load(b.values[1])));
        b.values[2] = m.store(m.add(m.load(b.values[2]), m.load(b.values[3])));
        return;
    }
}
}
