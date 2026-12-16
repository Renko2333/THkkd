#include "simulation/stages/extra/ExtraBoss.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Rotation.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/projectile/BubbleContact.hpp"

namespace kaikeidou::stages {
void ExtraBoss::surpriseGarden() {
    if (stage.frame == 1) {
        enemy().approach({fp::bits(192.0), fp::bits(90.0)}, {fp::bits(30.0), fp::bits(30.0)});
    } else if (stage.frame == 150) {
        actions.beginAttack(57, stage.bossHpMultiplier * 20000u, spells::SurpriseGarden);
        stage.integers[1] = 3;
    }
    if (signedFrame() < 250) return;
    stage.integers[0] = static_cast<std::uint32_t>(signedRemainder(stage.frame, 420));
    if (stage.integers[0] == 250) {
        if (stage.integers[1] == 0) {
            stage.integers[1] = 1;
            stage.integers[2] = 255;
            stage.integers[3] = 0;
            stage.integers[4] = 0;
        } else if (stage.integers[1] == 1) {
            stage.integers[1] = 2;
            stage.integers[2] = 255;
            stage.integers[3] = 255;
            stage.integers[4] = 0;
        } else if (stage.integers[1] == 2) {
            stage.integers[1] = 3;
            stage.integers[2] = 0;
            stage.integers[3] = 255;
            stage.integers[4] = 0;
        } else {
            stage.integers[1] = 0;
            stage.integers[2] = 0;
            stage.integers[3] = 0;
            stage.integers[4] = 255;
        }
        effect(EffectKind::BossCharge, {{stage.integers[2], stage.integers[3], stage.integers[4]}});
        stage.reals[0] = math.store(
            math.add(math.mul(randomReal(1200.0), math.constant(0.001)), math.constant(-2.1707963267949)));
        stage.reals[1] = stage.reals[0];
        const auto cosine = trig::cosine(stage.reals[0]);
        enemy().parameters.values[0] =
            math.store(math.add(math.mul(cosine, math.constant(150.0)), math.constant(192.0)));
        const auto sine = trig::sine(stage.reals[0]);
        enemy().parameters.values[1] =
            math.store(math.add(math.mul(sine, math.constant(150.0)), math.constant(224.0)));
        castPose();
    } else if (signedWord(stage.integers[0]) >= 290 || signedWord(stage.integers[0]) <= 50) {
        for (unsigned i = 0; i < 2; ++i) {
            std::uint64_t x = 0, y = 0;
            do {
                const auto angle = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
                const auto radius = math.store(math.mul(randomReal(1300.0), math.constant(0.1)));
                auto value = trig::cosine(stage.reals[i]);
                const auto xbase =
                    math.store(math.add(math.mul(value, math.constant(220.0)), math.constant(192.0)));
                value = trig::cosine(angle);
                x = math.store(math.add(math.mul(value, math.load(radius)), math.load(xbase)));
                value = trig::sine(stage.reals[i]);
                const auto ybase =
                    math.store(math.add(math.mul(value, math.constant(220.0)), math.constant(224.0)));
                value = trig::sine(angle);
                y = math.store(math.add(math.mul(value, math.load(radius)), math.load(ybase)));
            } while (
                compare(math.load(x), math.constant(0.)) < 0 || compare(math.load(x), math.constant(384.0)) > 0 ||
                compare(math.load(y), math.constant(0.)) < 0 || compare(math.load(y), math.constant(448.0)) > 0);
            const auto slot = allocate_projectile(
                projectiles,
                {BulletKind::Bead, 0, {{stage.integers[2], stage.integers[3], stage.integers[4]}}, 0, 255, 1});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = x;
            b.position.y = y;
            const auto direction = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
            b.velocity.x = math.store(trig::cosine(direction));
            b.velocity.y = math.store(trig::sine(direction));
            b.values[0] = 0;
            b.behavior = ProjectileBehavior::SurpriseBurst;
        }
        stage.reals[0] = math.store(math.add(math.load(stage.reals[0]), math.constant(0.03490658503988667)));
        stage.reals[1] = math.store(math.sub(math.load(stage.reals[1]), math.constant(0.03490658503988667)));
        if (stage.integers[0] == 20)
            effect(EffectKind::BossCharge,
                   {{255u - stage.integers[2], 255u - stage.integers[3], 255u - stage.integers[4]}});
    } else if (stage.integers[0] == 60) {
        const auto slot = allocate_projectile(
            projectiles, {BulletKind::LargeOrb,
                          0,
                          {{255u - stage.integers[2], 255u - stage.integers[3], 255u - stage.integers[4]}},
                          2,
                          255,
                          0});
        if (slot == -1) return;
        auto& b = links[static_cast<std::uint32_t>(slot)];
        b.position.x = enemy().position.x;
        b.position.y = enemy().position.y;
        b.behavior = ProjectileBehavior::SurpriseReturn;
        b.clearProtected = 1;
    }
}

void ExtraBoss::higherSelf() {
    if (stage.frame == 1)
        target(120.0, 30.0);
    else if (stage.frame == 150) {
        actions.beginAttack(60, stage.bossHpMultiplier * 23000u, spells::HigherSelf);
        stage.integers[1] = 1;
    }
    if (signedFrame() < 250) return;
    stage.integers[0] = static_cast<std::uint32_t>(signedRemainder(stage.frame, 600));
    const auto period = stage.integers[0];
    if (period == 250 || period == 350 || period == 450 || period == 550) {
        auto value = math.mul(randomReal(200.0), math.constant(0.1));
        stage.reals[0] = math.store(period == 350 || period == 450 ? math.sub(math.constant(344.0), value)
                                                                   : math.add(value, math.constant(40.0)));
        value = math.mul(randomReal(200.0), math.constant(0.1));
        stage.reals[1] = math.store(period == 450 || period == 550 ? math.sub(math.constant(408.0), value)
                                                                   : math.add(value, math.constant(40.0)));
        effectAt(EffectKind::Charge, {{255, 0, 0}}, stage.reals[0], stage.reals[1]);
        if (period == 250) stage.integers[1] = 0u - stage.integers[1];
    } else if (period == 290 || period == 390 || period == 490 || period == 590) {
        const auto start = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
        for (unsigned i = 0; i < 32; ++i) {
            const auto slot = allocate_projectile(
                projectiles, {BulletKind::Round, period >= 490 ? 3 : 2, {{255, 0, 0}}, 0, 255, 0});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.behavior = ProjectileBehavior::HigherSelf;
            b.position.x = stage.reals[0];
            b.position.y = stage.reals[1];
            const auto direction =
                math.store(math.add(math.mul(math.mul(math.integer(i), math.constant(0.1963495408493625)),
                                             math.integer(stage.integers[1])),
                                    math.load(start)));
            auto value = trig::cosine(direction);
            b.velocity.x = math.store(math.mul(value, math.constant(20.0)));
            value = trig::sine(direction);
            b.velocity.y = math.store(math.mul(value, math.constant(20.0)));
            b.counters[0] = 32;
            b.counters[1] = i;
        }
    } else if (period == 50) {
        effect(EffectKind::BossCharge, {{255, 0, 255}});
        castPose();
    } else if (period == 90) {
        const auto dx = math.store(math.sub(math.load(world.player.position.x), math.load(enemy().position.y)));
        const auto dy = math.store(math.sub(math.load(world.player.position.y), math.load(enemy().position.y)));
        const auto start = math.store(math.sub(trig::atan2(dy, dx), math.constant(angle::pi)));
        for (unsigned i = 0; i < 48; ++i) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Orb, 1, {{255, 0, 255}}, 2, 255, 0});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.behavior = ProjectileBehavior::HigherSelf;
            b.position.x = enemy().position.x;
            b.position.y = enemy().position.y;
            const auto direction = math.store(
                math.sub(math.load(start), math.mul(math.mul(math.integer(i), math.constant(0.130899693899575)),
                                                    math.integer(stage.integers[1]))));
            auto value = trig::cosine(direction);
            b.velocity.x = math.store(math.mul(value, math.constant(65.0)));
            value = trig::sine(direction);
            b.velocity.y = math.store(math.mul(value, math.constant(65.0)));
            b.counters[0] = 96;
            b.counters[1] = i * 2u;
        }
    } else if (period == 150) {
        auto value = randomReal(260.0);
        enemy().parameters.values[0] = math.store(math.add(value, math.constant(62.0)));
        value = randomReal(400.0);
        enemy().parameters.values[1] =
            math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(120.0)));
    }
}

void ExtraBoss::akashicRecord() {
    if (stage.frame == 1) {
        enemy().approach({fp::bits(344.0), fp::bits(80.0)}, {fp::bits(30.0), fp::bits(30.0)});
    } else if (stage.frame == 150) {
        actions.beginAttack(60, stage.bossHpMultiplier * 20000u, spells::AkashicRecord);
    } else if (stage.frame == 210) {
        effect(EffectKind::BossCharge, {{255, 0, 0}});
        stage.reals[0] = fp::bits(0.02);
        castPose();
    } else if (stage.frame == 250) {
        const auto slot = allocate_projectile(projectiles, {BulletKind::GiantOrb, 1, {{255, 0, 0}}, 2, 255, 1});
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = enemy().position.x;
            b.position.y = enemy().position.y;
            b.behavior = ProjectileBehavior::AkashicRecord;
            b.clearProtected = 1;
        }
        enemy().behavior = EnemyBehavior::Idle;
    }
}

void ExtraBoss::brane() {
    auto& s = projectiles.bubbles[0];
    if (stage.frame == 1) {
        actions.beginAttack(76, stage.bossHpMultiplier * 25000u, spells::Brane);
        enemy().contactDisabled = 1;
    } else if (stage.frame == 60) {
        effect(EffectKind::BossCharge, {{200, 0, 200}});
        castPose();
    } else if (stage.frame == 100) {
        s.targetRadius = fp::bits(180.0);
        projectiles.sounds.raise(SoundCue::Bubble);
        for (unsigned i = 0; i < 3; ++i) {
            const auto a = randomReal(6283.0);
            stage.reals[i] = math.store(math.mul(a, math.constant(0.001)));
        }
        stage.reals[3] = fp::bits(angle::pi);
        stage.reals[5] = 0;
        stage.reals[6] = fp::bits(8.0);
        stage.reals[7] = 0;
        stage.reals[10] = fp::bits(0.0038);
        stage.reals[11] = fp::bits(0.0048);
        stage.reals[12] = fp::bits(0.0058);
    } else if (stage.frame == 160)
        target(224.0, 20.0);
    else if (stage.frame == 220) {
        s.behavior = BubbleBehavior::Brane;
        s.values[0] = 0;
        for (unsigned i = 1; i <= 9; ++i)
            for (unsigned j = 0; j <= 9; ++j) {
                const auto slot = allocate_projectile(
                    projectiles, {BulletKind::Pearl, 0, {{255u - i * 25u, 0, i * 25u}}, 2, 255, 1});
                if (slot == -1) continue;
                auto value = trig::cosine(math.store(math.mul(math.integer(j), math.constant(0.6283185307179601))));
                const auto cx = math.store(value);
                value = trig::sine(math.store(math.mul(math.integer(i), math.constant(0.31415926535898003))));
                world.ex_vectors[i * 10u + j].x = binary_float::to_binary32(math.mul(value, math.load(cx)));
                value = trig::sine(math.store(math.mul(math.integer(j), math.constant(0.6283185307179601))));
                const auto sy = math.store(value);
                value = trig::sine(math.store(math.mul(math.integer(i), math.constant(0.31415926535898003))));
                world.ex_vectors[i * 10u + j].y = binary_float::to_binary32(math.mul(value, math.load(sy)));
                value = trig::cosine(math.store(math.mul(math.integer(i), math.constant(0.31415926535898003))));
                world.ex_vectors[i * 10u + j].z = binary_float::to_binary32(value);
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.position.x = math.store(math.add(
                    math.mul(binary_float::finite_binary32(world.ex_vectors[j].x), math.load(stage.reals[5])),
                    math.load(s.position.x)));
                b.position.y = math.store(math.add(
                    math.mul(binary_float::finite_binary32(world.ex_vectors[j].y), math.load(stage.reals[5])),
                    math.load(s.position.y)));
                b.behavior = ProjectileBehavior::Stationary;
                b.clearProtected = 1;
                links[i * 10u + j].linkedSlot() = static_cast<std::uint32_t>(slot);
            }
        for (unsigned i = 0; i < 2; ++i) {
            const auto slot = allocate_projectile(
                projectiles, {BulletKind::Round, 0, {{255u - i * 255u, 0, i * 255u}}, 2, 255, 1});
            if (slot == -1) continue;
            world.ex_vectors[i].x = 0;
            world.ex_vectors[i].y = 0;
            const auto value = trig::cosine(math.store(math.mul(math.integer(i), math.constant(angle::pi))));
            world.ex_vectors[i].z = binary_float::to_binary32(value);
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = math.store(
                math.add(math.mul(binary_float::finite_binary32(world.ex_vectors[i].x), math.load(stage.reals[5])),
                         math.load(s.position.x)));
            b.position.y = math.store(
                math.add(math.mul(binary_float::finite_binary32(world.ex_vectors[i].y), math.load(stage.reals[5])),
                         math.load(s.position.y)));
            b.behavior = ProjectileBehavior::Stationary;
            b.clearProtected = 1;
            links[i].linkedSlot() = static_cast<std::uint32_t>(slot);
        }
    } else if (stage.frame == 260)
        enemy().parameters.values[1] = fp::bits(50.0);
    if (signedFrame() < 220) return;
    constexpr std::array<double, 4> increments{{0.003, 0.004, 0.005, 0.0152}};
    for (unsigned i = 0; i < 4; ++i)
        stage.reals[i] = math.store(math.add(math.load(stage.reals[i]), math.constant(increments[i])));
    easeInPlace(stage.reals[5], stage.reals[6], fp::bits(150.0), math.precision);
    easeInPlace(stage.reals[6], fp::bits(180.0), fp::bits(150.0), math.precision);
    const auto rotate = [&](unsigned index) {
        for (unsigned axis = 0; axis < 3; ++axis) {
            const auto sine = trig::sine(stage.reals[axis]);
            const auto angle =
                math.store(math.add(math.mul(sine, math.constant(0.0025)), math.load(stage.reals[10u + axis])));
            stage6_rotate_float3(axis, world.ex_vectors[index], angle, math.precision);
        }
        const auto slot = links[index].linkedSlot();
        auto& b = links[slot];
        b.position.x = math.store(
            math.add(math.mul(binary_float::finite_binary32(world.ex_vectors[index].x), math.load(stage.reals[5])),
                     math.load(s.position.x)));
        b.position.y = math.store(
            math.add(math.mul(binary_float::finite_binary32(world.ex_vectors[index].y), math.load(stage.reals[5])),
                     math.load(s.position.y)));
        const auto z = binary_float::finite_binary32(world.ex_vectors[index].z);
        b.opacity = index < 2
                        ? colorInteger(math.add(math.mul(z, math.constant(100.0)), math.constant(145.0)))
                        : colorInteger(math.div(math.mul(z, math.constant(86.5)), math.constant(1.732))) + 168u;
    };
    for (unsigned i = 1; i <= 9; ++i)
        for (unsigned j = 0; j <= 9; ++j)
            rotate(i * 10u + j);
    for (unsigned i = 0; i < 2; ++i)
        rotate(i);
}

void ExtraBoss::parallelMaze() {
    if (stage.frame == 1)
        target(120.0, 30.0);
    else if (stage.frame == 80) {
        effect(EffectKind::BossCharge, {{0, 0, 255}});
        castPose();
    } else if (stage.frame == 110) {
        effect(EffectKind::BossCharge, {{0, 255, 0}});
        stage.integers[3] = randomInteger(1);
        stage.reals[0] = fp::bits(-angle::halfPi);
    } else if (stage.frame == 150) {
        actions.beginAttack(90, stage.bossHpMultiplier * 24000u, spells::ParallelMaze);
        enemy().parameters.values[0] = fp::bits(-230.0);
        enemy().parameters.values[1] = 0;
        enemy().parameters.values[2] = fp::bits(60.0);
        enemy().parameters.values[3] = fp::bits(30.0);
    } else if (signedFrame() >= 280) {
        if (stage.frame == 900) {
            enemy().parameters.values[0] = fp::bits(212.0);
            enemy().parameters.values[1] = fp::bits(90.0);
            enemy().parameters.values[2] = fp::bits(100.0);
            enemy().parameters.values[3] = fp::bits(30.0);
        } else if (stage.frame == 1160) {
            effect(EffectKind::BossCharge, {{255, 0, 0}});
            enemy().parameters.values[0] = fp::bits(192.0);
            castPose();
        } else if (signedFrame() >= 1200 && signedRemainder(stage.frame, 6) == 0) {
            StageScript::emit({{BulletKind::Petal, 2, {{255, 0, 0}}, 0, 255, 1},
                               enemy().position.x,
                               math.store(math.sub(math.load(enemy().position.y), math.constant(50.0))),
                               2,
                               fp::bits(angle::pi),
                               fp::bits(1.5),
                               stage.reals[0],
                               1,
                               LaunchPattern::Straight});
            auto negative = math.load(stage.reals[0]);
            negative.negative = !negative.negative;
            StageScript::emit({{BulletKind::Petal, 2, {{255, 0, 0}}, 0, 255, 1},
                               enemy().position.x,
                               math.store(math.sub(math.load(enemy().position.y), math.constant(50.0))),
                               2,
                               fp::bits(angle::pi),
                               fp::bits(1.7),
                               math.store(math.mul(negative, math.constant(1.3))),
                               1,
                               LaunchPattern::Straight});
            stage.reals[0] = math.store(math.add(math.load(stage.reals[0]), math.constant(0.18)));
        }
        const auto residue = signedRemainder(stage.frame, 240);
        if (residue == 40 || residue == 160) {
            const bool reverse = residue == 160;
            auto value = randomReal(800.0);
            const auto shift = math.store(math.mul(value, math.constant(0.01)));
            value = randomReal(400.0);
            const auto speed = math.store(math.add(math.mul(value, math.constant(0.001)), math.constant(1.2)));
            const auto top = randomInteger(24), bottom = randomInteger(24);
            const auto spawn = [&](unsigned i, std::uint64_t y) {
                const auto slot = allocate_projectile(
                    projectiles,
                    {BulletKind::Core, 1, reverse ? Color{{0, 255, 0}} : Color{{0, 0, 255}}, 0, 255, 1});
                if (slot == -1) return;
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.position.x = math.store(
                    reverse ? math.sub(math.add(math.constant(384.0), math.load(shift)), math.integer(i * 16u))
                            : math.add(math.sub(math.integer(0), math.load(shift)), math.integer(i * 16u)));
                b.position.y = y;
                b.velocity.x = reverse ? (speed ^ fp::signMask) : speed;
                b.velocity.y = fp::bits(0.4);
                b.behavior = reverse ? ProjectileBehavior::ParallelMazeReverse : ProjectileBehavior::ParallelMaze;
                b.clearProtected = 1;
                b.counters[0] = reverse ? 1u : 0u;
            };
            for (unsigned i = 0; i <= 24; ++i) {
                spawn(i, fp::bits(-8.0));
                if (i == top)
                    for (unsigned j = 1; j <= 2; ++j)
                        spawn(i, math.store(math.integer(j * 16u - 8u)));
                if (i == bottom)
                    for (unsigned j = 1; j <= 2; ++j)
                        spawn(i, math.store(math.integer(0xfffffff8u - j * 16u)));
            }
        }
        if (signedRemainder(stage.frame, 100) == 0) {
            stage.integers[3] = 1u - stage.integers[3];
            projectiles.sounds.raise(SoundCue::Switch);
        }
    }
}

void ExtraBoss::cosmicDance() {
    if (stage.frame == 1) {
        actions.beginAttack(70, 20000, spells::CosmicDance);
        stage.reals[0] = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
    } else if (stage.frame == 120) {
        const auto initialize = [&](unsigned i, bool outer) {
            auto& s = projectiles.bubbles[i];
            s.active = 1;
            s.values[0] = math.store(math.mul(math.integer(i), math.constant(1.2566370614359201)));
            s.values[1] = fp::bits(outer ? 145.0 : 280.0);
            s.values[2] = fp::bits(outer ? -0.0048 : 0.0062);
            s.values[3] = 0;
            auto value = trig::cosine(s.values[0]);
            s.position.x = math.store(math.add(math.mul(value, math.load(s.values[1])), math.constant(192.0)));
            value = trig::sine(s.values[0]);
            s.position.y = math.store(math.add(math.mul(value, math.load(s.values[1])), math.constant(90.0)));
            s.radius = 0;
            s.targetRadius = fp::bits(80.0);
            s.color[0] = fp::bits(0.9);
            s.color[1] = fp::bits(0.2);
            s.color[2] = fp::bits(0.7);
            s.behavior = BubbleBehavior::CosmicDance;
            s.touching = 0;
            s.phase = BubblePhase::Forming;
        };
        for (unsigned i = 0; i <= 4; ++i)
            if (i != 1) initialize(i, false);
        for (unsigned i = 10; i <= 14; ++i)
            initialize(i, true);
        projectiles.sounds.raise(SoundCue::Bubble);
        castPose();
    } else if (stage.frame == 240) {
        effect(EffectKind::BossCharge, {{240, 0, 200}});
        castPose();
    } else if (stage.frame == 280) {
        for (unsigned i = 0; i < 5; ++i) {
            auto& a = projectiles.bubbles[i];
            a.phase = BubblePhase::Active;
            a.radius = a.targetRadius;
            auto& b = projectiles.bubbles[i + 10u];
            b.phase = BubblePhase::Active;
            b.radius = b.targetRadius;
        }
    } else if (stage.frame == 540) {
        effect(EffectKind::BossCharge, {{200, 0, 240}});
        castPose();
    }
    if (signedFrame() >= 580 && signedRemainder(stage.frame, 20) == 0) {
        for (unsigned i = 0; i < 12; ++i) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Pellet, 0, {{200, 0, 240}}, 0, 255, 1});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.values[0] = math.store(
                math.add(math.mul(math.integer(i), math.constant(0.5235987755983)), math.load(stage.reals[0])));
            b.values[1] = fp::bits(40.0);
            auto value = trig::cosine(b.values[0]);
            b.position.x =
                math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(enemy().position.x)));
            value = trig::sine(b.values[0]);
            b.position.y =
                math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(enemy().position.y)));
            b.behavior = ProjectileBehavior::CosmicDance;
        }
        const auto value = randomReal(180.0);
        stage.reals[0] = math.store(math.sub(math.load(stage.reals[0]),
                                             math.add(math.mul(value, math.constant(0.001)), math.constant(0.11))));
    }
}

void ExtraBoss::skylark() {
    const auto pulse = [&](unsigned mode, double radius, bool initial = false) {
        const auto slot =
            allocate_projectile(projectiles, {BulletKind::PulseRing, 3, {{255, 255, 255}}, 0, 255, 1});
        if (slot == -1) return;
        auto& b = links[static_cast<std::uint32_t>(slot)];
        b.counters[0] = 0;
        b.counters[1] = mode;
        b.values[0] = fp::bits(radius);
        b.position.x = initial ? fp::bits(192.0) : stage.reals[0];
        b.position.y = initial ? fp::bits(150.0) : stage.reals[1];
        b.behavior = ProjectileBehavior::SkylarkWing;
        b.contactDisabled = 1;
        b.clearProtected = 1;
    };
    const auto follow = [&](bool player_y, double rate) {
        easeInPlace(stage.reals[0], world.player.position.x, stage.reals[2], math.precision);
        easeInPlace(stage.reals[1], player_y ? world.player.position.y : fp::bits(100.0), stage.reals[2],
                    math.precision);
        easeInPlace(stage.reals[2], fp::bits(1.0), fp::bits(rate), math.precision);
    };
    const auto corners = [&](Color color) {
        effectAt(EffectKind::Charge, color, 0, 0);
        effectAt(EffectKind::Charge, color, 0, fp::bits(448.0));
        effectAt(EffectKind::Charge, color, fp::bits(384.0), 0);
        effectAt(EffectKind::Charge, color, fp::bits(384.0), fp::bits(448.0));
    };
    const auto radial = [&](std::uint64_t angle, double speed, Number radius, Color color) {
        const auto slot = allocate_projectile(projectiles, {BulletKind::Petal, 0, color, 0, 255, 0});
        if (slot == -1) return;
        auto& b = links[static_cast<std::uint32_t>(slot)];
        b.counters[0] = 0;
        auto value = trig::cosine(angle);
        b.velocity.x = math.store(math.mul(value, math.constant(speed)));
        value = trig::sine(angle);
        b.velocity.y = math.store(math.mul(value, math.constant(speed)));
        value = trig::cosine(math.store(math.add(math.load(angle), math.constant(angle::pi))));
        b.position.x = math.store(math.add(math.mul(value, radius), math.constant(192.0)));
        value = trig::sine(math.store(math.add(math.load(angle), math.constant(angle::pi))));
        b.position.y = math.store(math.add(math.mul(value, radius), math.constant(224.0)));
        b.behavior = ProjectileBehavior::SkylarkTrail;
        b.angle = angle;
    };
    if (stage.frame == 1) {
        target(150.0, 20.0);
        return;
    }
    if (stage.frame == 150) {
        pulse(0, 80.0, true);
        castPose();
        return;
    }
    if (stage.frame == 210) {
        world.boss.animation.entryState = 4;
        stage.reals[0] = enemy().position.x;
        stage.reals[1] = enemy().position.y;
        stage.reals[2] = fp::bits(200.0);
        enemy().behavior = EnemyBehavior::Idle;
        enemy().position.x = fp::bits(90000.0);
        enemy().position.y = fp::bits(90000.0);
        return;
    }
    if (stage.frame == 300) {
        actions.beginAttack(100, 0, spells::Skylark);
        return;
    }
    if (stage.frame == 380) {
        for (auto x : {60.0, 324.0, 192.0})
            effectAt(EffectKind::Charge, {{255, 127, 0}}, fp::bits(x), 0);
        return;
    }
    if (signedFrame() >= 420 && signedFrame() <= 1999) {
        if (signedRemainder(stage.frame, 2) != 0) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Pellet, 0, {{255, 127, 0}}, 0, 255, 0});
            if (slot != -1) {
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.counters[0] = 0;
                auto value = randomReal(200.0);
                b.velocity.x = math.store(math.add(math.mul(value, math.constant(0.001)), math.constant(-0.1)));
                value = randomReal(500.0);
                b.velocity.y = math.store(math.add(math.mul(value, math.constant(0.001)), math.constant(2.0)));
                value = randomReal(4240.0);
                b.position.x = math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(-20.0)));
                b.position.y = fp::bits(-8.0);
                b.behavior = ProjectileBehavior::SkylarkAnchor;
            }
        }
        constexpr std::array<double, 6> radii{{80.0, 100.0, 120.0, 140.0, 160.0, 250.0}};
        for (unsigned i = 0; i < 6; ++i)
            if (stage.frame == 600u + i * 200u) {
                pulse(1, radii[i]);
                break;
            }
        if (stage.frame == 1999) {
            projectiles.clearBullets(BulletClear::All);
            stage.reals[10] = fp::bits(-60.0);
            stage.reals[11] = fp::bits(444.0);
        }
        if (signedFrame() >= 210) follow(false, 50.0);
        return;
    }
    if (signedFrame() >= 2000 && signedFrame() <= 3999) {
        if (stage.frame == 2000) {
            effectAt(EffectKind::Charge, {{0, 200, 40}}, fp::bits(10.0), 0);
            effectAt(EffectKind::Charge, {{230, 0, 0}}, fp::bits(374.0), 0);
        }
        if (signedRemainder(stage.frame, 3) == 0 && signedFrame() <= 3860)
            for (unsigned side = 0; side < 2; ++side) {
                const auto color = side ? Color{{230, 0, 0}} : Color{{0, 200, 40}};
                const auto slot = allocate_projectile(projectiles, {BulletKind::Tile, 0, color, 0, 255, 0});
                if (slot == -1) continue;
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.counters[0] = 0;
                b.velocity.x = 0;
                b.velocity.y = fp::bits(side ? 1.9 : 1.4);
                b.position.x = stage.reals[10u + side];
                b.position.y = fp::bits(-8.0);
                b.behavior = ProjectileBehavior::SkylarkAnchor;
                b.angle = fp::bits(angle::halfPi);
            }
        stage.reals[10] = math.store(math.add(math.load(stage.reals[10]), math.constant(1.95)));
        if (compare(math.constant(444.0), math.load(stage.reals[10])) < 0)
            stage.reals[10] = math.store(math.sub(math.load(stage.reals[10]), math.constant(504.0)));
        stage.reals[11] = math.store(math.sub(math.load(stage.reals[11]), math.constant(2.37)));
        if (compare(math.constant(-60.0), math.load(stage.reals[11])) > 0)
            stage.reals[11] = math.store(math.add(math.load(stage.reals[11]), math.constant(504.0)));
        if (signedRemainder(stage.frame, 200) == 100 && signedFrame() <= 3860) pulse(1, 140.0);
        if (stage.frame == 3999) {
            projectiles.clearBullets(BulletClear::All);
            stage.integers[0] = 0;
        }
        follow(false, 50.0);
        return;
    }
    if (signedFrame() < 4000) return;
    if (signedFrame() < 5500) {
        if (signedRemainder(stage.frame, 250) == 90)
            corners(stage.integers[0] == 0 ? Color{{0, 0, 255}} : Color{{255, 255, 0}});
        else if (signedRemainder(stage.frame, 250) == 130) {
            auto angle = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
            const auto color = stage.integers[0] == 0 ? Color{{0, 0, 255}} : Color{{255, 255, 0}};
            for (unsigned i = 0; i < 80; ++i) {
                radial(angle, 1.1, math.constant(310.0), color);
                angle = math.store(math.add(math.load(angle), math.constant(0.07853981633974501)));
            }
            stage.integers[0] = 1u - stage.integers[0];
        }
    } else if (stage.frame == 5720)
        corners({{255, 0, 255}});
    else if (stage.frame == 5760) {
        for (unsigned i = 0; i < 80; ++i) {
            if (i <= 3) {
                auto angle = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
                for (unsigned j = 0; j < 110; ++j) {
                    radial(angle, 1.415, math.integer(i * 10u + 310u), {{255, 0, 255}});
                    angle = math.store(math.add(math.load(angle), math.constant(0.05711986642890546)));
                }
            } else
                for (unsigned j = 0; j < 6; ++j)
                    radial(math.store(math.mul(math.integer(j), math.constant(1.0471975511966))), 1.415,
                           math.integer(i * 10u + 310u), {{255, 0, 255}});
        }
    }
    if (signedRemainder(stage.frame, 200) == 100) pulse(2, 100.0);
    if (stage.frame == 4000) stage.reals[2] = fp::bits(120.0);
    follow(true, 20.0);
}

void ExtraBoss::white() {
    if (stage.frame == 200) {
        actions.beginAttack(62, 0, spells::White);
        enemy().behavior = EnemyBehavior::Idle;
    } else if (stage.frame == 300) {
        effectAt(EffectKind::Charge, {{254, 254, 254}}, fp::bits(192.0), fp::bits(224.0));
        stage.reals[0] = fp::bits(0.05);
        stage.integers[0] = 6;
    }
    if (signedFrame() < 340 || signedRemainder(stage.frame, 150) != 40) return;
    effectAt(EffectKind::Flash, {{254, 254, 254}}, fp::bits(192.0), fp::bits(224.0));
    auto value = randomReal(6283.0);
    enemy().parameters.values[0] = math.store(math.mul(value, math.constant(0.001)));
    value = randomReal(6283.0);
    enemy().parameters.values[1] = math.store(math.mul(value, math.constant(0.001)));
    for (unsigned i = 0; i < 16; ++i) {
        for (unsigned j = 0; j < 10; ++j) {
            const auto slot =
                allocate_projectile(projectiles, {BulletKind::SolidRice, 2, {{254, 254, 254}}, 0, 255, 0});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.behavior = ProjectileBehavior::White;
            b.values[0] = math.store(math.add(math.mul(math.integer(j), math.constant(0.6283185307179601)),
                                              math.load(enemy().parameters.values[0])));
            b.values[1] = enemy().parameters.values[1];
            b.values[2] = fp::bits(0.01);
            b.values[3] = fp::bits(1.0);
            b.position.x = fp::bits(192.0);
            b.position.y = fp::bits(224.0);
            value = trig::sine(b.values[1]);
            b.angle = math.store(math.add(math.mul(value, math.constant(0.1)), math.load(b.values[0])));
            b.age = 0xfffffffeu - i * 5u;
        }
        enemy().parameters.values[1] =
            math.store(math.add(math.load(enemy().parameters.values[1]), math.load(stage.reals[0])));
    }
    stage.reals[0] = math.store(math.mul(math.load(stage.reals[0]), math.constant(-1.0)));
    if (signedFrame() < 700) return;
    value = randomReal(6283.0);
    enemy().parameters.values[0] = math.store(math.mul(value, math.constant(0.001)));
    for (std::uint32_t i = 0; signedWord(i) < signedWord(stage.integers[0]); ++i) {
        const auto slot = allocate_projectile(projectiles, {BulletKind::Halo, 1, {{254, 254, 254}}, 0, 255, 1});
        if (slot == -1) continue;
        auto& b = links[static_cast<std::uint32_t>(slot)];
        const auto angle = math.store(math.add(
            math.mul(math.div(math.constant(angle::twoPi), math.integer(stage.integers[0])), math.integer(i)),
            math.load(enemy().parameters.values[0])));
        b.behavior = ProjectileBehavior::WhiteFragment;
        value = randomReal(6283.0);
        b.values[0] = math.store(math.mul(value, math.constant(0.001)));
        const auto positive = randomInteger(1) != 0;
        value = randomReal(100.0);
        value = math.add(math.mul(value, math.constant(0.0001)), math.constant(0.003));
        if (!positive) value.negative = !value.negative;
        b.values[1] = math.store(value);
        b.position.x = fp::bits(192.0);
        b.position.y = fp::bits(224.0);
        value = trig::cosine(angle);
        b.velocity.x = math.store(math.mul(value, math.constant(0.3)));
        value = trig::sine(angle);
        b.velocity.y = math.store(math.mul(value, math.constant(0.3)));
        value = randomReal(6283.0);
        b.angle = math.store(math.mul(value, math.constant(0.001)));
        b.contactDisabled = 1;
        b.clearProtected = 1;
    }
    stage.integers[0] += 2;
}

void ExtraBoss::future() {
    if (stage.frame == 200) {
        actions.beginAttack(90, stage.bossHpMultiplier * 27000u, spells::Future);
    } else if (stage.frame == 300) {
        effect(EffectKind::BossCharge, {{255, 0, 0}});
        effectAt(EffectKind::PlayerCharge, {{255, 0, 0}}, world.player.position.x, world.player.position.y);
    }
    if (signedFrame() < 340) return;
    if (stage.frame == 340) {
        stage.reals[0] = enemy().position.x;
        stage.reals[1] = enemy().position.y;
        stage.reals[2] = world.player.position.x;
        stage.reals[3] = world.player.position.y;
        stage.integers[0] = 100;
        stage.integers[1] = 90000;
        stage.integers[2] = 0;
        effectAt(EffectKind::Flash, {{255, 0, 0}}, stage.reals[0], stage.reals[1]);
        effectAt(EffectKind::Flash, {{255, 0, 0}}, stage.reals[2], stage.reals[3]);
        auto value = randomReal(6283.0);
        const auto angle0 = math.store(math.mul(value, math.constant(0.001)));
        value = randomReal(6283.0);
        const auto angle1 = math.store(math.mul(value, math.constant(0.001)));
        for (unsigned i = 0; i < 16; ++i) {
            const auto parent = static_cast<std::uint32_t>(
                allocate_projectile(projectiles, {BulletKind::Round, 0, {{255, 0, 0}}, 2, 255, 1}));
            if (parent != 0xffffffffu) {
                auto& b = links[parent];
                b.values[0] = math.store(
                    math.add(math.mul(math.integer(i), math.constant(0.392699081698725)), math.load(angle0)));
                b.values[1] = fp::bits(600.0);
                value = trig::cosine(b.values[0]);
                b.position.x =
                    math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(stage.reals[2])));
                value = trig::sine(b.values[0]);
                b.position.y =
                    math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(stage.reals[3])));
                b.behavior = ProjectileBehavior::FutureOrbit;
                b.clearProtected = 1;
            }
            const auto slot = allocate_projectile(projectiles, {BulletKind::Round, 0, {{255, 0, 0}}, 2, 255, 1});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.counters[0] = parent;
            b.counters[1] = i;
            b.counters[2] = (i & 1u) * 60u;
            b.values[0] = math.store(
                math.add(math.mul(math.integer(i), math.constant(0.392699081698725)), math.load(angle1)));
            b.values[1] = fp::bits(50.0);
            value = trig::cosine(b.values[0]);
            b.position.x = math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(stage.reals[0])));
            value = trig::sine(b.values[0]);
            b.position.y = math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(stage.reals[1])));
            b.behavior = ProjectileBehavior::Future;
            b.clearProtected = 1;
        }
    }
    easeInPlace(stage.reals[0], enemy().position.x, fp::bits(100.0), math.precision);
    easeInPlace(stage.reals[1], enemy().position.y, fp::bits(100.0), math.precision);
    easeInPlace(stage.reals[2], enemy().position.x, fp::bits(150.0), math.precision);
    easeInPlace(stage.reals[3], enemy().position.y, fp::bits(150.0), math.precision);
    if (signedRemainder(stage.frame, 50) == 0) {
        StageScript::emit({{BulletKind::Tile, 0, {{255, 0, 0}}, 0, 255, 1},
                           enemy().position.x,
                           enemy().position.y,
                           16,
                           fp::bits(0.392699081698725),
                           fp::bits(2.0),
                           0,
                           0,
                           LaunchPattern::Straight});
        StageScript::emit({{BulletKind::Tile, 0, {{255, 0, 0}}, 0, 255, 1},
                           enemy().position.x,
                           enemy().position.y,
                           16,
                           fp::bits(0.392699081698725),
                           fp::bits(1.7),
                           fp::bits(0.1963495408493625),
                           0,
                           LaunchPattern::Straight});
    }
    if (signedRemainder(stage.frame, 400) == 339) {
        auto value = randomReal(1600.0);
        enemy().parameters.values[0] =
            math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(112.0)));
        value = randomReal(400.0);
        enemy().parameters.values[1] =
            math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(70.0)));
    }
    if (signedWord(enemy().hp) <= 9000) {
        if (signedWord(stage.integers[1]) > 9000) {
            projectiles.clearBullets(BulletClear::RespectProtection);
            stage.integers[2] = 0;
        }
    } else if (signedWord(enemy().hp) <= 18000 && signedWord(stage.integers[1]) > 18000) {
        projectiles.clearBullets(BulletClear::RespectProtection);
        stage.integers[2] = 0;
    }
    stage.integers[1] = enemy().hp;
    ++stage.integers[2];
}

}
