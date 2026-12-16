#include "simulation/stages/omniverse/Challenges.hpp"
#include "simulation/math/Angles.hpp"

namespace kaikeidou::stages {
using namespace extended;
void Challenges::origin() {
    if (stage.phase<ChallengePhase>() == ChallengePhase::Entrance) {
        if (stage.loadout.character != 0 && stage.loadout.character != 1) {
            begin(BossId::Megumi, 10, 54.0);
            return;
        }
        const bool marisa = stage.loadout.character == 1;
        if (stage.frame == 1) {
            begin(BossId::Megumi, 10, marisa ? 120.0 : 224.0);
        } else if (stage.frame == 60) {
            auto& b = projectiles.bubbles[0];
            b.active = 1;
            projectiles.sounds.raise(SoundCue::Bubble);
            b.position.x = fp::bits(192.0);
            b.position.y = fp::bits(marisa ? 384.0 : 224.0);
            b.radius = fp::bits(800.0);
            b.targetRadius = fp::bits(marisa ? 32.0 : 176.0);
            b.color[0] = marisa ? fp::bits(0.3) : fp::bits(1.0);
            b.color[1] = fp::bits(marisa ? 0.5 : 0.3);
            b.color[2] = marisa ? fp::bits(1.0) : fp::bits(0.3);
            b.behavior = marisa ? BubbleBehavior::Tree : BubbleBehavior::Fixed;
            b.touching = 0;
            b.phase = BubblePhase::Forming;
            enemy().animation = 3;
            enemy().animationTicks = 0;
            enemy().animationFrame = 0;
        } else if (stage.frame == 140)
            actions.beginBossEffect();
        else if (stage.frame == 190) {
            if (!marisa) projectiles.bubbles[0].phase = BubblePhase::Active;
            projectiles.bubbles[0].radius = projectiles.bubbles[0].targetRadius;
            stage.enter(ChallengePhase::Attack, UINT32_MAX);
        }
        return;
    }
    if (stage.phase<ChallengePhase>() != ChallengePhase::Attack) return;
    if (stage.loadout.character == 0)
        birthdayEve();
    else if (stage.loadout.character == 1)
        treeOfKnowledge();
    else
        lilith();
}

void Challenges::birthdayEve() {
    if (stage.frame == 0) {
        actions.beginAttack(60, 28000, spells::BirthdayEve);
        stage.reals[0] = fp::bits(-angle::halfPi);
        stage.reals[1] = 0;
        stage.reals[2] = fp::bits(-angle::halfPi);
        stage.integers[0] = 0;
        return;
    }
    if (stage.frame == 60) {
        effect(12, {{255, 0, 0}});
        const auto y = world.player.position.y, x = world.player.position.x;
        effectAt(13, {{255, 0, 255}}, x, y);
        return;
    }
    if (signedFrame() < 100) return;
    if (signedRemainder(stage.frame, 5) == 0) {
        const auto slot = allocate(9, 0, {{255, 0, 0}}, 2, 1);
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.values[0] = stage.reals[2];
            b.values[1] = fp::bits(176.0);
            b.values[2] = stage.reals[1];
            b.values[3] = 0;
            b.values[4] = 0;
            b.counters[0] = 0;
            if (signedRemainder(stage.frame, 10) == 0)
                b.counters[1] = 0;
            else if (signedRemainder(stage.frame, 10) == 5)
                b.counters[1] = 1;
            auto value = extended::cosine(b.values[0]);
            b.position.x = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.load(b.values[1])), arithmetic.constant(192.0)));
            value = extended::sine(b.values[0]);
            b.position.y = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.load(b.values[1])), arithmetic.constant(224.0)));
            b.behavior = ProjectileBehavior::BirthdayEve;
            b.clearProtected = 1;
        }
        stage.reals[2] = arithmetic.store(
            arithmetic.sub(arithmetic.load(stage.reals[2]), arithmetic.constant(0.4587989505128286)));
    }
    if (signedRemainder(stage.frame, 25) == 0) {
        const auto slot = allocate(9, 0, {{255, 0, 255}}, 2, 1);
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            const auto dx = arithmetic.store(
                           arithmetic.sub(arithmetic.load(world.player.position.x), arithmetic.constant(192.0))),
                       dy = arithmetic.store(
                           arithmetic.sub(arithmetic.load(world.player.position.y), arithmetic.constant(224.0)));
            b.values[0] = arithmetic.store(trig::atan2(dy, dx));
            b.values[1] = fp::bits(170.0);
            b.values[2] = stage.reals[1];
            b.values[3] = 0;
            b.values[4] = 0;
            b.counters[0] = 0;
            b.counters[1] = 2;
            auto value = extended::cosine(b.values[0]);
            b.position.x = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.load(b.values[1])), arithmetic.constant(192.0)));
            value = extended::sine(b.values[0]);
            b.position.y = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.load(b.values[1])), arithmetic.constant(224.0)));
            b.behavior = ProjectileBehavior::BirthdayEve;
            b.clearProtected = 1;
        }
    }
    stage.reals[0] = arithmetic.store(arithmetic.sub(arithmetic.load(stage.reals[0]), arithmetic.constant(0.04)));
    stage.reals[1] = arithmetic.store(arithmetic.add(arithmetic.load(stage.reals[1]), arithmetic.constant(0.025)));
}

void Challenges::treeOfKnowledge() {
    if (stage.frame == 0) {
        actions.beginAttack(60, 600, spells::TreeOfKnowledge);
        world.boss.clock.graceSeconds = 4;
        return;
    }
    if (stage.frame == 60) {
        effectAt(10, {{0, 0, 255}}, fp::bits(192.0), fp::bits(384.0));
        enemy().parameters.values[1] = fp::bits(-200.0);
        return;
    }
    const auto setupItem = [&](Item& b) {
        b.active = 1;
        b.reward = 3;
        b.age = 50;
        b.homing = 0;
    };
    const auto moveItem = [&](Item& b) {
        b.drift.x = 0;
        b.drift.y = 0;
        b.fallSpeed = fp::bits(1.5);
    };
    if (stage.frame == 100) {
        projectiles.bubbles[0].phase = BubblePhase::Active;
        for (unsigned col = 0; col < 5; ++col)
            for (unsigned row = 0; row < 5; ++row) {
                const auto slot = find_free_item(world.items);
                if (slot == -1) continue;
                auto& b = world.items.items[static_cast<std::uint32_t>(slot)];
                setupItem(b);
                b.kind = col == 0 || col == 4 ? 3u : col == 1 || col == 3 ? 0u : 4u;
                b.position.x = arithmetic.store(arithmetic.integer(172 + col * 10));
                b.position.y = arithmetic.store(arithmetic.integer(0u - 20u - row * 10));
                moveItem(b);
            }
        stage.integers[0] = 0;
        stage.integers[1] = 0;
        stage.integers[2] = 0;
        stage.integers[3] = 0;
        return;
    }
    if (signedFrame() < 160) return;
    if (stage.frame == 160) {
        enemy().position.x = fp::bits(-200.0);
        enemy().parameters.values[0] = enemy().position.x;
    } else if (stage.frame == 260) {
        std::uint64_t direction = 0;
        if (stage.loadout.weapon == 0) {
            std::uint64_t high = 0, low = fp::bits(384.0);
            for (unsigned i = 0; i < 4; ++i) {
                const auto x = world.options.options[i].position.x;
                if (lt(arithmetic.load(high), arithmetic.load(x))) high = x;
                if (gt(arithmetic.load(low), arithmetic.load(x))) low = x;
            }
            direction =
                arithmetic.store(arithmetic.sub(arithmetic.sub(arithmetic.load(high), arithmetic.constant(192.0)),
                                                arithmetic.sub(arithmetic.constant(192.0), arithmetic.load(low))));
            if (compare(arithmetic.load(0), arithmetic.load(direction)) == 0) {
                auto value = world.random.real_number(fp::bits(1.0), battlePrecision);
                direction =
                    arithmetic.store(arithmetic.sub(arithmetic.add(value, value), arithmetic.constant(1.0)));
            }
        } else {
            auto value = world.random.real_number(fp::bits(1.0), battlePrecision);
            direction = arithmetic.store(arithmetic.sub(arithmetic.add(value, value), arithmetic.constant(1.0)));
        }
        if (lt(arithmetic.load(0), arithmetic.load(direction))) {
            enemy().position.x = fp::bits(-200.0);
            enemy().parameters.values[0] = fp::bits(30.0);
        } else {
            enemy().position.x = fp::bits(584.0);
            enemy().parameters.values[0] = fp::bits(354.0);
        }
        enemy().position.y = fp::bits(416.0);
        enemy().parameters.values[1] = fp::bits(416.0);
        world.boss.animation.ring.x = enemy().position.x;
        world.boss.animation.ring.y = enemy().position.y;
    }
    if (signedRemainder(stage.frame, 20) == 0) {
        const auto slot = find_free_item(world.items);
        if (slot != -1) {
            auto& b = world.items.items[static_cast<std::uint32_t>(slot)];
            setupItem(b);
            b.kind = stage.integers[0] == 0 ? 0u : stage.integers[0] == 1 ? 3u : 4u;
            b.position.x = world.player.position.x;
            b.position.y = fp::bits(-20.0);
            moveItem(b);
        }
        const auto color = stage.integers[0] == 0   ? Color{{255, 0, 0}}
                           : stage.integers[0] == 1 ? Color{{0, 0, 255}}
                                                    : Color{{0, 255, 0}};
        const auto y = fp::bits(-20.0), x = world.player.position.x;
        emit({{9, 2, color, 2, 255, 0, 41},
              x,
              y,
              1,
              0,
              fp::bits(1.5),
              fp::bits(angle::halfPi),
              1,
              LaunchPattern::Straight});
        const auto old = stage.integers[0];
        ++stage.integers[0];
        if (old == 2) stage.integers[0] = 0;
    }
    if (signedRemainder(stage.frame, 80) == 40) {
        const auto slot = find_free_item(world.items);
        if (slot != -1) {
            auto& b = world.items.items[static_cast<std::uint32_t>(slot)];
            setupItem(b);
            if (stage.integers[2] == 0) {
                b.kind = 5;
                b.position.x = fp::bits(100.0);
            } else {
                b.kind = 7;
                b.position.x = fp::bits(284.0);
            }
            b.position.y = fp::bits(-100.0);
            moveItem(b);
            auto value = randomExtended(6283.0);
            auto angle = arithmetic.store(arithmetic.mul(value, arithmetic.constant(0.001)));
            const bool first = stage.integers[2] == 0;
            const auto color = first ? Color{{0, 255, 255}} : Color{{255, 255, 0}};
            for (unsigned i = 0; i < 9; ++i) {
                value = extended::sine(angle);
                const auto y = arithmetic.store(arithmetic.add(arithmetic.mul(value, arithmetic.constant(60.0)),
                                                               arithmetic.load(b.position.y)));
                value = extended::cosine(angle);
                const auto x = arithmetic.store(arithmetic.add(arithmetic.mul(value, arithmetic.constant(60.0)),
                                                               arithmetic.load(b.position.x)));
                emit({{1, 2, color, 2, 255, 0, 41},
                      x,
                      y,
                      1,
                      0,
                      fp::bits(1.5),
                      fp::bits(angle::halfPi),
                      1,
                      LaunchPattern::Straight});
                angle = arithmetic.store(
                    arithmetic.add(arithmetic.load(angle), arithmetic.constant(0.6981317007977333)));
            }
            const auto y = b.position.y, x = b.position.x;
            emit({{2, 2, color, 2, 255, 0, 41},
                  x,
                  y,
                  1,
                  0,
                  fp::bits(1.5),
                  fp::bits(angle::halfPi),
                  1,
                  LaunchPattern::Straight});
        }
        stage.integers[2] = 1u - stage.integers[2];
    }
    auto speed = fp::bits(2.0);
    while (signedWord(stage.integers[1]) >= 1) {
        const auto y = enemy().position.y, x = enemy().position.x;
        emit({{10, 1, {{255, 0, 127}}, 0, 255, 0, 41},
              x,
              y,
              4,
              fp::bits(0.65),
              speed,
              0,
              0,
              LaunchPattern::Straight});
        --stage.integers[1];
        speed = arithmetic.store(arithmetic.add(arithmetic.load(speed), arithmetic.constant(0.3)));
    }
    speed = fp::bits(1.7);
    while (signedWord(stage.integers[3]) >= 1) {
        const auto y = enemy().position.y, x = enemy().position.x;
        emit({{11, 1, {{127, 0, 255}}, 0, 255, 0, 41},
              x,
              y,
              3,
              fp::bits(0.5),
              speed,
              0,
              0,
              LaunchPattern::Straight});
        --stage.integers[3];
        speed = arithmetic.store(arithmetic.add(arithmetic.load(speed), arithmetic.constant(0.7)));
        enemy().parameters.values[1] = arithmetic.store(
            arithmetic.sub(arithmetic.load(enemy().parameters.values[1]), arithmetic.constant(0.7)));
    }
}

void Challenges::lilith() {
    if (signedFrame() >= 100) {
        if (signedFrame() >= 380) {
            const auto target = world.player.position.x;
            extended::ease(enemy().parameters.values[0], target, fp::bits(120.0), arithmetic.precision);
            auto value = extended::sine(enemy().parameters.values[2]);
            enemy().parameters.values[1] = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.constant(170.0)), arithmetic.constant(224.0)));
            enemy().parameters.values[2] = arithmetic.store(arithmetic.add(
                arithmetic.load(enemy().parameters.values[2]), arithmetic.load(enemy().parameters.values[3])));
            if (ge(arithmetic.constant(0.015), arithmetic.load(enemy().parameters.values[3])))
                enemy().parameters.values[3] = arithmetic.store(
                    arithmetic.add(arithmetic.load(enemy().parameters.values[3]), arithmetic.constant(0.0001)));
        }
        const auto dx = arithmetic.store(arithmetic.sub(arithmetic.load(world.player.position.x),
                                                        arithmetic.load(enemy().position.x))),
                   dy = arithmetic.store(arithmetic.sub(arithmetic.load(world.player.position.y),
                                                        arithmetic.load(enemy().position.y)));
        stage.reals[0] = arithmetic.store(trig::atan2(dy, dx));
    }
    if (stage.frame == 0) {
        actions.beginAttack(60, 20000, spells::Lilith);
        world.boss.clock.graceSeconds = 4;
        enemy().parameters.values[2] = fp::bits(-angle::halfPi);
        enemy().parameters.values[3] = 0;
        enemy().parameters.values[0] = fp::bits(192.0);
        auto value = extended::sine(enemy().parameters.values[2]);
        enemy().parameters.values[1] = arithmetic.store(
            arithmetic.add(arithmetic.mul(value, arithmetic.constant(170.0)), arithmetic.constant(224.0)));
        return;
    }
    if (stage.frame == 60) {
        effect(12, {{255, 255, 255}});
        return;
    }
    if (stage.frame == 100) {
        constexpr double radii[6]{72.8, 72.8, 80.60000000000001, 80.60000000000001, 91.0, 91.0};
        constexpr double angles[6]{0.54, -0.54, 0.315, -0.315, 0.14, -0.14};
        for (unsigned group = 0; group < 3; ++group) {
            const Color color = group == 0   ? Color{{0, 127, 255}}
                                : group == 1 ? Color{{127, 255, 0}}
                                             : Color{{255, 0, 127}};
            const auto rotation = group == 0   ? fp::bits(-2.0943951023932)
                                  : group == 1 ? 0
                                               : fp::bits(2.0943951023932);
            for (unsigned shape = 0; shape < 10; ++shape) {
                const auto slot = allocate(11, 1, color);
                if (slot == -1) continue;
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.values[0] =
                    shape < 6 ? fp::bits(radii[shape]) : arithmetic.store(arithmetic.integer((shape - 5) * 26u));
                b.values[1] = shape < 6 ? fp::bits(angles[shape]) : 0;
                b.values[2] = rotation;
                auto value = extended::cosine(arithmetic.store(
                    arithmetic.add(arithmetic.add(arithmetic.load(stage.reals[0]), arithmetic.load(b.values[2])),
                                   arithmetic.load(b.values[1]))));
                b.position.x = arithmetic.store(arithmetic.add(arithmetic.mul(value, arithmetic.load(b.values[0])),
                                                               arithmetic.load(enemy().position.x)));
                value = extended::sine(arithmetic.store(
                    arithmetic.add(arithmetic.add(arithmetic.load(stage.reals[0]), arithmetic.load(b.values[2])),
                                   arithmetic.load(b.values[1]))));
                b.position.y = arithmetic.store(arithmetic.add(arithmetic.mul(value, arithmetic.load(b.values[0])),
                                                               arithmetic.load(enemy().position.y)));
                b.behavior = ProjectileBehavior::GravityOrbit;
                b.clearProtected = 1;
            }
        }
        const auto dx = arithmetic.store(arithmetic.sub(arithmetic.load(world.player.position.x),
                                                        arithmetic.load(enemy().position.x))),
                   dy = arithmetic.store(arithmetic.sub(arithmetic.load(world.player.position.y),
                                                        arithmetic.load(enemy().position.y)));
        auto angle = arithmetic.store(trig::atan2(dy, dx));
        for (unsigned i = 0; i < 12; ++i) {
            const auto slot = allocate(1, 0, {{200, 0, 0}}, 0, 1);
            if (slot != -1) {
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.position.x = enemy().position.x;
                b.position.y = enemy().position.y;
                b.behavior = ProjectileBehavior::Lilith;
                auto value = extended::cosine(angle);
                b.velocity.x = arithmetic.store(value);
                value = extended::sine(angle);
                b.velocity.y = arithmetic.store(value);
                b.speed = 0;
                b.values[0] = fp::bits(30.0);
                b.values[1] = fp::bits(3.0);
            }
            angle = arithmetic.store(arithmetic.add(arithmetic.load(angle), arithmetic.constant(0.5235987755983)));
        }
        return;
    }
    if (stage.frame == 130) {
        effect(12, {{0, 127, 255}});
        return;
    }
    if (stage.frame == 180) {
        effect(12, {{127, 255, 0}});
        return;
    }
    if (stage.frame == 230) {
        effect(12, {{255, 0, 127}});
        return;
    }
    if (stage.frame != 170 && stage.frame != 220 && stage.frame != 270) return;
    const unsigned group = stage.frame == 170 ? 0u : stage.frame == 220 ? 1u : 2u;
    const auto first = randomInteger(1);
    const auto angle = first ? 0 : fp::bits(angle::pi);
    constexpr double rates[3]{0.2, 0.4, 0.3}, speeds[3]{3.5, 5.0, 8.0}, scales[3]{5.7, 5.6, 5.5};
    for (unsigned i = 0; i < 50; ++i) {
        const auto slot = allocate(15, 0,
                                   group == 0   ? Color{{16, 32, 64}}
                                   : group == 1 ? Color{{32, 64, 16}}
                                                : Color{{64, 16, 32}},
                                   2, 0);
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.values[0] = angle;
            b.values[1] = group == 0 ? fp::bits(-2.0943951023932) : group == 1 ? 0 : fp::bits(2.0943951023932);
            b.values[2] = fp::bits(rates[group]);
            b.values[3] = fp::bits(speeds[group]);
            b.position.x = enemy().position.x;
            b.position.y = enemy().position.y;
            b.speed = fp::bits(scales[group]);
            b.angle = group == 0   ? arithmetic.store(arithmetic.sub(arithmetic.load(stage.reals[0]),
                                                                     arithmetic.constant(2.0943951023932)))
                      : group == 1 ? stage.reals[0]
                                   : arithmetic.store(arithmetic.add(arithmetic.load(stage.reals[0]),
                                                                     arithmetic.constant(2.0943951023932)));
            b.behavior = i == 0 ? ProjectileBehavior::TreeOfKnowledge : ProjectileBehavior::KnowledgeTrail;
            b.counters[0] = i == 0 ? group * 72u : stage.integers[0];
            b.age = 0u - i * (group == 0 ? 1u : group == 1 ? 2u : 7u);
            b.clearProtected = 1;
        }
        stage.integers[0] = static_cast<std::uint32_t>(slot);
    }
}

}
