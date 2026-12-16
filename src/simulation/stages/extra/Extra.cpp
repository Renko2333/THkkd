#include "simulation/Systems.hpp"
#include "simulation/stages/StageScript.hpp"
#include "simulation/stages/extra/ExBossEarlyTimeline.hpp"
#include "simulation/stages/extra/ExBossLateTimeline.hpp"
#include "simulation/stages/extra/ExBossMiddleTimeline.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/Color.hpp"

namespace kaikeidou::stages {
namespace {
struct Waves final : StageScript {
    using StageScript::StageScript;
    void openingWaves() {
        const auto consume = [&](const std::array<unsigned, 5>& counts) {
            for (unsigned key = 0; key < 5; ++key)
                if (world.input.down(patternKeys[key]))
                    for (unsigned j = 0; j < counts[key]; ++j)
                        world.random.real_number(fp::bits(1.0), battlePrecision);
        };
        const auto curve = [&](Enemy& e, bool right, std::uint32_t items, std::uint32_t hp, std::uint32_t period) {
            e.setup(right ? 1u : 0u, hp, items, right ? 121u : 120u);
            e.position.x = fp::bits(right ? -30.0 : 414.0);
            e.position.y = fp::bits(10.0);
            e.parameters.values[0] = fp::bits(1.9);
            e.parameters.values[1] = fp::bits(-2.2);
            e.parameters.values[2] = fp::bits(-0.07);
            if (right) {
                e.parameters.values[3] = 0;
                e.parameters.values[4] = fp::bits(0.05);
                e.parameters.values[5] = fp::bits(4.084070449666741);
            }
            e.parameters.counters[0] = period;
        };
        const auto orbit = [&](bool second, unsigned group) {
            if (auto* e = world.enemies.spawn(second ? 2u : 0u, stage.bossHpMultiplier * 150u, 2, 122)) {
                e->parameters.values[0] = group == 0   ? fp::bits(angle::pi)
                                          : group == 1 ? fp::bits(4.7123889803847)
                                          : group == 2 ? 0
                                                       : fp::bits(angle::halfPi);
                e->parameters.values[1] = fp::bits(-0.015);
                e->parameters.values[2] =
                    fp::bits(group % 2 == 0 ? (second ? 250.0 : 290.0) : (second ? 220.0 : 260.0));
                e->parameters.values[3] = fp::bits(group == 1 ? 414.0 : group == 3 ? -30.0 : 192.0);
                e->parameters.values[4] = fp::bits(group == 0 ? -30.0 : group == 2 ? 478.0 : 224.0);
                e->parameters.counters[0] = truncateMagnitude(
                    math.store(math.div(math.constant(angle::pi), math.load(e->parameters.values[1]))));
                auto v = trig::cosine(e->parameters.values[0]);
                e->position.x = math.store(
                    math.add(math.mul(v, math.load(e->parameters.values[2])), math.load(e->parameters.values[3])));
                v = trig::sine(e->parameters.values[0]);
                e->position.y = math.store(
                    math.add(math.mul(v, math.load(e->parameters.values[2])), math.load(e->parameters.values[4])));
            }
        };
        if (stage.frame == 1)
            actions.output.playMusic(13);
        else if (stage.frame == 30) {
            for (unsigned j = 0; j < 3; ++j)
                if (auto* e = world.enemies.spawn(j ? 3u : 4u, 8500, 1, 118)) {
                    e->position.x = fp::bits(j == 0 ? 192.0 : j == 1 ? 404.0 : -20.0);
                    e->position.y = fp::bits(j ? 60.0 : -20.0);
                    e->velocity.x = fp::bits(j == 0 ? 192.0 : j == 1 ? 252.0 : 132.0);
                    e->velocity.y = fp::bits(j ? 140.0 : 100.0);
                    stage.integers[2 + j] = world.enemies.indexOf(e);
                }
        } else if (signedFrame() >= 31 && signedFrame() <= 1999) {
            if (!world.enemies.slot(stage.integers[2]).active || !world.enemies.slot(stage.integers[3]).active ||
                !world.enemies.slot(stage.integers[4]).active) {
                stage.frame = 2000;
                for (unsigned j = 2; j < 5; ++j)
                    world.enemies.slot(stage.integers[j]).hp = 0;
                actions.defeatEnemy(stage.integers[2]);
                actions.defeatEnemy(stage.integers[3]);
                actions.defeatEnemy(stage.integers[4]);
            }
            world.random.real_number(fp::bits(1.0), battlePrecision);
            consume({{1, 2, 3, 4, 5}});
        } else if (stage.frame == 2070) {
            actions.output.startTitle();
            stage.reals[0] = fp::bits(angle::halfPi);
        } else if (signedFrame() >= 2300 && signedFrame() <= 2700) {
            if (signedRemainder(stage.frame, 40) == 0) {
                for (unsigned j = 0; j < 2; ++j)
                    if (auto* e = world.enemies.spawn(j ? 4u : 3u, stage.bossHpMultiplier * 300u, 2, 119)) {
                        const auto c = trig::cosine(stage.reals[0]);
                        e->position.x = math.store(
                            math.add(math.mul(c, math.constant(80.0)), math.constant(j ? 112.0 : 272.0)));
                        e->position.y = fp::bits(-20.0);
                        e->parameters.values[0] = fp::bits(40.0);
                        e->parameters.values[1] = math.store(math.mul(
                            world.random.real_number(fp::bits(6283.0), battlePrecision), math.constant(0.001)));
                        e->parameters.values[2] = fp::bits(0.4);
                        if (world.random.integer_bits(1, battlePrecision, true))
                            e->parameters.values[2] =
                                math.store(math.mul(math.load(e->parameters.values[2]), math.constant(-1.0)));
                    }
                stage.reals[0] = math.store(math.add(math.load(stage.reals[0]), math.constant(0.98)));
            }
            consume({{2, 5, 4, 3, 1}});
            if (stage.frame == 2700) stage.frame = 3000;
        } else if (stage.frame == 3300 || stage.frame == 3660) {
            const bool right = stage.frame == 3660;
            stage.reals[0] = fp::bits(3.0);
            stage.reals[1] = fp::bits(0.92);
            if (auto* e = world.enemies.spawn())
                curve(*e, right, 8, stage.bossHpMultiplier * 2400u, right ? 4u : 24u);
        } else if (signedFrame() >= 4100 && signedFrame() <= 4400) {
            const auto rem = signedRemainder(stage.frame, 120);
            if (rem == 0 || rem == 60)
                if (auto* e = world.enemies.spawn())
                    curve(*e, rem == 60, 4, stage.bossHpMultiplier * 400u, rem == 60 ? 10u : 90u);
            if (stage.frame == 4400) stage.frame = 4600;
        } else if ((signedFrame() >= 5000 && signedFrame() <= 5200) ||
                   (signedFrame() >= 5500 && signedFrame() <= 5700) ||
                   (signedFrame() >= 6000 && signedFrame() <= 6200) ||
                   (signedFrame() >= 6500 && signedFrame() <= 6700)) {
            unsigned group = signedFrame() >= 6500   ? 3u
                             : signedFrame() >= 6000 ? 2u
                             : signedFrame() >= 5500 ? 1u
                                                     : 0u;
            const auto rem = signedRemainder(stage.frame, 50);
            if (rem == 0 || rem == 25) orbit(rem == 25, group);
            if (stage.frame == 5200 || stage.frame == 5700 || stage.frame == 6200 || stage.frame == 6700)
                stage.frame = stage.frame + 100u;
        } else if (stage.frame == 7050) {
            if (auto* e = world.enemies.spawn(5, stage.bossHpMultiplier * 5000u, 1, 123)) {
                e->position.x = fp::bits(224.0);
                e->position.y = fp::bits(-40.0);
                e->parameters.values[0] = 0;
                e->parameters.values[1] = 0;
            }
        } else if (signedFrame() >= 7200 && signedFrame() <= 7800) {
            const auto rem = signedRemainder(stage.frame, 40);
            if (rem == 0 || rem == 20)
                if (auto* e = world.enemies.spawn(rem == 20 ? 1u : 0u, stage.bossHpMultiplier * 100u, 1, 124)) {
                    e->position.x = fp::bits(rem == 20 ? -20.0 : 404.0);
                    e->position.y = 0;
                    e->parameters.values[0] = rem == 20 ? fp::bits(1.0) : fp::bits(-1.0);
                    e->parameters.values[1] = fp::bits(rem == 20 ? 0.06 : -0.06);
                }
        } else if (stage.frame == 8000)
            clear_projectiles(projectiles, 100);
        else if (stage.frame == 8100) {
            stage.advancePart();
        }
    }

    void midboss() {
        auto boss = world.boss.attack.enemyIndex;
        const auto enemy = [&]() -> Enemy& { return world.enemies.slot(boss); };

        const auto costume = [&](std::uint32_t value) {
            enemy().animation = value;
            enemy().animationTicks = 0;
            enemy().animationFrame = 0;
        };
        const auto target = [&](double y) {
            enemy().behavior = 17;
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = fp::bits(y);
            enemy().parameters.values[2] = fp::bits(40.0);
            enemy().parameters.values[3] = fp::bits(40.0);
        };
        const auto moveTarget = [&]() {
            enemy().parameters.values[0] = world.player.position.x;
            const auto ry = world.random.real_number(fp::bits(500.0), battlePrecision);
            enemy().parameters.values[1] =
                math.store(math.add(math.mul(ry, math.constant(0.1)), math.constant(70.0)));
            if (compare(math.constant(130.0), math.load(enemy().parameters.values[0])) > 0)
                enemy().parameters.values[0] = fp::bits(130.0);
            else if (compare(math.constant(254.0), math.load(enemy().parameters.values[0])) < 0)
                enemy().parameters.values[0] = fp::bits(254.0);
            const auto rx = world.random.real_number(fp::bits(60.0), battlePrecision);
            enemy().parameters.values[0] =
                math.store(math.add(math.add(rx, math.constant(-30.0)), math.load(enemy().parameters.values[0])));
        };
        switch (stage.phase<ExtraMidboss>()) {
        case ExtraMidboss::Entrance:
            if (stage.frame == 1) {
                boss = static_cast<std::uint32_t>(actions.spawnBoss(6));
                enemy().behavior = 14;
                enemy().position.x = fp::bits(192.0);
                enemy().position.y = fp::bits(-30.0);
                enemy().parameters.values[0] = fp::bits(192.0);
                enemy().parameters.values[1] = fp::bits(140.0);
            } else if (stage.frame == 10)
                actions.beginBossEffect();
            else if (stage.frame == 60) {
                stage.enter(ExtraMidboss::HighTide);
            }
            break;
        case ExtraMidboss::HighTide:
            if (stage.frame == 1)
                target(90.0);
            else if (stage.frame == 100) {
                actions.beginAttack(60, 27000, spells::HighTide);
            } else if (stage.frame == 160) {
                const auto color = packedColor(0, 0, 255);
                allocate_effect(world.effects, projectiles.sounds, {10, color, fp::bits(192.0), fp::bits(90.0)});
                costume(3);
            } else if (stage.frame == 200) {
                enemy().position.y = fp::bits(90.0);
                stage.reals[0] = fp::bits(328.0);
                const auto slot = allocate_projectile(projectiles, {18, 0, {{0, 0, 255}}, 2, 255, 1, 41});
                if (slot != -1) {
                    auto& b = projectiles.bullets[slot];
                    b.position.x = enemy().position.x;
                    b.position.y = enemy().position.y;
                    b.behavior = 109;
                    b.clearProtected = 1;
                    b.speed = 0;
                    const auto side = world.random.integer_bits(1, battlePrecision, true);
                    b.counters[0] = side;
                    b.values[0] = b.counters[0] ? fp::bits(angle::pi) : 0;
                    b.values[1] = fp::bits(0.1);
                }
                enemy().animation = 0;
            }
            if (signedWord(stage.frame) >= 200) {
                stage.reals[0] = math.store(math.sub(math.load(stage.reals[0]), math.constant(0.06)));
                if (signedRemainder(stage.frame, 300) == 199) moveTarget();
            }
            break;
        case ExtraMidboss::LowTide:
            if (stage.frame == 200) {
                target(110.0);
                actions.beginAttack(60, 8000, spells::LowTide);
            } else if (stage.frame == 260) {
                const auto y = enemy().position.y, x = enemy().position.x;
                const auto color = packedColor(255, 0, 0);
                allocate_effect(world.effects, projectiles.sounds, {12, color, x, y});
                costume(3);
            } else if (stage.frame == 300) {
                for (auto& b : projectiles.bullets)
                    if (b.kind == 18 && b.behavior == 25) {
                        b.behavior = 111;
                        b.values[1] = fp::bits(0.1);
                        break;
                    }
                stage.reals[0] = fp::bits(140.0);
                const auto slot = allocate_projectile(projectiles, {18, 0, {{255, 0, 0}}, 2, 255, 1, 41});
                if (slot != -1) {
                    auto& b = projectiles.bullets[slot];
                    b.position.x = enemy().position.x;
                    b.position.y = enemy().position.y;
                    b.behavior = 112;
                    b.clearProtected = 1;
                    b.values[0] = 0;
                }
                enemy().animation = 0;
            }
            if (signedWord(stage.frame) >= 300 && signedRemainder(stage.frame, 300) == 299) moveTarget();
            break;
        case ExtraMidboss::SaltMill:
            if (stage.frame == 200) {
                target(120.0);
                actions.beginAttack(60, 21000, spells::SaltMill);
                costume(3);
            } else if (stage.frame == 260) {
                stage.reals[0] = fp::bits(angle::halfPi);
                stage.reals[1] = 0;
                stage.integers[0] = 5;
                stage.integers[1] = 255;
                stage.integers[2] = 0;
                stage.integers[3] = 5;
                enemy().animation = 0;
            }
            if (signedWord(stage.frame) >= 260) {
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
                const auto emit = [&](bool second) {
                    auto speed =
                        math.add(math.mul(trig::sine(stage.reals[1]), math.constant(0.5)), math.constant(2.5));
                    if (second) speed = math.add(speed, speed);
                    const auto speed_bits = math.store(speed);
                    const auto x = math.store(math.add(math.mul(trig::cosine(stage.reals[0]), math.constant(192.0)),
                                                       math.constant(192.0)));
                    emit_projectiles(projectiles,
                                     {{second ? 2u : 4u,
                                       second ? 1 : 2,
                                       {{stage.integers[1], stage.integers[2], stage.integers[3]}},
                                       second ? 2u : 0u,
                                       255,
                                       0,
                                       41},
                                      x,
                                      fp::bits(second ? -35.0 : -8.0),
                                      1,
                                      0,
                                      speed_bits,
                                      fp::bits(angle::halfPi),
                                      1,
                                      0},
                                     world.player, stage, world.random, battlePrecision);
                };
                emit(false);
                if (signedRemainder(stage.frame, 68) == 0) emit(true);
                stage.reals[0] = math.store(math.add(math.load(stage.reals[0]), math.constant(0.12)));
                stage.reals[1] = math.store(math.add(math.load(stage.reals[1]), math.constant(0.033)));
                stage.reals[2] = math.store(math.add(math.load(stage.reals[2]), math.constant(0.188)));
            }
            break;
        case ExtraMidboss::Retreat:
            if (stage.frame == 32)
                actions.retireBoss(1);
            else if (stage.frame == 64) {
                stage.advancePart();
            }
            break;
        default: break;
        }
    }

    void secondHalf() {
        if (stage.frame == 100) {
            if (auto* e = world.enemies.spawn(5, stage.bossHpMultiplier * 3000u, 8, 125)) {
                e->position.x = fp::bits(-30.0);
                e->position.y = fp::bits(100.0);
                e->parameters.counters[0] = 0;
                e->parameters.values[0] = fp::bits(1.0);
            }
            stage.reals[0] = 0;
        } else if (signedFrame() >= 660 && signedFrame() <= 1200) {
            if (signedRemainder(stage.frame, 20) == 0) {
                if (auto* e = world.enemies.spawn(0, stage.bossHpMultiplier * 10u, 1, 126)) {
                    auto v = trig::cosine(stage.reals[0]);
                    e->position.x = math.store(math.add(math.mul(v, math.constant(30.0)), math.constant(434.0)));
                    e->position.y = fp::bits(432.0);
                    v = trig::sine(stage.reals[0]);
                    e->parameters.counters[0] =
                        truncateAt53(math.add(math.mul(v, math.constant(127.0)), math.constant(127.0)));
                }
                stage.reals[0] = math.store(math.add(math.load(stage.reals[0]), math.constant(0.5)));
            }
            if (stage.frame == 790)
                if (auto* e = world.enemies.spawn(4, stage.bossHpMultiplier * 2300u, 2, 127)) {
                    e->position.x = fp::bits(-30.0);
                    e->position.y = fp::bits(20.0);
                }
        } else if (stage.frame == 1400 || stage.frame == 1520 || stage.frame == 1640 || stage.frame == 1760) {
            if (auto* e = world.enemies.spawn(5, stage.bossHpMultiplier * 4000u, 1, 128)) {
                e->position.x = fp::bits(414.0);
                e->position.y = fp::bits(10.0);
                e->parameters.counters[3] = 0;
                if (stage.frame == 1400) {
                    e->parameters.counters[0] = 0;
                    e->parameters.counters[1] = 0;
                    e->parameters.counters[2] = 255;
                } else if (stage.frame == 1520) {
                    e->parameters.counters[0] = 0;
                    e->parameters.counters[1] = 255;
                    e->parameters.counters[2] = 0;
                } else if (stage.frame == 1640) {
                    e->parameters.counters[0] = 255;
                    e->parameters.counters[1] = 255;
                    e->parameters.counters[2] = 0;
                } else {
                    e->parameters.counters[0] = 255;
                    e->parameters.counters[1] = 0;
                    e->parameters.counters[2] = 0;
                }
            }
        } else if ((signedFrame() >= 1900 && signedFrame() <= 2300) ||
                   (signedFrame() >= 2400 && signedFrame() <= 2800)) {
            const bool right = signedFrame() >= 2400;
            if (signedRemainder(stage.frame, 8) == 0)
                if (auto* e = world.enemies.spawn(right ? 1u : 0u, stage.bossHpMultiplier * 80u, 1,
                                                  right ? 130u : 129u)) {
                    auto v =
                        math.mul(world.random.real_number(fp::bits(100.0), battlePrecision), math.constant(0.1));
                    e->position.x =
                        math.store(right ? math.sub(math.constant(414.0), v) : math.add(v, math.constant(-30.0)));
                    v = math.mul(world.random.real_number(fp::bits(300.0), battlePrecision), math.constant(0.1));
                    e->position.y = math.store(math.add(v, math.constant(right ? 70.0 : -20.0)));
                    e->parameters.values[0] = fp::bits(right ? -1.6 : 1.3);
                }
        } else if (signedFrame() >= 2900 && signedFrame() <= 3300) {
            if (signedRemainder(stage.frame, 8) == 0)
                if (auto* e = world.enemies.spawn(signedRemainder(stage.frame, 16) != 0 ? 1u : 0u,
                                                  stage.bossHpMultiplier * 100u, 1, 131)) {
                    auto v =
                        math.mul(world.random.real_number(fp::bits(500.0), battlePrecision), math.constant(0.1));
                    e->position.x = math.store(math.sub(math.add(v, math.constant(192.0)), math.constant(25.0)));
                    e->position.y = fp::bits(-20.0);
                    v = math.mul(world.random.real_number(fp::bits(30.0), battlePrecision), math.constant(0.01));
                    e->parameters.values[0] = math.store(math.add(v, math.constant(0.3)));
                    if (world.random.integer_bits(1, battlePrecision, true))
                        e->parameters.values[0] =
                            math.store(math.mul(math.load(e->parameters.values[0]), math.constant(-1.0)));
                }
        } else if (signedFrame() >= 3500 && signedFrame() <= 3900) {
            const auto rem = signedRemainder(stage.frame, 36);
            if (rem == 0 || rem == 18)
                if (auto* e = world.enemies.spawn(1, stage.bossHpMultiplier * 100u, 2, 132)) {
                    e->position.x = fp::bits(192.0);
                    e->position.y = fp::bits(-20.0);
                    e->parameters.values[0] = fp::bits(rem == 0 ? 3.4 : -3.4);
                    e->parameters.values[1] = fp::bits(rem == 0 ? -0.03 : 0.03);
                }
        } else if (stage.frame == 4000 || stage.frame == 5000) {
            const bool final = stage.frame == 5000;
            if (auto* e = world.enemies.spawn(5, stage.bossHpMultiplier * (final ? 10000u : 5000u), 1,
                                              final ? 134u : 133u)) {
                e->position.x = fp::bits(192.0);
                e->position.y = fp::bits(-30.0);
                e->parameters.values[0] = fp::bits(5.0);
                stage.integers[0] = world.enemies.indexOf(e);
            }
        } else if (signedFrame() >= 4001 && signedFrame() <= 4998) {
            if (!world.enemies.slot(stage.integers[0]).active) stage.frame = 4999;
        } else if (signedFrame() >= 5001 && signedFrame() <= 6999) {
            if (!world.enemies.slot(stage.integers[0]).active) stage.frame = 7000;
        } else if (stage.frame == 7050)
            clear_projectiles(projectiles, 100);
        else if (stage.frame == 7300) {
            stage.advancePart();
        }
    }
};
}

void stepExtra(BattleActions& actions) {
    auto& world = actions.world;
    auto& stage = world.stage;
    switch (stage.section()) {
    case StagePart::FirstHalf: Waves{actions}.openingWaves(); break;
    case StagePart::Midboss: Waves{actions}.midboss(); break;
    case StagePart::SecondHalf: Waves{actions}.secondHalf(); break;
    case StagePart::Boss: {
        const auto& input = world.input;
        auto& player = world.player;
        auto& random = world.random;

        if (stage.phase<ExtraAttack>() <= ExtraAttack::PhysicsBubble)
            ex_boss_early_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss.attack,
                                  world.boss.actor, world.boss.clock, stage.character, random, battlePrecision,
                                  actions, input);
        else if (stage.phase<ExtraAttack>() <= ExtraAttack::SeventhNonspell)
            ex_boss_middle_segment(stage, world.enemies, world.projectiles, world.effects, player,
                                   world.boss.attack, world.boss.actor, world.boss.clock, stage.character, random,
                                   battlePrecision, actions, world.ex_vectors);
        else
            ex_boss_late_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss.attack,
                                 world.boss.actor, world.boss.clock, stage.character, random, battlePrecision,
                                 actions, world.items, world.boss.animation, world.background, world.shake,
                                 world.ending, input);
        break;
    }
    }
}
}
