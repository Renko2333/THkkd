#include "simulation/stages/extra/ExtraBoss.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Rotation.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/projectile/BubbleContact.hpp"

namespace kaikeidou::stages {
void ExtraBoss::forbiddenPresent() {
    if (stage.frame == 1)
        target(224.0);
    else if (stage.frame == 150) {
        actions.beginAttack(70, stage.bossHpMultiplier * 7000u, spells::ForbiddenPresent);
    } else if (stage.frame == 250) {
        const auto color = packedColor(255, 255, 255);
        allocate_effect(world.effects, projectiles.sounds,
                        {EffectKind::Charge, color, fp::bits(192.0), fp::bits(224.0)});
        stage.integers[0] = 60;
        stage.reals[2] = fp::bits(192.0);
        stage.reals[3] = fp::bits(224.0);
        stage.reals[0] = stage.reals[2];
        stage.reals[1] = stage.reals[3];
        castPose();
    }
    if (signedFrame() < 290) return;
    if (stage.frame == 290) effect(EffectKind::Flash, {{255, 255, 255}});
    easeInPlace(stage.reals[2], world.player.position.x, fp::bits(20.0), math.precision);
    easeInPlace(stage.reals[3], world.player.position.y, fp::bits(20.0), math.precision);
    easeInPlace(stage.reals[0], stage.reals[2], fp::bits(40.0), math.precision);
    easeInPlace(stage.reals[1], stage.reals[3], fp::bits(40.0), math.precision);
    const auto emit = [&](bool reflected) {
        const auto angle = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
        const auto direction = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
        const auto radius = math.store(math.mul(randomReal(600.0), math.constant(0.1)));
        const auto color = randomInteger(97);
        stage.integers[1] = randomInteger(80) + 120u;
        std::uint64_t x, y;
        if (reflected) {
            const auto base = math.store(
                math.add(math.sub(math.constant(224.0), math.load(stage.reals[1])), math.constant(224.0)));
            const auto value = trig::sine(angle);
            y = math.store(math.add(math.mul(value, math.load(radius)), math.load(base)));
        } else {
            const auto value = trig::sine(angle);
            y = math.store(math.add(math.mul(value, math.load(radius)), math.load(stage.reals[1])));
        }
        if (reflected) {
            const auto base = math.store(
                math.add(math.sub(math.constant(192.0), math.load(stage.reals[0])), math.constant(192.0)));
            const auto value = trig::cosine(angle);
            x = math.store(math.add(math.mul(value, math.load(radius)), math.load(base)));
        } else {
            const auto value = trig::cosine(angle);
            x = math.store(math.add(math.mul(value, math.load(radius)), math.load(stage.reals[0])));
        }
        StageScript::emit({{BulletKind::Pellet,
                            0,
                            {{color + (reflected ? 97u : 157u), color + 97u, color + (reflected ? 157u : 97u)}},
                            0,
                            255,
                            1},
                           x,
                           y,
                           1,
                           0,
                           fp::bits(2.0),
                           direction,
                           1,
                           LaunchPattern::Ramp});
    };
    if (signedRemainder(stage.frame, 4) == 0)
        emit(false);
    else if (signedRemainder(stage.frame, 4) == 2)
        emit(true);
    if (signedRemainder(stage.frame, 300) == 269) trackPlayer(100.0);
}

void ExtraBoss::ascendedMaster() {
    if (stage.frame == 1)
        target(120.0, 30.0);
    else if (stage.frame == 160) {
        actions.beginAttack(60, stage.bossHpMultiplier * 20000u, spells::AscendedMaster);
    } else if (stage.frame == 260) {
        stage.reals[0] = 0;
        stage.reals[1] = fp::bits(-75.0);
        stage.reals[2] = math.store(math.mul(randomReal(360.0), math.constant(0.1)));
        stage.reals[3] = 0;
        stage.reals[4] = math.store(math.add(math.mul(randomReal(80.0), math.constant(0.1)), math.constant(-2.0)));
        castPose();
    }
    if (signedFrame() < 290) return;
    stage.integers[0] = static_cast<std::uint32_t>(signedRemainder(stage.frame, 270));
    if (stage.integers[0] == 20 || stage.integers[0] == 155) {
        const bool second = stage.integers[0] == 155;
        if (compare(math.constant(420.0), math.load(stage.reals[1])) > 0)
            stage.reals[1] = math.store(math.add(math.load(stage.reals[1]), math.constant(125.0)));
        stage.reals[2] = math.store(math.mul(randomReal(300.0), math.constant(0.1)));
        const auto shift = randomReal(100.0);
        stage.reals[3] = math.store(math.add(math.mul(shift, math.constant(0.01)), math.load(stage.reals[3])));
        stage.reals[4] = math.store(math.add(math.mul(randomReal(80.0), math.constant(0.1)), math.constant(-2.0)));
        const auto y = math.store(math.add(math.load(stage.reals[1]), math.load(stage.reals[2])));
        effectAt(EffectKind::Charge, second ? Color{{0, 255, 127}} : Color{{255, 127, 0}},
                 fp::bits(second ? 354.0 : 30.0), y);
    } else if ((signedWord(stage.integers[0]) >= 60 && signedWord(stage.integers[0]) <= 79) ||
               (signedWord(stage.integers[0]) >= 195 && signedWord(stage.integers[0]) <= 214)) {
        const bool second = signedWord(stage.integers[0]) >= 195;
        const auto slot = allocate_projectile(
            projectiles, {BulletKind::Round, 0, second ? Color{{0, 255, 127}} : Color{{255, 127, 0}}, 0, 255, 0});
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.behavior = ProjectileBehavior::HigherSelf;
            const auto offset = math.integer((stage.integers[0] - (second ? 195u : 60u)) * 20u);
            b.position.x =
                math.store(second ? math.sub(math.sub(math.constant(384.0), math.load(stage.reals[4])), offset)
                                  : math.add(math.add(math.constant(0.), math.load(stage.reals[4])), offset));
            const auto base = math.store(math.add(math.load(stage.reals[1]), math.load(stage.reals[2])));
            auto value = trig::sine(stage.reals[3]);
            b.position.y = math.store(math.add(math.mul(value, math.constant(4.0)), math.load(base)));
            b.velocity.x = 0;
            value = trig::sine(stage.reals[3]);
            b.velocity.y = math.store(math.add(math.add(value, value), math.constant(-50.0)));
            b.counters[0] = 50;
            b.counters[1] = 49;
        }
        stage.reals[3] = math.store(math.add(math.load(stage.reals[3]), math.constant(0.5)));
    } else if (stage.integers[0] == 19) {
        auto value = randomReal(100.0);
        enemy().parameters.values[0] = math.store(math.add(value, math.constant(142.0)));
        value = randomReal(400.0);
        enemy().parameters.values[1] =
            math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(100.0)));
    }
}

void ExtraBoss::rewind() {
    if (stage.frame == 1) {
        target(110.0, 30.0);
        return;
    }
    if (stage.frame == 150) {
        actions.beginAttack(60, stage.bossHpMultiplier * 24000u, spells::Rewind);
        stage.integers[3] = randomInteger(1) * 2u - 1u;
        return;
    }
    if (signedFrame() < 210) return;
    stage.integers[2] = static_cast<std::uint32_t>(signedRemainder(stage.frame, 600));
    if (stage.integers[2] == 210) {
        effect(EffectKind::BossCharge, {{255, 255, 0}});
        stage.integers[3] = 0u - stage.integers[3];
        castPose();
    } else if (signedWord(stage.integers[2]) >= 250 && signedWord(stage.integers[2]) <= 400) {
        if (signedRemainder(stage.integers[2], 10) != 0) return;
        const auto slot = allocate_projectile(projectiles, {BulletKind::LargeOrb, 1, {{255, 255, 0}}, 0, 255, 1});
        if (slot == -1) return;
        auto& b = links[static_cast<std::uint32_t>(slot)];
        b.counters[0] = 0;
        b.counters[1] = static_cast<std::uint32_t>(signedWord(stage.integers[2] - 160u) / 2) + 40u;
        b.values[0] = math.store(math.add(math.mul(randomReal(4240.0), math.constant(0.1)), math.constant(-20.0)));
        b.values[1] = math.store(math.add(math.mul(randomReal(600.0), math.constant(0.1)), math.constant(0.)));
        b.values[2] =
            math.store(math.add(math.mul(randomReal(60.0), math.constant(0.01)), math.constant(1.2707963267949)));
        b.position.x = b.values[0];
        b.position.y = b.values[1];
        auto value = trig::cosine(b.values[2]);
        b.velocity.x = math.store(math.mul(value, math.constant(4.8)));
        value = trig::sine(b.values[2]);
        b.velocity.y = math.store(math.mul(value, math.constant(4.8)));
        b.angle = b.values[2];
        b.behavior = ProjectileBehavior::Rewind;
        b.clearProtected = 1;
    } else if (stage.integers[2] == 460) {
        effect(EffectKind::BossCharge, {{0, 255, 255}});
        castPose();
    } else if (signedWord(stage.integers[2]) >= 500 && signedWord(stage.integers[2]) <= 548) {
        if (signedRemainder(stage.integers[2], 2) != 0) return;
        if (stage.integers[2] == 500) {
            stage.reals[0] = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
            stage.reals[1] = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
        }
        for (unsigned i = 0; i <= 4; ++i) {
            const auto rx = math.store(math.integer(i * 30u + 25u)), ry = math.store(math.integer(i * 18u + 15u));
            const auto rotation = math.store(
                math.add(math.mul(math.mul(math.integer(i), math.constant(0.08)), math.integer(stage.integers[3])),
                         math.load(stage.reals[0])));
            const auto slot = allocate_projectile(projectiles, {BulletKind::Pearl, 0, {{0, 255, 255}}, 2, 255, 1});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = math.store(ellipse(
                false, [&]() { return stage.reals[1]; }, [&]() { return rotation; },
                [&]() { return math.load(rx); }, [&]() { return math.load(ry); },
                [&]() { return math.load(enemy().position.x); }));
            b.position.y = math.store(ellipse(
                true, [&]() { return stage.reals[1]; }, [&]() { return rotation; }, [&]() { return math.load(rx); },
                [&]() { return math.load(ry); }, [&]() { return math.load(enemy().position.y); }));
            const auto dx = math.store(math.sub(math.load(b.position.x), math.load(enemy().position.x))),
                       dy = math.store(math.sub(math.load(b.position.y), math.load(enemy().position.y)));
            auto value = trig::atan2(dy, dx);
            const auto direction =
                math.store(math.sub(value, math.mul(math.integer(stage.integers[3]), math.constant(0.9))));
            const auto x = math.sub(math.load(b.position.x), math.load(enemy().position.x)),
                       y = math.sub(math.load(b.position.y), math.load(enemy().position.y));
            const auto square = math.store(math.add(math.mul(x, x), math.mul(y, y)));
            value = finite_square_root(square, math.precision);
            const auto speed = math.store(math.mul(value, math.constant(0.03)));
            value = trig::cosine(direction);
            b.velocity.x = math.store(math.mul(value, math.add(math.constant(1.8), math.load(speed))));
            value = trig::sine(direction);
            b.velocity.y = math.store(math.mul(value, math.add(math.constant(1.8), math.load(speed))));
            b.age = stage.integers[2] - 550u;
            b.counters[0] = 0;
            b.counters[1] = 60;
            if (i == 0) b.clearProtected = 1;
            b.behavior = directed(ProjectileBehavior::RampUpLeft,
                                  (compare(math.load(b.velocity.x), math.constant(0.)) >= 0 ? 2u : 0u) +
                                      (compare(math.load(b.velocity.y), math.constant(0.)) >= 0 ? 1u : 0u));
        }
        stage.reals[1] = math.store(math.add(math.load(stage.reals[1]), math.constant(0.251327412287184)));
    } else if (stage.integers[2] == 160) {
        auto value = randomReal(260.0);
        enemy().parameters.values[0] = math.store(math.add(value, math.constant(62.0)));
        value = randomReal(400.0);
        enemy().parameters.values[1] =
            math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(90.0)));
    }
}

void ExtraBoss::coldEquations() {
    auto& s = projectiles.bubbles[0];
    if (stage.frame == 1) {
        actions.beginAttack(90, stage.bossHpMultiplier * 17000u, spells::ColdEquations);
        enemy().contactDisabled = 1;
    } else if (stage.frame == 60) {
        effect(EffectKind::BossCharge, {{255, 255, 255}});
        castPose();
    } else if (stage.frame == 100) {
        s.targetRadius = fp::bits(160.0);
        projectiles.sounds.raise(SoundCue::Bubble);
        stage.integers[2] = 50;
        stage.reals[0] = fp::bits(1e-05);
    }
    if (signedFrame() < 150) return;
    if (signedWord(stage.integers[2]) >= 1) {
        --stage.integers[2];
        if (stage.integers[2] == 40)
            effectAt(EffectKind::BubbleCharge, {{255, 0, 255}}, s.position.x, s.position.y);
        else if (stage.integers[2] == 0) {
            const auto source = spawnColoredEffect(world.effects, projectiles.sounds, 5, 99999999,
                                                   EnemyBehavior::ColdEquations, s.position.x, s.position.y);
            if (auto* child = world.enemies.spawn()) {
                world.effects.slot(source).spawnEnemy(*child);
                child->parameters.counters[0] = 60;
                child->parameters.counters[1] = child->parameters.counters[0];
                child->parameters.values[0] = fp::bits(0.2855993321445273);
                child->parameters.values[1] = fp::bits(0.392699081698725);
            }
            enemy().parameters.values[0] =
                fp::bits(compare(math.constant(192.0), math.load(s.position.x)) >= 0 ? 344.0 : 40.0);
        }
    } else if (compare(math.constant(20.0), math.load(s.targetRadius)) < 0)
        s.targetRadius = math.store(math.sub(math.load(s.targetRadius), math.constant(0.03)));
}

void ExtraBoss::layeredGravity() {
    const auto aim = [&]() {
        const auto dx = math.store(math.sub(math.load(world.player.position.x), math.load(enemy().position.x))),
                   dy = math.store(math.sub(math.load(world.player.position.y), math.load(enemy().position.y)));
        stage.reals[0] = math.store(trig::atan2(dy, dx));
    };
    const auto shape = [&](unsigned layer) {
        const Color color = layer == 0 ? Color{{0, 0, 255}} : layer == 1 ? Color{{0, 255, 0}} : Color{{255, 0, 0}};
        constexpr std::array<double, 6> radii{{72.8, 72.8, 80.60000000000001, 80.60000000000001, 91.0, 91.0}},
            angles{{0.54, -0.54, 0.315, -0.315, 0.14, -0.14}};
        for (unsigned i = 0; i < 10; ++i) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Oval, 1, color, 0, 255, 0});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.values[0] = i < 6 ? fp::bits(radii[i]) : math.store(math.integer((i - 5u) * 26u));
            b.values[1] = i < 6 ? fp::bits(angles[i]) : 0;
            b.values[2] = layer == 0 ? fp::bits(-2.0943951023932) : layer == 1 ? 0 : fp::bits(2.0943951023932);
            auto value = trig::cosine(math.store(
                math.add(math.add(math.load(stage.reals[0]), math.load(b.values[2])), math.load(b.values[1]))));
            b.position.x =
                math.store(math.add(math.mul(value, math.load(b.values[0])), math.load(enemy().position.x)));
            value = trig::sine(math.store(
                math.add(math.add(math.load(stage.reals[0]), math.load(b.values[2])), math.load(b.values[1]))));
            b.position.y =
                math.store(math.add(math.mul(value, math.load(b.values[0])), math.load(enemy().position.y)));
            b.behavior = ProjectileBehavior::GravityOrbit;
            b.clearProtected = 1;
        }
    };
    if (stage.frame == 1)
        target(120.0, 30.0);
    else if (stage.frame == 80) {
        actions.beginAttack(90, stage.bossHpMultiplier * 20000u, spells::LayeredGravity);
    } else if (stage.frame == 180) {
        effect(EffectKind::BossCharge, {{0, 0, 255}});
        castPose();
    } else if (stage.frame == 220) {
        aim();
        stage.reals[1] = fp::bits(1.6);
        stage.reals[2] = fp::bits(3.9415926535898);
        stage.reals[3] = fp::bits(296.0);
        stage.integers[0] = 0xffffffffu;
        shape(0);
    } else if (stage.frame == 230)
        effect(EffectKind::BossCharge, {{0, 255, 0}});
    else if (stage.frame == 270)
        shape(1);
    else if (stage.frame == 280)
        effect(EffectKind::BossCharge, {{255, 0, 0}});
    else if (stage.frame == 320)
        shape(2);
    else if (signedFrame() >= 340 && signedRemainder(stage.frame, 2) == 0) {
        stage.reals[2] = math.store(math.add(math.load(stage.reals[2]), math.constant(0.08)));
        auto value = trig::cosine(stage.reals[2]);
        auto x = math.store(math.add(math.mul(value, math.load(stage.reals[3])), math.constant(192.0)));
        value = trig::sine(stage.reals[2]);
        auto y = math.store(math.add(math.mul(value, math.load(stage.reals[3])), math.constant(224.0)));
        if (compare(math.integer(0), math.load(x)) > 0)
            x = 0;
        else if (compare(math.constant(384.0), math.load(x)) < 0)
            x = fp::bits(384.0);
        if (compare(math.integer(0), math.load(y)) > 0)
            y = 0;
        else if (compare(math.constant(448.0), math.load(y)) < 0)
            y = fp::bits(448.0);
        ++stage.integers[0];
        const auto layer = signedWord(stage.integers[0]) <= 3                                         ? 0u
                           : signedWord(stage.integers[0]) >= 4 && signedWord(stage.integers[0]) <= 7 ? 1u
                                                                                                      : 2u;
        if (layer == 2 && stage.integers[0] == 11) stage.integers[0] = 0xffffffffu;
        const Color color = layer == 0 ? Color{{0, 0, 128}} : layer == 1 ? Color{{0, 128, 0}} : Color{{128, 0, 0}};
        const auto slot = allocate_projectile(projectiles, {BulletKind::Pellet, 3, color, 0, 255, 1});
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = x;
            b.position.y = y;
            b.values[0] = layer == 0 ? fp::bits(-2.0943951023932) : layer == 1 ? 0 : fp::bits(2.0943951023932);
            b.behavior = ProjectileBehavior::GravityDrift;
        }
    }
    if (signedFrame() >= 220) aim();
    if (signedFrame() >= 600 && signedRemainder(stage.frame, 400) == 200) {
        auto value = randomReal(100.0);
        enemy().parameters.values[0] = math.store(math.add(value, math.constant(142.0)));
        const bool below = compare(math.constant(224.0), math.load(enemy().position.y)) < 0;
        value = randomReal(40.0);
        enemy().parameters.values[1] =
            math.store(below ? math.add(value, math.constant(60.0)) : math.sub(math.constant(388.0), value));
        enemy().parameters.values[2] = fp::bits(170.0);
        enemy().parameters.values[3] = fp::bits(170.0);
    }
}

void ExtraBoss::rebirthDance() {
    if (stage.frame == 1) {
        actions.beginAttack(77, 20000, spells::RebirthDance);
    }
    if (signedFrame() < 120) return;
    auto step = signedRemainder(stage.frame, 1800) - 120;
    if (step < 0) step += 1800;
    const auto radial = [&](unsigned first, unsigned last, double radius) {
        projectiles.sounds.raise(SoundCue::Bubble);
        for (unsigned i = 0; i < 6; ++i) {
            for (unsigned j = first; j <= last; ++j)
                projectiles.bubbles[i * 4u + j].rebirth().targetDistance = fp::bits(radius);
            for (unsigned j = first; j <= last; ++j)
                projectiles.bubbles[i * 4u + j].rebirth().distanceDivisor = fp::bits(100.0);
        }
    };
    const auto turn_one = [&](unsigned j, bool subtract, double angle, double rate) {
        projectiles.sounds.raise(SoundCue::Bubble);
        for (unsigned i = 0; i < 6; ++i) {
            auto path = projectiles.bubbles[i * 4u + j].rebirth();
            path.targetAngle = math.store(subtract ? math.sub(math.load(path.targetAngle), math.constant(angle))
                                                   : math.add(math.load(path.targetAngle), math.constant(angle)));
            path.angleDivisor = fp::bits(rate);
        }
    };
    const auto turn_pair = [&](unsigned j, bool subtract, double angle) {
        projectiles.sounds.raise(SoundCue::Bubble);
        for (unsigned i = 0; i < 6; ++i) {
            for (unsigned k = 0; k < 2; ++k) {
                auto path = projectiles.bubbles[i * 4u + j + k * 2u].rebirth();
                path.targetAngle =
                    math.store(subtract ? math.sub(math.load(path.targetAngle), math.constant(angle))
                                        : math.add(math.load(path.targetAngle), math.constant(angle)));
            }
            projectiles.bubbles[i * 4u + j].rebirth().angleDivisor = fp::bits(540.0);
            projectiles.bubbles[i * 4u + j + 2u].rebirth().angleDivisor = fp::bits(540.0);
        }
    };
    const auto emit = [&](unsigned i, double speed) {
        auto& s = projectiles.bubbles[i];
        const auto angle = s.rebirth().angle, y = enemy().position.y, x = enemy().position.x;
        const auto blue = colorInteger(math.mul(math.load(s.color[2]), math.constant(254.0)));
        const auto green = colorInteger(math.mul(math.load(s.color[1]), math.constant(254.0)));
        const auto red = colorInteger(math.mul(math.load(s.color[0]), math.constant(254.0)));
        StageScript::emit({{BulletKind::Rice, 0, {{red, green, blue}}, 0, 255, 1},
                           x,
                           y,
                           1,
                           0,
                           fp::bits(speed),
                           angle,
                           1,
                           LaunchPattern::Straight});
    };
    if (step == 0 || step == 900) {
        effectAt(EffectKind::BossCharge, {{255, 255, 255}}, fp::bits(192.0), fp::bits(224.0));
        castPose();
    } else if (step == 40 || step == 940) {
        radial(step == 40 ? 1u : 0u, step == 40 ? 3u : 2u, 127.0);
        for (unsigned i = 0; i < 24; ++i) {
            if ((i & 1u) == (step == 40 ? 0u : 1u)) emit(i, 0.24);
            emit(i, 0.46);
            emit(i, 0.68);
        }
    } else if (step == 120)
        radial(2, 2, 190.0);
    else if (step == 180)
        turn_one(0, true, 3.6651914291881003, 590.0);
    else if (step == 220)
        turn_pair(1, false, 2.0943951023932);
    else if (step == 260)
        turn_one(2, true, angle::halfPi, 480.0);
    else if (step == 550 || step == 1450) {
        for (unsigned i = 0; i < 24; ++i)
            emit(i, 0.29);
    } else if (step == 650)
        radial(2, 2, 127.0);
    else if (step == 720 || step == 1620) {
        radial(step == 720 ? 1u : 0u, step == 720 ? 3u : 2u, 65.0);
        for (unsigned i = 0; i < 24; ++i)
            emit(i, 0.38);
    } else if (step == 1020)
        radial(1, 1, 190.0);
    else if (step == 1080)
        turn_one(3, false, 4.1887902047864, 590.0);
    else if (step == 1120)
        turn_pair(0, true, 2.6179938779915);
    else if (step == 1160)
        turn_one(1, false, 1.0471975511966, 480.0);
    else if (step == 1550)
        radial(1, 1, 127.0);
}

void ExtraBoss::spaceTimeWeapon() {
    if (stage.frame == 1)
        target(150.0, 20.0);
    else if (stage.frame == 60) {
        world.boss.animation.entryState = 4;
        stage.reals[0] = fp::bits(192.0);
        stage.reals[1] = fp::bits(150.0);
        stage.reals[2] = fp::bits(1.0);
        stage.reals[3] = fp::bits(1.0);
        stage.reals[4] = fp::bits(400.0);
        stage.integers[0] = 1;
        stage.integers[1] = 20;
        stage.integers[2] = stage.integers[1];
    } else if (signedFrame() >= 61 && signedFrame() <= 299) {
        enemy().position.x = math.store(
            math.add(math.mul(math.integer(stage.integers[0]), math.load(stage.reals[2])), math.constant(192.0)));
        if (--stage.integers[2] == 0) {
            stage.reals[2] = math.store(math.add(math.load(stage.reals[2]), math.load(stage.reals[3])));
            stage.reals[3] = math.store(math.add(math.load(stage.reals[3]), math.constant(0.15)));
            stage.integers[0] = 0u - stage.integers[0];
            if (signedWord(stage.integers[1]) >= 2) {
                --stage.integers[1];
                stage.integers[2] = stage.integers[1];
            } else
                stage.integers[2] = 1;
        }
        castPose();
        easeInPlace(stage.reals[0], fp::bits(192.0), stage.reals[4], math.precision);
        easeInPlace(stage.reals[1], fp::bits(-250.0), stage.reals[4], math.precision);
        easeInPlace(stage.reals[4], fp::bits(160.0), fp::bits(50.0), math.precision);
    } else if (stage.frame == 300) {
        enemy().behavior = EnemyBehavior::Idle;
        enemy().position.x = fp::bits(90000.0);
        enemy().position.y = fp::bits(90000.0);
    } else if (stage.frame == 350) {
        actions.beginAttack(100, 0, spells::SpaceTimeWeapon);
        stage.integers[0] = 0xffffffffu;
        stage.integers[1] = 0;
        auto value = randomReal(6283.0);
        stage.integers[3] = colorInteger(math.mul(value, math.constant(0.001)));
        value = randomReal(6283.0);
        stage.integers[4] = colorInteger(math.mul(value, math.constant(0.001)));
        constexpr std::array<Color, 6> colors{
            {{{255, 0, 0}}, {{0, 255, 0}}, {{0, 0, 255}}, {{0, 255, 255}}, {{255, 0, 255}}, {{255, 255, 0}}}};
        for (unsigned i = 2000; i <= 2005; ++i) {
            auto& b = links[i];
            b.phase = BulletPhase::Flying;
            b.age = 0;
            b.transitionTicks = 0;
            b.grazeCooldown = 0;
            b.kind = BulletKind::Pellet;
            b.blend = 1;
            b.opacity = 0;
            b.clearProtected = 1;
            b.contactDisabled = 1;
            b.scale = fp::bits(1.0);
            b.slot = i;
            const auto color = colors[i - 2000];
            final_projectile_recolor(projectiles, i, color[0], color[1], color[2]);
            if (i == 2003) {
                b.counters[3] = 200;
                b.counters[4] = 400;
            } else if (i == 2004) {
                b.counters[3] = 400;
                b.counters[4] = 0;
            } else if (i == 2005) {
                b.counters[3] = 0;
                b.counters[4] = 200;
            }
            projectiles.sounds.raise(SoundCue::Burst);
            b.counters[0] = 0;
            b.counters[1] = (i - 2000u) * 200u;
            b.behavior = ProjectileBehavior::SpaceTimeWeapon;
        }
    }
    if (signedFrame() < 360) return;
    if (signedFrame() <= 3200) {
        if (signedRemainder(stage.frame, 480) == 360) {
            constexpr std::array<double, 6> first{{30.0, 30.0, 80.0, 192.0, 182.0, 304.0}},
                second{{354.0, 369.0, 304.0, 192.0, 202.0, 80.0}};
            if (stage.integers[1] < 6) {
                stage.reals[2] = fp::bits(first[stage.integers[1]]);
                stage.reals[3] = fp::bits(-16.0);
                stage.integers[2] = stage.integers[1] == 5 ? 67u : 100u;
                if (stage.integers[1] <= 1) links[2000].values[0] = 0;
            }
            auto& a = links[2000];
            a.counters[0] = 1;
            a.counters[2] = 0xffffffffu;
            a.counters[3] = stage.integers[1];
            a.counters[5] = stage.integers[2];
            a.beamOrigin() = colorInteger(math.load(stage.reals[2]));
            a.beamLength() = 0;
            a.position.x = stage.reals[2];
            a.position.y = stage.reals[3];
            a.age = 0;
            if (stage.integers[1] < 6) {
                stage.reals[2] = fp::bits(second[stage.integers[1]]);
                stage.reals[3] = fp::bits(-16.0);
                if (stage.integers[1] <= 1) links[2002].values[0] = 0;
            }
            auto& b = links[2002];
            b.counters[0] = 1;
            b.counters[2] = 1;
            b.counters[3] = 0u - stage.integers[1];
            b.counters[5] = stage.integers[2];
            b.beamOrigin() = colorInteger(math.load(stage.reals[2]));
            b.beamLength() = 0;
            b.position.x = stage.reals[2];
            b.position.y = stage.reals[3];
            b.age = 0;
            if (stage.integers[1] < 6) {
                stage.reals[2] = fp::bits(192.0);
                stage.reals[3] = fp::bits(-16.0);
            }
            auto& c = links[2004];
            c.counters[0] = 2;
            c.counters[5] = stage.integers[2];
            c.beamOrigin() = colorInteger(math.load(stage.reals[2]));
            c.beamLength() = 0;
            c.position.x = stage.reals[2];
            c.position.y = stage.reals[3];
            c.age = 0;
            ++stage.integers[1];
        }
        return;
    }
    if (signedFrame() <= 4400) {
        spaceTimeMovement();
        return;
    }
    spaceTimeFinale();
}

void ExtraBoss::spaceTimeFinale() {
    if (signedFrame() >= 4588 && signedFrame() <= 4800)
        for (unsigned i = 0; i < 3000; ++i) {
            auto& b = links[i];
            if (b.flying() && b.kind == BulletKind::Core && b.color[2] == 255 &&
                compare(math.integer((4800u - stage.frame) * 2u),
                        math.add(math.load(b.position.x), math.constant(20.0))) <= 0)
                projectiles.bullets[i].clear(BulletClear::All);
        }
    if (stage.frame == 4800) {
        projectiles.clearBullets(BulletClear::All);
        randomReal(6283.0);
        randomReal(6283.0);
        stage.integers[0] = 0;
        stage.integers[1] = 0;
        stage.reals[8] = fp::bits(64.0);
        stage.reals[9] = fp::bits(320.0);
        stage.reals[2] = fp::bits(192.0);
        const auto value = randomReal(6283.0);
        stage.reals[3] = math.store(math.mul(value, math.constant(0.001)));
        stage.reals[4] = stage.reals[3];
        stage.reals[5] = fp::bits(0.0165);
        stage.reals[6] = fp::bits(0.0244);
        stage.reals[7] = fp::bits(80.0);
        stage.reals[10] = fp::bits(1.9);
    } else if (stage.frame == 4860) {
        effectAt(EffectKind::Charge, {{255, 0, 0}}, stage.reals[8], 0);
        effectAt(EffectKind::Charge, {{0, 0, 255}}, stage.reals[9], 0);
    }
    if (signedFrame() < 4900) return;
    if (signedRemainder(stage.frame, 180) >= 140) {
        stage.integers[1] = 1;
        if (signedRemainder(stage.frame, 180) == 140) projectiles.sounds.raise(SoundCue::Switch);
    } else {
        stage.integers[1] = 0;
        if (signedRemainder(stage.frame, 180) == 100)
            effectAt(EffectKind::Charge, {{255, 0, 255}}, stage.reals[2], 0);
        else if (signedRemainder(stage.frame, 180) == 0)
            projectiles.sounds.raise(SoundCue::Switch);
    }
    const auto line = [&](unsigned source, Color color) {
        const auto packed = packedColor(color[0], color[1], color[2]);
        const auto y2 = stage.integers[0] + 16u;
        const auto x2 = colorInteger(math.add(math.constant(32.0), math.load(stage.reals[source])));
        const auto x1 = colorInteger(math.add(math.constant(32.0), math.load(stage.reals[source])));
        actions.output.drawLine(x1, 16, x2, y2, packed, 1);
    };
    line(8, {{255, 0, 0}});
    line(9, {{0, 0, 255}});
    line(2, {{255, 0, 255}});
    if (signedWord(stage.integers[0]) < 448) stage.integers[0] += 8;
    if (signedRemainder(stage.frame, 2) == 0) {
        const auto first = static_cast<std::uint32_t>(
            allocate_projectile(projectiles, {BulletKind::Pellet, 0, {{255, 0, 0}}, 0, 255, 0}));
        if (first != 0xffffffffu) {
            auto& b = links[first];
            b.counters[0] = 0;
            b.position.y = fp::bits(-20.0);
            b.behavior = ProjectileBehavior::SpaceTimeFinale;
            b.clearProtected = 1;
        }
        const auto second = static_cast<std::uint32_t>(
            allocate_projectile(projectiles, {BulletKind::Pellet, 0, {{0, 0, 255}}, 0, 255, 0}));
        if (second != 0xffffffffu) {
            auto& b = links[second];
            b.counters[0] = 0;
            b.position.y = fp::bits(-20.0);
            b.behavior = ProjectileBehavior::SpaceTimeFinale;
            b.clearProtected = 1;
        }
        const auto slot = allocate_projectile(projectiles, {BulletKind::Pearl, 0, {{255, 0, 255}}, 2, 255, 0});
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = fp::bits(-999999.0);
            b.position.y = fp::bits(-20.0);
            b.behavior = ProjectileBehavior::SpaceTimeFinalShard;
            b.clearProtected = 1;
            b.counters[0] = first;
            b.counters[1] = second;
        }
        auto value = trig::sine(stage.reals[3]);
        links[first].position.x =
            math.store(math.add(math.mul(value, math.load(stage.reals[7])), math.load(stage.reals[8])));
        value = trig::sine(stage.reals[4]);
        links[second].position.x =
            math.store(math.add(math.mul(value, math.load(stage.reals[7])), math.load(stage.reals[9])));
    }
    stage.reals[8] = math.store(math.add(math.load(stage.reals[8]), math.constant(0.02)));
    stage.reals[9] = math.store(math.sub(math.load(stage.reals[9]), math.constant(0.02)));
    stage.reals[3] = math.store(math.add(math.load(stage.reals[3]), math.load(stage.reals[5])));
    stage.reals[4] = math.store(math.add(math.load(stage.reals[4]), math.load(stage.reals[6])));
    stage.reals[5] = math.store(math.add(math.load(stage.reals[5]), math.constant(5e-06)));
    stage.reals[7] = math.store(math.add(math.load(stage.reals[7]), math.constant(0.005)));
    stage.reals[10] = math.store(math.add(math.load(stage.reals[10]), math.constant(0.0011)));
    if (signedFrame() >= 5200) {
        stage.reals[5] = math.store(math.add(math.load(stage.reals[5]), math.constant(3.4e-05)));
        if (signedFrame() >= 5500)
            stage.reals[6] = math.store(math.add(math.load(stage.reals[6]), math.constant(3.5e-05)));
    }
}

void ExtraBoss::spaceTimeMovement() {
    struct Event {
        std::uint32_t frame, slot, mode;
        bool right;
        unsigned extra;
        bool advance;
    };
    constexpr std::array<Event, 11> events{{{3300, 2000, 3, false, 0, false},
                                            {3500, 2001, 3, true, 0, false},
                                            {3600, 2005, 4, true, 0, true},
                                            {3700, 2002, 3, false, 1, false},
                                            {3800, 2003, 4, false, 0, false},
                                            {3900, 2000, 3, true, 1, false},
                                            {4000, 2004, 4, true, 0, true},
                                            {4100, 2001, 3, false, 2, false},
                                            {4200, 2005, 4, false, 0, false},
                                            {4300, 2002, 3, true, 3, false},
                                            {4400, 2003, 4, true, 0, true}}};
    for (const auto& e : events)
        if (stage.frame == e.frame) {
            stage.reals[2] = fp::bits(e.right ? 400.0 : -16.0);
            stage.reals[3] = fp::bits(e.mode == 4 ? 224.0 : e.right ? 348.0 : 100.0);
            stage.integers[2] = 83;
            auto& b = links[e.slot];
            b.counters[0] = e.mode;
            if (e.mode == 3) {
                b.counters[2] = e.right ? 1u : 0xffffffffu;
                b.counters[3] = e.right ? 0u - stage.integers[1] : stage.integers[1];
                b.counters[5] = stage.integers[2];
                if (e.extra == 2) b.counters[6] = randomInteger(1);
            } else {
                b.counters[5] = stage.integers[2];
                b.counters[6] = e.right ? 0u - stage.integers[1] : stage.integers[1];
                b.counters[7] = randomInteger(7);
            }
            b.beamOrigin() = colorInteger(math.load(stage.reals[3]));
            b.beamLength() = 0;
            if (e.extra == 1) {
                const auto value = randomReal(6283.0);
                b.values[1] = math.store(math.mul(value, math.constant(0.001)));
            } else if (e.extra == 2) {
                b.values[0] = math.store(math.integer(randomInteger(6) * 5u - 15u));
                b.values[1] = 0;
            } else if (e.extra == 3)
                b.values[0] = fp::bits(40.0);
            b.position.x = stage.reals[2];
            b.position.y = stage.reals[3];
            b.age = 0;
            if (e.advance) ++stage.integers[1];
            return;
        }
}

void ExtraBoss::rainbow() {
    constexpr std::array<Color, 6> colors{
        {{{0, 0, 255}}, {{0, 255, 255}}, {{0, 255, 0}}, {{255, 255, 0}}, {{255, 0, 0}}, {{255, 0, 255}}}};
    const auto positive = [&](unsigned i) { return compare(math.integer(0), math.load(stage.reals[i])) < 0; };
    const auto advanceColor = [&](unsigned i) {
        ++stage.integers[i];
        if (stage.integers[i] == 6) stage.integers[i] = 0;
    };
    if (stage.frame == 200) {
        actions.beginAttack(62, 0, spells::Rainbow);
        enemy().behavior = EnemyBehavior::Idle;
        stage.integers[1] = randomInteger(5);
    } else if (stage.frame == 300) {
        effectAt(EffectKind::Charge, {{254, 254, 254}}, fp::bits(20.0), fp::bits(20.0));
        effectAt(EffectKind::Charge, {{254, 254, 254}}, fp::bits(364.0), fp::bits(20.0));
        stage.integers[0] = randomInteger(5);
        stage.reals[0] = fp::bits(randomInteger(1) ? 25.0 : -25.0);
        const auto to_right = positive(0);
        const auto value = randomReal(99.0);
        stage.reals[1] = math.store(to_right ? math.sub(math.constant(-80.0), math.mul(value, math.constant(0.1)))
                                             : math.add(math.mul(value, math.constant(0.1)), math.constant(464.0)));
        stage.integers[2] = 0;
        stage.reals[2] = fp::bits(positive(0) ? -30.0 : 30.0);
        stage.reals[3] = math.store(math.integer(positive(0) ? 464u : 0xffffffb0u));
        stage.reals[4] = fp::bits(140.0);
        stage.integers[3] = 2;
        stage.integers[4] = stage.integers[0];
    }
    if (signedFrame() < 340) return;
    if (signedRemainder(stage.frame, stage.integers[3]) == 0) {
        const auto color = colors[stage.integers[0]];
        const auto angle = fp::bits(positive(0) ? 1.4707963267949 : 1.6707963267949002);
        StageScript::emit({{BulletKind::SolidRice, 2, color, 0, 255, 1},
                           stage.reals[1],
                           fp::bits(-8.0),
                           1,
                           0,
                           fp::bits(1.9),
                           angle,
                           1,
                           LaunchPattern::Straight});
        stage.reals[1] = math.store(math.add(math.load(stage.reals[1]), math.load(stage.reals[0])));
        if (positive(0)) {
            if (compare(math.add(math.constant(384.0), math.load(stage.reals[4])), math.load(stage.reals[1])) < 0) {
                stage.reals[0] = math.store(math.mul(math.load(stage.reals[0]), math.constant(-1.0)));
                const auto value = randomReal(249.0);
                stage.reals[1] = math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(464.0)));
                advanceColor(0);
            }
        } else if (compare(math.sub(math.integer(0), math.load(stage.reals[4])), math.load(stage.reals[1])) > 0) {
            stage.reals[0] = math.store(math.mul(math.load(stage.reals[0]), math.constant(-1.0)));
            const auto value = randomReal(249.0);
            stage.reals[1] = math.store(math.sub(math.constant(-80.0), math.mul(value, math.constant(0.1))));
            advanceColor(0);
        }
    }
    const auto backgroundColor = [&](bool dim) {
        advanceColor(1);
        if (stage.integers[1] < 6)
            for (unsigned i = 0; i < 3; ++i)
                world.background.pilotTint[i] = colors[stage.integers[1]][i] ? fp::bits(1.0) : 0;
        if (dim)
            for (unsigned i = 0; i < 3; ++i)
                world.background.pilotTint[i] =
                    math.store(math.mul(math.load(world.background.pilotTint[i]), math.constant(0.3)));
    };
    if (signedFrame() >= 2430) {
        if (stage.frame == 3100) {
            stage.integers[3] = 1;
            stage.reals[4] = fp::bits(350.0);
        }
        if (signedRemainder(stage.frame, 100) == 0) backgroundColor(false);
        return;
    }
    if (signedRemainder(stage.frame, 100) == 0) backgroundColor(true);
    if (signedFrame() < 900 || signedRemainder(stage.frame, 13) != 0) return;
    const auto color = colors[stage.integers[4]];
    for (unsigned i = 0; i < 3; ++i) {
        const auto slot = allocate_projectile(projectiles, {BulletKind::Halo, 1, color, 0, 255, 0});
        if (slot == -1) continue;
        auto& b = links[static_cast<std::uint32_t>(slot)];
        b.behavior = ProjectileBehavior::Rainbow;
        b.values[0] = 0;
        const auto sign = randomInteger(1) != 0;
        auto value = randomReal(100.0);
        value = math.add(math.mul(value, math.constant(0.0001)), math.constant(0.003));
        if (!sign) value.negative = !value.negative;
        b.values[1] = math.store(value);
        const auto xbase = math.store(math.sub(math.load(stage.reals[3]), math.constant(10.0)));
        value = randomReal(2000.0);
        b.position.x = math.store(math.add(math.mul(value, math.constant(0.01)), math.load(xbase)));
        b.position.y = math.store(math.integer(i * 40u + 518u));
        b.velocity.x = 0;
        b.velocity.y = fp::bits(-0.6);
        value = randomReal(6283.0);
        b.angle = math.store(math.mul(value, math.constant(0.001)));
        b.contactDisabled = 1;
        b.clearProtected = 1;
    }
    stage.reals[3] = math.store(math.add(math.load(stage.reals[3]), math.load(stage.reals[2])));
    if (positive(2)) {
        if (compare(math.constant(464.0), math.load(stage.reals[3])) < 0) {
            stage.reals[2] = math.store(math.mul(math.load(stage.reals[2]), math.constant(-1.0)));
            advanceColor(4);
        }
    } else if (compare(math.constant(-80.0), math.load(stage.reals[3])) > 0) {
        stage.reals[2] = math.store(math.mul(math.load(stage.reals[2]), math.constant(-1.0)));
        advanceColor(4);
    }
}

void ExtraBoss::present() {
    if (stage.frame == 200) {
        actions.beginAttack(90, stage.bossHpMultiplier * 35000u, spells::Present);
        enemy().behavior = EnemyBehavior::Idle;
        stage.integers[0] = 0;
        stage.integers[1] = 90000;
    }
    if (signedFrame() < 300) return;
    const auto tier = signedWord(enemy().hp) > 21000 ? 0u : signedWord(enemy().hp) > 14000 ? 1u : 2u;
    if (tier == 1 && signedWord(stage.integers[1]) > 21000) {
        stage.integers[0] = 0;
        projectiles.clearBullets(BulletClear::All);
    } else if (tier == 2 && signedWord(stage.integers[1]) > 14000) {
        stage.integers[0] = 0;
        projectiles.clearBullets(BulletClear::All);
    }
    const auto flash = [&](bool burst) {
        effect(burst ? EffectKind::Flash : EffectKind::BossCharge, {{0, 255, 0}});
        effectAt(burst ? EffectKind::Flash : EffectKind::PlayerCharge, {{0, 255, 0}}, world.player.position.x,
                 world.player.position.y);
    };
    const auto emit = [&](unsigned count, double spacing, std::uint64_t speed, std::uint64_t angle,
                          bool absolute = false) {
        StageScript::emit({{BulletKind::Tile, 0, {{0, 255, 0}}, 0, 255, 1},
                           enemy().position.x,
                           enemy().position.y,
                           count,
                           fp::bits(spacing),
                           speed,
                           angle,
                           absolute ? 1u : 0u,
                           LaunchPattern::Straight});
    };
    const auto pair = [&](std::uint64_t speed0, std::uint64_t speed1) {
        emit(16, 0.392699081698725, speed0, 0);
        emit(16, 0.392699081698725, speed1, fp::bits(0.1963495408493625));
    };
    const auto lattice = [&](unsigned variant) {
        const auto selected = randomInteger(variant == 4 ? 2u : 5u);
        constexpr std::array<double, 6> angles{
            {2.6179938779915, -2.6179938779915, 3.6651914291881003, -3.6651914291881003, angle::pi, -angle::pi}};
        for (unsigned i = 0; i < 32; ++i) {
            const auto which = variant == 4 ? (i % 4u <= 1 ? 4u : 5u) : variant;
            const bool red = (which & 1u) != 0;
            const auto slot = allocate_projectile(
                projectiles, {BulletKind::Round, 0, red ? Color{{255, 0, 0}} : Color{{0, 0, 255}}, 2, 255, 0});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.values[0] = 0;
            b.values[1] = fp::bits(angles[which]);
            b.values[2] = 0;
            b.values[3] = math.store(math.integer(i * 12u + ((which == 1 || which == 3) ? 22u : 16u)));
            b.values[4] = fp::bits(which < 2 ? 30.0 : which < 4 ? 60.0 : 40.0);
            b.counters[0] = i % (variant == 4 ? 3u : 6u) == selected ? 1u : 0u;
            auto value = trig::cosine(b.values[0]);
            b.position.x = math.store(math.add(math.mul(value, math.load(b.values[2])), math.constant(192.0)));
            value = trig::sine(b.values[0]);
            b.position.y = math.store(math.add(math.mul(value, math.load(b.values[2])), math.constant(140.0)));
            b.behavior = ProjectileBehavior::Present;
            b.clearProtected = 1;
        }
    };
    const auto step = signedRemainder(stage.integers[0], tier == 0 ? 300u : tier == 1 ? 440u : 370u);
    if (step == 0)
        flash(false);
    else if (step == 40)
        flash(true);
    else if (tier == 0) {
        if (step == 60)
            lattice(0);
        else if (step == 120)
            lattice(1);
        else if (step == 180)
            pair(fp::bits(2.0), fp::bits(1.0));
        else if (step == 230)
            pair(fp::bits(1.75), fp::bits(0.75));
        else if (step == 280)
            pair(fp::bits(1.5), fp::bits(0.5));
    } else if (tier == 1) {
        if (step == 60)
            lattice(2);
        else if (step == 280)
            lattice(3);
        else if (step == 100 || step == 320)
            pair(fp::bits(2.0), fp::bits(1.0));
        else if (step == 160 || step == 380)
            pair(fp::bits(1.5), fp::bits(0.5));
    } else if (step == 60)
        lattice(4);
    if (tier == 2) {
        if (signedRemainder(stage.integers[0], 80) == 0) {
            emit(5, 1.2566370614359201, fp::bits(1.5), 0);
            emit(5, 1.2566370614359201, fp::bits(0.7), fp::bits(angle::pi));
            for (unsigned i = 1; i <= 2; ++i) {
                emit(5, 1.2566370614359201, fp::bits(1.5),
                     math.store(math.mul(math.integer(i), math.constant(0.04))));
                emit(5, 1.2566370614359201, fp::bits(1.5),
                     math.store(math.mul(math.integer(i), math.constant(-0.04))));
                emit(
                    5, 1.2566370614359201, fp::bits(0.7),
                    math.store(math.add(math.mul(math.integer(i), math.constant(0.04)), math.constant(angle::pi))));
                emit(5, 1.2566370614359201, fp::bits(0.7),
                     math.store(
                         math.add(math.mul(math.integer(i), math.constant(-0.04)), math.constant(angle::pi))));
            }
        }
        if (signedRemainder(stage.integers[0], 160) == 0)
            emit(19, 0.33069396353576846, fp::bits(2.0), fp::bits(angle::halfPi), true);
    }
    ++stage.integers[0];
    stage.integers[1] = enemy().hp;
}

}
