#include "simulation/stages/stage5/Stage5Boss.hpp"
#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/TurnRate.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"

namespace kaikeidou::stages {
namespace {
constexpr PreciseMath m{battleBits};

void animateVortex(BackgroundState& background) {
    auto orbit = background.vortex();
    auto sine = trig::sine(orbit.turnPhase);
    orbit.angle = m.store(m.add(m.add(m.mul(sine, m.constant(0.003)), m.constant(0.004)), m.load(orbit.angle)));
    sine = trig::sine(orbit.pulsePhase);
    orbit.radiusPhase =
        m.store(m.add(m.add(m.mul(sine, m.constant(0.003)), m.constant(0.006)), m.load(orbit.radiusPhase)));
    sine = trig::sine(orbit.radiusPhase);
    orbit.radius = m.store(m.mul(sine, m.constant(60.0)));
    auto cosine = trig::cosine(orbit.angle);
    background.center.x = m.store(m.add(m.mul(cosine, m.load(orbit.radius)), m.constant(192.0)));
    sine = trig::sine(orbit.angle);
    background.center.y = m.store(m.add(m.mul(sine, m.load(orbit.radius)), m.constant(224.0)));
}

void openingWaves(BattleActions& actions) {
    auto& world = actions.world;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& enemies = world.enemies;
    auto& projectiles = world.projectiles;
    const auto& bg = world.background;
    const auto time = signedWord(stage.frame);
    const auto pick = [&](std::array<std::uint32_t, 6> values) { return selectRank(stage.difficulty, values); };
    if (stage.frame == 1)
        actions.output.playMusic(9);
    else if (stage.frame == 30) {
        for (unsigned i = 0; i < 3; ++i)
            if (auto* e = enemies.spawn(EnemyKind::Large, 5100, 1, EnemyBehavior::VortexTrio)) {
                e->position = {bg.center.x, bg.center.y};
                e->parameters.values[0] = fp::bits(i == 0 ? 40.0 : i == 1 ? 344.0 : 192.0);
                e->parameters.values[1] = fp::bits(i == 2 ? 70.0 : 150.0);
                e->parameters.counters[0] = i == 0 ? 255u : 0u;
                e->parameters.counters[1] = i == 2 ? 255u : 0u;
                e->parameters.counters[2] = i == 1 ? 255u : 0u;
                stage.integers[i] = enemies.indexOf(e);
            }
        stage.integers[3] = pick({{90, 80, 70, 60, 0, 0}});
        stage.integers[4] = pick({{180, 160, 140, 120, 0, 0}});
        stage.reals[0] = fp::bits(2.0);
        stage.reals[1] = fp::bits(0.94);
    } else if (time >= 31 && time <= 1999) {
        if (!enemies.slot(stage.integers[0]).active && !enemies.slot(stage.integers[1]).active &&
            !enemies.slot(stage.integers[2]).active) {
            stage.frame = 2000;
        }
    } else if (stage.frame == 2100)
        actions.output.startTitle();
    else if (stage.frame == 2400) {
        for (unsigned side = 0; side < 2; ++side)
            if (auto* e = enemies.spawn(EnemyKind::Cyan, 1600, 1, EnemyBehavior::VortexPair)) {
                e->position = {bg.center.x, bg.center.y};
                e->parameters.values[0] = 0;
                e->parameters.counters[0] = pick({{34, 32, 30, 28, 0, 0}});
                e->parameters.counters[1] = side ? 0xffffffffu : 1u;
            }
    } else if ((time >= 2700 && time <= 3100) || (time >= 3800 && time <= 4100)) {
        const auto kind = time <= 3100 ? EnemyKind::Blue : EnemyKind::Red;
        if (signedRemainder(stage.frame, 41) == 0)
            for (unsigned side = 0; side < 2; ++side)
                if (auto* e = enemies.spawn(kind, 100, 1, EnemyBehavior::VortexDrift)) {
                    e->position.x = m.store(side ? m.sub(m.load(bg.center.x), m.constant(30.0))
                                                 : m.add(m.load(bg.center.x), m.constant(30.0)));
                    e->position.y = bg.center.y;
                    e->parameters.values[0] = fp::bits(side ? -1.2 : 1.2);
                }
    } else if (stage.frame == 3500) {
        for (std::uint32_t i = 0; i < 10; ++i)
            if (auto* e =
                    enemies.spawn(EnemyKind::Orange, stage.difficulty * 50u + 360u, 1, EnemyBehavior::VortexRing)) {
                e->position = {bg.center.x, bg.center.y};
                auto angle =
                    m.store(m.add(m.mul(m.integer(i), m.constant(0.6283185307179601)), m.constant(-angle::halfPi)));
                const auto cosine = trig::cosine(angle);
                e->parameters.values[0] = m.store(m.mul(cosine, m.constant(0.4)));
                angle =
                    m.store(m.add(m.mul(m.integer(i), m.constant(0.6283185307179601)), m.constant(-angle::halfPi)));
                const auto sine = trig::sine(angle);
                e->parameters.values[1] = m.store(m.mul(sine, m.constant(0.4)));
                e->parameters.counters[0] = pick({{35, 33, 31, 29, 0, 0}});
            }
    } else if (time >= 4500 && time <= 4800) {
        if (signedRemainder(stage.frame, 50) == 0) {
            if (stage.frame == 4500) stage.integers[0] = 0;
            const auto dx = m.store(m.sub(m.load(player.position.x), m.load(bg.center.x))),
                       dy = m.store(m.sub(m.load(player.position.y), m.load(bg.center.y)));
            const auto base = m.store(trig::atan2(dy, dx));
            for (std::uint32_t i = 0; i < 5; ++i)
                if (auto* e = enemies.spawn(EnemyKind::Blue, stage.difficulty * 50u + 360u, 1,
                                            EnemyBehavior::VortexFan)) {
                    e->position = {bg.center.x, bg.center.y};
                    auto angle = m.store(m.add(m.mul(m.integer(i), m.constant(1.2566370614359201)), m.load(base)));
                    const auto cosine = trig::cosine(angle);
                    e->parameters.values[0] = m.store(m.mul(cosine, m.constant(1.1)));
                    angle = m.store(m.add(m.mul(m.integer(i), m.constant(1.2566370614359201)), m.load(base)));
                    const auto sine = trig::sine(angle);
                    e->parameters.values[1] = m.store(m.mul(sine, m.constant(1.1)));
                    e->parameters.counters[0] = pick({{66, 62, 58, 54, 0, 0}});
                    e->parameters.counters[1] =
                        static_cast<std::uint32_t>(signedRemainder(stage.integers[0], e->parameters.counters[0]));
                    stage.integers[0] += 11;
                }
        }
    } else if (stage.frame == 5000) {
        if (auto* e = enemies.spawn(EnemyKind::Large, 4000, 1, EnemyBehavior::VortexGuard)) {
            e->position = {bg.center.x, bg.center.y};
            const auto dx = m.store(m.sub(m.load(player.position.x), m.load(e->position.x))),
                       dy = m.store(m.sub(m.load(player.position.y), m.load(e->position.y)));
            const auto angle = trig::atan2(dy, dx);
            e->parameters.values[0] = m.store(m.add(angle, m.constant(angle::pi)));
            stage.integers[0] = enemies.indexOf(e);
        }
    } else if (time >= 5001 && time <= 8999) {
        if (!enemies.slot(stage.integers[0]).active) {
            stage.frame = 9000;
        }
    } else if (stage.frame == 9400)
        projectiles.clearBullets(BulletClear::All);
    else if (stage.frame == 9500) {
        stage.advancePart();
    }
}

void midboss(BattleActions& actions) {
    auto& world = actions.world;
    auto& stage = world.stage;
    auto& bg = world.background;
    auto boss = world.boss.attack.enemyIndex;
    const auto enemy = [&]() -> Enemy& { return world.enemies.slot(boss); };
    switch (stage.phase<Stage5Midboss>()) {
    case Stage5Midboss::Entrance:
        if (stage.frame == 1) {
            boss = actions.spawnBoss(BossId::Megumi);
            enemy().behavior = EnemyBehavior::FollowVortex;
            enemy().position.x = bg.center.x;
            enemy().position.y = bg.center.y;
            enemy().parameters.counters[0] = 0;
            world.boss.actor.opacity = 0;
        } else if (stage.frame == 200)
            actions.startDialogue(9);
        if (signedWord(world.boss.actor.opacity) <= 254) ++world.boss.actor.opacity;
        break;
    case Stage5Midboss::Nonspell:
        if (stage.frame == 1)
            actions.beginBossEffect();
        else if (stage.frame == 41) {
            const auto y = enemy().position.y, x = enemy().position.x;
            const auto color = packedColor(255, 255, 255);
            allocate_effect(world.effects, world.projectiles.sounds, {EffectKind::BossCharge, color, x, y});
            world.boss.actor.opacity = 255;
            enemy().animation = 3;
            enemy().animationTicks = 0;
            enemy().animationFrame = 0;
        } else if (stage.frame == 81) {
            actions.beginAttack(30, stage.bossHpMultiplier * 12000u);
            enemy().parameters.counters[0] = 1;
            enemy().parameters.counters[1] = selectRank<std::uint32_t>(stage.difficulty, {{22, 22, 14, 12, 0, 0}});
            enemy().parameters.counters[2] = selectRank<std::uint32_t>(stage.difficulty, {{28, 28, 20, 14, 0, 0}});
            enemy().parameters.values[0] = fp::bits(-angle::halfPi);
            enemy().parameters.values[1] = fp::bits(-angle::halfPi);
        }
        break;
    case Stage5Midboss::Chorus:
        if (stage.frame == 41) {
            const auto hp = selectRank<std::uint32_t>(stage.difficulty, {{16000, 18000, 18000, 18000, 0, 0}});
            actions.beginAttack(48, hp, spells::Chorus(stage.difficulty));
            enemy().behavior = EnemyBehavior::Chorus;
            enemy().parameters.counters[0] =
                selectRank<std::uint32_t>(stage.difficulty, {{220, 190, 160, 150, 0, 0}});
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = fp::bits(90.0);
            enemy().parameters.values[2] = selectRank<std::uint64_t>(
                stage.difficulty, {{fp::bits(-0.016), fp::bits(-0.017), fp::bits(-0.018), fp::bits(-0.019), 0, 0}});
            stage.integers[0] = selectRank<std::uint32_t>(stage.difficulty, {{1, 1, 1, 3, 0, 0}});
            stage.reals[0] = selectRank<std::uint64_t>(
                stage.difficulty, {{fp::bits(0.6), fp::bits(0.8), fp::bits(1.0), fp::bits(1.0), 0, 0}});
            stage.reals[1] = turnStep(stage.integers[0], battleBits);
            bg.spellTint = {fp::bits(1.0), fp::bits(0.2), fp::bits(0.2)};
        }
        break;
    case Stage5Midboss::Retreat:
        enemy().position.x = easeToward(enemy().position.x, bg.center.x, fp::bits(30.0), battleBits);
        enemy().position.y = easeToward(enemy().position.y, bg.center.y, fp::bits(30.0), battleBits);
        if (stage.frame == 1)
            world.boss.animation.entryState = 3;
        else if (stage.frame == 160)
            actions.retireBoss(BossExit::Retreat);
        else if (stage.frame == 220) {
            stage.advancePart();
        }
        if (signedWord(stage.frame) >= 2) {
            enemy().parameters.values[2] = m.store(m.sub(m.load(enemy().parameters.values[2]), m.constant(0.4)));
            enemy().parameters.values[3] = m.store(m.sub(m.load(enemy().parameters.values[3]), m.constant(0.4)));
            world.boss.actor.opacity -= 2;
        }
        break;
    default: break;
    }
}

void secondHalf(BattleWorld& world) {
    auto& stage = world.stage;
    auto& enemies = world.enemies;
    auto& projectiles = world.projectiles;
    const auto& bg = world.background;
    const auto time = signedWord(stage.frame);
    if (stage.frame == 1) {
        stage.reals[0] = fp::bits(-angle::halfPi);
        stage.reals[1] = selectRank<std::uint64_t>(
            stage.difficulty, {{fp::bits(2.0), fp::bits(2.3), fp::bits(2.6), fp::bits(3.0), 0, 0}});
        stage.reals[2] = fp::bits(-0.3);
        stage.integers[0] = 100;
        stage.integers[1] = 220;
        stage.integers[2] = selectRank<std::uint32_t>(stage.difficulty, {{50, 45, 40, 35, 0, 0}});
        stage.integers[3] = 80;
    } else if ((time >= 100 && time <= 800) || (time >= 1200 && time <= 1900)) {
        const bool first = time <= 800;
        if (signedRemainder(stage.frame, first ? 22u : 26u) == 0) {
            for (std::uint32_t i = 0; i < 3; ++i)
                if (auto* e =
                        enemies.spawn(first ? EnemyKind::Blue : EnemyKind::Green, stage.difficulty * 20u + 100, 1,
                                      first ? EnemyBehavior::VortexCross : EnemyBehavior::VortexSpray)) {
                    const auto angle =
                        m.store(m.add(m.mul(m.integer(i), m.constant(2.0943951023932)), m.load(stage.reals[0])));
                    const auto cosine = trig::cosine(angle);
                    e->position.x = m.store(m.add(m.mul(cosine, m.constant(32.0)), m.load(bg.center.x)));
                    const auto sine = trig::sine(angle);
                    e->position.y = m.store(m.add(m.mul(sine, m.constant(32.0)), m.load(bg.center.y)));
                    const auto xCosine = trig::cosine(angle);
                    e->parameters.values[0] = m.store(m.mul(xCosine, m.constant(1.9)));
                    const auto ySine = trig::sine(angle);
                    e->parameters.values[1] = m.store(m.mul(ySine, m.constant(1.9)));
                }
            stage.reals[0] = m.store(m.add(m.load(stage.reals[0]), m.constant(0.5)));
        }
    } else if (time >= 2300 && time <= 3200) {
        if (signedRemainder(stage.frame, 20) == 0) {
            if (auto* e =
                    enemies.spawn(EnemyKind::Red, stage.difficulty * 20u + 80, 2, EnemyBehavior::VortexSpiral)) {
                e->parameters.values[0] = stage.reals[2];
                e->parameters.values[1] = fp::bits(420.0);
                const auto cosine = trig::cosine(e->parameters.values[0]);
                e->position.x = m.store(m.add(m.mul(cosine, m.load(e->parameters.values[1])), m.load(bg.center.x)));
                const auto sine = trig::sine(e->parameters.values[0]);
                e->position.y = m.store(m.add(m.mul(sine, m.load(e->parameters.values[1])), m.load(bg.center.y)));
                e->age = stage.frame;
            }
            stage.reals[2] = m.store(m.sub(m.load(stage.reals[2]), m.constant(0.5)));
        }
    } else if (stage.frame == 3650)
        projectiles.clearBullets(BulletClear::All);
    else if (stage.frame == 3750) {
        stage.advancePart();
    }
}

}

void stepStage5(BattleActions& actions) {
    auto& world = actions.world;
    auto& stage = world.stage;
    if (stage.part < 3 || (stage.part == 3 && stage.phase<Stage5Attack>() == Stage5Attack::Entrance))
        animateVortex(world.background);
    switch (stage.section()) {
    case StagePart::FirstHalf: openingWaves(actions); break;
    case StagePart::Midboss: midboss(actions); break;
    case StagePart::SecondHalf: secondHalf(world); break;
    case StagePart::Boss: stepStage5Boss(actions); break;
    }
}
}
