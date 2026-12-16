#include "simulation/stages/omniverse/Challenges.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/Systems.hpp"

namespace kaikeidou::stages {
using namespace extended;
void Challenges::finish() {
    if (stage.phase<ChallengePhase>() == ChallengePhase::Result) {
        if (stage.frame == 1) {
            if (world.boss.attack.result == 0) stage.subphase = static_cast<std::uint32_t>(ChallengePhase::Retreat);
            world.boss.actor.opacity = 255;
            world.boss.clock.guard = BossGuard::Off;
            if (enemy().kind == bossKind(BossId::Kanpukugu) && stage.loadout.character == 1) {
                world.enemies.slot(stage.integers[0]).behavior = EnemyBehavior::Idle;
                world.enemies.slot(stage.integers[0]).contactDisabled = 1;
                world.enemies.slot(stage.integers[0]).pose = BossPose::Idle;
            }
        } else if (stage.frame == 32) {
            if (enemy().kind == bossKind(BossId::Kanpukugu)) {
                if (stage.loadout.character == 0)
                    effectAt(EffectKind::BossBurst, {{0, 0, 0}}, fp::bits(192.0), fp::bits(80.0));
                else if (stage.loadout.character == 1 && world.enemies.slot(stage.integers[0]).active == 1) {
                    world.enemies.slot(stage.integers[0]).hp = 0;
                    world.enemies.slot(stage.integers[0]).drops = 0;
                    world.enemies.slot(stage.integers[0]).active = 0;
                    const auto y = world.enemies.slot(stage.integers[0]).position.y,
                               x = world.enemies.slot(stage.integers[0]).position.x;
                    effectAt(EffectKind::BossBurst, {{0, 0, 0}}, x, y);
                }
            }
            actions.retireBoss(BossExit::Collect);
        } else if (stage.frame == 256)
            world.ending.fade = 1;
        else if (stage.frame == 511) {
            actions.output.pauseBackground();
            actions.output.stopMusic();
            actions.output.returnToTitle();
        }
        return;
    }
    if (stage.phase<ChallengePhase>() != ChallengePhase::Retreat) return;
    if (stage.frame == 32) {
        enemy().behavior = EnemyBehavior::ApproachByAxis;
        if (lt(arithmetic.constant(214.0), arithmetic.load(enemy().position.y)) &&
            gt(arithmetic.constant(234.0), arithmetic.load(enemy().position.y)) &&
            lt(arithmetic.constant(182.0), arithmetic.load(enemy().position.x)) &&
            gt(arithmetic.constant(202.0), arithmetic.load(enemy().position.x))) {
            enemy().motion().targetX = arithmetic.store(arithmetic.integer(
                lt(arithmetic.load(world.player.position.x), arithmetic.load(enemy().position.x)) ? 544u
                                                                                                  : 0u - 160u));
            const auto base =
                arithmetic.store(arithmetic.sub(arithmetic.load(enemy().position.y), arithmetic.constant(60.0)));
            const auto value = randomExtended(1200.0);
            enemy().motion().targetY = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.1)), arithmetic.load(base)));
        } else if (ge(arithmetic.constant(96.0), arithmetic.load(enemy().position.x))) {
            enemy().motion().targetX = fp::bits(-160.0);
            const bool subtract = ge(arithmetic.constant(324.0), arithmetic.load(enemy().position.y));
            const auto value = randomExtended(500.0);
            enemy().motion().targetY =
                arithmetic.store(subtract ? arithmetic.sub(arithmetic.load(enemy().position.y),
                                                           arithmetic.mul(value, arithmetic.constant(0.1)))
                                          : arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.1)),
                                                           arithmetic.load(enemy().position.y)));
        } else if (lt(arithmetic.constant(288.0), arithmetic.load(enemy().position.x))) {
            enemy().motion().targetX = fp::bits(544.0);
            const bool subtract = ge(arithmetic.constant(324.0), arithmetic.load(enemy().position.y));
            const auto value = randomExtended(500.0);
            enemy().motion().targetY =
                arithmetic.store(subtract ? arithmetic.sub(arithmetic.load(enemy().position.y),
                                                           arithmetic.mul(value, arithmetic.constant(0.1)))
                                          : arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.1)),
                                                           arithmetic.load(enemy().position.y)));
        } else {
            const auto base =
                arithmetic.store(arithmetic.sub(arithmetic.load(enemy().position.x), arithmetic.constant(60.0)));
            const auto value = randomExtended(1200.0);
            enemy().motion().targetX = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.1)), arithmetic.load(base)));
            enemy().motion().targetY = gt(arithmetic.constant(324.0), arithmetic.load(enemy().position.y))
                                           ? fp::bits(-160.0)
                                           : fp::bits(608.0);
        }
        auto value = randomExtended(100.0);
        enemy().motion().divisorX = arithmetic.store(
            arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.1)), arithmetic.constant(30.0)));
        value = randomExtended(100.0);
        enemy().motion().divisorY = arithmetic.store(
            arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.1)), arithmetic.constant(30.0)));
    } else if (stage.frame == 140)
        actions.retireBoss(BossExit::Retreat);
    else if (stage.frame == 170) {
        stage.status = BattleStatus::ChallengeCleared;
    }
}

void Challenges::tanukiSlumber() {
    if (stage.phase<ChallengePhase>() == ChallengePhase::Entrance) {
        begin(BossId::Konoha, 2, 150.0);
        return;
    }
    if (stage.phase<ChallengePhase>() != ChallengePhase::Attack || stage.frame != 0) return;
    actions.beginAttack(60, 6000, spells::TanukiSlumber);
    enemy().pose = BossPose::Idle;
    enemy().behavior = EnemyBehavior::TanukiSlumber;
    enemy().age = 260;
    stage.integers[0] = 0;
}

void Challenges::motherAndDaughter() {
    if (stage.phase<ChallengePhase>() == ChallengePhase::Entrance) {
        begin(BossId::Naruko, 4, 50.0);
        return;
    }
    if (stage.phase<ChallengePhase>() != ChallengePhase::Attack) return;
    if (stage.frame == 0) {
        actions.beginAttack(60, 36000, spells::MotherAndDaughter);
        world.boss.clock.graceSeconds = 5;
        return;
    }
    if (stage.frame == 60) {
        effect(EffectKind::BossCharge, {{255, 255, 255}});
        stage.reals[0] = fp::bits(0.5);
        stage.reals[1] = fp::bits(0.016);
        stage.reals[2] = fp::bits(0.03);
        stage.reals[3] = fp::bits(1.0);
        stage.reals[4] = fp::bits(150.0);
        stage.integers[0] = 5;
        stage.integers[1] = 255;
        stage.integers[2] = 0;
        stage.integers[3] = 5;
        stage.integers[4] = 55;
        return;
    }
    if (signedFrame() < 100) return;
    if (stage.frame == 100) {
        enemy().behavior = EnemyBehavior::MotherAndDaughter;
        enemy().parameters.values[0] = 0;
    }
    switch (stage.integers[0]) {
    case 0:
        stage.integers[2] += 5;
        if (stage.integers[2] == 255) stage.integers[0] = 1;
        break;
    case 1:
        stage.integers[1] -= 5;
        if (stage.integers[1] == 0) stage.integers[0] = 2;
        break;
    case 2:
        stage.integers[3] += 5;
        if (stage.integers[3] == 255) stage.integers[0] = 3;
        break;
    case 3:
        stage.integers[2] -= 5;
        if (stage.integers[2] == 0) stage.integers[0] = 4;
        break;
    case 4:
        stage.integers[1] += 5;
        if (stage.integers[1] == 255) stage.integers[0] = 5;
        break;
    case 5:
        stage.integers[3] -= 5;
        if (stage.integers[3] == 0) stage.integers[0] = 0;
        break;
    default: break;
    }
    if (signedRemainder(stage.frame, 5) == 0) {
        auto slot = allocate(BulletKind::Pellet, 0, {{stage.integers[1], stage.integers[2], stage.integers[3]}});
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            auto value = extended::sine(stage.reals[0]);
            b.position.x = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.constant(192.0)), arithmetic.constant(192.0)));
            b.position.y = fp::bits(-20.0);
            b.behavior = ProjectileBehavior::MotherAndDaughter;
            b.values[0] = stage.reals[0];
            b.values[1] = signedRemainder(stage.frame, 80) <= signedWord(stage.integers[4]) ? 0 : stage.reals[4];
            b.counters[0] = 1;
        }
        slot = allocate(BulletKind::Pellet, 0, {{stage.integers[1], stage.integers[2], stage.integers[3]}});
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            auto value = extended::sine(stage.reals[0] ^ fp::signMask);
            b.position.x = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.constant(192.0)), arithmetic.constant(192.0)));
            b.position.y = fp::bits(468.0);
            b.behavior = ProjectileBehavior::MotherAndDaughter;
            b.values[0] = stage.reals[0] ^ fp::signMask;
            const auto low = signedWord(80u - stage.integers[4]);
            b.values[1] = signedRemainder(stage.frame, 80) >= low && signedRemainder(stage.frame, 80) <= 80
                              ? 0
                              : stage.reals[4];
            b.counters[0] = 0xffffffffu;
        }
    }
    stage.reals[0] =
        arithmetic.store(arithmetic.add(arithmetic.load(stage.reals[0]), arithmetic.load(stage.reals[1])));
    stage.reals[4] = arithmetic.store(arithmetic.add(arithmetic.load(stage.reals[4]), arithmetic.constant(0.02)));
    if (stage.frame == 1700) stage.integers[4] = 60;
}

void Challenges::flood() {
    if (stage.phase<ChallengePhase>() == ChallengePhase::Entrance) {
        begin(BossId::Miyo, 5, 100.0);
        return;
    }
    if (stage.phase<ChallengePhase>() != ChallengePhase::Attack || stage.frame != 0) return;
    actions.beginAttack(60, 37000, spells::Flood);
    enemy().behavior = EnemyBehavior::Flood;
    enemy().parameters.values[0] = fp::bits(192.0);
    enemy().parameters.values[1] = fp::bits(1.2);
    enemy().parameters.counters[0] = 0;
}

void Challenges::creation() {
    if (stage.phase<ChallengePhase>() == ChallengePhase::Entrance) {
        begin(BossId::Tubame, 6, 50.0);
        return;
    }
    if (stage.phase<ChallengePhase>() != ChallengePhase::Attack) return;
    if (stage.frame == 0) {
        actions.beginAttack(60, 14000, spells::Creation);
        world.boss.clock.graceSeconds = 6;
        return;
    }
    if (stage.frame == 60) {
        effect(EffectKind::BossCharge, {{0, 255, 0}});
        return;
    }
    if (stage.frame == 80) {
        effect(EffectKind::BossCharge, {{0, 0, 255}});
        return;
    }
    if (stage.frame == 100) {
        effect(EffectKind::BossCharge, {{255, 0, 0}});
        return;
    }
    if (stage.frame == 140) {
        constexpr double speeds[6]{40.0, 115.0, 190.0, 265.0, 280.0, 355.0};
        constexpr double limits[4]{0.0465, 0.031, 1.85, 0.9};
        for (unsigned i = 0; i < 6; ++i) {
            const auto slot = allocate(BulletKind::LargeOrb, 1,
                                       i < 2   ? Color{{0, 255, 0}}
                                       : i < 4 ? Color{{0, 0, 255}}
                                               : Color{{255, 0, 0}},
                                       2, 1);
            if (slot == -1) continue;
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.values[0] = fp::bits(angle::halfPi);
            b.values[1] = 0;
            b.values[2] = 0;
            b.values[3] = fp::bits(speeds[i]);
            if (i < 4) b.values[4] = fp::bits(limits[i]);
            b.counters[0] = i < 4 ? (i % 2 ? 0xffffffffu : 1u) : (i == 4 ? 0xffffffffu : 1u);
            auto value = extended::cosine(b.values[0]);
            if (i >= 2 && i < 4)
                value = extended::cosine(arithmetic.store(arithmetic.add(
                    arithmetic.mul(value, arithmetic.constant(1.5)), arithmetic.constant(angle::halfPi))));
            b.position.x = arithmetic.store(arithmetic.add(
                arithmetic.mul(value, i < 4 ? arithmetic.load(b.values[1]) : arithmetic.constant(200.0)),
                arithmetic.constant(192.0)));
            if (i < 4) {
                if (i >= 2) value = extended::cosine(b.values[0]);
                value = extended::sine(
                    i < 2 ? b.values[0]
                          : arithmetic.store(arithmetic.add(arithmetic.mul(value, arithmetic.constant(1.5)),
                                                            arithmetic.constant(angle::halfPi))));
                b.position.y = arithmetic.store(
                    arithmetic.add(arithmetic.mul(value, arithmetic.load(b.values[1])), arithmetic.constant(50.0)));
            } else
                b.position.y =
                    arithmetic.store(arithmetic.add(arithmetic.constant(50.0), arithmetic.load(b.values[1])));
            b.angle = fp::bits(angle::halfPi);
            constexpr ProjectileBehavior tracks[]{ProjectileBehavior::CreationFirst,
                                                  ProjectileBehavior::CreationSecond,
                                                  ProjectileBehavior::CreationThird};
            b.behavior = tracks[i / 2];
            b.clearProtected = 1;
        }
        return;
    }
    if (signedFrame() < 500) return;
    if (signedRemainder(stage.frame, 200) == 100) {
        effect(EffectKind::BossCharge, {{255, 255, 0}});
        return;
    }
    if (signedRemainder(stage.frame, 200) < 140 || signedRemainder(stage.frame, 200) > 169) return;
    if (signedRemainder(stage.frame, 200) == 140) {
        const auto value = randomInteger(1);
        stage.reals[0] = value ? 0 : fp::bits(angle::pi);
        const auto dx = arithmetic.store(
            arithmetic.sub(arithmetic.load(world.player.position.x), arithmetic.load(enemy().position.x)));
        const auto dy = arithmetic.store(
            arithmetic.sub(arithmetic.load(world.player.position.y), arithmetic.load(enemy().position.y)));
        stage.reals[1] = arithmetic.store(trig::atan2(dy, dx));
    }
    stage.reals[0] = arithmetic.store(arithmetic.add(arithmetic.load(stage.reals[0]), arithmetic.constant(0.1)));
    const auto slot = allocate(BulletKind::SolidOval, 3, {{64, 64, 0}}, 2, 0);
    if (slot == -1) return;
    auto& b = links[static_cast<std::uint32_t>(slot)];
    b.values[0] = stage.reals[0];
    b.values[1] = stage.reals[1];
    b.values[2] = fp::bits(0.3);
    b.values[3] = fp::bits(2.0);
    b.position.x = enemy().position.x;
    b.position.y = enemy().position.y;
    b.speed = fp::bits(6.0);
    b.angle = stage.reals[1];
    b.behavior = ProjectileBehavior::CreationBurst;
}

void Challenges::samsara() {
    if (stage.phase<ChallengePhase>() == ChallengePhase::Entrance) {
        begin(BossId::Kasumi, 8, 80.0);
        return;
    }
    if (stage.phase<ChallengePhase>() != ChallengePhase::Attack) return;
    if (stage.frame == 0) {
        actions.beginAttack(60, 10000, spells::Samsara);
        stage.integers[0] = 0;
        stage.integers[1] = 65;
        stage.integers[2] = 1;
        stage.integers[3] = 120;
        stage.integers[4] = 1;
        world.boss.actor.opacity = 0;
        world.boss.clock.guard = BossGuard::ScoreOnly;
        return;
    }
    if (stage.frame == 60) {
        effectAt(EffectKind::Charge, {{0, 0, 255}}, fp::bits(364.0), fp::bits(112.0));
        effectAt(EffectKind::Charge, {{0, 0, 255}}, fp::bits(364.0), fp::bits(336.0));
        return;
    }
    if (stage.frame == 80) {
        effectAt(EffectKind::Charge, {{0, 255, 0}}, fp::bits(96.0), fp::bits(20.0));
        effectAt(EffectKind::Charge, {{0, 255, 0}}, fp::bits(288.0), fp::bits(20.0));
        return;
    }
    if (stage.frame == 100) {
        effectAt(EffectKind::Charge, {{255, 0, 0}}, fp::bits(20.0), fp::bits(112.0));
        effectAt(EffectKind::Charge, {{255, 0, 0}}, fp::bits(20.0), fp::bits(336.0));
        return;
    }
    if (stage.frame == 120) {
        effectAt(EffectKind::Charge, {{255, 0, 255}}, fp::bits(96.0), fp::bits(428.0));
        effectAt(EffectKind::Charge, {{255, 0, 255}}, fp::bits(288.0), fp::bits(428.0));
        return;
    }
    if (signedFrame() < 160) return;
    if (signedRemainder(stage.frame, 120) == 0) {
        projectiles.sounds.raise(SoundCue::Switch);
        ++stage.integers[0];
        if (stage.integers[0] == 4) {
            stage.integers[0] = 0;
            stage.integers[1] -= 2;
            stage.integers[3] -= 2;
            world.boss.actor.opacity = 0;
            world.boss.clock.guard = BossGuard::ScoreOnly;
        } else if (stage.integers[0] == 3) {
            world.boss.actor.opacity = 255;
            world.boss.clock.guard = BossGuard::Off;
        }
    }
    --stage.integers[2];
    if (stage.integers[2] == 0) {
        stage.integers[2] = stage.integers[1];
        for (unsigned lane = 0; lane < 3; ++lane) {
            auto value = randomExtended(1200.0);
            auto position = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.01)), arithmetic.constant(-8.0)));
            while (ge(arithmetic.constant(lane == 1 ? 392.0 : 456.0), arithmetic.load(position))) {
                const auto slot = allocate(BulletKind::Core, 0,
                                           lane == 0   ? Color{{0, 0, 255}}
                                           : lane == 1 ? Color{{0, 255, 0}}
                                                       : Color{{255, 0, 0}});
                if (slot != -1) {
                    auto& b = links[static_cast<std::uint32_t>(slot)];
                    b.position.x = lane == 1 ? position : fp::bits(lane == 0 ? 394.0 : -10.0);
                    b.position.y = lane == 1 ? fp::bits(-10.0) : position;
                    (lane == 1 ? b.velocity.y : b.velocity.x) = lane == 0 ? fp::bits(-1.0) : fp::bits(1.0);
                    constexpr ProjectileBehavior lanes[]{ProjectileBehavior::LaneLeft, ProjectileBehavior::LaneDown,
                                                         ProjectileBehavior::LaneRight, ProjectileBehavior::LaneUp};
                    b.behavior = lanes[lane];
                }
                position = arithmetic.store(arithmetic.add(arithmetic.load(position), arithmetic.constant(12.0)));
            }
        }
    }
    --stage.integers[4];
    if (stage.integers[4] != 0) return;
    stage.integers[4] = stage.integers[3];
    for (unsigned side = 0; side < 2; ++side) {
        const auto value = randomExtended(1000.0);
        auto x = arithmetic.store(
            side == 0
                ? arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.01)), arithmetic.constant(-8.0))
                : arithmetic.sub(arithmetic.constant(392.0), arithmetic.mul(value, arithmetic.constant(0.01))));
        auto y = fp::bits(458.0);
        while (side == 0 ? ge(arithmetic.constant(392.0), arithmetic.load(x))
                         : le(arithmetic.constant(-8.0), arithmetic.load(x))) {
            const auto slot = allocate(BulletKind::Core, 0, {{255, 0, 255}});
            if (slot != -1) {
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.position.x = x;
                b.position.y = y;
                b.velocity.y = fp::bits(-0.8);
                b.behavior = ProjectileBehavior::LaneUp;
            }
            x = arithmetic.store(side == 0 ? arithmetic.add(arithmetic.load(x), arithmetic.constant(10.0))
                                           : arithmetic.sub(arithmetic.load(x), arithmetic.constant(10.0)));
            y = arithmetic.store(arithmetic.add(arithmetic.load(y), arithmetic.constant(7.0)));
        }
    }
}

void Challenges::step() {
    consumeInputRandom({7, 1, 3, 10, 5, 6});
    switch (static_cast<Challenge>(stage.part)) {
    case Challenge::TanukiSlumber: tanukiSlumber(); break;
    case Challenge::MotherAndDaughter: motherAndDaughter(); break;
    case Challenge::Flood: flood(); break;
    case Challenge::Creation: creation(); break;
    case Challenge::Samsara: samsara(); break;
    case Challenge::Origin: origin(); break;
    case Challenge::Stars: stars(); break;
    case Challenge::Light: light(); break;
    }
    finish();
}

void stepOmniverse(BattleActions& actions) {
    Challenges{actions}.step();
}

}
