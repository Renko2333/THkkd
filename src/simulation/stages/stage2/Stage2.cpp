#include "simulation/Systems.hpp"
#include "simulation/stages/StageScript.hpp"
#include "simulation/stages/stage2/Stage2Boss.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/FiniteDivide.hpp"
#include "simulation/stages/stage2/Stage2BossMath.hpp"

namespace kaikeidou::stages {
namespace {
struct Waves final : StageScript {
    using StageScript::StageScript;
    void openingWaves() {
        using namespace binary_float;

        const auto frame = stage.frame;
        const auto signedFrameIndex = frame >> 31 ? std::int64_t(frame) - 0x100000000ll : std::int64_t(frame);
        if (frame == 1) {
            actions.output.playMusic(3);
            actions.output.startTitle();
            world.background.integers[0] = 0;
            stage.integers[0] = 0;
        } else if (signedFrameIndex >= 180 && signedFrameIndex <= 189) {
            if (auto* e =
                    world.enemies.spawn((stage.frame & 1u) ? 0u : 2u, 40, 1, EnemyBehavior::SecondStageDescent)) {
                e->position.x = to_binary64(
                    math.add(math.mul(integer(stage.frame - 180u), math.constant(38.4)), math.constant(19.2)));
                e->position.y = fp::bits(-10.0);
                e->velocity.y = fp::bits(3.0);
                e->parameters.counters[0] = 0;
                e->parameters.counters[1] = stage.integers[0];
            }
            ++stage.integers[0];
        } else if (signedFrameIndex >= 320 && signedFrameIndex <= 329) {
            if (auto* e =
                    world.enemies.spawn((stage.frame & 1u) ? 0u : 1u, 40, 1, EnemyBehavior::SecondStageDescent)) {
                e->position.x = to_binary64(
                    math.add(math.mul(integer(329u - stage.frame), math.constant(38.4)), math.constant(19.2)));
                e->position.y = fp::bits(-10.0);
                e->velocity.y = fp::bits(3.0);
                e->parameters.counters[0] = 1;
                e->parameters.counters[1] = stage.integers[0];
            }
            stage.reals[0] = 0;
            ++stage.integers[0];
        } else if (signedFrameIndex >= 420 && signedFrameIndex <= 490) {
            if (signedFrameIndex % 10 == 0)
                if (auto* e = world.enemies.spawn(0, 40, 3, EnemyBehavior::WideSway)) {
                    e->position.x = fp::bits(192.0);
                    e->position.y = fp::bits(-20.0);
                    e->parameters.values[0] = stage.reals[0];
                    stage.reals[0] = to_binary64(math.sub(binary64(stage.reals[0]), math.constant(0.62)));
                }
        } else if (frame == 620 || frame == 650 || frame == 680 || frame == 710) {
            const bool earlier = frame == 620 || frame == 650;
            for (std::uint32_t side = 0; side < 2; ++side)
                if (auto* e = world.enemies.spawn(1, 40, 2,
                                                  earlier ? EnemyBehavior::RisingArc : EnemyBehavior::SideArc)) {
                    e->parameters.values[0] = to_binary64(integer(earlier ? 120u - side * 60u : side * 240u - 30u));
                    e->parameters.values[1] = to_binary64(
                        earlier ? math.add(math.mul(integer(side), math.constant(2.5)), math.constant(-1.25))
                                : math.sub(integer(1), math.add(integer(side), integer(side))));
                    e->parameters.values[2] = to_binary64(integer(earlier ? side * 300u + 42u : side * 240u + 72u));
                    const auto angle = radians(e->parameters.values[0], battleBits);
                    const auto cosine = trig::cosine(angle);
                    e->position.x = to_binary64(
                        math.add(math.mul(cosine, math.constant(128.0)), binary64(e->parameters.values[2])));
                    e->position.y = to_binary64(
                        math.add(math.mul(trig::sine(angle), math.constant(128.0)), math.constant(-10.0)));
                }
        } else if (frame == 780) {
            if (auto* e = world.enemies.spawn(5, 150000, 1, EnemyBehavior::SecondStageGuard)) {
                e->parameters.values[0] = fp::bits(3.0);
                e->parameters.counters[0] = 0;
                e->position.x = fp::bits(192.0);
                e->position.y = fp::bits(-15.0);
            }
        } else if (frame == 1300) {
            projectiles.clearBullets(BulletClear::All);
            stage.advancePart();
        }
    }

    void midboss() {
        using namespace binary_float;
        auto boss = world.boss.attack.enemyIndex;
        const auto enemy = [&]() -> Enemy& { return world.enemies.slot(boss); };

        switch (stage.phase<Stage2Midboss>()) {
        case Stage2Midboss::Entrance:
            if (stage.frame == 1) {
                boss = static_cast<std::uint32_t>(actions.spawnBoss(1));
                enemy().position.x = fp::bits(192.0);
                enemy().position.y = fp::bits(-30.0);
                enemy().behavior = EnemyBehavior::MagneticWhirlpool;
                enemy().parameters.counters[0] = 0;
            } else if (stage.frame == 10)
                actions.beginBossEffect();
            else if (stage.frame == 20) {
                const auto y = enemy().position.y, x = enemy().position.x;
                const auto color = packedColor(0, 255, 255);
                allocate_effect(world.effects, projectiles.sounds, {12, color, x, y});
            } else if (stage.frame == 60) {
                stage.enter(Stage2Midboss::Nonspell);
            }
            break;
        case Stage2Midboss::Nonspell:
            if (stage.frame == 1) {
                enemy().parameters.counters[0] = 1;
                actions.beginAttack(30, 9000);
                enemy().parameters.values[1] = fp::bits(-angle::halfPi);
                enemy().parameters.counters[1] = 0;
                enemy().parameters.counters[2] = 0;
                stage.integers[1] = pick({{50, 30, 25, 20, 0, 0}});
                stage.reals[0] = fp::bits(3.0);
                stage.reals[1] = fp::bits(0.7);
                const auto numerator =
                    rankedBits({{fp::bits(16.0), fp::bits(14.0), fp::bits(4.0), fp::bits(2.7), 0, 0}});
                stage.reals[2] = stage2_boss_turn_rate(numerator, stage.integers[1], battleBits);
                stage.reals[3] = rankedBits({{fp::bits(2.1), fp::bits(2.4), fp::bits(2.7), fp::bits(3.0), 0, 0}});
            }
            break;
        case Stage2Midboss::MagneticWhirlpool:
            if (stage.frame == 32) {
                const auto hp = pick({{12000, 12000, 11500, 11500, 0, 0}});
                actions.beginAttack(40, hp, spells::MagneticWhirlpool(stage.difficulty));
                enemy().behavior = EnemyBehavior::ApproachCenter;
                enemy().parameters.values[0] = fp::bits(192.0);
                enemy().parameters.values[1] = fp::bits(92.0);
                stage.integers[0] = 0;
                stage.integers[1] = pick({{100, 80, 60, 50, 0, 0}});
                stage.integers[2] = pick({{9, 10, 11, 12, 0, 0}});
                stage.reals[0] =
                    rankedBits({{fp::bits(75.0), fp::bits(65.0), fp::bits(60.0), fp::bits(55.0), 0, 0}});
                stage.reals[1] = rankedBits({{fp::bits(1.3), fp::bits(1.5), fp::bits(1.8), fp::bits(2.0), 0, 0}});
                stage.reals[2] =
                    rankedBits({{fp::bits(0.0013), fp::bits(0.0018), fp::bits(0.00185), fp::bits(0.0022), 0, 0}});
                stage.integers[3] = stage.difficulty == 3 ? 10u : 8u;
                stage.reals[3] = math.store(math.integer(stage.difficulty == 3 ? 60u : 80u));
            } else if (signedWord(stage.frame) >= 60) {
                if (signedRemainder(stage.frame, stage.integers[1]) == 0) {
                    const auto offset =
                        math.store(math.sub(divide(world.random.real_number(fp::bits(600.0), battlePrecision),
                                                   math.constant(10.), battleBits),
                                            math.constant(50.)));
                    const bool negative = stage.integers[0] == 0;
                    stage.integers[0] = 1u - stage.integers[0];
                    const auto shoot = [&](bool horizontal, bool reverse, std::uint64_t shift) {
                        for (std::uint32_t i = 0xffffffffu;
                             signedWord(i) <= signedWord(stage.integers[horizontal ? 3 : 2]); ++i) {
                            const auto slot = allocate_projectile(
                                projectiles, {0, 0,
                                              reverse ? std::array<std::uint32_t, 3>{{0, 16, 255}}
                                                      : std::array<std::uint32_t, 3>{{235, 0, 0}},
                                              0, 255, 1, 41});
                            if (slot == -1) continue;
                            auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
                            if (horizontal) {
                                bullet.position.x = math.store(math.add(
                                    math.mul(math.integer(i), math.load(stage.reals[3])), math.load(shift)));
                                bullet.position.y = fp::bits(-6.0);
                            } else {
                                bullet.position.x = fp::bits(-6.0);
                                bullet.position.y = math.store(math.add(
                                    math.mul(math.integer(i), math.load(stage.reals[0])), math.load(shift)));
                            }
                            bullet.values[0] = stage.reals[2] ^ (reverse ? fp::signMask : 0ull);
                            bullet.behavior = horizontal ? ProjectileBehavior::WhirlpoolHorizontal
                                                         : ProjectileBehavior::WhirlpoolVertical;
                        }
                    };
                    shoot(false, negative, offset);
                    if (signedWord(stage.difficulty) >= 2) {
                        const auto x =
                            math.store(math.sub(divide(world.random.real_number(fp::bits(420.0), battlePrecision),
                                                       math.constant(10.), battleBits),
                                                math.constant(21.)));
                        shoot(true, stage.integers[0] == 0, x);
                    }
                }
                if (signedWord(stage.frame) % 220 == 210) {
                    enemy().parameters.values[0] = math.store(math.sub(
                        math.add(world.random.real_number(fp::bits(160.0), battlePrecision), math.constant(192.)),
                        math.constant(80.)));
                    enemy().parameters.values[1] = math.store(math.sub(
                        math.add(world.random.real_number(fp::bits(60.0), battlePrecision), math.constant(140.)),
                        math.constant(30.)));
                }
            }
            break;
        case Stage2Midboss::Retreat:
            if (stage.frame == 32) {
                const auto x = fp::real(enemy().position.x);
                enemy().parameters.values[0] = x < 192. ? fp::bits(-100.0) : fp::bits(484.0);
                enemy().parameters.values[1] = fp::bits(-160.0);
                enemy().parameters.values[2] = fp::bits(45.0);
                enemy().parameters.values[3] = fp::bits(35.0);
                enemy().age = 0;
                enemy().behavior = EnemyBehavior::ApproachPoint;
            } else if (stage.frame == 114)
                actions.retireBoss(2);
            else if (stage.frame == 128) {
                stage.advancePart();
            }
            break;
        default: break;
        }
    }

    void secondHalf() {
        const auto angle = [&]() {
            return math.store(math.mul(world.random.real_number(fp::bits(6283.0), battlePrecision),
                                       binary_float::binary64(fp::bits(0.001))));
        };

        if (signedFrame() >= 60 && signedFrame() <= 130) {
            if (signedFrame() % 11 == 0) {
                if (auto* enemy = world.enemies.spawn(0, 60, 1, EnemyBehavior::AccelerateRight)) {
                    enemy->position.x = fp::bits(404.0);
                    enemy->position.y =
                        math.store(math.integer(static_cast<std::uint32_t>((signedFrame() % 7) * 28 + 10)));
                    enemy->parameters.values[0] = fp::bits(-4.0);
                    enemy->parameters.values[1] = angle();
                }
                if (auto* enemy = world.enemies.spawn(1, 60, 1, EnemyBehavior::AccelerateLeft)) {
                    enemy->position.x = fp::bits(-20.0);
                    enemy->position.y =
                        math.store(math.integer(static_cast<std::uint32_t>((signedFrame() % 7) * 28 + 10)));
                    enemy->parameters.values[0] = fp::bits(4.0);
                    enemy->parameters.values[1] = angle();
                }
            }
        } else if (signedFrame() >= 380 && signedFrame() <= 550) {
            if (signedFrame() % 20 == 0) {
                if (auto* enemy = world.enemies.spawn(2, 90, 1, EnemyBehavior::DownwardBurst)) {
                    enemy->position.x = math.store(math.integer(signedFrame() % 40 ? 40u : 90u));
                    enemy->position.y = fp::bits(-20.0);
                    enemy->parameters.values[0] = fp::bits(8.0);
                    enemy->parameters.values[1] = angle();
                }
                if (auto* enemy = world.enemies.spawn(2, 90, 1, EnemyBehavior::DownwardBurst)) {
                    enemy->position.x = math.store(math.integer(signedFrame() % 40 ? 344u : 294u));
                    enemy->position.y = fp::bits(-20.0);
                    enemy->parameters.values[0] = fp::bits(8.0);
                    enemy->parameters.values[1] = angle();
                }
            }
        } else if (stage.frame == 800) {
            if (auto* enemy = world.enemies.spawn(3, 170000, 3, EnemyBehavior::AimedEntrance)) {
                enemy->position.x = fp::bits(192.0);
                enemy->position.y = fp::bits(-20.0);
                enemy->parameters.values[0] = fp::bits(10.0);
            }
        } else if (stage.frame == 1200) {
            if (auto* enemy = world.enemies.spawn(4, 250000, 2, EnemyBehavior::SpiralEntrance)) {
                enemy->position.x = fp::bits(192.0);
                enemy->position.y = fp::bits(-20.0);
                enemy->parameters.counters[0] = 0;
                enemy->parameters.values[0] = fp::bits(25.0);
                enemy->parameters.values[2] =
                    rankedBits({{fp::bits(1.7), fp::bits(1.9), fp::bits(2.1), fp::bits(2.3), 0, 0}});
            }
        } else if (stage.frame == 1700) {
            if (auto* enemy = world.enemies.spawn(5, 250000, 1, EnemyBehavior::FanEntrance)) {
                enemy->position.x = fp::bits(192.0);
                enemy->position.y = fp::bits(-20.0);
                const std::array<std::uint32_t, 6> rates{{50, 30, 25, 20, 0, 0}};
                enemy->parameters.counters[0] = rates[stage.difficulty];
                enemy->parameters.counters[1] = 0;
                enemy->parameters.values[0] = fp::bits(12.0);
                enemy->parameters.values[1] =
                    rankedBits({{fp::bits(1.5), fp::bits(1.7), fp::bits(1.9), fp::bits(2.1), 0, 0}});
            }
        } else if (stage.frame == 2200)
            projectiles.clearBullets(BulletClear::All);
        else if (stage.frame == 2240) {
            stage.advancePart();
        }
    }
};
}
void stepStage2(BattleActions& actions) {
    switch (actions.world.stage.section()) {
    case StagePart::FirstHalf: Waves{actions}.openingWaves(); break;
    case StagePart::Midboss: Waves{actions}.midboss(); break;
    case StagePart::SecondHalf: Waves{actions}.secondHalf(); break;
    case StagePart::Boss: stepStage2Boss(actions); break;
    }
}
}
