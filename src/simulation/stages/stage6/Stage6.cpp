#include "simulation/Systems.hpp"
#include "simulation/stages/StageScript.hpp"
#include "simulation/stages/stage6/Stage6Boss.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/BubbleContact.hpp"

namespace kaikeidou::stages {
namespace {
struct Waves final : StageScript {
    using StageScript::StageScript;
    void openingWaves() {
        if (stage.frame == 1)
            actions.output.playMusic(11);
        else if (stage.frame == 30) {
            if (auto* e = world.enemies.spawn(EnemyKind::Blue, stage.bossHpMultiplier * 9000u, 16,
                                              EnemyBehavior::SixthStageGuard)) {
                e->position.x = fp::bits(112.0);
                e->position.y = fp::bits(-20.0);
                e->parameters.values[1] = fp::bits(0.02);
                e->parameters.counters[0] = selectRank<std::uint32_t>(stage.difficulty, {{10, 12, 14, 16, 0, 0}});
                stage.integers[0] = world.enemies.indexOf(e);
            }
        } else if (signedFrame() >= 31 && signedFrame() <= 1999) {
            if (world.enemies.slot(stage.integers[0]).active == 0) {
                stage.frame = 2000;
            }
        } else if (stage.frame == 2100) {
            actions.output.startTitle();
            stage.reals[0] = fp::bits(20.0);
            stage.reals[1] = selectRank<std::uint64_t>(
                stage.difficulty, {{fp::bits(1.2), fp::bits(1.3), fp::bits(1.45), fp::bits(1.6), 0, 0}});
            stage.reals[2] = selectRank<std::uint64_t>(
                stage.difficulty, {{fp::bits(0.55), fp::bits(0.45), fp::bits(0.35), fp::bits(0.25), 0, 0}});
            stage.integers[0] = 0;
            stage.integers[1] = 50;
            stage.integers[2] = selectRank<std::uint32_t>(stage.difficulty, {{2, 3, 6, 8, 0, 0}});
            stage.integers[3] = selectRank<std::uint32_t>(stage.difficulty, {{3, 4, 5, 7, 0, 0}});
            stage.integers[4] = 1;
        } else if (signedFrame() >= 2300 && signedFrame() <= 3500) {
            if (signedRemainder(stage.frame, 30) == 0) {
                if (auto* e = world.enemies.spawn(EnemyKind::Blue, 70, 1, EnemyBehavior::SixthStageCross)) {
                    e->position.x = math.store(math.integer(stage.integers[4] * 215u + 192u));
                    e->position.y = stage.reals[0];
                    e->parameters.values[0] =
                        math.store(math.mul(math.integer(stage.integers[4]), math.constant(-5.5)));
                }
                stage.reals[0] = math.store(math.add(math.load(stage.reals[0]), math.constant(20.0)));
                if (fp::real(stage.reals[0]) > 428.) {
                    stage.reals[0] = math.store(math.sub(math.load(stage.reals[0]), math.constant(408.0)));
                    stage.reals[1] = math.store(math.add(math.load(stage.reals[1]), math.constant(1.0)));
                }
                stage.integers[4] = 0u - stage.integers[4];
            }
        } else if ((signedFrame() >= 3700 && signedFrame() <= 4000) ||
                   (signedFrame() >= 4300 && signedFrame() <= 4600)) {
            const bool second = signedFrame() >= 4300;
            if (signedRemainder(stage.frame, 4) == 0)
                if (auto* e = world.enemies.spawn(EnemyKind::Blue, 1, 2, EnemyBehavior::SixthStageDive)) {
                    e->position.x = math.store(math.div(
                        world.random.real_number(fp::bits(38400.0), battlePrecision), math.constant(100.0)));
                    e->position.y = fp::bits(-20.0);
                    e->parameters.counters[0] = 0;
                    e->parameters.counters[1] = second ? 1u : 0u;
                    e->parameters.values[0] = fp::bits(3.0);
                    e->parameters.values[1] = math.store(
                        math.sub(math.constant(0.1), math.mul(math.integer(stage.frame - (second ? 4300u : 3700u)),
                                                              math.constant(0.00028))));
                }
        } else if ((signedFrame() >= 4900 && signedFrame() <= 5300) ||
                   (signedFrame() >= 5500 && signedFrame() <= 5900)) {
            const bool second = signedFrame() >= 5500;
            if (!second && stage.frame == 4900)
                stage.reals[0] = selectRank<std::uint64_t>(
                    stage.difficulty, {{fp::bits(2.5), fp::bits(2.8), fp::bits(3.1), fp::bits(3.4), 0, 0}});
            if (signedRemainder(stage.frame, 2) == 0)
                if (auto* e = world.enemies.spawn(second ? EnemyKind::Red : EnemyKind::Blue, 30, 1,
                                                  second ? EnemyBehavior::CurveRight : EnemyBehavior::CurveLeft)) {
                    const auto random_x = world.random.real_number(fp::bits(2000.0), battlePrecision);
                    e->position.x = math.store(
                        second ? math.sub(math.constant(-20.0), math.div(random_x, math.constant(100.0)))
                               : math.add(math.div(random_x, math.constant(100.0)), math.constant(404.0)));
                    e->position.y =
                        math.store(math.add(math.div(world.random.real_number(fp::bits(18000.0), battlePrecision),
                                                     math.constant(100.0)),
                                            math.constant(15.0)));
                    e->parameters.counters[0] =
                        selectRank<std::uint32_t>(stage.difficulty, {{22, 20, 18, 16, 0, 0}});
                    e->parameters.values[0] = math.store(math.add(
                        math.div(world.random.real_number(fp::bits(500.0), battlePrecision), math.constant(100.0)),
                        math.constant(5.0)));
                    e->age = world.random.integer_bits(e->parameters.counters[0] - 1u, battlePrecision, true);
                }
        } else if (stage.frame == 6200)
            projectiles.clearBullets(BulletClear::All);
        else if (stage.frame == 6250) {
            stage.advancePart();
        }
    }

    void midboss() {
        auto boss = world.boss.attack.enemyIndex;
        const auto enemy = [&]() -> Enemy& { return world.enemies.slot(boss); };
        const auto costume = [&](std::uint32_t v) {
            enemy().animation = v;
            enemy().animationTicks = 0;
            enemy().animationFrame = 0;
        };
        const auto effect = [&](std::array<std::uint32_t, 3> color) {
            const auto y = enemy().position.y, x = enemy().position.x;
            const auto packed = packedColor(color[0], color[1], color[2]);
            allocate_effect(world.effects, projectiles.sounds, {EffectKind::BossCharge, packed, x, y});
        };
        switch (stage.phase<Stage6Midboss>()) {
        case Stage6Midboss::LunaticEntrance:
            if (stage.frame == 1) {
                if (signedWord(stage.difficulty) <= 2) {
                    stage.enter(Stage6Midboss::Entrance);
                    return;
                }
                boss = actions.spawnBoss(BossId::Kasumi);
                enemy().position = {fp::bits(192.0), fp::bits(-20.0)};
                enemy().approach({fp::bits(192.0), fp::bits(150.0)});
                world.boss.actor.opacity = 0;
                actions.beginBossEffect();
            } else if (stage.frame == 80) {
                stage.advancePhase();
            }
            break;
        case Stage6Midboss::PilotSpell:
            if (stage.loadout.character == 0) {
                if (stage.frame == 1) {
                    enemy().parameters.values[0] = fp::bits(192.0);
                    enemy().parameters.values[1] = fp::bits(70.0);
                } else if (stage.frame == 61) {
                    actions.beginAttack(60, 4000, spells::RedAndPurple);
                } else if (stage.frame == 100) {
                    effect({{255, 0, 128}});
                    costume(3);
                } else if (stage.frame == 140) {
                    enemy().behavior = EnemyBehavior::RedAndPurple;
                    std::fill_n(enemy().parameters.values.begin(), 4, 0);
                    stage.integers[3] = 0;
                }
            } else if (stage.loadout.character == 1) {
                if (stage.frame == 1) {
                    enemy().parameters.values[0] = fp::bits(192.0);
                    enemy().parameters.values[1] = fp::bits(70.0);
                } else if (stage.frame == 61) {
                    actions.beginAttack(60, 5500, spells::BlueAndRed);
                } else if (stage.frame == 100)
                    effect({{255, 0, 0}});
                else if (stage.frame == 120) {
                    effect({{0, 0, 255}});
                    costume(3);
                } else if (stage.frame == 140) {
                    enemy().age = 0;
                    enemy().behavior = EnemyBehavior::BlueAndRed;
                    std::fill_n(enemy().parameters.values.begin(), 4, 0);
                    stage.reals[0] = math.store(math.mul(
                        math.div(math.sub(math.load(enemy().position.x), math.load(world.player.position.x)),
                                 math.constant(384.0)),
                        math.constant(50.0)));
                    stage.reals[1] = fp::bits(-6.0);
                    stage.integers[0] = 0;
                    stage.integers[3] = 0;
                }
            } else {
                if (stage.frame == 1) {
                    enemy().parameters.values[0] = fp::bits(192.0);
                    enemy().parameters.values[1] = fp::bits(224.0);
                } else if (stage.frame == 61) {
                    actions.beginAttack(60, 5700, spells::GreenAndPurple);
                } else if (stage.frame == 100) {
                    effect({{255, 0, 255}});
                    costume(3);
                } else if (stage.frame == 140) {
                    const auto slot =
                        allocate_projectile(projectiles, {BulletKind::LargeOrb, 2, {{255, 255, 255}}, 0, 255, 1});
                    if (slot != -1) {
                        auto& b = projectiles.bullets[slot];
                        b.position.x = fp::bits(192.0);
                        b.position.y = fp::bits(224.0);
                        b.behavior = ProjectileBehavior::Stationary;
                        b.clearProtected = 1;
                    }
                } else if (stage.frame == 180) {
                    enemy().behavior = EnemyBehavior::GreenAndPurple;
                    stage.reals[0] = fp::bits(3.6415926535898);
                    stage.reals[1] = 0;
                    stage.reals[2] = fp::bits(3.0);
                    stage.reals[3] = fp::bits(0.01);
                }
            }
            break;
        case Stage6Midboss::Retreat:
            if (stage.frame == 32)
                actions.retireBoss(BossExit::Explode);
            else if (stage.frame == 128) {
                stage.enter(Stage6Midboss::Entrance);
            }
            break;
        case Stage6Midboss::Entrance:
            if (stage.frame == 1) {
                boss = actions.spawnBoss(BossId::Megumi);
                enemy().position = {fp::bits(40.0), fp::bits(-20.0)};
                enemy().approach({fp::bits(344.0), fp::bits(60.0)}, {fp::bits(40.0), fp::bits(40.0)});
            } else if (stage.frame == 40) {
                enemy().motion().targetX = fp::bits(90.0);
                enemy().motion().targetY = fp::bits(130.0);
                enemy().motion().divisorX = fp::bits(20.0);
                enemy().motion().divisorY = fp::bits(40.0);
                actions.beginBossEffect();
            } else if (stage.frame == 80) {
                enemy().motion().targetX = fp::bits(192.0);
                enemy().motion().targetY = fp::bits(180.0);
                enemy().motion().divisorX = fp::bits(20.0);
                enemy().motion().divisorY = fp::bits(40.0);
            } else if (stage.frame == 180) {
                stage.advancePhase();
            }
            enemy().motion().divisorX =
                easeAllowZero(enemy().motion().divisorX, fp::bits(20.0), fp::bits(16.0), math.precision);
            enemy().motion().divisorY =
                easeAllowZero(enemy().motion().divisorY, fp::bits(15.0), fp::bits(14.0), math.precision);
            break;
        case Stage6Midboss::SilentSirenBubble: {
            auto& s = projectiles.bubbles[0];
            if (stage.frame == 1) {
                s.active = 1;
                s.position.x = fp::bits(192.0);
                s.position.y = fp::bits(180.0);
                s.radius = fp::bits(800.0);
                s.targetRadius = fp::bits(96.0);
                s.color[0] = fp::bits(1.0);
                s.color[1] = fp::bits(1.0);
                s.color[2] = fp::bits(1.0);
                s.behavior = BubbleBehavior::SilentSiren;
                s.touching = 0;
                s.phase = BubblePhase::Forming;
                s.values[0] = fp::bits(30.0);
                costume(3);
                world.boss.clock.guard = BossGuard::IgnoreHits;
            }
            if (binary_float::compare(math.add(math.load(s.targetRadius), math.constant(1.0)),
                                      math.load(s.radius)) > 0 &&
                markBubbleContacts(projectiles, world.player, math.precision)) {
                stage.advancePhase();
                s.phase = BubblePhase::Active;
                s.radius = s.targetRadius;
            }
            break;
        }
        case Stage6Midboss::SilentSiren:
            if (stage.frame == 1) {
                actions.beginAttack(44, 9000, spells::SilentSiren(stage.difficulty));
                enemy().behavior = EnemyBehavior::Idle;
                enemy().parameters.values[0] = fp::bits(192.0);
                enemy().parameters.values[1] = fp::bits(180.0);
                enemy().parameters.values[2] = fp::bits(1.9);
                enemy().parameters.values[3] = selectRank<std::uint64_t>(
                    stage.difficulty, {{fp::bits(1.4), fp::bits(1.4), fp::bits(-1.4), fp::bits(-1.4), 0, 0}});
                enemy().parameters.values[4] =
                    math.store(math.integer(selectRank<std::uint32_t>(stage.difficulty, {{64, 64, 64, 64, 0, 0}})));
                enemy().contactDisabled = 1;
                stage.integers[0] = selectRank<std::uint32_t>(stage.difficulty, {{0, 0, 0, 5, 0, 0}});
                stage.integers[1] = selectRank<std::uint32_t>(stage.difficulty, {{22, 16, 16, 15, 0, 0}});
                stage.reals[0] = selectPilot<std::uint64_t>(stage.loadout.character,
                                                            {{fp::bits(1.0), fp::bits(0.5), fp::bits(0.5)}});
                stage.reals[1] = selectPilot<std::uint64_t>(stage.loadout.character,
                                                            {{fp::bits(0.5), fp::bits(0.5), fp::bits(1.0)}});
                stage.reals[2] = selectPilot<std::uint64_t>(stage.loadout.character,
                                                            {{fp::bits(0.5), fp::bits(1.0), fp::bits(0.5)}});
                costume(4);
            }
            enemy().parameters.values[0] = math.store(
                math.add(math.load(enemy().parameters.values[0]), math.load(enemy().parameters.values[2])));
            enemy().parameters.values[1] = math.store(
                math.add(math.load(enemy().parameters.values[1]), math.load(enemy().parameters.values[3])));
            enemy().position.x =
                easeAllowZero(enemy().position.x, enemy().parameters.values[0], fp::bits(140.0), math.precision);
            if (fp::real(enemy().parameters.values[0]) < fp::real(fp::bits(20.0)))
                enemy().parameters.values[2] = fp::bits(1.9);
            else if (fp::real(enemy().parameters.values[0]) > fp::real(fp::bits(364.0)))
                enemy().parameters.values[2] = fp::bits(-1.9);
            if (fp::real(enemy().parameters.values[1]) < fp::real(fp::bits(20.0)))
                enemy().parameters.values[3] = fp::bits(1.4);
            else if (fp::real(enemy().parameters.values[1]) > fp::real(fp::bits(428.0)))
                enemy().parameters.values[3] = fp::bits(-1.4);
            if (signedRemainder(stage.frame, 30) == 1)
                for (auto& s : projectiles.bubbles)
                    if (!s.active) {
                        s.active = 1;
                        s.position.x = enemy().parameters.values[0];
                        s.position.y = enemy().parameters.values[1];
                        s.radius = 0;
                        s.targetRadius = enemy().parameters.values[4];
                        s.color[0] = stage.reals[0];
                        s.color[1] = stage.reals[1];
                        s.color[2] = stage.reals[2];
                        s.behavior = BubbleBehavior::SirenPulse;
                        s.touching = 0;
                        s.phase = BubblePhase::Forming;
                        break;
                    }
            if (!signedRemainder(stage.frame, stage.integers[1])) {
                const auto spawn = [&](bool second) {
                    const auto slot =
                        allocate_projectile(projectiles, {second ? BulletKind::Bead : BulletKind::Pellet,
                                                          0,
                                                          {{255, 255, 255}},
                                                          0,
                                                          255,
                                                          0,
                                                          SoundCue::Burst});
                    if (slot == -1) return;
                    auto& b = projectiles.bullets[slot];
                    const auto x = world.random.real_number(fp::bits(4440.0), battlePrecision);
                    b.position.x = math.store(math.add(math.div(x, math.constant(10.0)), math.constant(-30.0)));
                    b.position.y = fp::bits(second ? -8.0 : 456.0);
                    const auto direction = world.random.real_number(fp::bits(6283.0), battlePrecision);
                    const auto cosine = trig::cosine(math.store(math.mul(direction, math.constant(0.001))));
                    b.velocity.x = math.store(math.add(cosine, cosine));
                    const auto speed = world.random.real_number(fp::bits(second ? 200.0 : 300.0), battlePrecision);
                    b.velocity.y =
                        math.store(second ? math.add(math.div(speed, math.constant(200.0)), math.constant(0.4))
                                          : math.sub(math.constant(-0.4), math.div(speed, math.constant(200.0))));
                    b.behavior = ProjectileBehavior::RisingRain;
                };
                spawn(false);
                if (signedWord(stage.difficulty) >= 2) spawn(true);
            }
            break;
        case Stage6Midboss::Defeat:
            if (stage.frame == 32)
                actions.retireBoss(BossExit::Explode);
            else if (stage.frame == 64) {
                stage.part = 3;
                stage.enter(Stage6Attack::Dialogue);
            }
            break;
        default: break;
        }
    }
};
}
void stepStage6(BattleActions& actions) {
    switch (actions.world.stage.section()) {
    case StagePart::FirstHalf: Waves{actions}.openingWaves(); break;
    case StagePart::Midboss: Waves{actions}.midboss(); break;
    case StagePart::SecondHalf:
    case StagePart::Boss: stepStage6Boss(actions); break;
    }
}
}
