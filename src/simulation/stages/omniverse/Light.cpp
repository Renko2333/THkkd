#include "simulation/stages/omniverse/Challenges.hpp"
#include "simulation/math/Angles.hpp"

namespace kaikeidou::stages {
using namespace extended;
void Challenges::light() {
    if (stage.phase<ChallengePhase>() == ChallengePhase::Entrance) {
        if (stage.frame == 1) {
            if (world.player.continues == 0) actions.output.playMusic(14);
            boss = actions.spawnBoss(BossId::Kanpukugu);
            const auto x = extended::byPilot(stage.loadout.character, {{192, 999999, 192}});
            enemy().position.x = arithmetic.store(arithmetic.integer(x));
            const auto y = extended::byPilot(stage.loadout.character, {{0u - 30u, 0u - 999999u, 0u - 30u}});
            enemy().position.y = arithmetic.store(arithmetic.integer(y));
            if (stage.loadout.character == 1)
                enemy().behavior = EnemyBehavior::Idle;
            else {
                enemy().behavior = EnemyBehavior::Approach;
                enemy().motion().targetX = fp::bits(192.0);
                const auto target = extended::byPilot(stage.loadout.character, {{80, 80, 224}});
                enemy().motion().targetY = arithmetic.store(arithmetic.integer(target));
            }
        } else if (stage.frame == 10) {
            if (stage.loadout.character != 1) actions.beginBossEffect();
        } else if (stage.frame == 60) {
            stage.enter(ChallengePhase::Attack, UINT32_MAX);
        }
        return;
    }
    if (stage.phase<ChallengePhase>() != ChallengePhase::Attack) return;
    if (stage.loadout.character == 0)
        blackStar();
    else if (stage.loadout.character == 1)
        lifeAndDeath();
    else
        moreLight();
}

void Challenges::blackStar() {
    if (stage.frame == 0) {
        actions.beginAttack(90, 0, spells::BlackStar);
        return;
    }
    if (stage.frame == 100) {
        effect(EffectKind::BossCharge, {{255, 255, 255}});
        return;
    }
    if (stage.frame != 140) return;
    effect(EffectKind::Flash, {{255, 255, 255}});
    const auto slot = allocate(BulletKind::LargeOrb, 0, {{255, 255, 255}}, 0, 1);
    if (slot != -1) {
        auto& b = links[static_cast<std::uint32_t>(slot)];
        b.position.x = enemy().position.x;
        b.position.y = enemy().position.y;
        const auto value = randomExtended(6283.0);
        b.values[0] = arithmetic.store(arithmetic.mul(value, arithmetic.constant(0.001)));
        b.counters[0] = 0;
        b.behavior = ProjectileBehavior::BlackStar;
        b.clearProtected = 1;
    }
    for (unsigned i = 0; i < 12; ++i)
        for (unsigned arm = 0; arm < 5; ++arm) {
            const auto speed = arithmetic.store(arithmetic.add(
                arithmetic.mul(arithmetic.integer(i), arithmetic.constant(0.5)), arithmetic.constant(3.5)));
            const auto y = arm == 0 ? enemy().position.y
                                    : arithmetic.store(arithmetic.add(arithmetic.load(enemy().position.y),
                                                                      arithmetic.constant(arm < 3 ? 8.0 : 20.0)));
            const auto x =
                arm == 0 ? enemy().position.x
                         : arithmetic.store(arm % 2 ? arithmetic.add(arithmetic.load(enemy().position.x),
                                                                     arithmetic.constant(arm < 3 ? 35.0 : 80.0))
                                                    : arithmetic.sub(arithmetic.load(enemy().position.x),
                                                                     arithmetic.constant(arm < 3 ? 35.0 : 80.0)));
            emit({{BulletKind::Oval, 0, {{240, 240, 240}}, 0, 255, 1},
                  x,
                  y,
                  1,
                  0,
                  speed,
                  0,
                  0,
                  LaunchPattern::Straight});
        }
    enemy().behavior = EnemyBehavior::Idle;
    enemy().position.x = fp::bits(999999.0);
    enemy().position.y = fp::bits(-999999.0);
}

void Challenges::lifeAndDeath() {
    if (stage.frame == 0) {
        actions.beginAttack(60, 0, spells::LifeAndDeath);
        world.boss.attack.ringPhase = 0;
        stage.integers[1] = 0;
        stage.integers[2] = 41;
        stage.integers[3] = 1;
    } else if (stage.frame == 100)
        effectAt(EffectKind::Charge, {{255, 255, 255}}, fp::bits(192.0), fp::bits(140.0));
    else if (stage.frame == 140) {
        effectAt(EffectKind::Flash, {{255, 255, 255}}, fp::bits(192.0), fp::bits(140.0));
        const auto slot = allocate(BulletKind::HeavyOrb, 0, {{255, 255, 255}}, 0, 1);
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = fp::bits(192.0);
            b.position.y = fp::bits(140.0);
            b.behavior = ProjectileBehavior::LifeAndDeath;
            b.clearProtected = 1;
            b.angle = fp::bits(1.0);
        }
    } else if (stage.frame == 300)
        effectAt(EffectKind::Charge, {{255, 255, 255}}, fp::bits(192.0), fp::bits(140.0));
    if (signedFrame() < 200 || signedWord(stage.integers[2]) < 1) return;
    --stage.integers[2];
    if (stage.integers[2] == 40)
        effectAt(EffectKind::Charge, {{0, 0, 0}}, fp::bits(192.0), fp::bits(140.0));
    else if (stage.integers[2] == 0) {
        effectAt(EffectKind::Flash, {{0, 0, 0}}, fp::bits(192.0), fp::bits(140.0));
        const auto slot = actions.spawnBoss(BossId::Kanpukugu);
        auto& e = world.enemies.slot(slot);
        e.behavior = EnemyBehavior::LifeAndDeath;
        e.position.x = fp::bits(192.0);
        e.position.y = fp::bits(140.0);
        e.maxHp = 50;
        e.hp = 50;
        e.parameters.counters[0] = 38;
        e.parameters.counters[1] = 0;
        stage.integers[0] = slot;
        world.boss.attack.kind = AttackKind::Spell;
        world.boss.attack.enemyIndex = 0;
    }
}

void Challenges::updateStarOpacity() {
    const auto distanceExtended = [&](std::uint64_t x, std::uint64_t y, Projectile& b) {
        const auto dx = arithmetic.store(arithmetic.sub(arithmetic.load(x), arithmetic.load(b.position.x))),
                   dy = arithmetic.store(arithmetic.sub(arithmetic.load(y), arithmetic.load(b.position.y)));
        return extended::sqrt(
            arithmetic.store(arithmetic.add(arithmetic.mul(arithmetic.load(dx), arithmetic.load(dx)),
                                            arithmetic.mul(arithmetic.load(dy), arithmetic.load(dy)))),
            arithmetic.precision);
    };
    const auto distance = [&](std::uint64_t x, std::uint64_t y, Projectile& b) {
        return arithmetic.store(distanceExtended(x, y, b));
    };
    const auto decrease = [](Projectile& b, std::uint32_t amount) { b.opacity = b.opacity - amount; };
    for (std::uint32_t i = 1000; i < 3000; ++i) {
        auto& b = links[i];
        if (!b.flying()) continue;
        const auto dist = distance(world.player.position.x, world.player.position.y, b);
        if (ge(arithmetic.constant(96.0), arithmetic.load(dist))) {
            const auto amount = 192u - extended::convert(arithmetic.load(dist));
            decrease(b, amount);
        }
    }
    if (stage.loadout.weapon == 0) {
        if (world.input.down(BattleKey::Shoot)) {
            const bool slow = world.input.down(BattleKey::Focus);
            for (unsigned opt = 0; opt < 3; ++opt) {
                const auto x = arithmetic.store(arithmetic.sub(
                               arithmetic.load(world.options.options[opt].position.x), arithmetic.constant(32.0))),
                           y = arithmetic.store(arithmetic.sub(
                               arithmetic.load(world.options.options[opt].position.y), arithmetic.constant(16.0)));
                for (std::uint32_t i = 1000; i < 3000; ++i) {
                    auto& b = links[i];
                    if (!b.flying()) continue;
                    const auto dist = distance(x, y, b);
                    if (!slow) {
                        if (ge(arithmetic.constant(50.0), arithmetic.load(dist)))
                            decrease(b, 255);
                        else if (ge(arithmetic.constant(255.0), arithmetic.load(dist))) {
                            const auto amount =
                                255u -
                                extended::convert(arithmetic.mul(
                                    arithmetic.div(arithmetic.sub(arithmetic.load(dist), arithmetic.constant(50.0)),
                                                   arithmetic.constant(175.0)),
                                    arithmetic.constant(255.0)));
                            decrease(b, amount);
                        }
                    } else if (ge(arithmetic.constant(250.0), arithmetic.load(dist))) {
                        const auto amount =
                            i < 2000 ? 250u - extended::convert(arithmetic.load(dist))
                                     : 90u - extended::convert(arithmetic.mul(
                                                 arithmetic.div(arithmetic.load(dist), arithmetic.constant(25.0)),
                                                 arithmetic.constant(9.0)));
                        decrease(b, amount);
                    }
                }
            }
        }
        for (unsigned shot = 0; shot < 80; ++shot) {
            const auto& source = world.shots.weapon[shot];
            if (source.active != 1) continue;
            const auto x = source.position.x, y = source.position.y;
            for (std::uint32_t i = 1000; i < 3000; ++i) {
                auto& b = links[i];
                if (!b.flying()) continue;
                const auto dist = distance(x, y, b);
                if (ge(arithmetic.constant(100.0), arithmetic.load(dist))) {
                    const auto amount =
                        20u - extended::convert(arithmetic.div(arithmetic.load(dist), arithmetic.constant(5.0)));
                    decrease(b, amount);
                    if (le(arithmetic.sub(arithmetic.load(source.position.y),
                                          arithmetic.load(world.player.position.y)),
                           arithmetic.constant(60.0)))
                        decrease(b, 15);
                }
            }
        }
    } else if (stage.loadout.weapon == 1) {
        if (world.input.down(BattleKey::Shoot)) {
            const auto dx = arithmetic.store(arithmetic.sub(arithmetic.load(world.player.position.x),
                                                            arithmetic.load(enemy().position.x))),
                       dy = arithmetic.store(arithmetic.sub(arithmetic.load(world.player.position.y),
                                                            arithmetic.load(enemy().position.y)));
            (void)arithmetic.store(extended::sqrt(
                arithmetic.store(arithmetic.add(arithmetic.mul(arithmetic.load(dx), arithmetic.load(dx)),
                                                arithmetic.mul(arithmetic.load(dy), arithmetic.load(dy)))),
                arithmetic.precision));
            for (unsigned opt = 0; opt < 4; ++opt) {
                for (std::uint32_t i = 2000; i < 3000; ++i) {
                    auto& b = links[i];
                    if (!b.flying()) continue;
                    const auto radial = distanceExtended(world.player.position.x, world.player.position.y, b);
                    const auto delta = extended::absolute(arithmetic.store(
                        arithmetic.sub(arithmetic.load(world.options.options[opt].offset.y), radial)));
                    if (ge(arithmetic.constant(15.0), arithmetic.load(delta)))
                        decrease(b, 255);
                    else if (ge(arithmetic.constant(30.0), arithmetic.load(delta))) {
                        const auto amount =
                            255u -
                            extended::convert(arithmetic.mul(
                                arithmetic.div(arithmetic.sub(arithmetic.load(delta), arithmetic.constant(15.0)),
                                               arithmetic.constant(15.0)),
                                arithmetic.constant(255.0)));
                        decrease(b, amount);
                    }
                }
            }
        }
    } else {
        for (unsigned shot = 0; shot < 16; ++shot) {
            const auto& source = world.shots.weapon[shot];
            if (source.active != 1) continue;
            const auto x = source.position.x, y = source.position.y;
            for (std::uint32_t i = 1000; i < 3000; ++i) {
                auto& b = links[i];
                if (!b.flying()) continue;
                const auto dist = distance(x, y, b);
                if (i < 2000) {
                    if (ge(arithmetic.mul(arithmetic.load(source.scale), arithmetic.constant(60.0)),
                           arithmetic.load(dist))) {
                        const auto amount = extended::convert(arithmetic.mul(
                            arithmetic.sub(arithmetic.mul(arithmetic.load(source.scale), arithmetic.constant(60.0)),
                                           arithmetic.load(dist)),
                            arithmetic.constant(0.3)));
                        decrease(b, amount);
                    }
                } else if (ge(arithmetic.mul(arithmetic.load(source.scale), arithmetic.constant(50.0)),
                              arithmetic.load(dist)))
                    decrease(b, 255);
                else if (ge(arithmetic.mul(arithmetic.load(source.scale), arithmetic.constant(100.0)),
                            arithmetic.load(dist))) {
                    const auto numerator =
                        arithmetic.sub(arithmetic.load(dist),
                                       arithmetic.mul(arithmetic.load(source.scale), arithmetic.constant(50.0)));
                    const auto amount =
                        255u - extended::convert(arithmetic.mul(
                                   arithmetic.div(numerator, arithmetic.mul(arithmetic.load(source.scale),
                                                                            arithmetic.constant(50.0))),
                                   arithmetic.constant(255.0)));
                    decrease(b, amount);
                }
            }
        }
    }
    for (unsigned effect_index = 0; effect_index < 50; ++effect_index) {
        auto& f = world.effects.slot(effect_index);
        if (f.active != 1) continue;
        const auto x = arithmetic.store(arithmetic.sub(arithmetic.load(f.position.x), arithmetic.constant(32.0))),
                   y = arithmetic.store(arithmetic.sub(arithmetic.load(f.position.y), arithmetic.constant(16.0)));
        for (std::uint32_t i = 2000; i < 3000; ++i) {
            auto& b = links[i];
            if (!b.flying()) continue;
            const auto dist = distance(x, y, b);
            if (ge(arithmetic.integer(f.age * 6u), arithmetic.load(dist))) decrease(b, 255);
        }
    }
}

void Challenges::moreLight() {
    if (stage.frame == 0) {
        actions.beginAttack(60, 0, spells::MoreLight);
    } else if (stage.frame == 100)
        effect(EffectKind::BossCharge, {{255, 255, 255}});
    if (signedFrame() < 140) return;
    const auto initialize = [&](std::uint32_t slot, std::uint64_t angle, double speed) {
        auto& b = links[slot];
        b.behavior = ProjectileBehavior::MoreLight;
        const bool positive = randomInteger(1) != 0;
        auto value = randomExtended(100.0);
        value = arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.0001)), arithmetic.constant(0.003));
        if (!positive) value = negated(value);
        b.values[0] = arithmetic.store(value);
        b.position.x = fp::bits(192.0);
        b.position.y = fp::bits(224.0);
        value = extended::cosine(angle);
        b.velocity.x = arithmetic.store(arithmetic.mul(value, arithmetic.constant(speed)));
        value = extended::sine(angle);
        b.velocity.y = arithmetic.store(arithmetic.mul(value, arithmetic.constant(speed)));
        value = randomExtended(6283.0);
        b.angle = arithmetic.store(arithmetic.mul(value, arithmetic.constant(0.001)));
        b.contactDisabled = 1;
        b.clearProtected = 1;
    };
    if (stage.frame == 140) {
        for (unsigned group = 0; group < 2; ++group) {
            const auto value = randomExtended(6283.0);
            enemy().parameters.values[0] = arithmetic.store(arithmetic.mul(value, arithmetic.constant(0.001)));
            for (unsigned i = 0; i < 30; ++i) {
                const auto slot = allocate(BulletKind::DarkHalo, group == 0 ? 3 : 2, {{0, 0, 0}}, 1, 0);
                if (slot != -1) {
                    const auto angle = arithmetic.store(
                        arithmetic.add(arithmetic.mul(arithmetic.integer(i), arithmetic.constant(0.20943951023932)),
                                       arithmetic.load(enemy().parameters.values[0])));
                    initialize(static_cast<std::uint32_t>(slot), angle, group == 0 ? 3.0 : 1.5);
                }
            }
        }
        enemy().behavior = EnemyBehavior::Idle;
        enemy().position.x = fp::bits(999999.0);
        enemy().position.y = fp::bits(-999999.0);
        stage.integers[0] = 10;
        stage.integers[1] = 10;
        const auto side = randomInteger(1);
        stage.integers[2] = side;
    }
    if (signedRemainder(stage.frame, 45) == 0) {
        const auto kind = randomInteger(signedFrame() <= 1800 ? 2u : 4u);
        boss = static_cast<std::uint32_t>(allocate_enemy(world.enemies));
        if (boss != 0xffffffffu) {
            enemy().kind = kind + 100u;
            enemy().maxHp = 120;
            enemy().hp = 120;
            enemy().drops = 0;
            constexpr EnemyBehavior patterns[]{EnemyBehavior::LightRing, EnemyBehavior::LightOffsetRing,
                                               EnemyBehavior::LightRandomRing, EnemyBehavior::LightStream,
                                               EnemyBehavior::LightPairs};
            enemy().behavior = patterns[kind];
            if (stage.integers[2] != 0) {
                enemy().position.x = fp::bits(-20.0);
                enemy().velocity.x = fp::bits(1.0);
            } else {
                enemy().position.x = fp::bits(404.0);
                enemy().velocity.x = fp::bits(-1.0);
            }
            auto value = randomExtended(signedFrame() <= 1800 ? 26000.0 : 28000.0);
            enemy().position.y = arithmetic.store(
                arithmetic.add(arithmetic.mul(value, arithmetic.constant(0.01)), arithmetic.constant(10.0)));
            const auto age = randomInteger(99);
            enemy().age = age;
        }
        stage.integers[2] = 1u - stage.integers[2];
    }
    if (signedRemainder(stage.frame, 140) == 0) {
        const auto value = randomExtended(6283.0);
        enemy().parameters.values[0] = arithmetic.store(arithmetic.mul(value, arithmetic.constant(0.001)));
        for (std::uint32_t i = 0; signedWord(i) < signedWord(stage.integers[0]); ++i) {
            const auto slot = allocate(BulletKind::DarkHalo, 3, {{0, 0, 0}}, 1, 0);
            if (slot != -1) {
                const auto angle = arithmetic.store(
                    arithmetic.add(arithmetic.mul(arithmetic.div(arithmetic.constant(angle::twoPi),
                                                                 arithmetic.integer(stage.integers[0])),
                                                  arithmetic.integer(i)),
                                   arithmetic.load(enemy().parameters.values[0])));
                initialize(static_cast<std::uint32_t>(slot), angle, 0.3);
            }
        }
        if (signedWord(stage.integers[0]) < 26) ++stage.integers[0];
    } else if (signedRemainder(stage.frame, 140) == 70 && signedFrame() >= 1800) {
        const auto value = randomExtended(6283.0);
        enemy().parameters.values[0] = arithmetic.store(arithmetic.mul(value, arithmetic.constant(0.001)));
        for (std::uint32_t i = 0; signedWord(i) < signedWord(stage.integers[1]); ++i) {
            const auto slot = allocate(BulletKind::DarkHalo, 2, {{0, 0, 0}}, 1, 0);
            if (slot != -1) {
                const auto angle = arithmetic.store(
                    arithmetic.add(arithmetic.mul(arithmetic.div(arithmetic.constant(angle::twoPi),
                                                                 arithmetic.integer(stage.integers[1])),
                                                  arithmetic.integer(i)),
                                   arithmetic.load(enemy().parameters.values[0])));
                initialize(static_cast<std::uint32_t>(slot), angle, 0.3);
            }
        }
        if (signedWord(stage.integers[1]) < 14) ++stage.integers[1];
    }
    updateStarOpacity();
}

}
