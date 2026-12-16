#include "simulation/Systems.hpp"
#include "simulation/stages/StageScript.hpp"
#include "simulation/stages/stage1/Stage1Boss.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/BinaryFloat.hpp"

namespace kaikeidou::stages {
namespace {
struct Waves final : StageScript {
    using StageScript::StageScript;
    void openingWaves() {
        const auto frame = stage.frame;
        const auto signedFrameIndex = signedWord(frame);

        const auto curve = [](Enemy& enemy, std::uint64_t origin, double rate) {
            enemy.parameters.values[0] = origin;
            enemy.parameters.values[1] = 0;
            enemy.parameters.values[2] = fp::bits(rate);
        };
        if (frame == 1) actions.output.playMusic(1);
        if (frame == 10 || frame == 30 || frame == 50 || frame == 70 || frame == 90 || frame == 110 ||
            frame == 130) {
            const auto hp = frame == 130 ? 20u : 10u;
            for (unsigned side = 0; side < 2; ++side) {
                const auto kind = frame == 130   ? (side ? EnemyKind::Orange : EnemyKind::Cyan)
                                  : frame == 110 ? EnemyKind::Green
                                  : frame == 90  ? EnemyKind::Blue
                                                 : EnemyKind::Red;
                if (auto* enemy = world.enemies.spawn(kind, hp, 1, EnemyBehavior::OpeningCurve)) {
                    enemy->facing = side ? EnemyFacing::Left : EnemyFacing::Right;
                    const auto displacement = math.mul(math.integer(frame + 30u), math.constant(.75));
                    enemy->position.x = math.store(side ? math.add(displacement, math.constant(404.))
                                                        : math.sub(math.constant(-20.), displacement));
                    enemy->position.y = math.store(
                        math.sub(math.constant(-10.), math.mul(math.integer(frame + 30u), math.constant(.5))));
                    enemy->velocity.x = 0;
                    enemy->parameters.counters[0] = side;
                }
            }
        } else if (frame == 260)
            actions.output.startTitle();
        else if (frame == 500 || frame == 560) {
            for (unsigned i = 0; i < 5; ++i)
                if (auto* enemy = world.enemies.spawn(
                        i == 0 || i == 4 ? EnemyKind::Blue : (i == 2 ? EnemyKind::Green : EnemyKind::Red), 40, 1,
                        EnemyBehavior::PausedFormation)) {
                    enemy->position.x = math.store(math.integer(frame == 500 ? i * 50u + 50u : 334u - i * 50u));
                    enemy->parameters.counters[0] = frame == 500 ? i + 4u : 7u - i;
                    enemy->parameters.values[0] = fp::bits(frame == 500 ? -1.5 : 1.5);
                    enemy->position.y = fp::bits(-20.);
                    enemy->velocity.x = 0;
                    enemy->velocity.y = fp::bits(5.);
                }
        } else if (signedFrameIndex >= 630 && signedFrameIndex <= 780) {
            const auto waveFrame = signedFrameIndex % 60;
            if (waveFrame == 0 || waveFrame == 30)
                if (auto* enemy = world.enemies.spawn(waveFrame == 0 ? EnemyKind::Red : EnemyKind::Blue, 60, 2,
                                                      EnemyBehavior::VerticalSine)) {
                    enemy->position.x = fp::bits(192.);
                    enemy->position.y = fp::bits(-20.);
                    curve(*enemy, enemy->position.x, waveFrame == 0 ? .03 : -.03);
                }
        } else if (signedFrameIndex >= 870 && signedFrameIndex <= 1020) {
            const auto waveFrame = signedFrameIndex % 60;
            if (waveFrame == 0 || waveFrame == 30)
                if (auto* enemy = world.enemies.spawn(EnemyKind::Green, 60, 2, EnemyBehavior::WideVerticalSine)) {
                    enemy->position.x = fp::bits(waveFrame == 0 ? 334. : 50.);
                    enemy->position.y = fp::bits(-20.);
                    curve(*enemy, enemy->position.x, waveFrame == 0 ? .03 : -.03);
                }
        } else if (frame == 1150) {
            for (unsigned side = 0; side < 2; ++side)
                if (auto* enemy = world.enemies.spawn(side ? EnemyKind::Orange : EnemyKind::Cyan, 300, 1,
                                                      EnemyBehavior::LateralOscillation)) {
                    enemy->position.x = fp::bits(side ? 80. : 304.);
                    enemy->position.y = fp::bits(-20.);
                    curve(*enemy, enemy->position.x, side ? -.03 : .03);
                }
        } else if (signedFrameIndex >= 1200 && signedFrameIndex <= 1380) {
            const auto waveFrame = signedFrameIndex % 40;
            if (waveFrame == 0 || waveFrame == 20)
                if (auto* enemy = world.enemies.spawn(waveFrame == 0 ? EnemyKind::Red : EnemyKind::Green, 60, 3,
                                                      EnemyBehavior::HorizontalSine)) {
                    enemy->position.x = fp::bits(waveFrame == 0 ? 434. : -50.);
                    enemy->position.y = fp::bits(-20.);
                    curve(*enemy, enemy->position.y, waveFrame == 0 ? .03 : -.03);
                }
        } else if (signedFrameIndex >= 1440 && signedFrameIndex <= 1744) {
            if (signedFrameIndex % 32 == 0)
                if (auto* enemy = world.enemies.spawn(EnemyKind::Red, 60, 2, EnemyBehavior::CrossingShot)) {
                    enemy->position.x = fp::bits(192.);
                    enemy->position.y = fp::bits(-20.);
                    enemy->velocity.x = math.store(
                        math.mul(math.sub(math.constant(796.), math.mul(math.integer(frame), math.constant(.5))),
                                 math.constant(.015)));
                }
        } else if (frame == 1800 || frame == 1840 || frame == 1880) {
            if (auto* enemy = world.enemies.spawn(EnemyKind::Orange, 100, 1, EnemyBehavior::ParabolaRight)) {
                enemy->position.x = fp::bits(-20.);
                enemy->position.y = fp::bits(40.);
                enemy->velocity.y = fp::bits(-1.);
            }
            if (auto* enemy = world.enemies.spawn(EnemyKind::Cyan, 100, 1, EnemyBehavior::ParabolaLeft)) {
                enemy->position.x = fp::bits(404.);
                enemy->position.y = fp::bits(40.);
                enemy->velocity.y = fp::bits(-1.);
            }
        } else if (signedFrameIndex >= 2250 && signedFrameIndex <= 2700) {
            if (signedFrameIndex % 19 == 12)
                if (auto* enemy = world.enemies.spawn(EnemyKind::Blue, 50, 1, EnemyBehavior::VerticalReversal)) {
                    const auto argument = math.store(math.mul(math.integer(frame), math.constant(3.)));
                    const auto cosine = trig::cosine(argument);
                    enemy->position.x =
                        math.store(math.add(math.mul(cosine, math.constant(160.)), math.constant(192.)));
                    enemy->position.y = fp::bits(-20.);
                }
            if (signedFrameIndex % 100 == 0) {
                for (unsigned side = 0; side < 2; ++side)
                    if (auto* enemy =
                            world.enemies.spawn(side ? EnemyKind::Orange : EnemyKind::Cyan, 100, 1,
                                                side ? EnemyBehavior::CornerLeft : EnemyBehavior::CornerRight)) {
                        enemy->position.x = fp::bits(side ? 414. : -30.);
                        enemy->position.y = fp::bits(30.);
                    }
            }
        } else if (frame == 3000) {
            if (auto* enemy = world.enemies.spawn(EnemyKind::Large, 80, 1, EnemyBehavior::FallingVolley)) {
                enemy->position.x = fp::bits(192.);
                enemy->position.y = math.store(math.integer(0u - 33u - (stage.difficulty == 2 ? 10u : 0u)));
                const std::array<double, 6> speeds{{3.5, 4., 4.5, 5.05, 0., 0.}};
                enemy->velocity.y = fp::bits(speeds[stage.difficulty]);
            }
        } else if (frame == 3300) {
            projectiles.clearBullets(BulletClear::All);
            stage.advancePart();
        }
    }

    void midboss() {
        using namespace binary_float;

        auto boss = world.boss.attack.enemyIndex;
        const auto enemyAt = [&](std::uint32_t index) -> Enemy& { return world.enemies.slot(index); };

        const auto speed = [&]() {
            return selectRank(stage.difficulty, std::array<std::uint64_t, 6>{{fp::bits(1.1), fp::bits(1.4),
                                                                              fp::bits(1.9), fp::bits(2.0), 0, 0}});
        };
        const auto transitionEffect = [&](std::uint64_t y) {
            const auto color = packedColor(0, 255, 0);
            allocate_effect(world.effects, projectiles.sounds, {EffectKind::BossCharge, color, fp::bits(192.0), y});
            auto& enemy = enemyAt(boss);
            enemy.animation = 3;
            enemy.animationTicks = 0;
            enemy.animationFrame = 0;
        };
        const auto origin = [&]() {
            stage.reals[0] = fp::bits(192.0);
            stage.reals[1] = fp::bits(80.0);
        };
        const auto degrees = [&](std::uint64_t value) {
            return to_binary64(divide(multiply(binary64(value), binary64(fp::bits(angle::pi)), battleBits),
                                      integer(180), battleBits));
        };
        switch (stage.phase<Stage1Midboss>()) {
        case Stage1Midboss::Entrance:
            if (stage.frame == 1) {
                boss = actions.spawnBoss(BossId::Konoha);
                auto& enemy = enemyAt(boss);
                enemy.position = {fp::bits(192.0), fp::bits(-30.0)};
                enemy.approach({fp::bits(192.0), fp::bits(80.0)});
            } else if (stage.frame == 10)
                actions.beginBossEffect();
            else if (stage.frame == 60) {
                stage.enter(Stage1Midboss::Nonspell);
                transitionEffect(fp::bits(80.0));
            }
            break;
        case Stage1Midboss::Nonspell:
            if (stage.frame == 1) {
                actions.beginAttack(30, 11000);
                auto& enemy = enemyAt(boss);
                enemy.behavior = EnemyBehavior::MidbossWander;
                enemy.age = 0;
                origin();
                stage.integers[0] = pick({{40, 40, 40, 40, 0, 0}});
                stage.integers[1] = pick({{130, 100, 70, 60, 0, 0}});
                stage.integers[2] = pick({{220, 160, 100, 80, 0, 0}});
                stage.integers[3] = pick({{310, 220, 130, 100, 0, 0}});
                stage.integers[4] = pick({{4, 6, 12, 16, 0, 0}});
                stage.reals[2] = to_binary64(
                    divide(integer(360), add(integer(stage.integers[4]), integer(1), battleBits), battleBits));
                stage.reals[3] = speed();
            } else if (stage.frame == 40)
                enemyAt(boss).animation = 0;
            break;
        case Stage1Midboss::GambleOrNonspell:
            if (signedWord(stage.difficulty) <= 1) {
                if (stage.frame == 1) {
                    enemyAt(boss).behavior = EnemyBehavior::Approach;
                    origin();
                } else if (stage.frame == 40)
                    transitionEffect(fp::bits(80.0));
                else if (stage.frame == 80) {
                    actions.beginAttack(32, 9500);
                    auto& enemy = enemyAt(boss);
                    enemy.behavior = EnemyBehavior::Gamble;
                    enemy.age = 150;
                    stage.integers[0] = pick({{4, 6, 8, 8, 0, 0}});
                    origin();
                    stage.reals[3] = speed();
                    enemy.animation = 0;
                }
            } else if (signedWord(stage.frame) <= 32) {
                if (stage.frame == 1) {
                    auto& enemy = enemyAt(boss);
                    enemy.behavior = EnemyBehavior::Approach;
                    enemy.age = 0;
                    stage.reals[0] = fp::bits(192.0);
                    stage.reals[1] = fp::bits(70.0);
                } else if (stage.frame == 8) {
                    actions.beginAttack(40, pick({{0, 0, 14000, 9000, 0, 0}}), spells::Gamble(stage.difficulty));
                    enemyAt(boss).age = 0;
                    stage.integers[0] = 0;
                } else if (stage.frame == 20)
                    transitionEffect(fp::bits(70.0));
            } else {
                if (stage.frame == 60) enemyAt(boss).animation = 0;
                const auto remainder = signedWord(stage.frame) % 180;
                if (remainder >= 60 && remainder <= 86) {
                    if (remainder == 86) {
                        const auto slot =
                            allocate_projectile(projectiles, {BulletKind::Orb, 2, {{255, 0, 0}}, 2, 255, 0});
                        if (slot != -1) {
                            auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
                            bullet.behavior = ProjectileBehavior::GambleSelector;
                            bullet.position.x = enemyAt(boss).position.x;
                            bullet.position.y = enemyAt(boss).position.y;
                            auto angle = to_binary64(add(world.random.real_number(fp::bits(90.0), battlePrecision),
                                                         integer(0xffffffd3u), battleBits));
                            if (world.random.integer_bits(1, battlePrecision, true))
                                angle = to_binary64(add(binary64(angle), integer(180), battleBits));
                            angle = degrees(angle);
                            bullet.velocity.x = to_binary64(multiply(trig::cosine(angle), integer(15), battleBits));
                            bullet.velocity.y =
                                to_binary64(multiply(trig::sine(angle), binary64(fp::bits(0.25)), battleBits));
                            bullet.age = 86;
                            bullet.clearProtected = 1;
                        }
                    } else {
                        const auto slot =
                            allocate_projectile(projectiles, {BulletKind::Round, 1, {{0, 0, 255}}, 0, 255, 0});
                        if (slot != -1) {
                            auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
                            bullet.position.x = enemyAt(boss).position.x;
                            bullet.position.y = enemyAt(boss).position.y;
                            const auto angle =
                                degrees(to_binary64(world.random.real_number(fp::bits(359.0), battlePrecision)));
                            bullet.velocity.x = to_binary64(multiply(trig::cosine(angle), integer(30), battleBits));
                            bullet.velocity.y = to_binary64(trig::sine(angle));
                            bullet.age = static_cast<std::uint32_t>(remainder);
                            bullet.behavior = ProjectileBehavior::GambleRelease;
                        }
                    }
                }
                if (stage.difficulty == 2) {
                    if (remainder == 150)
                        for (std::uint32_t i = 0; i <= 20; ++i) {
                            const auto slot = allocate_projectile(
                                projectiles, {BulletKind::Pellet, 3, {{255, 0, 255}}, 0, 255, 1});
                            if (slot == -1) continue;
                            auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
                            bullet.position.x = enemyAt(boss).position.x;
                            bullet.position.y = enemyAt(boss).position.y;
                            bullet.velocity.x = 0;
                            bullet.velocity.y =
                                to_binary64(add(multiply(integer(i), binary64(fp::bits(0.14)), battleBits),
                                                integer(1), battleBits));
                            bullet.behavior = ProjectileBehavior::StraightDownRight;
                        }
                } else if (signedWord(stage.frame) % 17 == 0) {
                    const auto slot =
                        allocate_projectile(projectiles, {BulletKind::Pellet, 3, {{255, 0, 255}}, 0, 255, 0});
                    if (slot != -1) {
                        auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
                        bullet.position.x = fp::bits(192.0);
                        bullet.position.y = fp::bits(-20.0);
                        bullet.velocity.x = 0;
                        bullet.velocity.y = fp::bits(2.0);
                        bullet.behavior = ProjectileBehavior::StraightDownRight;
                    }
                }
            }
            break;
        case Stage1Midboss::Retreat:
            if (stage.frame == 32) {
                auto& enemy = enemyAt(boss);
                const double x = fp::real(enemy.position.x);
                enemy.approach({x < 192. ? fp::bits(-100.0) : fp::bits(484.0), fp::bits(-160.0)},
                               {fp::bits(45.0), fp::bits(35.0)});
                enemy.age = 0;
            } else if (stage.frame == 114)
                actions.retireBoss(BossExit::Retreat);
            else if (stage.frame == 128) {
                stage.advancePart();
            }
            break;
        default: break;
        }
    }

    void secondHalf() {
        const auto frame = stage.frame;
        const auto signedFrameIndex = signedWord(frame);

        const auto selected = [&](std::uint32_t a, std::uint32_t b, std::uint32_t c, std::uint32_t d) {
            const std::array<std::uint32_t, 6> values{{a, b, c, d, 0, 0}};
            return values[stage.difficulty];
        };
        if (signedFrameIndex >= 0 && signedFrameIndex < 500) {
            const auto cycle = frame % 100;
            if (cycle < 60 && frame % 10 == 0)
                if (auto* enemy = world.enemies.spawn(EnemyKind::Green, 40, 2, EnemyBehavior::CrossingFormation)) {
                    enemy->position.x = fp::bits(-20.0);
                    enemy->position.y = fp::bits(70.0);
                    enemy->velocity.x = fp::bits(4.0);
                    enemy->age = 0u - cycle / 2u;
                    enemy->parameters.counters[0] = stage.difficulty == 0
                                                        ? std::uint32_t(cycle < 21)
                                                        : (stage.difficulty == 1 ? std::uint32_t(cycle < 31) : 1u);
                }
            if (cycle > 39 && frame % 10 == 0)
                if (auto* enemy = world.enemies.spawn(EnemyKind::Blue, 40, 1, EnemyBehavior::CrossingFormation)) {
                    enemy->position.x = fp::bits(404.0);
                    enemy->position.y = fp::bits(110.0);
                    enemy->velocity.x = fp::bits(-4.0);
                    enemy->age = 0u - (cycle - 40u) / 2u;
                    enemy->parameters.counters[0] = stage.difficulty == 0
                                                        ? std::uint32_t(cycle < 61)
                                                        : (stage.difficulty == 1 ? std::uint32_t(cycle < 71) : 1u);
                }
            if (cycle == 50)
                if (auto* enemy = world.enemies.spawn(EnemyKind::Red, 40, 5, EnemyBehavior::CenterVolley)) {
                    enemy->position.x = fp::bits(-20.0);
                    enemy->position.y = fp::bits(30.0);
                    enemy->velocity.x = fp::bits(4.0);
                    enemy->age = 0;
                    enemy->parameters.counters[1] = 0;
                }
        } else if (signedFrameIndex >= 600 && signedFrameIndex < 1100) {
            auto& side = stage.integers[8];
            auto& kind = stage.integers[9];
            if (frame == 700) {
                kind = 0;
                side = 0;
            }
            if (frame % 200 < 81 && frame % 8 == 0) {
                const auto hp = signedWord(kind) > 2 ? 80u : 40u;
                if (auto* child = world.enemies.spawn(static_cast<EnemyKind>(kind), hp, 1,
                                                      EnemyBehavior::DepartingFormation)) {
                    child->position.x = math.store(math.integer(side != 0 ? 0xffffffecu : 404u));
                    child->position.y = math.store(math.integer((frame % 28u) * 9u + 30u));
                    child->velocity.x = math.store(math.integer(side != 0 ? 3u : 0xfffffffdu));
                    ++kind;
                    if (kind == 5) kind = 0;
                    side = 1u - side;
                }
            }
        } else if (signedFrameIndex >= 1200 && signedFrameIndex <= 2300) {
            if (frame == 1200) {
                if (auto* allocated =
                        world.enemies.spawn(EnemyKind::Large, 4000, 1, EnemyBehavior::StationaryGuard)) {
                    auto& enemy = *allocated;
                    enemy.position.x = fp::bits(192.0);
                    enemy.position.y = fp::bits(-30.0);
                    enemy.age = 0;
                    stage.integers[0] = selected(65, 50, 22, 18);
                    stage.reals[0] = fp::bits(3.0);
                    stage.reals[1] = fp::bits(0.92);
                    stage.integers[1] = world.enemies.indexOf(allocated);
                }
            }
            const auto tracked = stage.integers[1];
            const auto& enemy = world.enemies.slot(tracked);
            if (enemy.active == 0) {
                stage.frame = 2400;
            }
        } else if (frame == 2560)
            projectiles.clearBullets(BulletClear::All);
        else if (frame == 2600) {
            stage.advancePart();
        }
    }
};
}
void stepStage1(BattleActions& actions) {
    switch (actions.world.stage.section()) {
    case StagePart::FirstHalf: Waves{actions}.openingWaves(); break;
    case StagePart::Midboss: Waves{actions}.midboss(); break;
    case StagePart::SecondHalf: Waves{actions}.secondHalf(); break;
    case StagePart::Boss: stepStage1Boss(actions); break;
    }
}
}
