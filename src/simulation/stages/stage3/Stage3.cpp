#include "simulation/Systems.hpp"
#include "simulation/stages/StageScript.hpp"
#include "simulation/stages/stage3/Stage3Boss.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteDivide.hpp"
#include "simulation/math/TurnRate.hpp"
#include "simulation/Color.hpp"

namespace kaikeidou::stages {
namespace {
struct Waves final : StageScript {
    using StageScript::StageScript;
    void openingWaves() {
        using namespace binary_float;

        if (stage.frame == 1)
            actions.output.playMusic(5);
        else if (stage.frame == 20) {
            for (std::uint32_t i = 0; i <= 9; ++i)
                if (auto* e = world.enemies.spawn(i <= 1   ? EnemyKind::Green
                                                  : i <= 3 ? EnemyKind::Blue
                                                           : EnemyKind::Red,
                                                  80, 1, EnemyBehavior::ThirdStageVolley)) {
                    e->position.x = fp::bits(192.0);
                    e->position.y = fp::bits(-20.0);
                    const auto half = binary_float::integer(i / 2), twice = math.add(half, half);
                    e->parameters.values[0] = math.store(i % 2 ? math.sub(math.constant(9.0), twice)
                                                               : math.add(twice, math.constant(-9.0)));
                    e->parameters.values[1] = e->parameters.values[0];
                }
        } else if (stage.frame == 140)
            actions.output.startTitle();
        else if (stage.frame == 400 || stage.frame == 520) {
            const bool right = stage.frame == 520;
            for (std::uint32_t i = 0; i <= 9; ++i)
                if (auto* e = world.enemies.spawn(i <= 1   ? EnemyKind::Green
                                                  : i <= 3 ? EnemyKind::Blue
                                                           : EnemyKind::Red,
                                                  80, 1, EnemyBehavior::ColorVolley)) {
                    e->position.x = fp::bits(right ? 352.0 : 32.0);
                    e->position.y = fp::bits(-20.0);
                    e->parameters.values[0] = math.store(math.integer(right ? 0u - (9u - i) * 2u : (9u - i) * 2u));
                    e->parameters.values[1] =
                        math.store(math.mul(binary64(e->parameters.values[0]), math.constant(0.3)));
                    e->parameters.counters[0] = pick({{5, 4, 4, 4, 0, 0}});
                }
        } else if (stage.frame == 640 || stage.frame == 720 || stage.frame == 1200 || stage.frame == 1320) {
            const auto count = signedFrame() <= 720 ? 4u : 8u;
            const auto period =
                signedFrame() <= 720 ? pick({{25, 14, 10, 8, 0, 0}}) : pick({{35, 25, 16, 12, 0, 0}});
            for (std::uint32_t i = 0; i < count; ++i) {
                const auto kind = stage.frame == 640 || stage.frame == 1200 ? EnemyKind::Green : EnemyKind::Red;
                auto* allocated = world.enemies.spawn();
                if (allocated) allocated->kind = kind;
                auto& e = allocated ? *allocated : world.enemies.overflow;
                e.maxHp = 50;
                e.hp = 50;
                e.drops = 1;
                e.parameters.values[0] = fp::bits(-256.0);
                e.parameters.values[1] = fp::bits(128.0);
                e.parameters.values[2] = math.store(divide(math.mul(math.integer(i), math.constant(angle::twoPi)),
                                                           math.integer(count), battleBits));
                const auto cosine = trig::cosine(e.parameters.values[2]);
                e.position.x =
                    math.store(math.add(math.mul(cosine, math.constant(100.0)), binary64(e.parameters.values[0])));
                const auto sine = trig::sine(e.parameters.values[2]);
                e.position.y =
                    math.store(math.add(math.mul(sine, math.constant(100.0)), binary64(e.parameters.values[1])));
                e.parameters.counters[0] = period;
                e.behavior = EnemyBehavior::CircularFormation;
            }
        } else if (stage.frame == 900) {
            if (auto* e = world.enemies.spawn(EnemyKind::Large, 2800, 1, EnemyBehavior::ThirdStageGuard)) {
                e->position.x = fp::bits(192.0);
                e->position.y = fp::bits(-20.0);
                e->velocity.y = fp::bits(12.0);
                e->parameters.values[0] = 0;
                e->parameters.values[1] =
                    rankedBits({{fp::bits(0.32), fp::bits(0.288), fp::bits(0.26), fp::bits(0.23), 0, 0}});
                e->parameters.values[2] =
                    rankedBits({{fp::bits(1.3), fp::bits(1.6), fp::bits(2.4), fp::bits(2.8), 0, 0}});
                e->parameters.counters[0] = pick({{6, 5, 4, 3, 0, 0}});
                e->parameters.counters[1] = 0;
                e->parameters.counters[2] = pick({{6, 7, 8, 9, 0, 0}});
                e->parameters.counters[3] = pick({{60, 50, 40, 30, 0, 0}});
            }
        } else if (signedFrame() >= 1480 && signedFrame() <= 1620) {
            if (signedFrame() % 20 == 0) {
                if (stage.frame == 1480) {
                    stage.integers[0] = 120;
                    stage.integers[1] = 200;
                    stage.integers[2] = 0;
                }
                if (auto* e = world.enemies.spawn(EnemyKind::Red, 60, 1, EnemyBehavior::RisingWave)) {
                    e->position.x = math.store(math.integer(stage.integers[2] * 300u + 42u));
                    e->position.y = fp::bits(468.0);
                    e->velocity.x = math.store(math.integer(2u - stage.integers[2] * 4u));
                    e->parameters.counters[0] = pick({{60, 50, 40, 30, 0, 0}});
                    e->parameters.counters[1] =
                        world.random.integer_bits(e->parameters.counters[0] - 1u, battlePrecision, true);
                    stage.integers[2] = 1u - stage.integers[2];
                }
            }
        } else if (signedFrame() >= 2000 && signedFrame() <= 2300) {
            if (signedFrame() % 15 == 0) {
                if (stage.frame == 1480) stage.integers[2] = 0;
                if (auto* e = world.enemies.spawn()) {
                    e->kind = static_cast<EnemyKind>(stage.integers[2]);
                    e->maxHp = signedWord(stage.integers[2]) < 3 ? 150u : 300u;
                    e->hp = e->maxHp;
                    e->drops = signedWord(stage.integers[2]) < 3 ? 2u : 1u;
                    e->behavior = EnemyBehavior::DriftingWave;
                    e->position.x = fp::bits(384.0);
                    e->position.y = fp::bits(-20.0);
                    e->velocity.x = math.store(math.sub(
                        math.constant(-0.8), math.mul(math.integer(static_cast<std::uint32_t>(signedFrame() % 17)),
                                                      math.constant(0.11))));
                    e->velocity.y = math.store(math.add(
                        math.mul(math.integer(static_cast<std::uint32_t>(signedFrame() % 6)), math.constant(1.5)),
                        math.constant(1.2)));
                    ++stage.integers[2];
                    if (stage.integers[2] == 5) stage.integers[2] = 0;
                }
            }
        } else if (stage.frame == 2500) {
            for (std::uint32_t i = 0; i <= 30; ++i)
                if (auto* e = world.enemies.spawn()) {
                    const auto kind = i == 0    ? EnemyKind::Large
                                      : i <= 4  ? EnemyKind::Orange
                                      : i <= 8  ? EnemyKind::Cyan
                                      : i <= 12 ? EnemyKind::Green
                                      : i <= 22 ? EnemyKind::Blue
                                                : EnemyKind::Red;
                    const auto hp = i == 0 ? 2000u : i <= 8 ? 200u : 100u;
                    e->kind = kind;
                    e->maxHp = hp;
                    e->hp = hp;
                    e->drops = i <= 8 ? 1u : 3u;
                    if (i) {
                        const std::array<std::array<std::uint32_t, 3>, 5> colors{
                            {{{255, 0, 0}}, {{0, 0, 255}}, {{0, 255, 0}}, {{0, 255, 255}}, {{255, 255, 0}}}};
                        const auto& color = colors[unsigned(kind)];
                        e->parameters.counters[3] = color[0];
                        e->parameters.counters[4] = color[1];
                        e->parameters.counters[5] = color[2];
                    }
                    e->behavior = EnemyBehavior::GroupDescent;
                    e->position.x = fp::bits(192.0);
                    e->position.y =
                        i ? math.store(math.sub(math.constant(-35.0), binary_float::integer((i + 1) / 2)))
                          : fp::bits(-20.0);
                    e->velocity.y = fp::bits(7.0);
                    stage.integers[0] = pick({{80, 45, 28, 20, 0, 0}});
                    if (!i)
                        e->parameters.values[0] = 0;
                    else if (i % 2) {
                        e->parameters.values[0] = math.store(math.mul(
                            math.sub(math.constant(-1.0), binary_float::integer(i / 2)), math.constant(0.5)));
                        e->parameters.counters[0] = 0;
                        e->parameters.values[2] =
                            math.store(math.add(math.constant(-angle::halfPi), binary64(e->parameters.values[0])));
                    } else {
                        e->parameters.values[0] =
                            math.store(math.mul(binary_float::integer(i / 2), math.constant(0.5)));
                        e->parameters.counters[0] = static_cast<std::uint32_t>(signedWord(stage.integers[0]) / 2);
                        e->parameters.values[2] =
                            math.store(math.add(math.constant(-angle::halfPi), binary64(e->parameters.values[0])));
                    }
                    e->parameters.values[1] = e->parameters.values[0];
                }
        } else if (stage.frame == 3000) {
            if (auto* e = world.enemies.spawn(EnemyKind::Large, 11000, 1, EnemyBehavior::ThirdStageSentinel)) {
                e->position.x = fp::bits(232.0);
                e->position.y = fp::bits(-30.0);
                e->parameters.counters[0] = pick({{11, 9, 7, 5, 0, 0}});
                e->parameters.counters[1] = 255;
                e->parameters.counters[2] = pick({{4, 7, 11, 15, 0, 0}});
                e->parameters.values[0] = turnStep(e->parameters.counters[2], battleBits);
                e->parameters.values[1] =
                    rankedBits({{fp::bits(1.5), fp::bits(2.0), fp::bits(2.5), fp::bits(2.8), 0, 0}});
                e->parameters.values[2] = 0;
                e->parameters.values[3] = fp::bits(0.1);
            }
        } else if (stage.frame == 3800) {
            projectiles.clearBullets(BulletClear::All);
            stage.advancePart();
        }
    }

    void midboss() {
        auto boss = world.boss.attack.enemyIndex;
        const auto enemy = [&]() -> Enemy& { return world.enemies.slot(boss); };

        const auto integer = [](std::uint32_t value) {
            return binary_float::to_binary64(binary_float::integer(value));
        };
        const auto effect = [&](std::uint32_t r, std::uint32_t g, std::uint32_t b) {
            const auto y = enemy().position.y, x = enemy().position.x;
            const auto color = packedColor(r, g, b);
            allocate_effect(world.effects, projectiles.sounds, {EffectKind::BossCharge, color, x, y});
        };
        switch (stage.phase<Stage3Midboss>()) {
        case Stage3Midboss::Entrance:
            if (stage.frame == 1) {
                boss = actions.spawnBoss(BossId::Miyo);
                enemy().position = {fp::bits(414.0), fp::bits(83.0)};
                enemy().approach({fp::bits(192.0), fp::bits(140.0)});
            } else if (stage.frame == 60)
                actions.startDialogue(4);
            break;
        case Stage3Midboss::Prepare:
            if (stage.frame == 1)
                actions.beginBossEffect();
            else if (stage.frame == 40) {
                stage.enter(Stage3Midboss::Nonspell);
                effect(0, 255, 0);
            }
            break;
        case Stage3Midboss::Nonspell:
            if (stage.frame == 1) {
                actions.beginAttack(30, stage.bossHpMultiplier * 13000u);
                enemy().behavior = EnemyBehavior::LadleRings;
                enemy().parameters.counters[0] = 0;
                stage.integers[0] = pick({{3, 4, 5, 6, 0, 0}});
                stage.integers[1] = pick({{3, 3, 4, 5, 0, 0}});
                stage.integers[2] = pick({{160, 140, 120, 120, 0, 0}});
            }
            break;
        case Stage3Midboss::BottomlessLadle:
            if (stage.frame == 1) {
                enemy().behavior = EnemyBehavior::Approach;
                enemy().parameters.counters[0] = 1;
                enemy().motion().targetX = integer(enemy().parameters.counters[0] * 120u + 192u);
                enemy().motion().targetY = fp::bits(120.0);
            } else if (stage.frame == 140) {
                effect(0, 255, 255);

                actions.beginAttack(40, 11000, spells::BottomlessLadle(stage.difficulty));
                enemy().position.x = integer(enemy().parameters.counters[0] * 120u + 192u);
                enemy().position.y = fp::bits(120.0);
                enemy().behavior = EnemyBehavior::BottomlessLadle;
                enemy().parameters.counters[1] = pick({{230, 220, 210, 210, 0, 0}});
            }
            break;
        case Stage3Midboss::Retreat:
            if (stage.frame == 32)
                actions.retireBoss(BossExit::Explode);
            else if (stage.frame == 64) {
                stage.advancePart();
            }
            break;
        default: break;
        }
    }

    void secondHalf() {
        using namespace binary_float;

        if (signedFrame() >= 60 && signedFrame() <= 250) {
            if (signedFrame() % 30 == 0)
                if (auto* e = world.enemies.spawn(EnemyKind::Blue, 80, 2, EnemyBehavior::PausedFan)) {
                    const auto cosine =
                        trig::cosine(math.store(math.mul(math.integer(stage.frame), math.constant(1.2))));
                    e->position.x =
                        math.store(math.add(math.mul(cosine, math.constant(170.0)), math.constant(192.0)));
                    e->position.y = fp::bits(-20.0);
                    e->parameters.values[0] = fp::bits(!(fp::real(e->position.x) <= 192.) ? 1.3 : -1.3);
                    e->parameters.values[1] = fp::bits(!(fp::real(e->position.x) <= 192.) ? -0.08 : 0.08);
                }
        } else if (signedFrame() >= 400 && signedFrame() <= 700) {
            if (stage.frame == 400) stage.integers[2] = 1;
            if (signedFrame() % 12 == 0) {
                if (auto* e = world.enemies.spawn(static_cast<EnemyKind>(stage.integers[2]), 120, 1,
                                                  EnemyBehavior::PausedStream)) {
                    const auto angle = [&]() {
                        return math.store(math.mul(world.random.real_number(fp::bits(6283.0), battlePrecision),
                                                   math.constant(0.001)));
                    };
                    const auto x = math.store(
                        math.add(math.mul(trig::sine(angle()), math.constant(100.0)), math.constant(192.0)));
                    const auto xcos = trig::cosine(angle());
                    e->position.x = math.store(math.add(math.mul(xcos, math.constant(60.0)), binary64(x)));
                    e->position.y = fp::bits(-20.0);
                    const auto speed =
                        math.store(math.add(math.mul(trig::sine(angle()), math.constant(1.1)), math.constant(3.0)));
                    const auto speed_sine = trig::sine(angle());
                    e->parameters.values[0] =
                        math.store(math.add(math.mul(speed_sine, math.constant(1.0)), binary64(speed)));
                    e->parameters.values[1] = fp::bits(stage.integers[2] ? 2.8 : -2.8);
                }
                stage.integers[2] = 1u - stage.integers[2];
            }
        } else if (stage.frame == 900 || stage.frame == 1650 || stage.frame == 1840) {
            const bool first = stage.frame == 900;
            const std::uint32_t count = first ? 16u : 18u;
            const auto period = first ? pick({{52, 39, 30, 25, 0, 0}}) : pick({{64, 47, 36, 25, 0, 0}});
            for (std::uint32_t i = 0; i < count; ++i)
                if (auto* e = world.enemies.spawn(first ? (i % 4 ? EnemyKind::Cyan : EnemyKind::Orange)
                                                        : (i % 3 ? EnemyKind::Blue : EnemyKind::Red),
                                                  first ? 500u : 130u, first ? 1u : 2u,
                                                  EnemyBehavior::CircularFormation)) {
                    e->parameters.values[0] = fp::bits(-256.0);
                    e->parameters.values[1] = fp::bits(128.0);
                    e->parameters.values[2] = math.store(divide(
                        math.mul(math.integer(i), math.constant(angle::twoPi)), math.integer(count), battleBits));
                    e->parameters.values[3] = fp::bits(1.8);
                    const auto cosine = trig::cosine(e->parameters.values[2]);
                    e->position.x = math.store(
                        math.add(math.mul(cosine, math.constant(100.0)), binary64(e->parameters.values[0])));
                    const auto sine = trig::sine(e->parameters.values[2]);
                    e->position.y = math.store(
                        math.add(math.mul(sine, math.constant(100.0)), binary64(e->parameters.values[1])));
                    e->parameters.counters[0] = period;
                }
        } else if (stage.frame == 2400)
            projectiles.clearBullets(BulletClear::All);
        else if (stage.frame == 2440) {
            stage.advancePart();
        }
    }
};
}
void stepStage3(BattleActions& actions) {
    switch (actions.world.stage.section()) {
    case StagePart::FirstHalf: Waves{actions}.openingWaves(); break;
    case StagePart::Midboss: Waves{actions}.midboss(); break;
    case StagePart::SecondHalf: Waves{actions}.secondHalf(); break;
    case StagePart::Boss: stepStage3Boss(actions); break;
    }
}
}
