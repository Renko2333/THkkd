#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/stages/stage4/Palette.hpp"

namespace kaikeidou::stages::stage4::shots {

inline void opening(BattleWorld& world, std::uint32_t index) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
    b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
    const auto age = signedWord(b.age);
    if (age >= 60 && age <= 86) {
        if (b.age == 60) final_projectile_recolor(projectiles, index, 255, 0, 0);
        const auto dx = m.store(m.sub(m.load(playerX), m.load(b.position.x))),
                   dy = m.store(m.sub(m.load(playerY), m.load(b.position.y)));
        const auto angle = m.store(trig::atan2(dy, dx));
        const auto cosine = trig::cosine(angle);
        b.velocity.x = m.store(m.add(m.mul(cosine, m.load(stage.reals[0])), m.load(b.velocity.x)));
        const auto sine = trig::sine(angle);
        b.velocity.y = m.store(m.add(m.mul(sine, m.constant(0.12)), m.load(b.velocity.y)));
    } else if (age >= 87 && age <= 130) {
        b.velocity.x = m.store(m.mul(m.load(b.velocity.x), m.constant(0.99)));
        b.velocity.y = m.store(m.mul(m.load(b.velocity.y), m.constant(0.99)));
    }
    const auto x = fp::real(b.position.x), y = fp::real(b.position.y);
    if (y > 480. || x < -32. || x > 416. || y < -64.) b.phase = BulletPhase::Free;
}

inline void midboss(BattleWorld& world, std::uint32_t index) {
    auto& projectiles = world.projectiles;
    auto& stage = world.stage;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
    b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
    const auto y = fp::real(b.position.y);
    if (y > 464. || y < -16.) b.phase = BulletPhase::Free;
    b.contactDisabled = stage.integers[3] != b.counters[0];
}

inline void earlyBoss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    if (behavior == ProjectileBehavior::MirageVolley) {
        const auto cx = trig::cosine(b.values[0]);
        b.position.x = m.store(m.add(m.mul(cx, m.load(b.values[2])), m.constant(192.0)));
        const auto sy = trig::sine(b.values[0]);
        b.position.y = m.store(m.add(m.mul(sy, m.load(b.values[2])), m.constant(224.0)));
        b.values[0] = m.store(m.add(m.load(b.values[0]), m.load(b.values[1])));
        b.values[2] = m.store(m.add(m.load(b.values[2]), m.load(b.values[3])));
        if (fp::real(b.values[2]) > 330.) b.phase = BulletPhase::Free;
        b.contactDisabled = stage.integers[3] != b.counters[0];
        return;
    }
    if (behavior == ProjectileBehavior::MirageSeed) {
        const auto reset = [&](std::uint32_t state) {
            b.counters[2] = state;
            b.age = 0;
            b.values[1] = 0;
        };
        switch (b.counters[2]) {
        case 0xfffffffeu:
            if (b.age == 60) reset(3);
            return;
        case 0xffffffffu:
            if (b.age == 60) reset(1);
            return;
        case 0:
            b.values[1] = m.store(m.mul(m.load(b.values[1]), m.constant(0.95)));
            if (b.age == 60) {
                reset(1);
                if (signedWord(stage.difficulty) >= 2)
                    b.values[3] = m.store(m.mul(m.load(b.values[3]), m.constant(-1.0)));
            }
            break;
        case 1:
            b.position.y = b.values[2];
            b.values[2] = m.store(m.add(m.load(b.values[2]), m.constant(1.0)));
            b.values[1] = m.store(m.add(m.load(b.values[1]), m.load(stage.reals[3])));
            if (fp::real(b.values[2]) >= 404.) {
                b.counters[2] = 2;
                b.age = 0;
            }
            break;
        case 2:
            b.values[1] = m.store(m.mul(m.load(b.values[1]), m.constant(0.95)));
            if (b.age == 60) reset(3);
            break;
        case 3:
            b.position.y = b.values[2];
            b.values[2] = m.store(m.sub(m.load(b.values[2]), m.constant(1.0)));
            b.values[1] = m.store(m.add(m.load(b.values[1]), m.load(stage.reals[3])));
            if (fp::real(b.values[2]) <= 44.) {
                b.counters[2] = 0;
                b.age = 0;
            }
            break;
        default: break;
        }
        b.values[0] = m.store(m.add(m.load(b.values[0]), m.load(b.values[3])));
        if (signedRemainder(b.age, stage.integers[3])) return;
        const bool easy = signedWord(stage.difficulty) <= 1;
        const auto child = allocate_projectile(
            projectiles, {BulletKind::Core, 2, stage4::patternColor(stage, b.counters[1]), 0, 255, 1});
        if (child < 0) return;
        auto& c = projectiles.bullets[static_cast<std::size_t>(child)];
        const auto cosine = trig::cosine(b.values[0]);
        c.position.x =
            m.store(m.add(m.mul(cosine, m.load(b.values[1])), easy ? m.load(b.position.x) : m.constant(192.0)));
        const auto sine = trig::sine(b.values[0]);
        c.position.y = m.store(
            m.add(m.mul(m.mul(sine, m.load(b.values[1])), m.constant(easy ? 0.2 : 0.3)), m.load(b.position.y)));
        c.behavior = ProjectileBehavior::MirageImage;
        c.contactDisabled = 1;
        c.counters[0] = b.counters[0];
        c.counters[1] = b.counters[1];
        c.values[0] = easy ? b.position.x : fp::bits(192.0);
        c.values[1] = b.position.y;
        return;
    }
    const auto age = signedWord(b.age);
    if (age <= 179) return;
    if (age <= 239) {
        if (b.age == 180) {
            b.contactDisabled = 0;
            std::uint64_t angle = 0;
            bool angled = false;
            if (b.counters[0] == 0) {
                const auto dx = m.store(m.sub(m.load(playerX), m.load(b.values[0]))),
                           dy = m.store(m.sub(m.load(playerY), m.load(b.values[1])));
                angle = m.store(m.add(trig::atan2(dy, dx), m.load(stage.reals[1])));
                stage.reals[1] = m.store(m.add(m.load(stage.reals[1]), m.constant(angle::halfPi)));
                angled = true;
            } else if (b.counters[0] == 2) {
                angle = m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
                angled = true;
            }
            if (angled) {
                const auto cosine = trig::cosine(angle);
                b.velocity.x = m.store(m.mul(cosine, m.load(stage.reals[2])));
                const auto sine = trig::sine(angle);
                b.velocity.y = m.store(m.mul(sine, m.load(stage.reals[2])));
            } else if (b.counters[0] == 1) {
                const auto cosine = trig::cosine(stage.reals[0]);
                b.velocity.x = m.store(m.mul(cosine, m.add(m.load(stage.reals[2]), m.constant(0.4))));
                const auto sine = trig::sine(stage.reals[0]);
                b.velocity.y = m.store(m.mul(sine, m.add(m.load(stage.reals[2]), m.constant(0.4))));
                stage.reals[0] = m.store(m.sub(m.load(stage.reals[0]), m.constant(3.2415926535898003)));
            }
        }
        b.position.x = m.store(m.add(m.div(m.mul(m.integer(b.age - 180u), m.load(b.velocity.x)), m.constant(60.0)),
                                     m.load(b.position.x)));
        b.position.y = m.store(m.add(m.div(m.mul(m.integer(b.age - 180u), m.load(b.velocity.y)), m.constant(60.0)),
                                     m.load(b.position.y)));
        return;
    }
    b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
    b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
    const auto x = fp::real(b.position.x), y = fp::real(b.position.y);
    if (y > 456. || x < -8. || x > 392. || y < -8.) b.phase = BulletPhase::Free;
}

inline void finalBoss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];

    const auto age = [&]() { return signedWord(b.age); };
    const auto colors = [&]() { return stage4::patternColor(stage, b.counters[1]); };
    const auto emit = [&](BulletKind kind, std::int32_t group, std::array<std::uint32_t, 3> color,
                          std::uint32_t blend, std::uint64_t x, std::uint64_t y, std::uint32_t count,
                          std::uint64_t spacing, std::uint64_t speed, std::uint64_t angle, std::uint32_t absolute,
                          LaunchPattern pattern, std::uint32_t delayed) {
        emit_projectiles(
            projectiles,
            {{kind, group, color, blend, 255, delayed}, x, y, count, spacing, speed, angle, absolute, pattern},
            playerX, playerY, stage, random, battlePrecision);
    };
    if (behavior == ProjectileBehavior::SensoryEmitter) {
        if (!signedRemainder(b.age, stage.integers[3])) {
            const auto color = colors();
            const auto child = allocate_projectile(projectiles, {BulletKind::Core, 3, color, 0, 255, 1});
            if (child != -1) {
                auto& c = projectiles.bullets[child];
                c.position.x = b.position.x;
                c.position.y = b.position.y;
                c.behavior = ProjectileBehavior::SensorySpiral;
                c.contactDisabled = 0;
                const auto dx = m.store(m.sub(m.load(c.position.x), m.constant(192.0)));
                const auto dy = m.store(m.sub(m.load(c.position.y), m.constant(224.0)));
                c.values[0] = m.store(trig::atan2(dy, dx));
                const auto square = m.store(m.add(m.mul(m.load(dx), m.load(dx)), m.mul(m.load(dy), m.load(dy))));
                c.values[1] = m.store(finite_square_root(square, m.precision));
                c.counters[1] = b.counters[1];
            }
        }
        const auto bounce = [&](std::uint64_t& position, std::uint64_t& velocity, double low, double high) {
            if (fp::real(position) < low) {
                velocity = m.store(m.mul(m.load(velocity), m.constant(-1.0)));
                position = m.store(m.add(m.load(position), m.constant(0.1)));
            } else if (fp::real(position) > high) {
                velocity = m.store(m.mul(m.load(velocity), m.constant(-1.0)));
                position = m.store(m.sub(m.load(position), m.constant(0.1)));
            }
        };
        if (b.counters[0] == 0) {
            b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
            b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
            if (fp::real(b.position.x) < -115.0)
                b.position.x = m.store(m.add(m.load(b.position.x), m.constant(614.0)));
            if (fp::real(b.position.y) < -85.0)
                b.position.y = m.store(m.add(m.load(b.position.y), m.constant(618.0)));
        } else if (b.counters[0] == 1) {
            b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
            b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
            bounce(b.position.x, b.velocity.x, -115.0, 499.0);
            bounce(b.position.y, b.velocity.y, -85.0, 533.0);
        } else {
            b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
            bounce(b.position.x, b.velocity.x, -115.0, 499.0);
        }
        return;
    }
    if (behavior == ProjectileBehavior::SensorySpiral) {
        const auto rotation = signedWord(b.counters[1]);
        if (rotation >= 0) {
            const auto cosine = trig::cosine(b.values[0]);
            b.position.x = m.store(m.add(m.mul(cosine, m.load(b.values[1])), m.constant(192.0)));
            const auto sine = trig::sine(b.values[0]);
            b.position.y = m.store(m.add(m.mul(sine, m.load(b.values[1])), m.constant(224.0)));
            const auto increment = stage.reals[rotation];
            b.values[0] = m.store(m.add(m.load(b.values[0]), m.load(increment)));
        } else {
            const auto cosine = m.store(trig::cosine(b.values[0]));
            const auto radius_x = trig::cosine(b.values[2]);
            b.position.x =
                m.store(m.add(m.mul(m.add(m.mul(radius_x, m.constant(32.0)), m.load(b.values[1])), m.load(cosine)),
                              m.constant(192.0)));
            const auto sine = m.store(trig::sine(b.values[0]));
            const auto radius_y = trig::cosine(b.values[2]);
            b.position.y =
                m.store(m.add(m.mul(m.add(m.mul(radius_y, m.constant(32.0)), m.load(b.values[1])), m.load(sine)),
                              m.constant(224.0)));
            const auto increment = m.load(stage.reals[-rotation - 1]);
            b.values[0] = m.store(m.add(m.add(increment, increment), m.load(b.values[0])));
            b.values[2] = m.store(m.add(m.load(b.values[2]), m.constant(0.015)));
        }
        if (b.age == 700) projectiles.bullets[index].clear(BulletClear::All);
        return;
    }
    if (behavior == ProjectileBehavior::DreamSeal || behavior == ProjectileBehavior::DreamSealHard) {
        b.position.x = easeToward(b.position.x, b.values[0], fp::bits(60.0), m.precision);
        b.position.y = easeToward(b.position.y, b.values[1], fp::bits(20.0), m.precision);
        if (signedWord(stage.frame) < 260) return;
        if (signedRemainder(b.age, 282) == 281) {
            const auto base = m.store(m.sub(m.load(b.values[2]), m.constant(80.0)));
            const auto value = random.real_number(fp::bits(160.0), battlePrecision);
            b.values[0] = m.store(m.add(value, m.load(base)));
            b.values[1] = m.store(m.add(random.real_number(fp::bits(40.0), battlePrecision), m.constant(80.0)));
        }
        if (signedRemainder(b.age, stage.integers[3])) return;
        const bool first = behavior == ProjectileBehavior::DreamSeal;
        const auto kind = first ? BulletKind::SmallCore : BulletKind::LargeCore;
        const auto pattern = first ? LaunchPattern::DreamShot : LaunchPattern::DreamShotHard;
        if (b.counters[0] == 0) {
            const auto angle =
                first ? 0
                      : m.store(m.add(m.mul(random.real_number(fp::bits(240.0), battlePrecision), m.constant(0.01)),
                                      m.constant(-1.2)));
            const auto speed = stage.reals[1];
            const auto spacing =
                m.store(m.mul(random.real_number(fp::bits(300.0), battlePrecision), m.constant(0.01)));
            const auto y = b.position.y, x = b.position.x;
            const auto color = colors();
            emit(kind, 1, color, 0, x, y, first ? 2u : 3u, spacing, speed, angle, 0, pattern, 0);
        } else if (b.counters[0] == 1) {
            const auto angle = stage.reals[2];
            const auto speed = first ? m.store(m.add(m.load(stage.reals[1]), m.constant(0.2))) : stage.reals[1];
            const auto y = b.position.y, x = b.position.x;
            const auto color = colors();
            emit(kind, 1, color, 0, x, y, first ? 5u : 6u, fp::bits(first ? 1.2566370614359201 : 1.0471975511966),
                 speed, angle, 1, pattern, 0);
            stage.reals[2] = m.store(m.add(m.load(stage.reals[2]), m.constant(0.111)));
        } else {
            const auto angle =
                m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
            const auto speed = stage.reals[1];
            const auto y = b.position.y, x = b.position.x;
            const auto color = colors();
            emit(kind, 1, color, 0, x, y, first ? 4u : 5u, fp::bits(first ? angle::halfPi : 1.2566370614359201),
                 speed, angle, 1, pattern, 0);
        }
        return;
    }
    if (behavior == ProjectileBehavior::DreamShot || behavior == ProjectileBehavior::DreamShotHard) {
        const auto dx = m.store(m.sub(m.load(b.position.x), m.load(playerX))),
                   dy = m.store(m.sub(m.load(b.position.y), m.load(playerY)));
        const auto square = m.store(m.add(m.mul(m.load(dx), m.load(dx)), m.mul(m.load(dy), m.load(dy))));
        const auto distance = finite_square_root(square, m.precision);
        if (compare(distance, m.constant(96.0)) <= 0) {
            b.contactDisabled = 0;
            b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
            b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
        } else {
            b.contactDisabled = 1;
            b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x), m.constant(4.0)), m.load(b.position.x)));
            b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y), m.constant(4.0)), m.load(b.position.y)));
        }
        const auto x = fp::real(b.position.x), y = fp::real(b.position.y);
        const bool first = behavior == ProjectileBehavior::DreamShot;
        const auto lower = first ? -8.0 : -60.0;
        if (y > (first ? 456.0 : 508.0) || x < lower || x > (first ? 392.0 : 444.0) || y < lower)
            b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::AstralProjection) {
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
        b.values[0] = m.store(m.add(m.load(b.values[0]), m.constant(0.015)));
        if (age() >= 60 && age() <= 280) {
            if (b.age == 60) b.blend = 0;
            const auto dx = m.store(m.sub(m.load(playerX), m.load(b.position.x))),
                       dy = m.store(m.sub(m.load(playerY), m.load(b.position.y)));
            const auto angle = m.store(trig::atan2(dy, dx));
            const auto cosine = trig::cosine(angle);
            b.velocity.x = m.store(m.add(m.mul(cosine, m.constant(0.01)), m.load(b.velocity.x)));
            const auto sine = trig::sine(angle);
            b.velocity.y = m.store(m.add(m.mul(sine, m.constant(0.01)), m.load(b.velocity.y)));
            b.velocity.x = m.store(m.mul(m.load(b.velocity.x), m.constant(0.999)));
            b.velocity.y = m.store(m.mul(m.load(b.velocity.y), m.constant(0.999)));
        } else if (age() >= 281 && age() <= 300) {
            b.velocity.x = m.store(m.mul(m.load(b.velocity.x), m.constant(0.995)));
            b.velocity.y = m.store(m.mul(m.load(b.velocity.y), m.constant(0.995)));
        } else if (age() >= 301) {
            const auto x = fp::real(b.position.x), y = fp::real(b.position.y);
            if (y > 464.0 || x < -16.0 || x > 400.0 || y < -16.0) b.phase = BulletPhase::Free;
        }
        return;
    }
    if (behavior == ProjectileBehavior::PhantomMirror) {
        if (b.age == 40) {
            b.position.y = b.values[0];
            b.values[1] = m.store(m.mul(random.real_number(fp::bits(160.0), battlePrecision), m.constant(0.1)));
            b.values[3] = 0;
        } else if (age() >= 80) {
            if (signedRemainder(b.age, 20) == 0) {
                b.values[2] = m.store(m.mul(m.load(b.values[2]), m.constant(-1.0)));
                const auto phase =
                    m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
                for (std::uint32_t i = 0; signedWord(i) < signedWord(stage.integers[5]); ++i) {
                    const auto angle = m.store(
                        m.add(m.mul(m.div(m.constant(angle::twoPi), m.integer(stage.integers[5])), m.integer(i)),
                              m.load(phase)));
                    const auto direction = m.store(m.add(m.load(angle), m.load(b.values[2])));
                    const auto speed = m.store(m.add(m.load(stage.reals[0]), m.load(b.values[3])));
                    const auto sine = trig::sine(angle);
                    const auto y = m.store(m.add(m.mul(sine, m.load(b.values[1])), m.load(b.position.y)));
                    const auto cosine = trig::cosine(angle);
                    const auto x = m.store(m.add(m.mul(cosine, m.load(b.values[1])), m.load(b.position.x)));
                    emit(BulletKind::Pearl, 2, {{0, 255, 200}}, 2, x, y, 1, 0, speed, direction, 1,
                         LaunchPattern::SecondaryRamp, 1);
                }
                b.values[1] = m.store(m.add(m.load(b.values[1]), m.constant(24.0)));
                b.values[3] = m.store(m.add(m.load(b.values[3]), m.constant(0.2)));
            }
            if (b.age == 200) b.age = stage.integers[6];
        }
        return;
    }
}
}
