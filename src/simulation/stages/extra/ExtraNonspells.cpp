#include "simulation/stages/extra/ExtraBoss.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Rotation.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/projectile/BubbleContact.hpp"

namespace kaikeidou::stages {
std::uint32_t ExtraBoss::orbitChild(std::uint32_t parent, unsigned i, Color color, ExtraAttack variant, bool second,
                                    unsigned delayed, BulletKind kind, double initialRadius) {
    const auto slot =
        static_cast<std::uint32_t>(allocate_projectile(projectiles, {kind, 2, color, 0, 255, delayed}));
    if (slot == 0xffffffffu) return slot;
    auto& b = links[slot];
    b.counters[0] = parent;
    b.counters[1] = i;
    b.values[0] = math.store(
        math.mul(math.integer(b.counters[1]),
                 math.constant(variant == ExtraAttack::FifthNonspell ? 0.392699081698725 : angle::quarterPi)));
    const auto radius = initialRadius ? fp::bits(initialRadius)
                        : variant == ExtraAttack::ThirdNonspell
                            ? fp::bits((stage.integers[0] == 1) != second ? 50.0 : 90.0)
                            : fp::bits(50.0);
    b.values[1] = radius;
    b.angle = math.store(math.add(math.load(links[b.counters[0]].angle), math.load(b.values[0])));
    const auto& xparent = links[b.counters[0]];
    const auto cosine = trig::cosine(b.angle);
    b.position.x = math.store(math.add(math.mul(cosine, math.load(b.values[1])), math.load(xparent.position.x)));
    const auto& yparent = links[b.counters[0]];
    const auto sine = trig::sine(b.angle);
    b.position.y = math.store(math.add(math.mul(sine, math.load(b.values[1])), math.load(yparent.position.y)));
    b.behavior = ProjectileBehavior::OrbitChild;
    b.clearProtected = 1;
    return slot;
}

void ExtraBoss::link(std::uint32_t first, std::uint32_t second, unsigned numerator, double divisor, Color color,
                     unsigned delayed) {
    const auto slot = allocate_projectile(projectiles, {BulletKind::Pellet, 3, color, 0, 255, delayed});
    if (slot == -1) return;
    auto& b = links[static_cast<std::uint32_t>(slot)];
    b.counters[0] = first;
    b.counters[1] = second;
    b.values[0] = math.store(math.div(math.integer(numerator), math.constant(divisor)));
    b.position.x = fp::bits(-500.0);
    b.position.y = fp::bits(-500.0);
    b.behavior = ProjectileBehavior::OrbitLink;
}

void ExtraBoss::openingNonspell(ExtraAttack variant) {
    const Color color = variant == ExtraAttack::FirstNonspell    ? Color{{0, 0, 255}}
                        : variant == ExtraAttack::SecondNonspell ? Color{{0, 255, 255}}
                                                                 : Color{{0, 255, 0}};
    if (variant == ExtraAttack::FirstNonspell && stage.frame == 1) {
        enemy().approach({fp::bits(192.0), fp::bits(80.0)});
        actions.beginBossEffect();
    } else if (stage.frame == (variant == ExtraAttack::FirstNonspell ? 81u : 40u)) {
        target();
        actions.beginAttack(40, stage.bossHpMultiplier * (variant == ExtraAttack::FirstNonspell    ? 17000u
                                                          : variant == ExtraAttack::SecondNonspell ? 16000u
                                                                                                   : 15000u));
        effect(EffectKind::BossCharge, color);
        stage.integers[0] = randomInteger(1) * 2u - 1u;
        if (variant == ExtraAttack::SecondNonspell) stage.integers[1] = randomInteger(3);
        castPose();
    }
    const auto start = variant == ExtraAttack::FirstNonspell ? 120u : 80u;
    if (signedFrame() < start) return;
    if (variant == ExtraAttack::FirstNonspell) {
        randomReal(1.0);
        consumeInputRandom({5, 4, 1, 2, 3});
    }
    if (signedRemainder(stage.frame, 170) == start) {
        const auto angle = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
        std::array<std::uint32_t, 2> parents{};
        for (unsigned side = 0; side < 2; ++side) {
            const bool giant =
                variant == ExtraAttack::ThirdNonspell && (side ? stage.integers[0] == 1 : stage.integers[0] != 1);
            const auto kind = giant ? BulletKind::GiantOrb : BulletKind::LargeOrb;
            parents[side] =
                static_cast<std::uint32_t>(allocate_projectile(projectiles, {kind, 1, color, 2, 255, 1}));
            if (parents[side] == 0xffffffffu) continue;
            auto& b = links[parents[side]];
            b.position.x = enemy().position.x;
            b.position.y = enemy().position.y;
            b.behavior = ProjectileBehavior::OrbitAnchor;
            b.angle =
                variant == ExtraAttack::SecondNonspell && side
                    ? math.store(math.add(math.mul(math.integer(stage.integers[0]), math.constant(angle::halfPi)),
                                          math.load(angle)))
                    : angle;
            b.velocity.y = fp::bits(1.5);
            b.values[0] = variant == ExtraAttack::ThirdNonspell
                              ? math.store(math.integer((side ? 344u : 20u) + (stage.integers[0] != 1 ? 20u : 0u)))
                              : fp::bits(side ? 364.0 : 20.0);
            if (variant == ExtraAttack::SecondNonspell) {
                b.values[1] = fp::bits(0.033);
                if (signedWord(stage.integers[1]) <= 1)
                    b.values[1] = math.store(math.mul(math.load(b.values[1]), math.constant(-1.0)));
            } else
                b.values[1] = math.store(math.mul(math.integer(stage.integers[0]), math.constant(0.033)));
            b.values[9] = fp::bits(variant == ExtraAttack::ThirdNonspell ? 568.0 : 528.0);
            b.clearProtected = 1;
        }
        for (unsigned i = 0; i < 8; ++i) {
            const auto first = orbitChild(parents[0], i, color, variant, false);
            const auto second = orbitChild(parents[1], i, color, variant, true);
            if (i == 0 || i == 4)
                for (unsigned j = 1; j < (variant == ExtraAttack::FirstNonspell    ? 10u
                                          : variant == ExtraAttack::SecondNonspell ? 8u
                                                                                   : 9u);
                     ++j)
                    link(first, second, j,
                         variant == ExtraAttack::FirstNonspell    ? 10.0
                         : variant == ExtraAttack::SecondNonspell ? 8.0
                                                                  : 9.0,
                         color);
        }
        stage.integers[0] = 0u - stage.integers[0];
        if (variant == ExtraAttack::SecondNonspell) {
            ++stage.integers[1];
            if (stage.integers[1] == 4) stage.integers[1] = 0;
        }
    }
    if (signedRemainder(stage.frame, 300) == (variant == ExtraAttack::FirstNonspell ? 119 : 79)) trackPlayer();
}

void ExtraBoss::fourthNonspell() {
    if (stage.frame == 40) {
        target();
        actions.beginAttack(40, stage.bossHpMultiplier * 16000u);
        stage.integers[0] = randomInteger(1) * 2u - 1u;
        stage.reals[0] = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
        const auto x = math.store(math.integer(stage.integers[0] == 1 ? 20u : 364u));
        effectAt(EffectKind::Charge, {{255, 255, 0}}, x, fp::bits(20.0));
        castPose();
    }
    if (signedFrame() < 80) return;
    const Color yellow{{255, 255, 0}};
    const auto anchor = [&](double y) {
        const auto slot = static_cast<std::uint32_t>(
            allocate_projectile(projectiles, {BulletKind::LargeOrb, 1, yellow, 2, 255, 0}));
        if (slot == 0xffffffffu) return slot;
        auto& b = links[slot];
        b.position.x = math.store(math.integer(stage.integers[0] == 1 ? 20u : 364u));
        b.position.y = fp::bits(y);
        b.behavior = ProjectileBehavior::OrbitPivot;
        b.angle = stage.reals[0];
        b.velocity.y = fp::bits(1.5);
        b.values[9] = fp::bits(678.0);
        b.clearProtected = 1;
        return slot;
    };
    if (signedRemainder(stage.frame, 100) == 80) {
        if (stage.frame == 80) {
            const auto parent = anchor(-80.0);
            for (unsigned i = 0; i < 8; ++i) {
                const auto slot = orbitChild(parent, i, yellow, ExtraAttack::FourthNonspell, false, 0);
                if (i == 0)
                    stage.integers[1] = slot;
                else if (i == 4)
                    stage.integers[2] = slot;
            }
            stage.integers[0] = 0u - stage.integers[0];
        }
        const auto parent = anchor(-230.0);
        stage.integers[3] = stage.integers[1];
        stage.integers[4] = stage.integers[2];
        for (unsigned i = 0; i < 8; ++i) {
            const auto slot = orbitChild(parent, i, yellow, ExtraAttack::FourthNonspell, false, 0);
            if (i == 0) {
                for (unsigned j = 1; j < 9; ++j)
                    link(stage.integers[3], slot, j, 9.0, yellow, 0);
                stage.integers[1] = slot;
            } else if (i == 4) {
                for (unsigned j = 1; j < 9; ++j)
                    link(stage.integers[4], slot, j, 9.0, yellow, 0);
                stage.integers[2] = slot;
            }
        }
        stage.integers[0] = 0u - stage.integers[0];
    }
    stage.reals[0] = math.store(math.add(math.load(stage.reals[0]), math.constant(0.033)));
    if (signedRemainder(stage.frame, 300) == 79) trackPlayer();
}

void ExtraBoss::fifthNonspell() {
    if (stage.frame == 40) {
        target();
        actions.beginAttack(40, stage.bossHpMultiplier * 17000u);
        effect(EffectKind::BossCharge, {{255, 0, 0}});
        stage.integers[0] = randomInteger(1) * 2u - 1u;
        castPose();
    }
    if (signedFrame() < 80) return;
    if (signedRemainder(stage.frame, 160) == 80) {
        const auto angle = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
        std::array<std::uint32_t, 2> parents{};
        for (unsigned side = 0; side < 2; ++side) {
            parents[side] = static_cast<std::uint32_t>(
                allocate_projectile(projectiles, {BulletKind::LargeOrb, 1, {{255, 0, 0}}, 2, 255, 1}));
            if (parents[side] == 0xffffffffu) continue;
            auto& b = links[parents[side]];
            b.position.x = enemy().position.x;
            b.position.y = enemy().position.y;
            b.behavior = ProjectileBehavior::OrbitAnchor;
            b.angle = angle;
            b.velocity.y = fp::bits(1.6);
            b.values[0] = fp::bits(side ? 364.0 : 20.0);
            b.values[1] = math.store(math.mul(math.integer(stage.integers[0]), math.constant(0.05)));
            b.values[9] = fp::bits(528.0);
            b.clearProtected = 1;
        }
        for (unsigned i = 0; i < 16; ++i) {
            const auto first = orbitChild(parents[0], i, {{255, 0, 0}}, ExtraAttack::FifthNonspell, false);
            const auto second = orbitChild(parents[1], i, {{255, 0, 0}}, ExtraAttack::FifthNonspell, true);
            if (i >= 6 && i <= 10)
                for (unsigned j = 1; j < 7; ++j)
                    link(first, second, j, 7.0, {{255, 0, 0}});
        }
        stage.integers[0] = 0u - stage.integers[0];
    }
    if (signedRemainder(stage.frame, 300) == 79) trackPlayer();
}

void ExtraBoss::sixthNonspell() {
    if (stage.frame == 40) {
        target();
        actions.beginAttack(60, stage.bossHpMultiplier * 12000u);
        stage.integers[0] = randomInteger(1) * 2u - 1u;
        const auto a = randomReal(6283.0);
        stage.reals[0] = math.store(math.mul(a, math.constant(0.001)));
        effectAt(EffectKind::Charge, {{255, 0, 255}}, math.store(math.integer(stage.integers[0] * 90u + 192u)),
                 fp::bits(20.0));
        castPose();
    }
    if (signedFrame() < 80) return;
    if (signedRemainder(stage.frame, 150) == 80) {
        const auto parent = static_cast<std::uint32_t>(
            allocate_projectile(projectiles, {BulletKind::GiantOrb, 1, {{255, 0, 255}}, 2, 255, 0}));
        if (parent != 0xffffffffu) {
            auto& b = links[parent];
            b.position.x = math.store(math.integer(stage.integers[0] * 90u + 192u));
            b.position.y = fp::bits(-150.0);
            b.behavior = ProjectileBehavior::ReverseOrbit;
            b.angle = math.store(math.add(math.mul(math.integer(stage.integers[0]), math.load(stage.reals[0])),
                                          math.constant(0.1963495408493625)));
            b.velocity.y = fp::bits(1.2);
            b.counters[0] = stage.integers[0];
            b.values[9] = fp::bits(598.0);
            b.clearProtected = 1;
        }
        for (unsigned i = 0; i < 8; ++i)
            for (unsigned j = 0; j < 3; ++j) {
                const auto slot =
                    allocate_projectile(projectiles, {BulletKind::Round, 2, {{255, 0, 255}}, 0, 255, 0});
                if (slot == -1) continue;
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.counters[0] = parent;
                b.counters[1] = i;
                b.values[0] =
                    math.store(math.add(math.mul(math.integer(b.counters[1]), math.constant(angle::quarterPi)),
                                        math.constant(angle::halfPi)));
                b.values[1] =
                    math.store(math.add(math.mul(math.integer(j), math.constant(20.0)), math.constant(90.0)));
                b.angle = math.store(math.add(math.load(links[b.counters[0]].angle), math.load(b.values[0])));
                const auto& px = links[b.counters[0]];
                auto value = trig::cosine(b.angle);
                b.position.x =
                    math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(px.position.x)));
                const auto& py = links[b.counters[0]];
                value = trig::sine(b.angle);
                b.position.y =
                    math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(py.position.y)));
                b.behavior = ProjectileBehavior::OrbitChild;
                b.clearProtected = 1;
            }
        stage.integers[0] = 0u - stage.integers[0];
    }
    stage.reals[0] = math.store(math.add(math.load(stage.reals[0]), math.constant(0.021)));
    if (signedRemainder(stage.frame, 300) == 79) trackPlayer(70.0, 100.0);
}

void ExtraBoss::seventhNonspell() {
    if (stage.frame == 40) {
        target(190.0);
        actions.beginAttack(60, stage.bossHpMultiplier * 18000u);
        effectAt(EffectKind::Charge, {{64, 64, 64}}, fp::bits(50.0), fp::bits(90.0));
        effectAt(EffectKind::Charge, {{64, 64, 64}}, fp::bits(334.0), fp::bits(90.0));
        castPose();
    }
    if (signedFrame() < 80) return;
    if (stage.frame == 80) {
        std::array<std::uint32_t, 2> parents{};
        for (unsigned side = 0; side < 2; ++side) {
            parents[side] = static_cast<std::uint32_t>(
                allocate_projectile(projectiles, {BulletKind::GiantOrb, 1, {{64, 64, 64}}, 0, 255, 1}));
            if (parents[side] == 0xffffffffu) continue;
            auto& b = links[parents[side]];
            b.position.x = fp::bits(side ? 334.0 : 50.0);
            b.position.y = fp::bits(90.0);
            b.behavior = ProjectileBehavior::NestedOrbit;
            b.angle = fp::bits(-angle::halfPi);
            b.values[0] = fp::bits(side ? -0.45 : 0.45);
            b.values[1] = fp::bits(side ? 93.0 : -93.0);
            b.values[2] = 0;
            b.clearProtected = 1;
        }
        stage.integers[0] = parents[0];
        stage.integers[1] = parents[1];
        stage.reals[0] = fp::bits(3.0);
        stage.reals[1] = fp::bits(0.94);
        for (unsigned i = 0; i < 8; ++i) {
            orbitChild(parents[0], i, {{0, 0, 0}}, ExtraAttack::SeventhNonspell, false, 1,
                       BulletKind::InvertedRound, 75.0);
            orbitChild(parents[1], i, {{0, 0, 0}}, ExtraAttack::SeventhNonspell, true, 1, BulletKind::InvertedRound,
                       75.0);
            if (i == 0) {
                orbitChild(parents[0], i, {{0, 0, 0}}, ExtraAttack::SeventhNonspell, false, 1,
                           BulletKind::InsetPellet, 30.0);
                orbitChild(parents[1], i, {{0, 0, 0}}, ExtraAttack::SeventhNonspell, true, 1,
                           BulletKind::InsetPellet, 30.0);
            }
        }
    }
    const auto distance = magnitudeBits(math.store(
        math.sub(math.load(links[stage.integers[1]].position.x), math.load(links[stage.integers[0]].position.x))));
    if (compare(math.load(distance), math.constant(187.0)) <= 0) {
        constexpr std::array<unsigned, 3> periods{{5, 9, 7}};
        constexpr std::array<double, 3> angle_range{{120.0, 80.0, 150.0}}, angle_base{{-0.6, -0.4, -0.75}},
            speed_base{{1.3, 1.5, 0.9}};
        for (unsigned k = 0; k < 3; ++k)
            if (signedRemainder(stage.frame, periods[k]) == 0) {
                auto value = randomReal(angle_range[k]);
                const auto angle =
                    math.store(math.add(math.mul(value, math.constant(0.01)), math.constant(angle_base[k])));
                value = randomReal(100.0);
                const auto speed =
                    math.store(math.add(math.mul(value, math.constant(0.01)), math.constant(speed_base[k])));
                const auto ybase =
                    math.store(math.sub(math.load(links[stage.integers[0]].position.y), math.constant(8.0)));
                value = randomReal(160.0);
                const auto y = math.store(math.add(math.mul(value, math.constant(0.1)), math.load(ybase)));
                const auto x = math.store(math.div(math.add(math.load(links[stage.integers[0]].position.x),
                                                            math.load(links[stage.integers[1]].position.x)),
                                                   math.constant(2.0)));
                const auto blue = randomInteger(255), green = randomInteger(255), red = randomInteger(255);
                StageScript::emit({{k == 2 ? BulletKind::Bead : BulletKind::Pellet,
                                    k == 2 ? 3 : 2,
                                    {{red, green, blue}},
                                    0,
                                    255,
                                    0},
                                   x,
                                   y,
                                   2,
                                   fp::bits(angle::pi),
                                   speed,
                                   angle,
                                   1,
                                   LaunchPattern::Accelerating});
            }
    }
    if (signedRemainder(stage.frame, 300) == 79) trackPlayer(180.0);
}

void ExtraBoss::eighthNonspell() {
    const auto satellites = [&](std::uint32_t parent, unsigned count_index, unsigned layers, double radial_step,
                                double radial_base, BulletKind kind, std::int32_t group, Color color, bool track) {
        for (std::uint32_t i = 0; signedWord(i) < signedWord(stage.integers[count_index]); ++i)
            for (unsigned j = 0; j < layers; ++j) {
                const auto slot = allocate_projectile(projectiles, {kind, group, color, 0, 255, 1});
                if (slot == -1) continue;
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.counters[0] = parent;
                b.counters[1] = i;
                b.values[0] = math.store(
                    math.mul(math.div(math.constant(angle::twoPi), math.integer(stage.integers[count_index])),
                             math.integer(b.counters[1])));
                b.values[1] = math.store(
                    math.add(math.mul(math.integer(j), math.constant(radial_step)), math.constant(radial_base)));
                b.angle = math.store(math.add(math.load(links[b.counters[0]].angle), math.load(b.values[0])));
                const auto& px = links[b.counters[0]];
                auto value = trig::cosine(b.angle);
                b.position.x =
                    math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(px.position.x)));
                const auto& py = links[b.counters[0]];
                value = trig::sine(b.angle);
                b.position.y =
                    math.store(math.add(math.mul(value, math.load(b.values[1])), math.load(py.position.y)));
                b.behavior = ProjectileBehavior::OrbitChild;
                b.clearProtected = 1;
                if (track) {
                    if (i == 0 && j == 0)
                        stage.integers[3] = static_cast<std::uint32_t>(slot);
                    else if (i == 3 && j == 0)
                        stage.integers[4] = static_cast<std::uint32_t>(slot);
                }
            }
    };
    constexpr std::array<Color, 3> colors{{{{0, 255, 0}}, {{255, 0, 0}}, {{0, 0, 255}}}};
    const auto outerPosition = [&](bool vertical, bool extended_position) {
        auto value = vertical ? trig::sine(fp::bits(4.1887902047864)) : trig::cosine(fp::bits(4.1887902047864));
        const auto first =
            math.store(math.add(math.mul(value, math.constant(170.0)), math.constant(vertical ? 224.0 : 192.0)));
        if (!extended_position) return first;
        value = vertical ? trig::sine(fp::bits(-0.5235987755983)) : trig::cosine(fp::bits(-0.5235987755983));
        return math.store(math.add(math.mul(value, math.constant(140.0)), math.load(first)));
    };
    if (stage.frame == 40) {
        projectiles.cursors[0] = 0;
        projectiles.cursors[1] = 0;
        projectiles.cursors[2] = 1000;
        projectiles.cursors[3] = 2000;
        target(224.0, 20.0);
        actions.beginAttack(70, stage.bossHpMultiplier * 23000u);
        stage.reals[0] = fp::bits(0.0045);
        stage.reals[3] = fp::bits(-0.009);
        stage.reals[10] = fp::bits(210.0);
        stage.integers[0] = 18;
        stage.integers[1] = 6;
        stage.reals[1] =
            math.store(math.sub(math.load(stage.reals[3]),
                                math.div(math.mul(math.sub(math.load(stage.reals[0]), math.load(stage.reals[3])),
                                                  math.integer(stage.integers[0])),
                                         math.integer(stage.integers[1]))));
        stage.reals[2] = stage.integers[2] == 0
                             ? fp::negativeInfinity
                             : math.store(math.sub(
                                   math.load(stage.reals[3]),
                                   math.div(math.mul(math.sub(math.load(stage.reals[0]), math.load(stage.reals[3])),
                                                     math.integer(stage.integers[0])),
                                            math.integer(stage.integers[2]))));
        stage.reals[4] = 0;
        effectAt(EffectKind::Charge, {{32, 32, 32}}, fp::bits(192.0), fp::bits(224.0));
        castPose();
    } else if (stage.frame == 80) {
        StageScript::emit({{BulletKind::Orb, 3, {{0, 0, 0}}, 0, 255, 1},
                           fp::bits(192.0),
                           fp::bits(224.0),
                           16,
                           fp::bits(0.392699081698725),
                           fp::bits(1.1),
                           0,
                           0,
                           LaunchPattern::Straight});
    } else if (stage.frame == 170) {
        effectAt(EffectKind::Charge, {{255, 255, 255}}, fp::bits(192.0), fp::bits(224.0));
        castPose();
    } else if (stage.frame == 210) {
        const auto parent = static_cast<std::uint32_t>(
            allocate_projectile(projectiles, {BulletKind::GiantOrb, 1, {{255, 255, 255}}, 2, 255, 1}));
        if (parent != 0xffffffffu) {
            auto& b = links[parent];
            b.position.x = fp::bits(192.0);
            b.position.y = fp::bits(224.0);
            b.behavior = ProjectileBehavior::SatelliteAnchor;
            b.angle = 0;
            b.clearProtected = 1;
        }
        satellites(parent, 0, 3, 20.0, 100.0, BulletKind::Round, 2, {{255, 255, 255}}, false);
    } else if (stage.frame == 260) {
        for (unsigned i = 0; i < 3; ++i) {
            const auto angle = math.store(
                math.add(math.mul(math.integer(i), math.constant(2.0943951023932)), math.constant(-angle::halfPi)));
            auto value = trig::sine(angle);
            const auto y = math.store(math.add(math.mul(value, math.load(stage.reals[10])), math.constant(224.0)));
            value = trig::cosine(angle);
            const auto x = math.store(math.add(math.mul(value, math.load(stage.reals[10])), math.constant(192.0)));
            effectAt(EffectKind::Charge, colors[i], x, y);
        }
        effectAt(EffectKind::Charge, {{0, 0, 0}}, fp::bits(192.0), fp::bits(224.0));
        auto y = outerPosition(true, false);
        auto x = outerPosition(false, false);
        effectAt(EffectKind::Charge, {{0, 255, 255}}, x, y);
        y = outerPosition(true, true);
        x = outerPosition(false, true);
        effectAt(EffectKind::Charge, {{255, 255, 0}}, x, y);
        effectAt(EffectKind::Charge, {{255, 0, 255}}, fp::bits(317.0), fp::bits(164.0));
    } else if (stage.frame == 300) {
        for (unsigned i = 0; i < 3; ++i) {
            const auto angle = math.store(
                math.add(math.mul(math.integer(i), math.constant(2.0943951023932)), math.constant(-angle::halfPi)));
            const auto parent = static_cast<std::uint32_t>(
                allocate_projectile(projectiles, {BulletKind::LargeOrb, 1, colors[i], 2, 255, 1}));
            if (parent != 0xffffffffu) {
                auto& b = links[parent];
                auto value = trig::cosine(angle);
                b.position.x =
                    math.store(math.add(math.mul(value, math.load(stage.reals[10])), math.constant(192.0)));
                value = trig::sine(angle);
                b.position.y =
                    math.store(math.add(math.mul(value, math.load(stage.reals[10])), math.constant(224.0)));
                b.behavior = ProjectileBehavior::SatelliteRing;
                b.angle = angle;
                b.values[0] = angle;
                b.clearProtected = 1;
            }
            satellites(parent, 1, 3, 20.0, 50.0, BulletKind::Round, 2, colors[i], false);
        }
        auto parent = static_cast<std::uint32_t>(
            allocate_projectile(projectiles, {BulletKind::LargeOrb, 1, {{0, 0, 0}}, 0, 255, 1}));
        if (parent != 0xffffffffu) {
            auto& b = links[parent];
            b.position.x = fp::bits(192.0);
            b.position.y = fp::bits(224.0);
            b.behavior = ProjectileBehavior::SatelliteSpoke;
            b.angle = 0;
            b.clearProtected = 1;
        }
        satellites(parent, 1, 4, 20.0, 50.0, BulletKind::Round, 2, {{0, 0, 0}}, true);
        parent = static_cast<std::uint32_t>(
            allocate_projectile(projectiles, {BulletKind::LargeOrb, 2, {{0, 255, 255}}, 0, 255, 1}));
        if (parent != 0xffffffffu) {
            auto& b = links[parent];
            b.position.x = outerPosition(false, false);
            b.position.y = outerPosition(true, false);
            b.behavior = ProjectileBehavior::SatelliteLoop;
            b.angle = fp::bits(0.5235987755983);
            b.clearProtected = 1;
        }
        satellites(parent, 1, 3, 20.0, 50.0, BulletKind::Round, 3, {{0, 255, 255}}, false);
        parent = static_cast<std::uint32_t>(
            allocate_projectile(projectiles, {BulletKind::Orb, 2, {{255, 255, 0}}, 0, 255, 1}));
        if (parent != 0xffffffffu) {
            auto& b = links[parent];
            b.position.x = outerPosition(false, true);
            b.position.y = outerPosition(true, true);
            b.behavior = ProjectileBehavior::SatelliteSpoke;
            b.angle = 0;
            b.clearProtected = 1;
        }
        satellites(parent, 1, 3, 10.0, 30.0, BulletKind::Pellet, 3, {{255, 255, 0}}, false);
        for (unsigned side = 0; side < 2; ++side)
            for (unsigned i = 1; i < 12; ++i) {
                const auto slot =
                    allocate_projectile(projectiles, {BulletKind::Pellet, 3, {{255, 0, 255}}, 0, 255, 1});
                if (slot == -1) continue;
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.counters[0] = stage.integers[3u + side];
                b.position.x = fp::bits(-500.0);
                b.position.y = fp::bits(-500.0);
                b.values[0] = math.store(math.integer(i));
                b.behavior = ProjectileBehavior::SatelliteFollower;
                b.clearProtected = 1;
            }
    }
    if (signedFrame() >= 331 && signedFrame() <= 1000) {
        if (compare(math.integer(1), math.load(stage.reals[4])) > 0)
            stage.reals[4] = math.store(math.add(math.load(stage.reals[4]), math.constant(0.004)));
    } else if (signedFrame() >= 1600 && compare(math.constant(-1.1), math.load(stage.reals[4])) < 0)
        stage.reals[4] = math.store(math.sub(math.load(stage.reals[4]), math.constant(0.01)));
}

}
