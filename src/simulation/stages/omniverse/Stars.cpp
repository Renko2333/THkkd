#include "simulation/stages/omniverse/Challenges.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/effects/ColoredEffect.hpp"

namespace kaikeidou::stages {
using namespace extended;
void Challenges::stars() {
    if (stage.phase<ChallengePhase>() == ChallengePhase::Entrance) {
        if (stage.frame == 1) {
            if (world.player.continues == 0) actions.output.playMusic(12);
            boss = actions.spawnBoss(BossId::Mikoto);
            enemy().behavior = EnemyBehavior::Approach;
            enemy().position.x = fp::bits(192.0);
            const auto y = extended::byPilot(stage.loadout.character, {{0u - 30u, 0u - 30u, 478}});
            enemy().position.y = arithmetic.store(arithmetic.integer(y));
            enemy().motion().targetX = fp::bits(192.0);
            const auto target = extended::byPilot(stage.loadout.character, {{80, 80, 368}});
            enemy().motion().targetY = arithmetic.store(arithmetic.integer(target));
        } else if (stage.frame == 10)
            actions.beginBossEffect();
        else if (stage.frame == 60) {
            stage.enter(ChallengePhase::Attack, UINT32_MAX);
        }
        return;
    }
    if (stage.phase<ChallengePhase>() != ChallengePhase::Attack) return;
    if (stage.loadout.character == 0)
        whiteStar();
    else if (stage.loadout.character == 1)
        defyingFate();
    else
        saltAndLight();
}

void Challenges::defyingFate() {
    const auto clone = [&](std::uint32_t effect_index, std::uint64_t angle, std::uint64_t speed) {
        const auto slot = allocate_enemy(world.enemies);
        if (slot == -1) return;
        auto& e = world.enemies.slot(static_cast<std::uint32_t>(slot));
        auto& f = world.effects.slot(effect_index);
        f.spawnEnemy(e);
        auto value = extended::cosine(angle);
        e.velocity.x = arithmetic.store(arithmetic.mul(value, arithmetic.load(speed)));
        value = extended::sine(angle);
        e.velocity.y = arithmetic.store(arithmetic.mul(value, arithmetic.load(speed)));
    };
    if (stage.frame == 0) {
        actions.beginAttack(60, 0, spells::DefyingFate);
        stage.reals[0] = fp::bits(-1.4707963267949);
        stage.integers[0] = 0;
    } else if (stage.frame == 60)
        effectAt(EffectKind::Charge, {{0, 0, 255}}, fp::bits(192.0), fp::bits(224.0));
    else if (stage.frame == 110)
        enemy().parameters.values[1] = fp::bits(-200.0);
    else if (signedFrame() >= 100 && signedFrame() <= 320) {
        if (stage.frame == 200) {
            enemy().position.x = fp::bits(-200.0);
            enemy().parameters.values[0] = enemy().position.x;
        }
        if (signedRemainder(stage.frame, 20) == 0) {
            auto value = randomExtended(200.0);
            const auto y = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.1)), arithmetic.constant(214.0)));
            value = randomExtended(200.0);
            const auto x = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.1)), arithmetic.constant(182.0)));
            const auto effect_index = spawnColoredEffect(world.effects, projectiles.sounds, 1, 0x540be3ff,
                                                         EnemyBehavior::DefyingFatePair, x, y);
            for (unsigned i = 0; i < 2; ++i) {
                const auto angle = stage.reals[0];
                value = randomExtended(100.0);
                const auto speed = arithmetic.store(
                    arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.01)), arithmetic.constant(1.2)));
                clone(static_cast<std::uint32_t>(effect_index), angle, speed);
                value = randomExtended(100.0);
                stage.reals[0] = arithmetic.store(arithmetic.add(
                    arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.001)), arithmetic.constant(0.4)),
                    arithmetic.load(stage.reals[0])));
            }
        }
    } else if (stage.frame == 2400) {
        enemy().position.x = fp::bits(192.0);
        enemy().parameters.values[0] = enemy().position.x;
        enemy().parameters.values[1] = fp::bits(80.0);
    } else if (stage.frame == 2600) {
        const auto value = randomExtended(6283.0);
        auto angle = arithmetic.store(arithmetic.mul(value, arithmetic.constant(0.001)));
        for (unsigned i = 0; i < 60; ++i) {
            const auto slot = allocate(BulletKind::Orb, 1, {{0, 0, 0}}, 0, 1);
            if (slot != -1) {
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.position.x = enemy().position.x;
                b.position.y = enemy().position.y;
                auto trig = extended::cosine(angle);
                b.velocity.x = arithmetic.store(arithmetic.mul(trig, arithmetic.constant(0.35)));
                trig = extended::sine(angle);
                b.velocity.y = arithmetic.store(arithmetic.mul(trig, arithmetic.constant(0.29)));
                b.behavior = ProjectileBehavior::DefyingFate;
                b.clearProtected = 1;
            }
            angle = arithmetic.store(arithmetic.add(arithmetic.load(angle), arithmetic.constant(0.10471975511966)));
        }
    } else if (signedFrame() >= 2700 && signedRemainder(stage.frame, 50) == 0) {
        const auto color = randomInteger(4);
        const auto y = enemy().position.y, x = enemy().position.x;
        const auto effect_index = spawnColoredEffect(world.effects, projectiles.sounds, color, 0x540be3ff,
                                                     EnemyBehavior::DefyingFateFan, x, y);
        auto angle = stage.reals[0];
        for (unsigned i = 0; i < 5; ++i) {
            clone(static_cast<std::uint32_t>(effect_index), angle, fp::bits(1.0));
            angle =
                arithmetic.store(arithmetic.add(arithmetic.load(angle), arithmetic.constant(1.2566370614359201)));
        }
        const auto value = randomExtended(100.0);
        stage.reals[0] = arithmetic.store(arithmetic.add(
            arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.001)), arithmetic.constant(0.4)),
            arithmetic.load(stage.reals[0])));
    }
    if (signedFrame() < 400 || signedFrame() > 2600) return;
    if (signedRemainder(stage.frame, 300) == 100) {
        effectAt(EffectKind::Charge, {{0, 0, 255}}, fp::bits(8.0), fp::bits(8.0));
        effectAt(EffectKind::Charge, {{0, 0, 255}}, fp::bits(8.0), fp::bits(440.0));
        effectAt(EffectKind::Charge, {{0, 0, 255}}, fp::bits(376.0), fp::bits(8.0));
        effectAt(EffectKind::Charge, {{0, 0, 255}}, fp::bits(376.0), fp::bits(440.0));
    } else if (signedRemainder(stage.frame, 300) == 140) {
        for (unsigned corner = 0; corner < 4; ++corner)
            emit({{BulletKind::Orb, 0, {{0, 0, 255}}, 2, 255, 1},
                  fp::bits(corner < 2 ? 8.0 : 376.0),
                  fp::bits(corner % 2 ? 440.0 : 8.0),
                  1,
                  0,
                  fp::bits(2.0),
                  0,
                  0,
                  LaunchPattern::Straight});
    }
}

void Challenges::saltAndLight() {
    if (stage.frame == 0) {
        actions.beginAttack(60, 0, spells::SaltAndLight);
    } else if (stage.frame == 60)
        effect(EffectKind::BossCharge, {{0, 0, 255}});
    else if (stage.frame == 100) {
        stage.reals[0] = fp::bits(192.0);
        stage.reals[1] = fp::bits(0.05);
        stage.reals[2] = 0;
        const auto slot = allocate(BulletKind::LargeOrb, 0, {{0, 0, 255}}, 2, 1);
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = enemy().position.x;
            b.position.y = enemy().position.y;
            b.behavior = ProjectileBehavior::SaltAndLight;
            b.clearProtected = 1;
            b.speed = 0;
            const auto value = randomInteger(1);
            b.counters[0] = value;
            b.values[0] = b.counters[0] != 0 ? fp::bits(angle::pi) : 0;
            b.values[1] = 0;
        }
        enemy().animation = 0;
    } else if (stage.frame == 110)
        enemy().parameters.values[1] = fp::bits(648.0);
    else if (stage.frame == 200) {
        enemy().position.x = fp::bits(-200.0);
        enemy().parameters.values[0] = enemy().position.x;
    } else if (stage.frame == 1500) {
        stage.reals[1] = fp::bits(0.045);
        stage.reals[2] = 0;
    } else if (stage.frame == 1600) {
        enemy().position.x = fp::bits(192.0);
        enemy().position.y = fp::bits(-200.0);
        enemy().parameters.values[0] = enemy().position.x;
        enemy().parameters.values[1] = fp::bits(80.0);
        world.boss.animation.ring.x = enemy().position.x;
        world.boss.animation.ring.y = enemy().position.y;
    } else if (stage.frame == 1660)
        effect(EffectKind::BossCharge, {{255, 0, 0}});
    else if (stage.frame == 1700) {
        const auto slot = allocate(BulletKind::LargeOrb, 0, {{255, 0, 0}}, 2, 1);
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = enemy().position.x;
            b.position.y = enemy().position.y;
            b.behavior = ProjectileBehavior::LightAnchor;
            b.clearProtected = 1;
            b.values[0] = fp::bits(15.0);
            b.values[1] = b.position.x;
            b.values[2] = b.position.y;
            b.values[3] = fp::bits(0.4);
            b.counters[0] = 90;
        }
        enemy().animation = 0;
    } else if (stage.frame == 1710)
        enemy().parameters.values[1] = fp::bits(-200.0);
    else if (stage.frame == 2900) {
        enemy().position.x = arithmetic.store(arithmetic.integer(
            le(arithmetic.constant(192.0), arithmetic.load(world.player.position.x)) ? 0u - 200u : 584u));
        enemy().position.y = fp::bits(192.0);
        enemy().parameters.values[0] = arithmetic.store(
            arithmetic.integer(ge(arithmetic.constant(192.0), arithmetic.load(enemy().position.x)) ? 30u : 354u));
        enemy().parameters.values[1] = enemy().position.y;
        world.boss.animation.ring.x = enemy().position.x;
        world.boss.animation.ring.y = enemy().position.y;
    } else if (stage.frame == 2960)
        effect(EffectKind::BossCharge, {{0, 255, 0}});
    else if (stage.frame == 3000) {
        const auto slot = allocate(BulletKind::LargeOrb, 0, {{0, 255, 0}}, 2, 1);
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = enemy().position.x;
            b.position.y = enemy().position.y;
            b.behavior = ProjectileBehavior::LightHoming;
            b.clearProtected = 1;
        }
        enemy().animation = 0;
    }
    if (signedFrame() >= 100) {
        stage.reals[1] =
            arithmetic.store(arithmetic.mul(arithmetic.load(stage.reals[1]), arithmetic.constant(0.998)));
        if (signedFrame() < 1500)
            stage.reals[2] =
                arithmetic.store(arithmetic.add(arithmetic.load(stage.reals[2]), arithmetic.constant(0.0085)));
    }
}

}
