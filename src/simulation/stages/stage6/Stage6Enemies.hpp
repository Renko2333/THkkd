#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/Rules.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/CircleCollision.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"

namespace kaikeidou::stages::stage6::enemies {

inline void opening(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t off) { return m.load(off); };
    const auto put = [&](std::uint64_t& off, binary_float::Number v) { off = m.store(v); };
    const auto value = [&](std::uint64_t off) { return fp::real(off); };
    const auto emit = [&](BulletKind kind, std::array<std::uint32_t, 3> color, std::uint32_t count,
                          std::uint64_t spacing, std::uint64_t speed, std::uint64_t angle, std::uint32_t absolute,
                          LaunchPattern pattern) {
        const auto y = enemy.position.y, x = enemy.position.x;
        emit_projectiles(projectiles,
                         {{kind, 0, color, 0, 255, 1}, x, y, count, spacing, speed, angle, absolute, pattern},
                         player, stage, random, battlePrecision);
    };
    if (behavior == EnemyBehavior::SixthStageGuard) {
        if (signedWord(enemy.age) <= 119) {
            enemy.position.x = easeToward(enemy.position.x, fp::bits(192.0), fp::bits(20.0), m.precision);
            const auto divisor = m.store(m.integer(120u - enemy.age));
            enemy.position.y = easeToward(enemy.position.y, fp::bits(224.0), divisor, m.precision);
            return;
        }
        if (signedWord(enemy.age) >= 1600) {
            put(enemy.position.x, m.sub(q(enemy.position.x), m.constant(3.5)));
            const auto target = m.store(m.add(q(enemy.position.y), m.constant(10.0)));
            enemy.position.y = easeToward(enemy.position.y, target, fp::bits(60.0), m.precision);
            if (value(enemy.position.x) < -20.) enemy.active = 0;
            return;
        }
        if (signedRemainder(enemy.age, 120) == 0 || signedRemainder(enemy.age, 120) == 10 ||
            signedRemainder(enemy.age, 120) == 20 || signedRemainder(enemy.age, 120) == 30) {
            if (signedRemainder(enemy.age, 120) == 0) {
                put(enemy.parameters.values[0],
                    m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
                put(enemy.parameters.values[1], m.mul(q(enemy.parameters.values[1]), m.constant(-1.8)));
            }
            put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), q(enemy.parameters.values[1])));
            for (std::uint32_t i = 0; signedWord(i) < signedWord(enemy.parameters.counters[0]); ++i) {
                const auto slot =
                    allocate_projectile(projectiles, {BulletKind::Round, 0, {{64, 64, 255}}, 0, 255, 1});
                if (slot == -1) continue;
                auto& b = projectiles.bullets[static_cast<std::size_t>(slot)];
                b.values[0] = enemy.position.x;
                b.values[1] = enemy.position.y;
                b.counters[0] = 60;
                b.counters[1] = 40;
                b.values[2] = m.store(m.add(
                    m.mul(m.div(m.constant(angle::twoPi), m.integer(enemy.parameters.counters[0])), m.integer(i)),
                    q(enemy.parameters.values[0])));
                b.values[3] = fp::bits(48.0);
                b.values[4] = fp::bits(-2.6);
                b.values[5] = 0;
                b.behavior = ProjectileBehavior::SixthStageGuard;
                const auto cosine = trig::cosine(b.values[2]);
                b.position.x = m.store(m.add(m.mul(cosine, m.load(b.values[3])), m.load(b.values[0])));
                const auto sine = trig::sine(b.values[2]);
                b.position.y = m.store(m.add(m.mul(sine, m.load(b.values[3])), m.load(b.values[1])));
            }
        }
        return;
    }
    if (behavior == EnemyBehavior::SixthStageCross) {
        put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
        if (signedWord(enemy.age) <= 20)
            put(enemy.parameters.values[0], m.mul(q(enemy.parameters.values[0]), m.constant(0.96)));
        if (enemy.age == 30) {
            emit(BulletKind::Rice, {{96, 96, 255}}, stage.integers[2], stage.reals[2], stage.reals[1], 0, 0,
                 LaunchPattern::Ramp);
            const auto speed = m.store(m.sub(m.load(stage.reals[1]), m.constant(0.2)));
            const auto spacing = stage.reals[2] ^ fp::signMask;
            emit(BulletKind::Rice, {{96, 96, 255}}, stage.integers[3], spacing, speed, 0, 0, LaunchPattern::Ramp);
        }
        if (value(enemy.position.x) < -20. || value(enemy.position.x) > 404.) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::SixthStageDive) {
        put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[0])));
        put(enemy.parameters.values[0], m.sub(q(enemy.parameters.values[0]), q(enemy.parameters.values[1])));
        if (value(enemy.parameters.values[0]) <= 0. && enemy.parameters.counters[0] == 0) {
            enemy.parameters.counters[0] = 1;
            if (enemy.parameters.counters[1] == 0) {
                if (stage.difficulty == 3)
                    emit(BulletKind::Round, {{0, 0, 255}}, 1, 0, fp::bits(1.0), 0, 0, LaunchPattern::Straight);
                emit(BulletKind::Round, {{64, 0, 255}}, 1, 0, fp::bits(1.5), 0, 0, LaunchPattern::Straight);
                emit(BulletKind::Round, {{128, 0, 255}}, 1, 0, fp::bits(2.0), 0, 0, LaunchPattern::Straight);
                if (signedWord(stage.difficulty) >= 1) {
                    emit(BulletKind::Round, {{192, 0, 255}}, 1, 0, fp::bits(2.5), 0, 0, LaunchPattern::Straight);
                    if (signedWord(stage.difficulty) >= 2)
                        emit(BulletKind::Round, {{255, 0, 255}}, 1, 0, fp::bits(3.0), 0, 0,
                             LaunchPattern::Straight);
                }
            } else {
                if (signedWord(stage.difficulty) >= 1) {
                    if (signedWord(stage.difficulty) >= 2) {
                        if (stage.difficulty == 3)
                            emit(BulletKind::InsetPellet, {{0, 255, 255}}, 2, fp::bits(1.2), fp::bits(3.02907079),
                                 0, 0, LaunchPattern::Straight);
                        emit(BulletKind::InsetPellet, {{0, 192, 255}}, 2, fp::bits(0.9), fp::bits(2.77639852), 0, 0,
                             LaunchPattern::Straight);
                    }
                    emit(BulletKind::InsetPellet, {{0, 128, 255}}, 2, fp::bits(0.6), fp::bits(2.616879), 0, 0,
                         LaunchPattern::Straight);
                }
                emit(BulletKind::InsetPellet, {{0, 64, 255}}, 2, fp::bits(0.3), fp::bits(2.52839111), 0, 0,
                     LaunchPattern::Straight);
                emit(BulletKind::InsetPellet, {{0, 0, 255}}, 1, 0, fp::bits(2.5), 0, 0, LaunchPattern::Straight);
            }
        }
        if (value(enemy.position.y) < -20.) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::CurveLeft || behavior == EnemyBehavior::CurveRight) {
        const bool right = behavior == EnemyBehavior::CurveRight;
        put(enemy.position.x, right ? m.add(q(enemy.position.x), q(enemy.parameters.values[0]))
                                    : m.sub(q(enemy.position.x), q(enemy.parameters.values[0])));
        if (signedRemainder(enemy.age, enemy.parameters.counters[0]) == 0) {
            const std::array<std::uint32_t, 3> color = right ? std::array<std::uint32_t, 3>{{255, 128, 128}}
                                                             : std::array<std::uint32_t, 3>{{128, 128, 255}};
            auto a = m.div(random.real_number(fp::bits(450.0), battlePrecision), m.constant(1000.0));
            auto angle =
                m.store(right ? m.sub(m.constant(1.7207963267949), a) : m.add(a, m.constant(1.4207963267949002)));
            emit(BulletKind::Pellet, color, 1, 0, stage.reals[0], angle, 1, LaunchPattern::Straight);
            a = m.div(random.real_number(fp::bits(450.0), battlePrecision), m.constant(1000.0));
            angle =
                m.store(right ? m.add(a, m.constant(-1.7207963267949)) : m.sub(m.constant(-1.4207963267949002), a));
            emit(BulletKind::Pellet, color, 1, 0, stage.reals[0], angle, 1, LaunchPattern::Straight);
        }
        if (right ? value(enemy.position.x) > 404. : value(enemy.position.x) < -20.) enemy.active = 0;
        return;
    }
}

inline void midboss(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& actor = world.boss.actor;
    auto& clock = world.boss.clock;
    const bool focused = world.input.down(BattleKey::Focus);
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto put = [&](std::uint64_t& o, binary_float::Number v) { o = m.store(v); };
    const auto real = [](std::uint64_t v) { return fp::real(v); };
    static constexpr std::array<std::array<std::uint32_t, 3>, 12> colors{{{{255, 0, 128}},
                                                                          {{255, 0, 0}},
                                                                          {{255, 128, 0}},
                                                                          {{255, 255, 0}},
                                                                          {{128, 255, 0}},
                                                                          {{0, 255, 0}},
                                                                          {{0, 255, 128}},
                                                                          {{0, 255, 255}},
                                                                          {{0, 128, 255}},
                                                                          {{0, 0, 255}},
                                                                          {{128, 0, 255}},
                                                                          {{255, 0, 255}}}};
    if (behavior == EnemyBehavior::RedAndPurple || behavior == EnemyBehavior::BlueAndRed) {
        const auto sine = trig::sine(enemy.parameters.values[0]);
        const auto first = m.store(m.add(
            m.mul(sine, m.constant(behavior == EnemyBehavior::RedAndPurple ? 130.0 : 150.0)), m.constant(192.0)));
        if (behavior == EnemyBehavior::BlueAndRed) enemy.position.x = first;
        const auto second = trig::sine(enemy.parameters.values[2]);
        if (behavior == EnemyBehavior::RedAndPurple)
            put(enemy.position.x, m.add(m.mul(second, m.constant(50.0)), m.load(first)));
        else
            put(enemy.position.y, m.add(m.mul(second, m.constant(40.0)), m.constant(70.0)));
        put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), q(enemy.parameters.values[1])));
        put(enemy.parameters.values[2], m.add(q(enemy.parameters.values[2]), q(enemy.parameters.values[3])));
        if (real(enemy.parameters.values[1]) <
            real(fp::bits(behavior == EnemyBehavior::RedAndPurple ? 0.0112 : 0.009)))
            put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), m.constant(2e-05)));
        if (real(enemy.parameters.values[3]) <
            real(fp::bits(behavior == EnemyBehavior::RedAndPurple ? 0.007 : 0.005)))
            put(enemy.parameters.values[3], m.add(q(enemy.parameters.values[3]), m.constant(2e-05)));
        if (behavior == EnemyBehavior::RedAndPurple) {
            if (!signedRemainder(enemy.age, 6)) {
                auto x = enemy.position.x;
                if (real(x) > real(fp::bits(392.0))) x = m.store(m.sub(m.load(x), m.constant(400.0)));
                if (real(x) < real(fp::bits(-8.0))) x = m.store(m.add(m.load(x), m.constant(400.0)));
                for (unsigned j = 0; j < 12; ++j) {
                    const auto slot = allocate_projectile(projectiles, {BulletKind::Core, 0, colors[j], 0, 255, 0});
                    if (slot != -1) {
                        auto& b = projectiles.bullets[slot];
                        b.position.x = x;
                        b.position.y = fp::bits(-8.0);
                        b.values[0] = fp::bits(1.9);
                        b.behavior = ProjectileBehavior::SirenFall;
                        b.counters[0] = j == 0;
                    }
                    x = m.store(m.add(m.load(x), m.constant(33.0)));
                    if (real(x) > real(fp::bits(392.0))) x = m.store(m.sub(m.load(x), m.constant(400.0)));
                }
            }
            if (!signedRemainder(stage.frame, 30)) {
                stage.integers[3] = 1 - stage.integers[3];
                projectiles.sounds.raise(SoundCue::Switch);
                if (!stage.integers[3]) {
                    actor.opacity = 0;
                    clock.guard = BossGuard::ScoreOnly;
                }
            }
            if (stage.integers[3] == 1) {
                std::uint32_t safe = 1;
                for (const auto& b : projectiles.bullets) {
                    if (b.flying() && b.counters[0] == 1 &&
                        circles_overlap(b.position.x, b.position.y, player.position.x, player.position.y,
                                        fp::bits(28.0), fp::bits(1.0), m.precision)) {
                        safe = 0;
                        break;
                    }
                }
                actor.opacity = safe ? 0 : 255;
                clock.guard = safe ? BossGuard::ScoreOnly : BossGuard::Off;
            }
            return;
        }
        stage.reals[0] = m.store(m.mul(
            m.div(m.sub(q(enemy.position.x), m.load(player.position.x)), m.constant(384.0)), m.constant(50.0)));
        stage.reals[1] = m.store(m.add(m.load(stage.reals[1]), m.constant(1.0)));
        if (real(stage.reals[1]) == real(fp::bits(6.0))) stage.reals[1] = fp::bits(-6.0);
        if (!signedRemainder(enemy.age, 140)) {
            stage.integers[0] = 1 - stage.integers[0];
            const auto line = [&](bool reverse) {
                const auto r = random.real_number(fp::bits(1600.0), battlePrecision);
                auto x = m.store(reverse ? m.sub(m.constant(400.0), m.div(r, m.constant(100.0)))
                                         : m.add(m.div(r, m.constant(100.0)), m.constant(-16.0)));
                while (reverse ? real(x) >= -16.0 : real(x) <= 400.0) {
                    const auto slot =
                        allocate_projectile(projectiles, {BulletKind::Core, 0,
                                                          reverse ? std::array<std::uint32_t, 3>{{0, 0, 255}}
                                                                  : std::array<std::uint32_t, 3>{{255, 0, 0}},
                                                          0, 255, 0});
                    if (slot != -1) {
                        auto& b = projectiles.bullets[slot];
                        b.counters[1] = reverse ? 0xffffffffu : 1;
                        b.values[1] = fp::bits(-58.0);
                        b.values[2] = x;
                        b.position.x = m.store(
                            m.add(m.mul(m.integer(b.counters[1]), m.load(stage.reals[1])), m.load(b.values[2])));
                        b.position.y = m.store(
                            m.add(m.mul(m.integer(b.counters[1]), m.load(stage.reals[0])), m.load(b.values[1])));
                        b.values[0] = fp::bits(0.9);
                        b.behavior = ProjectileBehavior::SirenLine;
                        b.counters[0] = reverse ? 1 : 0;
                    }
                    x = m.store(reverse ? m.sub(m.load(x), m.constant(12.0)) : m.add(m.load(x), m.constant(12.0)));
                }
            };
            if (!stage.integers[0]) line(false);
            line(true);
            if (stage.integers[0] == 1) line(false);
        }
        if (!signedRemainder(stage.frame, 50)) {
            stage.integers[3] = 1 - stage.integers[3];
            projectiles.sounds.raise(SoundCue::Switch);
        }
        bool vulnerable = false;
        if (signedWord(enemy.age) >= 240) vulnerable = real(magnitudeBits(stage.reals[0])) <= real(fp::bits(4.0));
        actor.opacity = vulnerable ? 255 : 0;
        clock.guard = vulnerable ? BossGuard::Off : BossGuard::ScoreOnly;
        return;
    }
    const auto cosine = trig::cosine(stage.reals[0]);
    put(enemy.position.x, m.add(m.mul(cosine, m.load(stage.reals[1])), m.constant(192.0)));
    const auto sine = trig::sine(stage.reals[0]);
    put(enemy.position.y, m.add(m.mul(sine, m.load(stage.reals[1])), m.constant(224.0)));
    if (focused) {
        if (real(stage.reals[3]) < real(fp::bits(0.02)))
            stage.reals[3] = m.store(m.add(m.load(stage.reals[3]), m.constant(5e-05)));
        stage.reals[0] = m.store(m.sub(m.load(stage.reals[0]), m.load(stage.reals[3])));
    } else {
        if (real(stage.reals[3]) > real(fp::bits(0.0035)))
            stage.reals[3] = m.store(m.sub(m.load(stage.reals[3]), m.constant(5e-05)));
        stage.reals[0] = m.store(m.sub(m.load(stage.reals[0]), m.load(stage.reals[3])));
    }
    stage.reals[1] = m.store(m.add(m.load(stage.reals[1]), m.load(stage.reals[2])));
    stage.reals[2] = m.store(m.mul(m.load(stage.reals[2]), m.constant(0.97)));
    if (!signedRemainder(enemy.age, 10))
        for (unsigned j = 0; j < 12; ++j) {
            const auto slot =
                allocate_projectile(projectiles, {BulletKind::Pellet, 1, colors[(j + 11) % 12], 0, 255, 0});
            if (slot == -1) continue;
            auto& b = projectiles.bullets[slot];
            const auto base =
                m.store(m.sub(m.mul(m.integer(j), m.constant(0.5235987755983)), m.constant(0.26179938779915)));
            const auto r = random.real_number(fp::bits(2094.0), battlePrecision);
            b.values[0] = m.store(m.add(m.div(r, m.constant(4000.0)), m.load(base)));
            b.values[1] = fp::bits(36.0);
            const auto speed = random.real_number(fp::bits(1000.0), battlePrecision);
            b.values[2] = m.store(m.add(m.div(speed, m.constant(1000.0)), m.constant(1.7)));
            const auto bc = trig::cosine(m.store(m.add(m.load(stage.reals[0]), m.load(b.values[0]))));
            b.position.x = m.store(m.add(m.mul(bc, m.load(b.values[1])), m.constant(192.0)));
            const auto bs = trig::sine(m.store(m.add(m.load(stage.reals[0]), m.load(b.values[0]))));
            b.position.y = m.store(m.add(m.mul(bs, m.load(b.values[1])), m.constant(224.0)));
            b.behavior = ProjectileBehavior::SirenOrbit;
            b.counters[0] = j;
        }
    if (!signedRemainder(stage.frame, 10)) {
        ++stage.integers[3];
        if (stage.integers[3] == 12) stage.integers[3] = 0;
    }
    const auto ex = m.store(m.sub(q(enemy.position.x), m.constant(192.0))),
               ey = m.store(m.sub(q(enemy.position.y), m.constant(224.0)));
    const auto angle = trig::atan2(ey, ex);
    const auto px = m.store(m.sub(m.constant(192.0), m.load(player.position.x))),
               py = m.store(m.sub(m.constant(224.0), m.load(player.position.y)));
    const auto saved = m.store(angle);
    const auto other = trig::atan2(py, px);
    const auto diff = m.store(m.sub(m.load(saved), other));
    const auto absolute = magnitudeBits(diff);
    const bool vulnerable = real(absolute) <= real(fp::bits(0.5235987755983));
    actor.opacity = vulnerable ? 255 : 0;
    clock.guard = vulnerable ? BossGuard::Off : BossGuard::ScoreOnly;
}

inline void earlyBoss(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    auto& effects = world.effects;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t off) { return m.load(off); };
    const auto put = [&](std::uint64_t& off, binary_float::Number value) { off = m.store(value); };
    const auto value = [&](std::uint64_t off) { return fp::real(off); };
    const auto aim = [&]() {
        const auto dx = m.store(m.sub(m.load(player.position.x), q(enemy.position.x)));
        const auto dy = m.store(m.sub(m.load(player.position.y), q(enemy.position.y)));
        return trig::atan2(dy, dx);
    };
    if (behavior == EnemyBehavior::AlternatingSpray || behavior == EnemyBehavior::DoubleSpray) {
        enemy.position.x = easeToward(enemy.position.x, enemy.parameters.values[0], fp::bits(20.0), m.precision);
        enemy.position.y = easeToward(enemy.position.y, enemy.parameters.values[1], fp::bits(20.0), m.precision);
        const auto effect = [&](bool blue) {
            const auto y = enemy.position.y, x = enemy.position.x;
            const auto color = packedColor(blue ? 0u : 255u, 0, blue ? 255u : 0u);
            allocate_effect(effects, projectiles.sounds, {EffectKind::BossCharge, color, x, y});
        };
        const auto shot = [&](bool blue, bool dynamic_sign) {
            const auto slot = allocate_projectile(
                projectiles, {BulletKind::LargeOrb, 0, {{blue ? 0u : 255u, 0, blue ? 255u : 0u}}, 2, 255, 0});
            if (slot == -1) return;
            auto& b = projectiles.bullets[static_cast<std::size_t>(slot)];
            b.counters[0] = dynamic_sign ? enemy.parameters.counters[0] : blue ? 1u : 0xffffffffu;
            const auto direction = aim();
            b.values[0] = m.store(dynamic_sign ? m.sub(direction, m.mul(m.integer(b.counters[0]), m.constant(1.9)))
                                  : blue       ? m.sub(direction, m.constant(1.9))
                                               : m.add(direction, m.constant(1.9)));
            b.values[1] = fp::bits(4.0);
            b.values[2] = dynamic_sign ? m.store(m.mul(m.integer(b.counters[0]), m.constant(0.03)))
                                       : fp::bits(blue ? 0.03 : -0.03);
            b.position.x = enemy.position.x;
            b.position.y = enemy.position.y;
            b.behavior = ProjectileBehavior::BirthArc;
            b.clearProtected = 1;
        };
        if (enemy.age == (behavior == EnemyBehavior::AlternatingSpray ? 40u : 20u)) {
            effect(behavior == EnemyBehavior::DoubleSpray || enemy.parameters.counters[0] == 1);
            enemy.animation = 3;
            enemy.animationTicks = 0;
            enemy.animationFrame = 0;
        } else if (behavior == EnemyBehavior::DoubleSpray && enemy.age == 40)
            effect(false);
        else if (enemy.age == 80) {
            enemy.animation = 0;
            if (behavior == EnemyBehavior::AlternatingSpray)
                shot(enemy.parameters.counters[0] == 1, true);
            else {
                shot(true, false);
                shot(false, false);
            }
        } else if (enemy.age == stage.integers[3] - 60u) {
            put(enemy.parameters.values[0],
                m.add(random.real_number(fp::bits(30.0), battlePrecision), m.constant(177.0)));
            put(enemy.parameters.values[1],
                m.add(random.real_number(fp::bits(20.0), battlePrecision), m.constant(70.0)));
        } else if (enemy.age == stage.integers[3]) {
            enemy.age = 0;
            if (behavior == EnemyBehavior::AlternatingSpray)
                enemy.parameters.counters[0] = 0u - enemy.parameters.counters[0];
        }
        return;
    }
    if (behavior == EnemyBehavior::Birth) {
        if (signedWord(enemy.age) <= 29) {
            if (enemy.age == 0) {
                const auto base = m.store(m.sub(aim(), m.constant(0.2)));
                const auto angle = m.store(m.add(
                    m.mul(random.real_number(fp::bits(400.0), battlePrecision), m.constant(0.001)), m.load(base)));
                const auto cosine = trig::cosine(angle);
                put(enemy.velocity.x, m.mul(cosine, m.load(stage.reals[1])));
                const auto sine = trig::sine(angle);
                put(enemy.velocity.y, m.mul(sine, m.load(stage.reals[1])));
            }
            put(enemy.position.x, m.add(m.div(m.mul(m.integer(enemy.age), q(enemy.velocity.x)), m.constant(30.0)),
                                        q(enemy.position.x)));
            put(enemy.position.y, m.add(m.div(m.mul(m.integer(enemy.age), q(enemy.velocity.y)), m.constant(30.0)),
                                        q(enemy.position.y)));
        } else {
            put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.velocity.x)));
            put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.velocity.y)));
        }
        if (value(enemy.position.x) < -30. || value(enemy.position.x) > 414. || value(enemy.position.y) < -30. ||
            value(enemy.position.y) > 478.)
            enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::Evolution) {
        put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.velocity.x)));
        put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.velocity.y)));
        if (value(enemy.position.x) < 20. || value(enemy.position.x) > 364.)
            put(enemy.velocity.x, m.mul(q(enemy.velocity.x), m.constant(-1.0)));
        if (value(enemy.position.y) < 20. || value(enemy.position.y) > 428.)
            put(enemy.velocity.y, m.mul(q(enemy.velocity.y), m.constant(-1.0)));
        if (enemy.age == 60)
            enemy.kind = 103;
        else if (enemy.age == 120)
            enemy.kind = 102;
        else if (enemy.age == 180)
            enemy.kind = 104;
        else if (enemy.age == 240)
            enemy.kind = 100;
        else if (enemy.age == 300)
            enemy.kind = 105;
        if (enemy.kind == 105 && signedRemainder(enemy.age, enemy.parameters.counters[0]) == 0) {
            const auto speed = fp::bits(signedWord(stage.difficulty) <= 1 ? 2.5 : 2.7);
            const auto y = enemy.position.y, x = enemy.position.x;
            emit_projectiles(projectiles,
                             {{BulletKind::Petal, 0, {{230, 20, 255}}, 0, 255, 1},
                              x,
                              y,
                              3,
                              fp::bits(2.0943951023932),
                              speed,
                              0,
                              0,
                              LaunchPattern::Straight},
                             player, stage, random, battlePrecision);
        }
        return;
    }
    if (behavior == EnemyBehavior::TrenchVertical) {
        put(enemy.position.y, m.add(q(enemy.position.y), m.constant(2.0)));
        if (signedRemainder(enemy.age, enemy.parameters.counters[0]) == 0) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Pellet, 1, {{0, 64, 255}}, 0, 255, 1});
            if (slot != -1) {
                auto& b = projectiles.bullets[static_cast<std::size_t>(slot)];
                const auto x = m.store(m.add(q(enemy.position.x), m.constant(16.0)));
                const auto x_random = random.real_number(fp::bits(32.0), battlePrecision);
                b.position.x = m.store(m.sub(m.load(x), x_random));
                const auto y = m.store(m.add(q(enemy.position.y), m.constant(16.0)));
                const auto y_random = random.real_number(fp::bits(32.0), battlePrecision);
                b.position.y = m.store(m.sub(m.load(y), y_random));
                b.values[0] = enemy.parameters.values[0];
                b.values[1] = enemy.parameters.values[1];
                b.values[2] = enemy.parameters.values[2];
                b.behavior = ProjectileBehavior::BirthTarget;
            }
        }
        if (value(enemy.position.y) > 478.) enemy.active = 0;
        return;
    }
}

inline void finalBoss(BattleActions& actions, Enemy& enemy, std::uint32_t index) {
    auto& world = actions.world;
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto put = [&](std::uint64_t& o, binary_float::Number v) { o = m.store(v); };
    const auto real = [](std::uint64_t v) { return fp::real(v); };
    if (behavior == EnemyBehavior::TrenchHorizontal) {
        put(enemy.position.x, m.sub(q(enemy.position.x), m.constant(2.0)));
        if (!signedRemainder(enemy.age, enemy.parameters.counters[0])) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Pellet, 1, {{0, 64, 255}}, 0, 255, 1});
            if (slot != -1) {
                auto& b = projectiles.bullets[slot];
                const auto x = m.store(m.add(q(enemy.position.x), m.constant(16.0)));
                const auto rx = random.real_number(fp::bits(32.0), battlePrecision);
                b.position.x = m.store(m.sub(m.load(x), rx));
                const auto y = m.store(m.add(q(enemy.position.y), m.constant(16.0)));
                const auto ry = random.real_number(fp::bits(32.0), battlePrecision);
                b.position.y = m.store(m.sub(m.load(y), ry));
                b.values[0] = enemy.parameters.values[0];
                b.values[1] = enemy.parameters.values[1];
                b.values[2] = enemy.parameters.values[2];
                b.behavior = ProjectileBehavior::TrenchStream;
            }
        }
        if (real(enemy.position.x) < real(fp::bits(-30.0))) enemy.active = 0;
        return;
    }
    if (behavior == EnemyBehavior::MarineBenefitForward || behavior == EnemyBehavior::MarineBenefitReverse) {
        const auto cosine = trig::cosine(enemy.parameters.values[0]);
        put(enemy.position.x, m.add(m.mul(cosine, q(enemy.parameters.values[1])), m.constant(192.0)));
        const auto sine = trig::sine(enemy.parameters.values[0]);
        put(enemy.position.y, m.add(m.mul(sine, q(enemy.parameters.values[1])), m.constant(160.0)));
        const auto denominator = enemy.parameters.counters[0];
        if (!denominator)
            enemy.parameters.values[0] =
                behavior == EnemyBehavior::MarineBenefitForward ? fp::infinity : fp::negativeInfinity;
        else {
            const auto rate = m.div(m.constant(angle::twoPi), m.integer(denominator));
            put(enemy.parameters.values[0], behavior == EnemyBehavior::MarineBenefitForward
                                                ? m.add(rate, q(enemy.parameters.values[0]))
                                                : m.sub(q(enemy.parameters.values[0]), rate));
        }
        if (enemy.age == enemy.parameters.counters[0]) {
            enemy.hp = 0;
            enemy.drops = 0;
            actions.defeatEnemy(index);
        }
        return;
    }
    if (behavior == EnemyBehavior::MarineBenefitEdge) {
        put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[0])));
        if (signedRemainder(enemy.age, 80) == 10)
            emit_projectiles(projectiles,
                             {{BulletKind::Orb, 0, {{255, 0, 255}}, 2, 255, 1},
                              enemy.position.x,
                              enemy.position.y,
                              1,
                              0,
                              fp::bits(2.6),
                              0,
                              0,
                              LaunchPattern::Straight},
                             player, stage, random, battlePrecision);
        if (real(enemy.position.y) > real(fp::bits(488.0))) enemy.active = 0;
        return;
    }
}
}
