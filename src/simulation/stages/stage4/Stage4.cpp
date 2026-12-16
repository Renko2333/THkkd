#include "simulation/Systems.hpp"
#include "simulation/stages/StageScript.hpp"
#include "simulation/stages/stage4/Stage4Boss.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Angles.hpp"

namespace kaikeidou::stages {
namespace {
struct Waves final : StageScript {
    using StageScript::StageScript;
    void openingWaves() {
        using namespace binary_float;

        const auto trackedActive = [&]() {
            const auto index = stage.integers[0];
            return world.enemies.slot(index).active;
        };
        if (stage.frame == 1)
            actions.output.playMusic(7);
        else if (stage.frame == 30 || stage.frame == 200) {
            const bool right = stage.frame == 200;
            for (std::uint32_t i = 0; i < 12; ++i)
                if (auto* e = world.enemies.spawn(i % 3, 80, 1, EnemyBehavior::FourthStageFormation)) {
                    e->position.x = fp::bits(right ? 414.0 : -30.0);
                    e->position.y = fp::bits(right ? 150.0 : 80.0);
                    auto angle = math.mul(math.integer(i), math.constant(0.13));
                    e->parameters.values[0] = math.store(right ? math.sub(math.constant(-1.3), angle)
                                                               : math.add(angle, math.constant(1.3)));
                    e->parameters.values[1] =
                        math.store(math.add(math.mul(math.integer(i), math.constant(0.04)), math.constant(-0.07)));
                    auto turn = math.integer(i);
                    if (right) turn.negative = !turn.negative;
                    e->parameters.values[2] = math.store(math.mul(turn, math.constant(0.2)));
                }
            if (!right) {
                stage.integers[0] = pick({{38, 30, 25, 20, 0, 0}});
                stage.reals[0] = fp::bits(5.0);
                stage.reals[1] = fp::bits(0.9);
                stage.reals[2] = rankedBits({{fp::bits(1.4), fp::bits(2.0), fp::bits(2.2), fp::bits(2.4), 0, 0}});
            }
        } else if (stage.frame == 420)
            actions.output.startTitle();
        else if (stage.frame == 550) {
            for (std::uint32_t i = 0; i < 3; ++i)
                if (auto* e = world.enemies.spawn(5, 10000, 1, EnemyBehavior::OrbitGuard)) {
                    e->parameters.values[0] = fp::bits(192.0);
                    e->parameters.values[1] = fp::bits(-160.0);
                    e->parameters.values[2] = math.store(math.mul(math.integer(i), math.constant(2.0943951023932)));
                    e->parameters.values[3] = 0;
                    auto cosine = trig::cosine(e->parameters.values[2]);
                    auto a = e->parameters.values[3];
                    auto saved = math.store(cosine);
                    auto sine = trig::sine(a);
                    e->position.x =
                        math.store(math.add(math.mul(math.mul(sine, binary64(saved)), math.constant(128.0)),
                                            binary64(e->parameters.values[0])));
                    auto sine0 = trig::sine(e->parameters.values[2]);
                    a = e->parameters.values[3];
                    saved = math.store(sine0);
                    sine = trig::sine(a);
                    e->position.y =
                        math.store(math.add(math.mul(math.mul(sine, binary64(saved)), math.constant(128.0)),
                                            binary64(e->parameters.values[1])));
                    e->parameters.counters[0] = pick({{120, 100, 80, 60, 0, 0}});
                    e->age = 0;
                }
        } else if (static_cast<std::int32_t>(signedFrame()) >= 800 &&
                   static_cast<std::int32_t>(signedFrame()) <= 1100) {
            if (static_cast<std::int32_t>(signedFrame()) % 15 == 0) {
                if (auto* e = world.enemies.spawn(0, 80, 2, EnemyBehavior::SineDescent)) {
                    e->parameters.values[0] = fp::bits(-30.0);
                    e->parameters.values[1] = math.store(math.mul(math.integer(stage.frame), math.constant(0.3)));
                    e->parameters.values[2] = math.store(math.mul(math.integer(stage.frame), math.constant(0.1)));
                    auto sine = trig::sine(e->parameters.values[1]);
                    e->position.x =
                        math.store(math.add(math.mul(sine, math.constant(9.0)), binary64(e->parameters.values[0])));
                    e->position.y = math.store(math.integer(stage.integers[1]));
                }
                stage.integers[1] += 9;
            }
            if (stage.frame == 800) {
                stage.integers[0] = pick({{35, 25, 20, 16, 0, 0}});
                stage.integers[1] = 30;
                stage.reals[2] = rankedBits({{fp::bits(1.4), fp::bits(2.0), fp::bits(2.2), fp::bits(2.4), 0, 0}});
            }
        } else if (static_cast<std::int32_t>(signedFrame()) >= 1400 &&
                   static_cast<std::int32_t>(signedFrame()) <= 1600) {
            if (static_cast<std::int32_t>(signedFrame()) % 35 == 0)
                for (unsigned i = 0; i < 2; ++i)
                    if (auto* e = world.enemies.spawn(1, 130, 2, EnemyBehavior::StraightDescent)) {
                        e->position.x = fp::bits(i ? 222.0 : 40.0);
                        e->position.y = fp::bits(-30.0);
                    }
            if (stage.frame == 1400) {
                stage.integers[0] = pick({{120, 90, 40, 25, 0, 0}});
                stage.reals[0] = rankedBits({{fp::bits(1.3), fp::bits(1.8), fp::bits(2.2), fp::bits(2.4), 0, 0}});
            }
        } else if (static_cast<std::int32_t>(signedFrame()) >= 1900 &&
                   static_cast<std::int32_t>(signedFrame()) <= 2100) {
            if (static_cast<std::int32_t>(signedFrame()) % 35 == 0)
                for (unsigned i = 0; i < 2; ++i)
                    if (auto* e = world.enemies.spawn(1, 130, 2, EnemyBehavior::StraightDescent)) {
                        e->position.x = fp::bits(i ? 162.0 : 344.0);
                        e->position.y = fp::bits(-30.0);
                    }
        } else if (static_cast<std::int32_t>(signedFrame()) >= 2300 &&
                   static_cast<std::int32_t>(signedFrame()) <= 2500) {
            if (static_cast<std::int32_t>(signedFrame()) % 30 == 0)
                for (unsigned i = 0; i < 2; ++i)
                    if (auto* e = world.enemies.spawn(2, 80, 2, EnemyBehavior::DiagonalVolley)) {
                        e->position.x = fp::bits(i ? 414.0 : -30.0);
                        e->position.y = fp::bits(30.0);
                        e->parameters.values[0] = fp::bits(i ? -1.5 : 1.5);
                        e->parameters.values[1] = 0;
                        e->parameters.values[2] = fp::bits(0.01);
                        e->age = static_cast<std::uint32_t>(static_cast<std::int32_t>(signedFrame()) % 19);
                    }
            if (stage.frame == 2300) {
                stage.integers[0] = 4;
                stage.integers[1] = 26;
                stage.integers[2] = pick({{60, 50, 40, 30, 0, 0}});
                stage.reals[0] = rankedBits({{fp::bits(1.8), fp::bits(2.1), fp::bits(2.4), fp::bits(2.7), 0, 0}});
            }
        } else if (static_cast<std::int32_t>(signedFrame()) >= 2800 &&
                   static_cast<std::int32_t>(signedFrame()) <= 3400) {
            const auto r = static_cast<std::int32_t>(signedFrame()) % 78;
            if (r == 0 || r == 26 || r == 52)
                if (auto* e = world.enemies.spawn()) {
                    const auto kind = static_cast<std::uint32_t>(r / 26);
                    e->setup(kind, 99999999, 2, EnemyBehavior::SideGuard);
                    const auto rv = world.random.real_number(fp::bits(100.0), battlePrecision);
                    e->position.x = math.store(kind == 1 ? math.sub(math.constant(354.0), rv)
                                                         : math.add(rv, math.constant(kind == 0 ? 30.0 : 142.0)));
                    e->position.y = fp::bits(-30.0);
                    e->parameters.values[0] = kind == 2 ? 0 : fp::bits(kind == 0 ? -0.5 : 0.5);
                    e->parameters.values[1] = kind == 2 ? fp::bits(-0.5) : 0;
                    e->parameters.values[2] = fp::bits(kind == 0 ? 255.0 : 32.0);
                    e->parameters.values[3] = fp::bits(kind == 2 ? 255.0 : 32.0);
                    e->parameters.values[4] = fp::bits(kind == 1 ? 255.0 : 32.0);
                }
        } else if (stage.frame == 3700) {
            if (auto* e = world.enemies.spawn(5, 9000, 1, EnemyBehavior::DownwardGuard)) {
                e->position.x = fp::bits(192.0);
                e->position.y = fp::bits(-30.0);
                e->parameters.values[0] = 0;
                e->parameters.counters[0] = pick({{24, 18, 12, 8, 0, 0}});
                e->parameters.counters[1] = pick({{60, 40, 15, 10, 0, 0}});
                stage.integers[0] = world.enemies.indexOf(e);
            }
        } else if (static_cast<std::int32_t>(signedFrame()) >= 3701 &&
                   static_cast<std::int32_t>(signedFrame()) <= 5500) {
            if (!trackedActive()) {
                stage.frame = 5900;
            }
        } else if (stage.frame == 6000) {
            if (auto* e = world.enemies.spawn(5, 9000, 1, EnemyBehavior::CenterGuard)) {
                e->position.x = fp::bits(-30.0);
                e->position.y = fp::bits(50.0);
                e->parameters.counters[0] = pick({{35, 25, 15, 10, 0, 0}});
                e->parameters.values[0] = 0;
                stage.reals[0] =
                    rankedBits({{fp::bits(0.19), fp::bits(0.21), fp::bits(0.22), fp::bits(0.23), 0, 0}});
                stage.integers[0] = world.enemies.indexOf(e);
            }
        } else if (static_cast<std::int32_t>(signedFrame()) >= 6001 &&
                   static_cast<std::int32_t>(signedFrame()) <= 8500) {
            if (!trackedActive()) {
                stage.frame = 8800;
            }
        } else if (stage.frame == 9000)
            projectiles.clearBullets(BulletClear::All);
        else if (stage.frame == 9040) {
            stage.advancePart();
        }
    }

    void midboss() {
        auto boss = world.boss.attack.enemyIndex;
        const auto enemy = [&]() -> Enemy& { return world.enemies.slot(boss); };

        const auto change = [&](std::uint64_t& o, double c, bool subtract) {
            const auto a = math.load(o);
            o = math.store(subtract ? math.sub(a, math.constant(c)) : math.add(a, math.constant(c)));
        };
        const auto effect = [&](const std::uint32_t* color) {
            const auto y = enemy().position.y, x = enemy().position.x;
            const auto packed = packedColor(color[0], color[1], color[2]);
            allocate_effect(world.effects, projectiles.sounds, {12, packed, x, y});
        };
        switch (stage.phase<Stage4Midboss>()) {
        case Stage4Midboss::Entrance:
            if (stage.frame == 1) {
                stage.integers[0] = selectPilot<std::uint32_t>(stage.loadout.character, {{255, 64, 64}});
                stage.integers[1] = selectPilot<std::uint32_t>(stage.loadout.character, {{64, 64, 255}});
                stage.integers[2] = selectPilot<std::uint32_t>(stage.loadout.character, {{64, 255, 64}});
                stage.integers[10] = selectPilot<std::uint32_t>(stage.loadout.character, {{64, 64, 255}});
                stage.integers[11] = selectPilot<std::uint32_t>(stage.loadout.character, {{64, 255, 64}});
                stage.integers[12] = selectPilot<std::uint32_t>(stage.loadout.character, {{255, 64, 64}});
                stage.integers[20] = selectPilot<std::uint32_t>(stage.loadout.character, {{64, 255, 64}});
                stage.integers[21] = selectPilot<std::uint32_t>(stage.loadout.character, {{255, 64, 64}});
                stage.integers[22] = selectPilot<std::uint32_t>(stage.loadout.character, {{64, 64, 255}});
                boss = static_cast<std::uint32_t>(actions.spawnBoss(4));
                enemy().behavior = EnemyBehavior::ApproachPoint;
                enemy().position.x = fp::bits(192.0);
                enemy().position.y = fp::bits(488.0);
                enemy().parameters.values[0] = fp::bits(192.0);
                enemy().parameters.values[1] = fp::bits(80.0);
                enemy().parameters.values[2] = fp::bits(100.0);
                enemy().parameters.values[3] = fp::bits(100.0);
                world.boss.actor.opacity = 0;
            } else if (stage.frame == 190)
                actions.beginBossEffect();
            else if (stage.frame == 230) {
                stage.enter(Stage4Midboss::Nonspell);
            }
            if (signedWord(stage.frame) >= 2) {
                change(enemy().parameters.values[2], 0.4, true);
                change(enemy().parameters.values[3], 0.4, true);
                ++world.boss.actor.opacity;
            }
            break;
        case Stage4Midboss::Nonspell:
            if (stage.frame == 1)
                effect(stage.integers.data() + 10);
            else if (stage.frame == 21) {
                effect(stage.integers.data() + 20);
                enemy().animation = 3;
                enemy().animationTicks = 0;
                enemy().animationFrame = 0;
            } else if (stage.frame == 61) {
                actions.beginAttack(40, 12000);
                enemy().behavior = EnemyBehavior::FourthMidboss;
                enemy().parameters.values[0] = 0;
                enemy().parameters.values[1] = 0;
                enemy().parameters.counters[0] =
                    selectRank<std::uint32_t>(stage.difficulty, {{59, 69, 74, 79, 0, 0}});
                enemy().parameters.counters[1] = selectRank<std::uint32_t>(stage.difficulty, {{5, 5, 4, 3, 0, 0}});
                enemy().parameters.counters[2] = selectRank<std::uint32_t>(stage.difficulty, {{3, 2, 2, 2, 0, 0}});
                stage.integers[3] = 0;
            }
            if (signedWord(world.boss.actor.opacity) <= 254) ++world.boss.actor.opacity;
            break;
        case Stage4Midboss::Retreat:
            if (stage.frame == 1) {
                enemy().behavior = EnemyBehavior::ApproachPoint;
                enemy().parameters.values[0] = fp::bits(192.0);
                enemy().parameters.values[1] = 0;
                enemy().parameters.values[2] = fp::bits(100.0);
                enemy().parameters.values[3] = fp::bits(100.0);
                world.boss.actor.opacity = 255;
            } else if (stage.frame == 160)
                actions.retireBoss(2);
            else if (stage.frame == 220) {
                stage.advancePart();
            }
            if (signedWord(stage.frame) >= 2) {
                change(enemy().parameters.values[1], 6.5, false);
                change(enemy().parameters.values[2], 0.4, true);
                change(enemy().parameters.values[3], 0.4, true);
                --world.boss.actor.opacity;
            }
            break;
        default: break;
        }
    }

    void secondHalf() {
        const auto frame = signedWord(stage.frame);
        if (stage.frame == 50) {
            for (std::int32_t side = -1; side <= 1; side += 2)
                if (auto* e = world.enemies.spawn(5, 8000, 1, EnemyBehavior::RotatingVolley)) {
                    e->position.x = math.store(math.integer(static_cast<std::uint32_t>(side * 185 + 192)));
                    e->position.y = fp::bits(-30.0);
                    e->parameters.values[0] = math.store(math.add(
                        math.mul(math.integer(static_cast<std::uint32_t>(side)), math.constant(angle::halfPi)),
                        math.constant(angle::halfPi)));
                    e->parameters.counters[0] = pick({{150, 130, 110, 90, 0, 0}});
                    e->age = side == -1 ? 0 : pick({{75, 65, 55, 45, 0, 0}});
                }
        } else if (stage.frame == 200 || stage.frame == 400) {
            const bool first = stage.frame == 200;
            for (std::uint32_t i = 0; i < 12; ++i)
                if (auto* e = world.enemies.spawn(1, 160, first ? 1u : 2u, EnemyBehavior::BurstCycle)) {
                    e->position.x = fp::bits(first ? -30.0 : 414.0);
                    e->position.y = first ? 0 : fp::bits(30.0);
                    const auto offset = math.mul(math.integer(i), math.constant(0.13));
                    e->parameters.values[0] = math.store(first ? math.add(offset, math.constant(0.8))
                                                               : math.sub(math.constant(-0.8), offset));
                    e->parameters.values[1] =
                        math.store(math.add(math.mul(math.integer(i), math.constant(0.06)), math.constant(0.07)));
                    e->parameters.values[2] = math.store(
                        math.add(math.mul(math.integer(i), math.constant(first ? 0.2 : 0.11)), math.constant(0.5)));
                    e->parameters.counters[0] = pick({{150, 130, 110, 90, 0, 0}});
                    e->parameters.counters[1] = pick({{1u - i % 2, 1, 1, 1, 0, 0}});
                }
        } else if (frame >= 1000 && frame <= 1600) {
            if (stage.frame == 1000) {
                stage.reals[0] = fp::bits(0.12);
                stage.reals[1] = fp::bits(192.0);
            }
            if (frame % 40 == 0) {
                if (auto* e = world.enemies.spawn(0, 200, 2, EnemyBehavior::DivingWave)) {
                    e->position.x = stage.reals[1];
                    e->position.y = fp::bits(-20.0);
                    e->parameters.values[0] = fp::bits(5.0);
                    e->parameters.counters[0] = pick({{90, 85, 70, 60, 0, 0}});
                }
                stage.reals[1] = math.store(math.add(math.load(stage.reals[1]), math.constant(64.0)));
                if (fp::real(stage.reals[1]) > 352.0)
                    stage.reals[1] = math.store(math.sub(math.load(stage.reals[1]), math.constant(320.0)));
            }
        } else if (stage.frame == 1800) {
            stage.integers[3] = 60;
            stage.integers[4] = 90;
            for (std::int32_t side = -1; side <= 1; side += 2)
                if (auto* e = world.enemies.spawn(side == -1 ? 3u : 4u, 6000, 3, EnemyBehavior::SidePair)) {
                    e->position.x = fp::bits(192.0);
                    e->position.y = fp::bits(-30.0);
                    e->parameters.values[0] = fp::bits(-angle::halfPi);
                    e->parameters.values[1] =
                        math.store(math.mul(math.integer(static_cast<std::uint32_t>(side)), math.constant(0.02)));
                    e->parameters.counters[0] = pick({{44, 36, 28, 24, 0, 0}});
                    e->parameters.counters[1] = static_cast<std::uint32_t>(side);
                }
        } else if (stage.frame == 3500)
            projectiles.clearBullets(BulletClear::All);
        else if (stage.frame == 3540) {
            stage.advancePart();
        }
    }
};
}
void stepStage4(BattleActions& actions) {
    switch (actions.world.stage.section()) {
    case StagePart::FirstHalf: Waves{actions}.openingWaves(); break;
    case StagePart::Midboss: Waves{actions}.midboss(); break;
    case StagePart::SecondHalf: Waves{actions}.secondHalf(); break;
    case StagePart::Boss: stepStage4Boss(actions); break;
    }
}
}
