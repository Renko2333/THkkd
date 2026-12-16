#include "simulation/stages/extra/ExtraBoss.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Rotation.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/projectile/BubbleContact.hpp"

namespace kaikeidou::stages {
namespace {
std::uint64_t trailSample(const ProjectilePools& projectiles, std::uint32_t sequence) {
    const auto sample = sequence - 50;
    const auto& source = projectiles.bullets[sample / 30];
    const auto channel = sample % 30;
    const auto pair = [](std::uint32_t low, std::uint32_t high) { return low | (std::uint64_t(high) << 32); };
    switch (channel) {
    case 0: return pair(static_cast<unsigned>(source.phase), static_cast<unsigned>(source.kind));
    case 1: return pair(static_cast<unsigned>(source.behavior), source.age);
    case 2: return pair(source.transitionTicks, source.grazeCooldown);
    case 3: return pair(source.color[0], source.color[1]);
    case 4: return source.color[2];
    case 5: return std::uint64_t(source.blend) << 32;
    case 6: return pair(source.opacity, source.clearProtected);
    case 7: return pair(source.slot, source.contactDisabled);
    case 8: return source.position.x;
    case 9: return source.position.y;
    case 10: return source.velocity.x;
    case 11: return source.velocity.y;
    case 12: return source.angle;
    case 13: return source.speed;
    case 14: return source.scale;
    case 15:
    case 16:
    case 17:
    case 18: {
        const auto i = (channel - 15) * 2;
        return pair(source.counters[i], source.counters[i + 1]);
    }
    case 19: return pair(source.animationTicks, source.animationFrame);
    default: return source.values[channel - 20];
    }
}
void claimGridLines(ProjectilePools& pool, std::uint32_t column, std::uint32_t row) {
    const auto at = [&](std::uint32_t x, std::uint32_t y) -> Projectile& { return pool.bullets[y * 10u + x]; };
    if (at(column, row).gridCell()) return;
    at(column, row).gridCell() = 1;
    constexpr std::array<std::array<int, 2>, 8> directions{
        {{{-1, 0}}, {{1, 0}}, {{0, -1}}, {{0, 1}}, {{-1, -1}}, {{-1, 1}}, {{1, -1}}, {{1, 1}}}};
    for (const auto& direction : directions) {
        const auto dx = direction[0], dy = direction[1];
        const auto origin_x = static_cast<std::int32_t>(column), origin_y = static_cast<std::int32_t>(row);
        for (auto x = origin_x + dx, y = origin_y + dy; x >= 0 && x <= 7 && y >= 0 && y <= 11; x += dx, y += dy) {
            const auto cell = at(static_cast<std::uint32_t>(x), static_cast<std::uint32_t>(y)).gridCell();
            if (cell == 1) {
                for (auto xx = origin_x + dx, yy = origin_y + dy; xx != x || yy != y; xx += dx, yy += dy)
                    at(static_cast<std::uint32_t>(xx), static_cast<std::uint32_t>(yy)).gridCell() = 1;
                break;
            }
            if (cell == 0) break;
        }
    }
}
}

void ExtraBoss::pandoraTurtle() {
    if (stage.frame == 1) {
        enemy().approach({fp::bits(192.0), fp::bits(150.0)}, {fp::bits(30.0), fp::bits(30.0)});
    } else if (stage.frame == 150) {
        actions.beginAttack(61, 27000, spells::PandoraTurtle);
        stage.reals[0] = fp::bits(192.0);
        stage.reals[1] = fp::bits(150.0);
        stage.reals[2] =
            math.store(math.add(math.mul(randomReal(6283.0), math.constant(0.001)), math.constant(-angle::halfPi)));
        stage.reals[3] = 0;
        if (randomInteger(1)) stage.reals[3] = math.store(math.mul(math.load(stage.reals[3]), math.constant(-1.0)));
        stage.reals[4] = fp::bits(80.0);
        stage.reals[5] = stage.reals[0];
        stage.reals[6] = stage.reals[1];
    } else if (stage.frame == 240) {
        const auto color = packedColor(0, 127, 255);
        allocate_effect(world.effects, projectiles.sounds,
                        {EffectKind::Charge, color, fp::bits(192.0), fp::bits(150.0)});
        castPose();
    } else if (stage.frame == 280) {
        for (unsigned i = 0; i < 6; ++i) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Round, 3, {{0, 127, 255}}, 2, 255, 1});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.counters[0] = i;
            b.values[0] = math.store(math.mul(math.integer(b.counters[0]), math.constant(1.0471975511966)));
            b.values[1] = stage.reals[4];
            auto value = trig::cosine(math.store(math.add(math.load(stage.reals[2]), math.load(b.values[0]))));
            b.position.x = math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(stage.reals[0])));
            value = trig::sine(math.store(math.add(math.load(stage.reals[2]), math.load(b.values[0]))));
            b.position.y = math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(stage.reals[1])));
            b.behavior = ProjectileBehavior::PandoraOrbit;
            b.clearProtected = 1;
            stage.integers[i] = static_cast<std::uint32_t>(slot);
        }
        for (unsigned i = 0; i < 6; ++i)
            for (unsigned j = 1; j <= 4; ++j) {
                const auto slot =
                    allocate_projectile(projectiles, {BulletKind::Pearl, 2, {{0, 127, 255}}, 2, 255, 1});
                if (slot == -1) continue;
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.counters[0] = i;
                b.counters[1] = i == 5 ? 0u : i + 1u;
                b.counters[2] = j;
                auto &first = links[stage.integers[b.counters[0]]], &second = links[stage.integers[b.counters[1]]];
                b.position.x = math.store(
                    math.add(math.mul(math.div(math.sub(math.load(second.position.x), math.load(first.position.x)),
                                               math.constant(5.0)),
                                      math.integer(b.counters[2])),
                             math.load(first.position.x)));
                const auto &first_y = links[stage.integers[b.counters[0]]],
                           &second_y = links[stage.integers[b.counters[1]]];
                b.position.y = math.store(math.add(
                    math.mul(math.div(math.sub(math.load(second_y.position.y), math.load(first_y.position.y)),
                                      math.constant(5.0)),
                             math.integer(b.counters[2])),
                    math.load(first_y.position.y)));
                b.behavior = ProjectileBehavior::PandoraChild;
                b.clearProtected = 1;
            }
        const auto slot = allocate_projectile(projectiles, {BulletKind::Pearl, 3, {{64, 255, 64}}, 2, 255, 1});
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.values[0] = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
            b.values[1] = 0;
            b.values[2] = 0;
            auto value = trig::cosine(b.values[0]);
            b.position.x = math.store(math.add(math.mul(value, math.constant(0.0)), math.load(stage.reals[0])));
            value = trig::sine(b.values[0]);
            b.position.y = math.store(math.add(math.mul(value, math.constant(0.0)), math.load(stage.reals[1])));
            b.behavior = ProjectileBehavior::PandoraTurn;
            b.clearProtected = 1;
        }
        effect(EffectKind::Flash, {{64, 64, 255}});
    }
    if (signedFrame() < 320) return;
    easeInPlace(stage.reals[0], stage.reals[5], fp::bits(30.0), math.precision);
    easeInPlace(stage.reals[1], stage.reals[6], fp::bits(30.0), math.precision);
    stage.integers[6] = static_cast<std::uint32_t>(signedRemainder(stage.frame, 940));
    if (signedWord(stage.integers[6]) >= 320 && signedWord(stage.integers[6]) <= 559) {
        if (signedRemainder(stage.integers[6], 4) == 0) {
            const auto vertex = static_cast<std::uint32_t>(signedWord(stage.integers[6] - 320u) / 40);
            const auto slot = allocate_projectile(projectiles, {BulletKind::Pearl, 0, {{255, 0, 0}}, 2, 255, 0});
            if (slot == -1) return;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = links[stage.integers[vertex]].position.x;
            b.position.y = links[stage.integers[vertex]].position.y;
            auto value = trig::cosine(math.store(math.add(
                math.mul(math.integer(vertex), math.constant(1.0471975511966)), math.load(stage.reals[2]))));
            b.values[0] = math.store(math.mul(value, math.constant(4.0)));
            value = trig::sine(math.store(math.add(math.mul(math.integer(vertex), math.constant(1.0471975511966)),
                                                   math.load(stage.reals[2]))));
            b.values[1] = math.store(math.mul(value, math.constant(4.0)));
            b.counters[0] = 9;
            b.behavior = ProjectileBehavior::PandoraDrift;
        }
    } else if ((signedWord(stage.integers[6]) >= 620 && signedWord(stage.integers[6]) <= 860) ||
               (signedWord(stage.integers[6]) >= 861 && signedWord(stage.integers[6]) <= 920)) {
        const bool speeding = signedWord(stage.integers[6]) <= 860;
        if (speeding && stage.integers[6] == 620) stage.reals[3] = 0;
        stage.reals[2] = math.store(math.add(math.load(stage.reals[2]), math.load(stage.reals[3])));
        easeInPlace(stage.reals[3], speeding ? fp::bits(0.05) : 0, fp::bits(speeding ? 40.0 : 30.0),
                    math.precision);
        if (signedRemainder(stage.integers[6], 40) < 20 && signedRemainder(stage.integers[6], 3) == 0) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Pearl, 1, {{200, 0, 250}}, 2, 255, 0});
            if (slot == -1) return;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = links[stage.integers[0]].position.x;
            b.position.y = links[stage.integers[0]].position.y;
            auto value = trig::cosine(stage.reals[2]);
            b.values[0] = math.store(math.add(value, value));
            value = trig::sine(stage.reals[2]);
            b.values[1] = math.store(math.add(value, value));
            b.counters[0] = 4;
            b.behavior = ProjectileBehavior::PandoraDrift;
        }
    } else if (stage.integers[6] == 100) {
        stage.reals[5] =
            math.store(math.add(math.mul(randomReal(1600.0), math.constant(0.1)), math.constant(112.0)));
        stage.reals[6] =
            math.store(math.add(math.mul(randomReal(800.0), math.constant(0.1)), math.constant(110.0)));
    } else if (stage.integers[6] == 200) {
        auto value = randomReal(1200.0);
        enemy().parameters.values[0] =
            math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(132.0)));
        value = randomReal(400.0);
        enemy().parameters.values[1] =
            math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(130.0)));
    }
}

void ExtraBoss::projection() {
    if (stage.frame == 1)
        target(80.0, 30.0);
    else if (stage.frame == 150) {
        actions.beginAttack(60, stage.bossHpMultiplier * 17000u, spells::Projection);
    } else if (stage.frame == 250) {
        const auto y = world.player.position.y, x = world.player.position.x;
        effectAt(EffectKind::PlayerCharge, {{0, 0, 255}}, x, y);
        stage.reals[0] = fp::bits(-2.0943951023932);
        castPose();
    }
    if (signedFrame() < 290) return;
    if (signedRemainder(stage.frame, 2) == 0) {
        const auto slot = allocate_projectile(projectiles, {BulletKind::Petal, 1, {{0, 0, 255}}, 0, 255, 1});
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.behavior = ProjectileBehavior::Projection;
            auto value = trig::cosine(stage.reals[0]);
            b.velocity.x = math.store(math.mul(value, math.constant(5.0)));
            value = trig::sine(stage.reals[0]);
            b.velocity.y = math.store(math.mul(value, math.constant(5.0)));
            b.position.x = math.store(math.add(math.mul(math.load(b.velocity.x), math.constant(16.0)),
                                               math.load(world.player.position.x)));
            b.position.y = math.store(math.add(math.mul(math.load(b.velocity.y), math.constant(16.0)),
                                               math.load(world.player.position.y)));
            const auto dx = math.store(math.sub(math.load(b.position.x), math.load(world.player.position.x)));
            const auto dy = math.store(math.sub(math.load(b.position.y), math.load(world.player.position.y)));
            b.angle = math.store(trig::atan2(dy, dx));
            value = math.load(b.velocity.x);
            value.negative = !value.negative;
            b.values[0] = math.store(math.mul(value, math.constant(4.0)));
            value = math.load(b.velocity.y);
            value.negative = !value.negative;
            b.values[1] = math.store(math.mul(value, math.constant(4.0)));
            b.counters[0] = 30;
            b.counters[1] = 0;
            b.counters[2] = signedRemainder(stage.frame, 8) == 0 ? 1u : 0u;
        }
        stage.reals[0] = math.store(math.add(math.load(stage.reals[0]), math.constant(0.09)));
    }
    if (signedRemainder(stage.frame, 200) == 80) {
        auto value = randomReal(280.0);
        enemy().parameters.values[0] = math.store(math.add(value, math.constant(52.0)));
        value = randomReal(300.0);
        enemy().parameters.values[1] =
            math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(80.0)));
    }
}

void ExtraBoss::broomStar() {
    if (stage.frame == 1) {
        target(80.0, 30.0);
        return;
    }
    if (stage.frame == 150) {
        actions.beginAttack(60, stage.bossHpMultiplier * 16000u, spells::BroomStar);
        return;
    }
    if (stage.frame == 210) {
        effect(EffectKind::BossCharge, {{0, 0, 255}});
        stage.integers[1] = randomInteger(1) * 2u - 1u;
        stage.reals[2] = fp::bits(-angle::quarterPi);
        castPose();
        return;
    }
    if (signedFrame() < 250) return;
    stage.integers[0] = static_cast<std::uint32_t>(signedRemainder(stage.frame, 250));
    stage.reals[0] = fp::bits(280.0);
    stage.reals[1] = fp::bits(190.0);
    stage.reals[2] = math.store(math.sub(math.load(stage.reals[2]), math.constant(0.0075)));
    auto value = trig::cosine(stage.reals[2]);
    stage.reals[3] = math.store(math.add(math.mul(value, math.constant(180.0)), math.load(enemy().position.x)));
    value = trig::sine(stage.reals[2]);
    stage.reals[4] = math.store(math.add(math.mul(value, math.constant(180.0)), math.load(enemy().position.y)));
    for (std::uint64_t theta = 0; compare(math.constant(angle::twoPi), math.load(theta)) > 0;
         theta = math.store(math.add(math.load(theta), math.constant(0.0015)))) {
        const auto color = packedColor(255, 255, 255);
        const auto y = colorInteger(
            math.add(ellipse(
                         true, [&]() { return theta; }, [&]() { return stage.reals[2]; },
                         [&]() { return math.load(stage.reals[0]); }, [&]() { return math.load(stage.reals[1]); },
                         [&]() { return math.load(stage.reals[4]); }),
                     math.constant(16.0)));
        const auto x = colorInteger(
            math.add(ellipse(
                         false, [&]() { return theta; }, [&]() { return stage.reals[2]; },
                         [&]() { return math.load(stage.reals[0]); }, [&]() { return math.load(stage.reals[1]); },
                         [&]() { return math.load(stage.reals[3]); }),
                     math.constant(32.0)));
        actions.output.drawPixel(x, y, color);
    }
    if (stage.integers[0] == 0) {
        const auto slot = allocate_projectile(projectiles, {BulletKind::GiantOrb, 1, {{0, 0, 255}}, 2, 255, 1});
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.values[0] = fp::bits(angle::pi);
            b.values[1] = math.store(math.mul(math.integer(stage.integers[1]), math.constant(0.06)));
            b.position.x = math.store(ellipse(
                false, [&]() { return b.values[0]; }, [&]() { return stage.reals[2]; },
                [&]() { return math.load(stage.reals[0]); }, [&]() { return math.load(stage.reals[1]); },
                [&]() { return math.load(stage.reals[3]); }));
            b.position.y = math.store(ellipse(
                true, [&]() { return b.values[0]; }, [&]() { return stage.reals[2]; },
                [&]() { return math.load(stage.reals[0]); }, [&]() { return math.load(stage.reals[1]); },
                [&]() { return math.load(stage.reals[4]); }));
            b.behavior = ProjectileBehavior::BroomStar;
            b.clearProtected = 1;
        }
        stage.integers[1] = 0u - stage.integers[1];
    }
}

void ExtraBoss::chickenAndEgg() {
    auto& s = projectiles.bubbles[0];
    if (stage.frame == 1) {
        actions.beginAttack(76, stage.bossHpMultiplier * 19000u, spells::ChickenAndEgg);
        enemy().contactDisabled = 1;
    } else if (stage.frame == 60) {
        effect(EffectKind::BossCharge, {{255, 255, 255}});
        castPose();
    } else if (stage.frame == 100) {
        s.targetRadius = fp::bits(120.0);
        projectiles.sounds.raise(SoundCue::Bubble);
    } else if (stage.frame == 160) {
        target(224.0, 20.0);
        effect(EffectKind::BossCharge, {{255, 0, 0}});
        const auto a = randomReal(6283.0);
        stage.reals[0] = math.store(math.mul(a, math.constant(0.001)));
        stage.reals[1] = fp::bits(0.001);
        stage.reals[2] = fp::bits(200.0);
        stage.reals[3] = 0;
        stage.integers[10] = 0xffffffffu;
        stage.integers[11] = 60;
    } else if (stage.frame == 200) {
        for (unsigned i = 0; i < 5; ++i) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Orb, 1, {{255, 0, 0}}, 2, 255, 1});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            const auto angle = math.mul(math.integer(i), math.constant(angle::pi));
            b.values[0] = math.store(math.div(math.add(angle, angle), math.constant(5.0)));
            b.values[2] = stage.reals[2];
            auto value = trig::cosine(math.store(math.add(math.load(stage.reals[0]), math.load(b.values[0]))));
            b.position.x = math.store(math.add(math.mul(value, math.load(b.values[2])), math.load(s.position.x)));
            value = trig::sine(math.store(math.add(math.load(stage.reals[0]), math.load(b.values[0]))));
            b.position.y = math.store(math.add(math.mul(value, math.load(b.values[2])), math.load(s.position.y)));
            b.behavior = ProjectileBehavior::ChickenAndEgg;
            b.clearProtected = 1;
            b.counters[0] = 0;
            b.counters[1] = 0;
            stage.integers[i] = static_cast<std::uint32_t>(slot);
        }
        const auto slot = allocate_projectile(projectiles, {BulletKind::LargeOrb, 1, {{255, 240, 0}}, 0, 255, 1});
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = fp::bits(192.0);
            b.position.y = fp::bits(224.0);
            b.behavior = ProjectileBehavior::EggHoming;
            b.clearProtected = 1;
        }
        enemy().parameters.values[1] = fp::bits(60.0);
    }
    if (signedFrame() >= 211 && signedFrame() <= 270)
        stage.reals[1] = math.store(math.add(math.load(stage.reals[1]), math.constant(0.00023)));
    if (signedFrame() < 211) return;
    const auto sine = trig::sine(stage.reals[3]);
    stage.reals[0] = math.store(math.add(math.add(math.mul(sine, math.constant(0.006)), math.load(stage.reals[1])),
                                         math.load(stage.reals[0])));
    stage.reals[3] = math.store(math.add(math.load(stage.reals[3]), math.constant(0.01)));
    if (--stage.integers[11]) return;
    if (++stage.integers[10] == 5) {
        for (unsigned i = 0; i < 5; ++i) {
            links[stage.integers[i]].counters[0] = 1;
            links[stage.integers[i]].counters[1] = 1;
        }
        stage.integers[10] = 0xffffffffu;
        stage.integers[11] = 90;
    } else {
        links[stage.integers[stage.integers[10]]].counters[0] = 1;
        stage.integers[11] = stage.integers[10] == 4 ? 90u : 60u;
    }
}

void ExtraBoss::reversibleUniverse() {
    if (stage.frame == 1)
        target(120.0, 30.0);
    else if (stage.frame == 100) {
        effect(EffectKind::BossCharge, {{255, 255, 255}});
        stage.integers[0] = 0;
        stage.integers[1] = 0;
        stage.integers[2] = 0;
        links[1000].values[9] = fp::bits(-48.0);
        for (unsigned x = 0; x < 8; ++x)
            for (unsigned y = 0; y < 12; ++y)
                for (unsigned side = 0; side < 2; ++side) {
                    const auto slot = y * 10u + x + (side ? 0u : 200u);
                    auto& b = links[slot];
                    b.phase = BulletPhase::Flying;
                    b.age = 0;
                    b.transitionTicks = 0;
                    b.grazeCooldown = 0;
                    b.kind = side ? BulletKind::InnerOrb : BulletKind::OuterOrb;
                    b.blend = 0;
                    b.opacity = 255;
                    b.clearProtected = 1;
                    b.contactDisabled = side ? 0u : 1u;
                    b.scale = fp::bits(1.0);
                    b.slot = slot;
                    const auto shade = side ? 0u : 254u;
                    final_projectile_recolor(projectiles, slot, shade, shade, shade);
                    b.gridCell() = 0;
                    b.counters[0] = x;
                    b.counters[1] = y;
                    b.position.x = math.store(math.integer(b.counters[0] * 48u - 2976u));
                    b.position.y =
                        math.store(math.add(math.add(math.load(links[1000].values[9]), math.constant(24.0)),
                                            math.integer(b.counters[1] * 48u)));
                    b.behavior = side ? ProjectileBehavior::GridBlack : ProjectileBehavior::GridWhite;
                }
    } else if (stage.frame == 240) {
        actions.beginAttack(90, stage.bossHpMultiplier * 24000u, spells::ReversibleUniverse);
        enemy().parameters.values[0] = fp::bits(614.0);
        enemy().parameters.values[1] = 0;
        enemy().parameters.values[2] = fp::bits(60.0);
        enemy().parameters.values[3] = fp::bits(30.0);
    }
    if (signedFrame() < 140) return;
    if (signedFrame() >= 320) {
        if (stage.frame == 700) {
            enemy().parameters.values[0] = fp::bits(172.0);
            enemy().parameters.values[1] = fp::bits(72.0);
            enemy().parameters.values[2] = fp::bits(100.0);
            enemy().parameters.values[3] = fp::bits(30.0);
        } else if (stage.frame == 960) {
            effect(EffectKind::BossCharge, {{0, 0, 255}});
            enemy().parameters.values[0] = fp::bits(192.0);
            castPose();
        } else if (signedFrame() >= 1000 && signedRemainder(stage.frame, 60) == 0)
            for (unsigned i = 0; i < 2; ++i) {
                StageScript::emit(
                    {{BulletKind::Petal, 2, {{0, 0, 255}}, 0, 255, 1},
                     enemy().position.x,
                     math.store(math.add(math.load(enemy().position.y), math.constant(20.0))),
                     9,
                     fp::bits(0.6981317007977333),
                     math.store(math.add(math.mul(math.integer(i), math.constant(0.4)), math.constant(1.2))),
                     fp::bits(angle::pi),
                     0,
                     LaunchPattern::Straight});
                StageScript::emit(
                    {{BulletKind::Petal, 2, {{0, 0, 255}}, 0, 255, 1},
                     enemy().position.x,
                     math.store(math.add(math.load(enemy().position.y), math.constant(20.0))),
                     9,
                     fp::bits(0.6981317007977333),
                     math.store(math.add(math.mul(math.integer(i), math.constant(0.4)), math.constant(2.4))),
                     0,
                     0,
                     LaunchPattern::Straight});
            }
        links[1000].values[9] = math.store(math.add(math.load(links[1000].values[9]), math.constant(0.8)));
        if (compare(math.integer(0), math.load(links[1000].values[9])) <= 0) {
            links[1000].values[9] = math.store(math.sub(math.load(links[1000].values[9]), math.constant(48.0)));
            for (unsigned x = 0; x < 8; ++x) {
                for (unsigned y = 11; y >= 1; --y)
                    links[y * 10u + x].gridCell() = links[(y - 1u) * 10u + x].gridCell();
                links[x].gridCell() = 0;
            }
            ++stage.integers[2];
            const auto place = [&](std::uint32_t value) {
                for (unsigned i = 0; i < 3; ++i) {
                    std::uint32_t x;
                    do {
                        x = randomInteger(7);
                    } while (links[x].gridCell() != 0);
                    links[x].gridCell() = value;
                }
            };
            const auto residue = signedRemainder(stage.integers[2], 6);
            if (residue <= 2) {
                if (residue <= 1) place(1);
                place(0xffffffffu);
            } else if (residue == 4) {
                for (unsigned x = 0; x < 8; ++x)
                    links[x].gridCell() = 0xffffffffu;
            } else if (residue == 5) {
                place(1);
                place(0xffffffffu);
            }
        }
        if (signedRemainder(stage.frame, 180) == 0)
            effectAt(EffectKind::PlayerCharge, {{255, 255, 255}}, world.player.position.x, world.player.position.y);
        if (signedRemainder(stage.frame, 180) == 40) {
            auto x = colorInteger(math.div(math.load(world.player.position.x), math.constant(48.0)));
            if (signedWord(x) < 0) x = 0;
            if (signedWord(x) > 7) x = 7;
            auto y = colorInteger(
                math.div(math.sub(math.load(world.player.position.y), math.load(links[1000].values[9])),
                         math.constant(48.0)));
            if (signedWord(y) < 0) y = 0;
            if (signedWord(y) > 11) y = 11;
            claimGridLines(projectiles, x, y);
            projectiles.sounds.raise(SoundCue::Switch);
        }
    }
    for (unsigned i = 1; i <= 8; ++i) {
        const auto y2 = stage.integers[0] + 16u;
        actions.output.drawLine(i * 48u + 32u, 16, i * 48u + 32u, y2, 0xffffff, 1);
    }
    for (unsigned i = 1; i <= 10; ++i) {
        const auto y2 = colorInteger(
            math.add(math.add(math.add(math.constant(16.0), math.load(links[1000].values[9])), math.constant(0.0)),
                     math.integer(i * 48u)));
        const auto x2 = stage.integers[1] + 32u;
        const auto y1 = colorInteger(
            math.add(math.add(math.add(math.constant(16.0), math.load(links[1000].values[9])), math.constant(0.0)),
                     math.integer(i * 48u)));
        actions.output.drawLine(32, y1, x2, y2, 0xffffff, 1);
    }
    if (signedWord(stage.integers[0]) <= 448) stage.integers[0] += 4;
    if (signedWord(stage.integers[1]) <= 384) stage.integers[1] += 4;
}

void ExtraBoss::danseMacabre() {
    if (stage.frame == 1) {
        actions.beginAttack(70, 6000, spells::DanseMacabre);
        world.boss.clock.graceSeconds = 9;
        stage.integers[1] = 0;
        stage.reals[0] = fp::bits(20.4203522483337);
        stage.integers[2] = 0;
        stage.reals[1] = 0;
        stage.integers[3] = 0;
    } else if (stage.frame == 120) {
        effectAt(EffectKind::BossCharge, {{255, 255, 255}}, fp::bits(192.0), fp::bits(224.0));
        castPose();
    } else if (stage.frame == 500) {
        effectAt(EffectKind::BossCharge, {{0, 0, 255}}, fp::bits(192.0), fp::bits(224.0));
        castPose();
    }
    if (signedFrame() >= 160 && signedRemainder(stage.frame, 20) == 0) {
        for (unsigned i = 0; i < 16; ++i)
            if (static_cast<std::int64_t>(i) == signedRemainder(stage.integers[0], 16)) {
                auto& s = projectiles.bubbles[i];
                s.pulseTicks() = 100;
                s.color[0] = fp::bits(1.0);
                s.color[1] = fp::bits(1.0);
                s.color[2] = fp::bits(1.0);
                projectiles.sounds.raise(SoundCue::Bubble);
            }
        ++stage.integers[0];
    }
    if (signedFrame() < 540 || signedRemainder(stage.frame, 10) != 0) return;
    if (stage.integers[3]) --stage.integers[3];
    ++stage.integers[2];
    if (signedRemainder(stage.integers[2], 8) <= 5 && stage.integers[3] == 0) {
        const auto slot = allocate_projectile(projectiles, {BulletKind::Orb, 1, {{0, 0, 255}}, 2, 255, 1});
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            auto value = trig::cosine(stage.reals[0]);
            b.velocity.x = math.store(math.mul(value, math.constant(3.2)));
            value = trig::sine(stage.reals[0]);
            b.velocity.y = math.store(math.mul(value, math.constant(3.2)));
            b.position.x = enemy().position.x;
            b.position.y = enemy().position.y;
            b.behavior = ProjectileBehavior::DanseOrbit;
        }
    }
    if (stage.integers[1] == 0) {
        stage.reals[0] = math.store(math.sub(math.load(stage.reals[0]), math.constant(0.22)));
        if (compare(math.constant(angle::halfPi), math.load(stage.reals[0])) > 0) {
            stage.integers[1] = 1;
            stage.integers[3] = 6;
        }
    } else {
        stage.reals[0] = math.store(math.add(math.load(stage.reals[0]), math.constant(0.22)));
        if (compare(math.constant(20.4203522483337), math.load(stage.reals[0])) < 0) {
            stage.integers[1] = 0;
            stage.integers[3] = 6;
        }
    }
    if (signedRemainder(stage.frame, 20) == 0)
        for (unsigned i = 0; i < 3; ++i) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Stud, 2, {{255, 127, 255}}, 0, 255, 1});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            const auto dx = math.store(math.sub(math.load(world.player.position.x), math.load(enemy().position.x))),
                       dy = math.store(math.sub(math.load(world.player.position.y), math.load(enemy().position.y)));
            auto value = trig::atan2(dy, dx);
            b.values[0] = math.store(
                math.add(math.add(value, math.constant(0.65)), math.mul(math.integer(i), math.constant(0.15))));
            b.values[1] = fp::bits(40.0);
            value = trig::cosine(b.values[0]);
            b.position.x =
                math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(enemy().position.x)));
            value = trig::sine(b.values[0]);
            b.position.y =
                math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(enemy().position.y)));
            b.behavior = ProjectileBehavior::DanseDrift;
        }
}

void ExtraBoss::maelstrom() {
    const auto initialize = [&](std::uint32_t slot, BulletPhase phase, BulletKind kind, unsigned blend,
                                Color color) {
        auto& b = links[slot];
        b.phase = phase;
        b.age = 0;
        b.transitionTicks = 0;
        b.grazeCooldown = 0;
        b.kind = kind;
        b.blend = blend;
        b.opacity = 255;
        b.clearProtected = 1;
        b.contactDisabled = 0;
        b.scale = fp::bits(1.0);
        b.slot = slot;
        final_projectile_recolor(projectiles, slot, color[0], color[1], color[2]);
        projectiles.sounds.raise(SoundCue::Volley);
    };
    const auto tracked = [&](std::uint32_t slot) {
        auto& b = links[slot];
        b.counters[0] = 0xffffffffu;
        b.counters[1] = 0;
        b.counters[2] = 1;
        b.counters[3] = 1;
        b.counters[4] = 0;
        b.values[0] = trailSample(projectiles, stage.integers[0]);
    };
    if (signedFrame() >= 60 && signedFrame() <= 339) {
        if (signedFrame() <= 109)
            stage.reals[11] = math.store(math.add(math.load(stage.reals[11]), math.constant(7.0)));
        else if (signedFrame() >= 290)
            stage.reals[10] = math.store(math.add(math.load(stage.reals[10]), math.constant(7.0)));
        for (unsigned i = 0; i <= 10; ++i) {
            const auto angle = math.store(math.sub(math.mul(math.integer(i), math.constant(0.5711986642890546)),
                                                   math.constant(angle::halfPi)));
            const auto cosine = math.store(trig::cosine(angle)), sine = math.store(trig::sine(angle));
            const auto y2 = colorInteger(math.mul(math.load(sine), math.load(stage.reals[11]))) + 166u;
            const auto x2 = colorInteger(math.mul(math.load(cosine), math.load(stage.reals[11]))) + 224u;
            const auto y1 = colorInteger(math.mul(math.load(sine), math.load(stage.reals[10]))) + 166u;
            const auto x1 = colorInteger(math.mul(math.load(cosine), math.load(stage.reals[10]))) + 224u;
            actions.output.drawLine(x1, y1, x2, y2, 0xffff, 1);
        }
    }
    if (stage.frame == 1) {
        target(150.0, 20.0);
        stage.reals[10] = 0;
        stage.reals[11] = 0;
        return;
    }
    if (stage.frame == 110) {
        actions.beginAttack(80, 0, spells::Maelstrom);
        return;
    }
    if (stage.frame == 200) {
        effectAt(EffectKind::Charge, {{0, 255, 255}}, fp::bits(192.0), fp::bits(150.0));
        castPose();
        return;
    }
    if (stage.frame == 240) {
        constexpr std::array<double, 6> speeds{{4.8, 4.6, 4.3, 3.9, 3.4, 2.8}};
        for (const auto kind : {BulletKind::Orb, BulletKind::Round})
            for (auto speed : speeds)
                StageScript::emit({{kind, 0, {{0, 255, 255}}, 2, 255, 1},
                                   fp::bits(192.0),
                                   fp::bits(150.0),
                                   11,
                                   fp::bits(0.5711986642890546),
                                   fp::bits(speed),
                                   fp::bits(-angle::halfPi),
                                   1,
                                   LaunchPattern::Straight});
        return;
    }
    if (stage.frame == 245) {
        enemy().behavior = EnemyBehavior::Idle;
        enemy().position.x = fp::bits(90000.0);
        enemy().position.y = fp::bits(90000.0);
        return;
    }
    if (signedFrame() >= 280 && signedFrame() <= 349) {
        easeInPlace(stage.reals[1], fp::bits(224.0), fp::bits(20.0), math.precision);
        return;
    }
    if (signedFrame() < 350) return;
    if (stage.frame == 350) {
        stage.reals[0] = fp::bits(192.0);
        stage.reals[1] = fp::bits(224.0);
        effectAt(EffectKind::Charge, {{0, 255, 255}}, stage.reals[0], stage.reals[1]);
        castPose();
        return;
    }
    if (stage.frame == 390) {
        initialize(0, BulletPhase::Appearing, BulletKind::HeavyOrb, 2, {{0, 127, 127}});
        for (unsigned i = 0; i < 6; ++i) {
            links[0].counters[i] = 0;
            links[1].counters[i] = 0;
        }
        links[0].position.x = stage.reals[0];
        links[0].position.y = stage.reals[1];
        links[0].behavior = ProjectileBehavior::Maelstrom;
        stage.integers[0] = 0;
        return;
    }
    if (stage.frame == 410) {
        for (unsigned i = 0; i < 6; ++i) {
            links[0].counters[i] = 1;
            links[0].values[i] = 0;
        }
        return;
    }
    if (stage.frame == 720) {
        for (unsigned i = 0; i < 6; ++i) {
            links[1].counters[i] = 1;
            links[1].values[i] = fp::bits(270.0);
        }
        return;
    }
    if (stage.frame == 760) {
        effectAt(EffectKind::Charge, {{64, 255, 0}}, stage.reals[0], stage.reals[1]);
        stage.integers[0] = 99;
        return;
    }
    if (signedFrame() >= 800 && signedFrame() <= 1150) {
        if (signedRemainder(stage.frame, 50) == 0) {
            ++stage.integers[0];
            const auto slot = stage.integers[0];
            initialize(slot, BulletPhase::Flying, BulletKind::Orb, 2, {{32, 200, 0}});
            tracked(slot);
            constexpr std::array<double, 8> radii{{60.0, -60.0, 53.0, -53.0, 49.0, -42.0, 42.0, -35.0}};
            for (unsigned i = 0; i < 8; ++i)
                if (stage.frame == 800u + i * 50u) {
                    links[slot].values[1] = fp::bits(radii[i]);
                    break;
                }
            links[slot].position.x = stage.reals[0];
            links[slot].position.y = stage.reals[1];
            links[slot].behavior = ProjectileBehavior::Stationary;
        }
        return;
    }
    if (signedFrame() >= 1600 && signedFrame() <= 2600) {
        if (stage.frame == 1600)
            effectAt(EffectKind::Charge, {{255, 0, 0}}, stage.reals[0], stage.reals[1]);
        else if (signedFrame() >= 1640 && signedFrame() <= 1899) {
            if (signedRemainder(stage.frame, 6) == 0) {
                ++stage.integers[0];
                const auto slot = stage.integers[0];
                initialize(slot, BulletPhase::Appearing, BulletKind::Stud, 0, {{255, 0, 0}});
                tracked(slot);
                links[slot].values[1] = fp::bits(-100.0);
                links[slot].position.x = stage.reals[0];
                links[slot].position.y = stage.reals[1];
                links[slot].behavior = ProjectileBehavior::Stationary;
            }
        } else if (stage.frame == 2100)
            effectAt(EffectKind::Charge, {{0, 0, 255}}, stage.reals[0], stage.reals[1]);
        else if (signedFrame() >= 2140 && signedFrame() <= 2399 && signedRemainder(stage.frame, 6) == 0) {
            ++stage.integers[0];
            const auto slot = stage.integers[0];
            initialize(slot, BulletPhase::Appearing, BulletKind::Stud, 0, {{0, 0, 255}});
            tracked(slot);
            links[slot].values[1] = fp::bits(120.0);
            links[slot].position.x = stage.reals[0];
            links[slot].position.y = stage.reals[1];
            links[slot].behavior = ProjectileBehavior::Stationary;
        }
        return;
    }
    if (signedFrame() < 3000) return;
    const auto selectRing = [&]() {
        const auto dx = math.sub(math.load(stage.reals[0]), math.load(world.player.position.x)),
                   dy = math.sub(math.load(stage.reals[1]), math.load(world.player.position.y));
        const auto distance = math.store(
            finite_square_root(math.store(math.add(math.mul(dx, dx), math.mul(dy, dy))), math.precision));
        constexpr std::array<double, 5> bounds{{80.0, 120.0, 160.0, 200.0, 240.0}};
        for (unsigned i = 0; i < 5; ++i)
            if (compare(math.constant(bounds[i]), math.load(distance)) >= 0) return i;
        return 5u;
    };
    if (signedRemainder(stage.frame, 200) <= 39) {
        if (signedRemainder(stage.frame, 200) == 0)
            effectAt(EffectKind::Charge, {{255, 0, 255}}, stage.reals[0], stage.reals[1]);
        const auto ring = selectRing();
        for (unsigned i = 0; i < 6; ++i)
            links[0].counters[i] = i == ring ? 2u : 1u;
    } else if (signedRemainder(stage.frame, 200) == 40) {
        const auto ring = selectRing();
        links[0].counters[ring] = 2;
        const auto direction =
            math.store(math.integer(signedRemainder(stage.integers[0], 2) != 0 ? 80u : 0xffffffb0u));
        const auto dx = math.store(math.sub(math.load(world.player.position.x), math.load(stage.reals[0]))),
                   dy = math.store(math.sub(math.load(world.player.position.y), math.load(stage.reals[1])));
        auto angle = math.store(trig::atan2(dy, dx));
        for (unsigned i = 0; i < 3; ++i) {
            if (i) angle = math.store(math.add(math.load(angle), math.constant(2.0943951023932)));
            ++stage.integers[0];
            const auto slot = stage.integers[0];
            initialize(slot, BulletPhase::Appearing, BulletKind::Round, 0, {{127, 0, 127}});
            auto& b = links[slot];
            b.counters[0] = 0xffffffffu;
            b.counters[1] = ring;
            b.counters[2] = 0;
            b.counters[3] = 1;
            b.counters[4] = 0;
            b.values[0] = math.store(degreesExtended(angle, math.precision));
            b.values[1] = direction;
            b.position.x = stage.reals[0];
            b.position.y = stage.reals[1];
            auto value = trig::cosine(angle);
            b.velocity.x = math.store(math.add(value, value));
            value = trig::sine(angle);
            b.velocity.y = math.store(math.add(value, value));
            b.behavior = ProjectileBehavior::Stationary;
        }
    }
}

void ExtraBoss::black() {
    if (stage.frame == 200) {
        actions.beginAttack(62, 0, spells::Black);
        enemy().behavior = EnemyBehavior::Idle;
    } else if (stage.frame == 300) {
        effectAt(EffectKind::PlayerCharge, {{0, 0, 0}}, world.player.position.x, world.player.position.y);
        stage.integers[0] = 1;
        stage.reals[4] = fp::bits(300.0);
    }
    if (signedFrame() < 340) return;
    if (signedRemainder(stage.frame, 340) <= 27) {
        if (signedRemainder(stage.frame, 340) == 0) {
            stage.reals[0] = world.player.position.x;
            stage.reals[1] = world.player.position.y;
            const auto dx = math.store(math.sub(math.constant(192.0), math.load(world.player.position.x))),
                       dy = math.store(math.sub(math.constant(224.0), math.load(world.player.position.y)));
            stage.reals[2] = math.store(trig::atan2(dy, dx));
            stage.reals[3] = 0;
            stage.integers[0] = 0u - stage.integers[0];
            stage.reals[4] = math.store(math.sub(math.load(stage.reals[4]), math.constant(20.0)));
        }
        std::uint32_t last = 0;
        for (unsigned i = 0; i < 4; ++i) {
            const auto radius = math.store(math.integer(i * 30u + 160u));
            const auto slot = allocate_projectile(projectiles, {BulletKind::SolidRice, 2, {{0, 0, 0}}, 0, 255, 0});
            last = static_cast<std::uint32_t>(slot);
            if (slot != -1) {
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.behavior = ProjectileBehavior::Black;
                b.values[0] = 0;
                auto value = trig::cosine(stage.reals[2]);
                b.position.x = math.store(math.add(math.mul(value, math.load(radius)), math.load(stage.reals[0])));
                value = trig::sine(stage.reals[2]);
                b.position.y = math.store(math.add(math.mul(value, math.load(radius)), math.load(stage.reals[1])));
                const auto dx = math.store(math.sub(math.load(stage.reals[0]), math.load(b.position.x))),
                           dy = math.store(math.sub(math.load(stage.reals[1]), math.load(b.position.y)));
                value = trig::atan2(dy, dx);
                b.angle = math.store(math.add(
                    value, math.mul(math.sub(math.constant(0.3), math.mul(math.integer(i), math.constant(0.1))),
                                    math.integer(stage.integers[0]))));
                value = trig::cosine(b.angle);
                b.velocity.x = math.store(math.mul(value, math.constant(0.7)));
                value = trig::sine(b.angle);
                b.velocity.y = math.store(math.mul(value, math.constant(0.7)));
                b.age = static_cast<std::uint32_t>(signedRemainder(stage.frame, 340) - 28);
            }
            stage.integers[0] = 0u - stage.integers[0];
        }
        for (unsigned i = 0; i < 3; ++i) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Halo, 1, {{0, 0, 0}}, 0, 255, 1});
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.behavior = ProjectileBehavior::BlackFragment;
            b.values[0] = 0;
            const auto positive = randomInteger(1) != 0;
            auto value = randomReal(100.0);
            value = math.add(math.mul(value, math.constant(0.0001)), math.constant(0.003));
            if (!positive) value.negative = !value.negative;
            b.values[1] = math.store(value);
            value = trig::cosine(stage.reals[2]);
            b.position.x =
                math.store(math.add(math.mul(value, math.add(math.integer(i * 60u), math.load(stage.reals[4]))),
                                    math.load(stage.reals[0])));
            value = trig::sine(stage.reals[2]);
            b.position.y =
                math.store(math.add(math.mul(value, math.add(math.integer(i * 60u), math.load(stage.reals[4]))),
                                    math.load(stage.reals[1])));
            value = trig::cosine(links[last].angle);
            value.negative = !value.negative;
            b.velocity.x = math.store(math.mul(value, math.constant(0.2)));
            value = trig::sine(links[last].angle);
            value.negative = !value.negative;
            b.velocity.y = math.store(math.mul(value, math.constant(0.2)));
            value = randomReal(6283.0);
            b.angle = math.store(math.mul(value, math.constant(0.001)));
            b.age = static_cast<std::uint32_t>(signedRemainder(stage.frame, 340) - 28);
            b.contactDisabled = 1;
            b.clearProtected = 1;
        }
        stage.reals[2] = math.store(math.add(math.load(stage.reals[2]), math.constant(0.2243994752564143)));
    } else if (signedRemainder(stage.frame, 340) == 300)
        effectAt(EffectKind::PlayerCharge, {{0, 0, 0}}, world.player.position.x, world.player.position.y);
}

void ExtraBoss::past() {
    if (stage.frame == 200) {
        actions.beginAttack(90, stage.bossHpMultiplier * 33000u, spells::Past);
        enemy().behavior = EnemyBehavior::Idle;
        stage.integers[1] = 90000;
    }
    if (signedFrame() < 300) return;
    if (signedRemainder(stage.frame, 300) == 0) {
        effect(EffectKind::BossCharge, {{0, 0, 255}});
        effectAt(EffectKind::PlayerCharge, {{0, 0, 255}}, world.player.position.x, world.player.position.y);
    } else if (signedRemainder(stage.frame, 300) == 40) {
        effect(EffectKind::Flash, {{0, 0, 255}});
        effectAt(EffectKind::Flash, {{0, 0, 255}}, world.player.position.x, world.player.position.y);
        const auto left = compare(math.constant(192.0), math.load(enemy().position.x)) >= 0;
        auto value = randomReal(200.0);
        const auto target_x = math.store(left ? math.sub(math.constant(364.0), math.mul(value, math.constant(0.1)))
                                              : math.add(math.mul(value, math.constant(0.1)), math.constant(20.0)));
        stage.reals[0] = math.store(
            math.div(math.sub(math.load(target_x), math.load(enemy().position.x)), math.constant(220.0)));
        value = randomReal(600.0);
        stage.reals[1] = math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(90.0)));
    } else if (signedRemainder(stage.frame, 300) >= 80 && signedRemainder(stage.frame, 300) <= 299) {
        enemy().position.x = math.store(math.add(math.load(enemy().position.x), math.load(stage.reals[0])));
        enemy().position.y = easeToward(enemy().position.y, stage.reals[1], fp::bits(80.0), math.precision);
        const auto spawn = [&](unsigned level, double angle_max, double angle_base) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Round, 0, {{0, 0, 255}}, 2, 255, 1});
            if (slot == -1) return;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.counters[0] = 0;
            b.counters[1] = level;
            auto value = randomReal(angle_max);
            b.values[0] = math.store(math.add(math.mul(value, math.constant(0.001)), math.constant(angle_base)));
            value = randomReal(280.0);
            b.values[1] = math.store(math.add(math.mul(value, math.constant(0.0001)), math.constant(-0.014)));
            b.position.x = enemy().position.x;
            b.position.y = enemy().position.y;
            b.behavior = ProjectileBehavior::Past;
            b.clearProtected = 1;
        };
        if (signedWord(enemy().hp) > 22000) {
            if (signedRemainder(stage.frame, 22) == 0) spawn(0, 600.0, -1.8707963267949002);
        } else if (signedWord(enemy().hp) > 11000) {
            if (signedRemainder(stage.frame, 34) == 0) spawn(1, 500.0, 1.3207963267949);
        } else if (signedRemainder(stage.frame, 48) == 0)
            spawn(2, 600.0, -1.8707963267949002);
        else if (signedRemainder(stage.frame, 48) == 24)
            spawn(2, 600.0, 1.2707963267949);
    }
    if (signedWord(enemy().hp) <= 11000) {
        if (signedWord(stage.integers[1]) > 11000) projectiles.clearBullets(BulletClear::All);
    } else if (signedWord(enemy().hp) <= 22000 && signedWord(stage.integers[1]) > 22000)
        projectiles.clearBullets(BulletClear::All);
    stage.integers[1] = enemy().hp;
}

}
