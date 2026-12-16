#include "simulation/stages/stage3/Stage3Boss.hpp"
#include "simulation/stages/BossScript.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/TurnRate.hpp"

namespace kaikeidou::stages {
namespace {
struct Boss final : BossScript {
    using BossScript::BossScript;
    void effectAt(EffectKind kind, std::uint64_t x, std::uint64_t y, std::uint32_t red, std::uint32_t green,
                  std::uint32_t blue) {
        const auto color = packedColor(red, green, blue);
        allocate_effect(world.effects, projectiles.sounds, {kind, color, x, y});
    }

    void effect(std::uint32_t red, std::uint32_t green, std::uint32_t blue) {
        const auto y = enemy().position.y, x = enemy().position.x;
        effectAt(EffectKind::BossCharge, x, y, red, green, blue);
    }

    void move(double target_y, double divisor) {
        enemy().behavior = EnemyBehavior::SwallowEntrance;
        enemy().parameters.values[0] = math.store(
            math.div(math.sub(math.constant(192.0), math.load(enemy().position.x)), math.constant(divisor)));
        enemy().parameters.values[1] = math.store(
            math.div(math.sub(math.constant(target_y), math.load(enemy().position.y)), math.constant(divisor)));
    }

    Color rgb() {
        return std::array<std::uint32_t, 3>{{stage.integers[10], stage.integers[11], stage.integers[12]}};
    }

    void entrance() {
        if (stage.frame == 1) {
            boss = actions.spawnBoss(BossId::Tubame);
            enemy().behavior = EnemyBehavior::SwallowEntrance;
            enemy().position.x = fp::bits(414.0);
            enemy().position.y = fp::bits(90.0);
            enemy().parameters.values[0] = fp::bits(-2.775);
            enemy().parameters.values[1] = 0;
        } else if (stage.frame == 40)
            actions.beginBossEffect();
        else if (stage.frame == 80)
            enemy().behavior = EnemyBehavior::Idle;
        else if (stage.frame == 130) {
            stage.enter(Stage3Attack::FirstNonspell);
        }
    }

    void firstNonspell() {
        if (stage.frame == 10) {
            actions.beginAttack(30, stage.bossHpMultiplier * 12000u);
            enemy().behavior = EnemyBehavior::SwallowFirstNonspell;
            enemy().parameters.counters[0] = pick({{200, 170, 200, 180, 0, 0}});
            enemy().parameters.values[0] = 0;
            enemy().parameters.values[1] = 0;
            enemy().parameters.values[2] =
                rankedBits({{fp::bits(0.009), fp::bits(0.009), fp::bits(0.018), fp::bits(0.018), 0, 0}});
            stage.integers[0] = 10;
            stage.integers[1] = 60;
            stage.integers[2] = pick({{20, 16, 12, 10, 0, 0}});
            stage.reals[0] = rankedBits({{fp::bits(1.5), fp::bits(1.6), fp::bits(1.7), fp::bits(1.7), 0, 0}});
        } else if (stage.frame == 26)
            effect(128, 128, 128);
    }

    void dialogue() {
        if (stage.frame == 1) actions.startDialogue(5);
    }

    void swallowForecast() {
        if (stage.frame == 1)
            move(140.0, 50.0);
        else if (stage.frame == 51) {
            effect(255, 255, 255);

            actions.beginAttack(40, stage.bossHpMultiplier * 12000u, spells::SwallowForecast(stage.difficulty));
            enemy().behavior = EnemyBehavior::SwallowForecast;
            enemy().age = 70;
            enemy().parameters.counters[0] = pick({{300, 280, 250, 250, 0, 0}});
            enemy().parameters.counters[1] = pick({{14, 11, 7, 5, 0, 0}});
            stage.reals[0] = 0;
            stage.reals[1] = fp::bits(384.0);
            stage.reals[2] = rankedBits({{fp::bits(1.1), fp::bits(1.4), fp::bits(1.5), fp::bits(1.6), 0, 0}});
            stage.integers[0] = 0;
        }
    }

    void secondNonspell() {
        if (stage.frame == 1)
            move(90.0, 50.0);
        else if (stage.frame == 51) {
            actions.beginAttack(30, stage.bossHpMultiplier * 12000u);
            enemy().behavior = EnemyBehavior::SwallowSecondNonspell;
            enemy().age = 40;
            stage.integers[0] = 10;
            stage.integers[1] = 60;
            stage.integers[2] = pick({{60, 38, 14, 10, 0, 0}});
            stage.reals[0] = rankedBits({{fp::bits(1.1), fp::bits(1.2), fp::bits(1.3), fp::bits(1.4), 0, 0}});
            effectAt(EffectKind::Charge, fp::bits(-16.0), fp::bits(150.0), 128, 128, 128);
        } else if (stage.frame == 20) {
            effectAt(EffectKind::Charge, fp::bits(400.0), fp::bits(150.0), 128, 128, 128);
            enemy().animation = 3;
            enemy().animationTicks = 0;
            enemy().animationFrame = 0;
        }
    }

    void storm() {
        auto& rainAngle = stage.reals[20];
        if (stage.frame == 1)
            move(50.0, 50.0);
        else if (stage.frame == 21) {
            const bool normal = signedWord(stage.difficulty) <= 2;
            stage.integers[10] = normal ? 20u : 220u;
            stage.integers[11] = normal ? 80u : 50u;
            stage.integers[12] = normal ? 200u : 10u;
            for (unsigned i = 0; i < 4; ++i) {
                const auto color = rgb();
                effectAt(EffectKind::Charge, i >= 2 ? fp::bits(448.0) : 0, i % 2 ? fp::bits(448.0) : 0, color[0],
                         color[1], color[2]);
            }
            enemy().animation = 3;
            enemy().animationTicks = 0;
            enemy().animationFrame = 0;
        } else if (stage.frame == 51) {
            const auto hp = pick({{23000, 23000, 17000, 17000, 0, 0}}) * stage.bossHpMultiplier;
            actions.beginAttack(50, hp, spells::Storm(stage.difficulty));
            enemy().behavior = EnemyBehavior::Idle;
            const auto color = rgb();
            effect(color[0], color[1], color[2]);
        } else if (stage.frame == 60) {
            stage.reals[0] = fp::bits(angle::halfPi);
            stage.reals[4] = 0;
            stage.reals[1] = 0;
            stage.reals[5] = 0;
            stage.reals[2] = 0;
            stage.reals[6] = 0;
            stage.reals[3] = 0;
            stage.reals[7] = 0;
            stage.reals[10] = 0;
            stage.reals[11] = 0;
            stage.reals[12] = 0;
            stage.reals[13] = 0;
            stage.reals[14] = fp::bits(300.0);
            rainAngle = fp::bits(angle::halfPi);
        } else if (signedWord(stage.frame) >= 61) {
            auto value = trig::sine(stage.reals[4]);
            stage.reals[0] = math.store(math.add(
                math.add(math.mul(value, math.constant(0.002)), math.constant(0.01)), math.load(stage.reals[0])));
            value = trig::sine(stage.reals[6]);
            stage.reals[2] = math.store(math.mul(value, math.constant(200.0)));
            stage.reals[6] = math.store(math.add(math.load(stage.reals[6]), math.constant(0.0069)));
            value = trig::sine(stage.reals[7]);
            stage.reals[3] = math.store(math.mul(value, math.constant(80.0)));
            stage.reals[7] = math.store(math.add(math.load(stage.reals[7]), math.constant(0.0028)));
            stage.reals[14] = math.store(math.mul(math.load(stage.reals[14]), math.constant(0.996)));
            if (stage.difficulty <= 3) {
                const auto difficulty = stage.difficulty;
                value = trig::sine(stage.reals[5]);
                stage.reals[1] = math.store(math.mul(value, math.constant(difficulty == 0   ? 200.0
                                                                          : difficulty == 1 ? 310.0
                                                                                            : 100.0)));
                stage.reals[5] = math.store(math.add(math.load(stage.reals[5]), math.constant(0.001)));
                value = trig::sine(stage.reals[11]);
                if (difficulty <= 1)
                    stage.reals[10] = math.store(math.mul(value, math.constant(difficulty == 0 ? 0.13 : 0.31)));
                else
                    stage.reals[10] = math.store(
                        math.add(math.add(math.mul(value, math.constant(difficulty == 2 ? 0.003 : 0.004)),
                                          math.constant(difficulty == 2 ? 0.007 : 0.015)),
                                 math.load(stage.reals[10])));
                stage.reals[11] = math.store(
                    math.add(math.load(stage.reals[11]), math.constant(difficulty <= 1 ? 0.0088 : 0.0095)));
                value = trig::sine(stage.reals[13]);
                stage.reals[12] =
                    math.store(math.add(math.add(math.mul(value, math.constant(difficulty % 2 ? 25.0 : 20.0)),
                                                 math.constant(difficulty == 0   ? 55.0
                                                               : difficulty == 1 ? 45.0
                                                               : difficulty == 2 ? 50.0
                                                                                 : 40.0)),
                                        math.load(stage.reals[14])));
                stage.reals[13] =
                    math.store(math.add(math.load(stage.reals[13]), math.constant(difficulty == 0   ? 0.0007
                                                                                  : difficulty == 1 ? 0.011
                                                                                                    : 0.013)));
                if (difficulty == 3 && signedRemainder(stage.frame, 90) == 0) {
                    emit({{BulletKind::Rice, 0, {{255, 16, 0}}, 2, 255, 1},
                          enemy().position.x,
                          enemy().position.y,
                          7,
                          fp::bits(0.8975979010256572),
                          fp::bits(1.3),
                          rainAngle,
                          1,
                          LaunchPattern::Straight});
                    rainAngle = math.store(math.sub(math.load(rainAngle), math.constant(0.3)));
                }
            }
            if (stage.frame == 61) {
                for (std::uint32_t i = 0; i <= 4; ++i)
                    for (std::uint32_t j = 0; j <= 6; ++j)
                        for (std::uint32_t k = 0; k < 6; ++k) {
                            const auto base_x = math.store(
                                math.mul(math.sub(math.constant(3.0), math.integer(j)), math.constant(240.0)));
                            const auto theta =
                                math.store(math.mul(math.integer(k), math.constant(-0.5235987755983)));
                            auto v = trig::cosine(theta);
                            const auto x =
                                math.store(math.add(math.mul(v, math.constant(120.0)), math.load(base_x)));
                            const auto base_y = math.store(math.integer(i * 50u));
                            v = trig::sine(theta);
                            const auto y =
                                math.store(math.add(math.mul(v, math.constant(150.0)), math.load(base_y)));
                            v = trig::cosine(stage.reals[0]);
                            const auto dx =
                                math.store(math.sub(math.load(x), math.add(math.mul(v, math.load(stage.reals[1])),
                                                                           math.constant(192.0))));
                            v = trig::sine(stage.reals[0]);
                            const auto dy =
                                math.store(math.sub(math.load(y), math.add(math.mul(v, math.load(stage.reals[1])),
                                                                           math.constant(224.0))));
                            auto angle = math.store(trig::atan2(dy, dx));
                            const auto square = math.store(math.add(math.mul(math.load(dx), math.load(dx)),
                                                                    math.mul(math.load(dy), math.load(dy))));
                            const auto distance = math.store(finite_square_root(square, battleBits));
                            for (unsigned side = 0; side < 2; ++side) {
                                if (side) angle = math.store(math.add(math.load(angle), math.constant(angle::pi)));
                                const auto index =
                                    allocate_projectile(projectiles, {BulletKind::LargeOrb, 0, rgb(), 2, 255, 1});
                                if (index == -1) continue;
                                auto& bullet = projectiles.bullets[static_cast<std::size_t>(index)];
                                bullet.behavior = ProjectileBehavior::Storm;
                                bullet.counters[0] = side ? 0xffffffffu : 1u;
                                bullet.values[0] = angle;
                                bullet.values[1] = distance;
                                auto origin = math.store(math.add(math.constant(192.0), math.load(stage.reals[2])));
                                v = trig::cosine(stage.reals[0]);
                                auto partial = math.store(math.add(
                                    math.mul(math.mul(math.integer(bullet.counters[0]), math.load(stage.reals[1])),
                                             v),
                                    math.load(origin)));
                                auto argument =
                                    math.store(math.add(math.load(bullet.values[0]), math.load(stage.reals[10])));
                                v = trig::cosine(argument);
                                bullet.position.x = math.store(math.add(
                                    math.mul(math.add(math.load(bullet.values[1]), math.load(stage.reals[12])), v),
                                    math.load(partial)));
                                origin = math.store(math.add(math.constant(224.0), math.load(stage.reals[3])));
                                v = trig::sine(stage.reals[0]);
                                partial = math.store(math.add(
                                    math.mul(math.mul(math.integer(bullet.counters[0]), math.load(stage.reals[1])),
                                             v),
                                    math.load(origin)));
                                argument =
                                    math.store(math.add(math.load(bullet.values[0]), math.load(stage.reals[10])));
                                v = trig::sine(argument);
                                bullet.position.y = math.store(math.add(
                                    math.mul(math.add(math.load(bullet.values[1]), math.load(stage.reals[12])), v),
                                    math.load(partial)));
                                bullet.clearProtected = 1;
                            }
                        }
            }
        }
    }

    void thirdNonspell() {
        if (stage.frame == 1)
            move(90.0, 50.0);
        else if (stage.frame == 51) {
            actions.beginAttack(30, stage.bossHpMultiplier * 12000u);
            enemy().behavior = EnemyBehavior::SwallowThirdNonspell;
            stage.integers[0] = 10;
            stage.integers[1] = 60;
            stage.integers[2] = pick({{17, 15, 13, 12, 0, 0}});
            stage.reals[0] = fp::bits(1.1);
            effect(128, 128, 128);
        }
    }

    void biwa() {
        if (stage.frame == 1)
            move(140.0, 100.0);
        else if (stage.frame == 90) {
            stage.reals[1] = math.store(math.integer(pick({{160, 150, 140, 130, 0, 0}})));
            effectAt(EffectKind::Charge, math.store(math.sub(math.constant(192.0), math.load(stage.reals[1]))), 0,
                     255, 255, 255);
            effectAt(EffectKind::Charge, math.store(math.add(math.constant(192.0), math.load(stage.reals[1]))), 0,
                     255, 255, 255);
            enemy().animation = 3;
            enemy().animationTicks = 0;
            enemy().animationFrame = 0;
        } else if (stage.frame == 101) {
            actions.beginAttack(50, 26000, spells::Biwa(stage.difficulty));
            enemy().behavior = EnemyBehavior::Idle;
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(140.0);
            stage.integers[0] = pick({{160, 100, 80, 65, 0, 0}});
            stage.integers[1] = pick({{8, 10, 13, 13, 0, 0}});
            stage.integers[3] = 0;
        } else if (signedWord(stage.frame) >= 130) {
            if (signedRemainder(stage.frame, 5) == 0)
                for (unsigned side = 0; side < 2; ++side)
                    for (unsigned position = 0; position < 3; ++position) {
                        auto x = side ? math.add(math.constant(192.0), math.load(stage.reals[1]))
                                      : math.sub(math.constant(192.0), math.load(stage.reals[1]));
                        if (position == 0)
                            x = math.sub(x, math.constant(30.0));
                        else if (position == 2)
                            x = math.add(x, math.constant(30.0));
                        emit({{BulletKind::SolidRice, 2, {{255, 255, 255}}, 0, 255, 0},
                              math.store(x),
                              fp::bits(-8.0),
                              1,
                              0,
                              fp::bits(5.5),
                              fp::bits(angle::halfPi),
                              1,
                              LaunchPattern::Straight});
                    }
            if (signedRemainder(stage.frame, 20) == 0)
                stage.integers[2] = world.random.integer_bits(255, battlePrecision, true);
            if (stage.frame == 200) {
                stage.reals[0] = fp::bits(-260.0);
                for (unsigned side = 0; side < 2; ++side) {
                    const auto index =
                        allocate_projectile(projectiles, {BulletKind::ColossalOrb, 1, {{255, 100, 0}}, 2, 255, 0});
                    if (index == -1) continue;
                    auto& bullet = projectiles.bullets[static_cast<std::size_t>(index)];
                    bullet.behavior = ProjectileBehavior::Biwa;
                    bullet.values[0] = side ? 0 : fp::bits(-angle::halfPi);
                    bullet.values[1] = fp::bits(side ? 0.0143 : 0.01);
                    bullet.values[2] = fp::bits(-angle::halfPi);
                    bullet.values[3] = fp::bits(side ? 0.019 : 0.022);
                    bullet.values[4] = math.store(math.integer(pick({{144, 184, 224, 224, 0, 0}})));
                    bullet.values[5] = math.store(math.integer(pick({{80, 90, 100, 100, 0, 0}})));
                    bullet.position.x =
                        math.store(side ? math.add(math.constant(192.0), math.load(stage.reals[1]))
                                        : math.sub(math.constant(192.0), math.load(stage.reals[1])));
                    auto value = trig::sine(bullet.values[0]);
                    const auto partial = math.store(
                        math.add(math.mul(value, math.load(bullet.values[5])), math.load(bullet.values[4])));
                    value = trig::sine(bullet.values[2]);
                    bullet.position.y = math.store(
                        math.add(math.add(math.mul(value, math.load(bullet.values[5])), math.load(partial)),
                                 math.load(stage.reals[0])));
                    bullet.clearProtected = 1;
                }
            }
            stage.reals[0] = math.store(math.mul(math.load(stage.reals[0]), math.constant(0.995)));
            if (signedWord(stage.frame) > signedWord(stage.integers[0] + 40u)) {
                if (stage.integers[3] == 0 && signedRemainder(stage.frame, stage.integers[0]) == 0) {
                    stage.integers[3] = 1;
                    effect(255, 255, 255);
                } else if (signedRemainder(stage.frame, stage.integers[0]) == 40) {
                    const auto spacing = turnStep(stage.integers[1], battleBits);
                    emit({{BulletKind::Petal, 3, {{0, 0, 0}}, 0, 255, 1},
                          enemy().position.x,
                          enemy().position.y,
                          stage.integers[1],
                          spacing,
                          fp::bits(1.5),
                          0,
                          0,
                          LaunchPattern::RandomBend});
                }
            }
        }
    }

    void step() {
        switch (stage.phase<Stage3Attack>()) {
        case Stage3Attack::Entrance: entrance(); break;
        case Stage3Attack::FirstNonspell: firstNonspell(); break;
        case Stage3Attack::Dialogue: dialogue(); break;
        case Stage3Attack::SwallowForecast: swallowForecast(); break;
        case Stage3Attack::SecondNonspell: secondNonspell(); break;
        case Stage3Attack::Storm: storm(); break;
        case Stage3Attack::ThirdNonspell: thirdNonspell(); break;
        case Stage3Attack::Biwa: biwa(); break;
        case Stage3Attack::Defeat: defeat(6); break;
        case Stage3Attack::Clear: clearStage(); break;
        }
    }
};
}

void stepStage3Boss(BattleActions& actions) {
    Boss{actions}.step();
}
}
