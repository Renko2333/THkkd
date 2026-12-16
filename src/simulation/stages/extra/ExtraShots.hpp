#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/Rules.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"

namespace kaikeidou::stages::extra::shots {
inline void opening(BattleWorld& world, std::uint32_t index) {
    auto& projectiles = world.projectiles;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    auto v = trig::cosine(b.angle);
    b.position.x = m.store(m.add(m.mul(v, m.load(b.speed)), m.load(b.position.x)));
    v = trig::sine(b.angle);
    b.position.y = m.store(m.add(m.mul(v, m.load(b.speed)), m.load(b.position.y)));
    b.speed = easeToward(b.speed, b.values[0], fp::bits(30.0), m.precision);
    const auto x = fp::real(b.position.x), y = fp::real(b.position.y);
    if (x < -8.0 || y < -8.0 || x > 392.0 || y > 456.0) b.phase = BulletPhase::Free;
}

inline void midboss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& shake = world.shake;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];

    if (behavior == ProjectileBehavior::HighTide || behavior == ProjectileBehavior::LowTide) {
        const bool left = b.counters[0] != 0;
        const auto wall = left ? 20.0 : 364.0;
        const auto comparison = compare(m.constant(wall), m.load(b.position.x));
        const bool bounce = left ? comparison >= 0 : comparison <= 0;
        if (!bounce) {
            const auto cosine = trig::cosine(b.values[0]);
            b.position.x = m.store(m.add(m.mul(cosine, m.load(b.speed)), m.load(b.position.x)));
            const auto sine = trig::sine(b.values[0]);
            b.position.y = m.store(m.add(m.mul(sine, m.load(b.speed)), m.load(b.position.y)));
            b.speed = m.store(m.add(m.load(b.speed), m.load(b.values[1])));
            return;
        }
        b.position.x = fp::bits(wall);
        b.counters[0] = left ? 0u : 1u;
        const auto dx = m.store(m.sub(m.constant(left ? 364.0 : 20.0), m.load(b.position.x)));
        const auto destination = random.real_number(
            fp::bits(behavior == ProjectileBehavior::HighTide ? 1200.0 : 1400.0), battlePrecision);
        const auto dy =
            m.store(m.sub(m.add(m.mul(destination, m.constant(0.1)), m.constant(-20.0)), m.load(b.position.y)));
        const auto angle = trig::atan2(dy, dx);
        b.values[0] = m.store(angle);
        b.speed = 0;
        if (behavior == ProjectileBehavior::HighTide)
            b.values[1] = m.store(m.add(m.load(b.values[1]), m.constant(0.016)));
        else if (compare(m.constant(2.3), m.load(b.values[1])) > 0)
            b.values[1] = m.store(m.add(m.load(b.values[1]), m.constant(0.2)));
        for (unsigned i = 0; i < (behavior == ProjectileBehavior::HighTide ? 26u : 32u); ++i) {
            const auto red = random.integer_bits(100, battlePrecision, true);
            const auto blue = red + random.integer_bits(35, battlePrecision, true) + 120u;
            const auto green = red + random.integer_bits(90, battlePrecision, true) + 30u;
            const auto slot =
                allocate_projectile(projectiles, {BulletKind::Pellet, 0, {{red, green, blue}}, 0, 255, 0});
            if (slot == -1) continue;
            auto& spawned = projectiles.bullets[slot];
            const auto direction1 =
                m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
            const auto radius =
                m.store(m.mul(random.real_number(fp::bits(4000.0), battlePrecision), m.constant(0.01)));
            const auto direction2 =
                m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
            const auto speed = m.store(m.add(
                m.mul(random.real_number(fp::bits(150.0), battlePrecision), m.constant(0.01)), m.constant(1.)));
            const auto xcos = trig::cosine(direction1);
            spawned.position.x = m.store(m.add(m.mul(xcos, m.load(radius)), m.load(b.position.x)));
            const auto ysin = trig::sine(direction1);
            spawned.position.y = m.store(m.add(m.mul(ysin, m.load(radius)), m.load(b.position.y)));
            spawned.behavior = ProjectileBehavior::HighTideFragment;
            spawned.speed = 0;
            const auto vx = trig::cosine(direction2);
            spawned.values[0] = m.store(m.mul(vx, m.load(speed)));
            const auto vy = trig::sine(direction2);
            spawned.values[1] = m.store(m.sub(m.mul(vy, m.load(speed)), m.constant(2.2)));
            spawned.values[2] = m.store(m.add(
                m.mul(random.real_number(fp::bits(100.0), battlePrecision), m.constant(0.001)), m.constant(0.1)));
            spawned.values[3] = fp::bits(0.98);
            spawned.values[4] = m.store(m.add(
                m.mul(random.real_number(fp::bits(100.0), battlePrecision), m.constant(0.001)), m.constant(0.95)));
        }
        if (shake.active == 0) set_effect_screen_shake(shake, 6, 12);
        return;
    }
    if (behavior == ProjectileBehavior::HighTideFragment) {
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.values[0])));
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.values[1])));
        b.values[1] = m.store(m.add(m.load(b.values[1]), m.load(b.values[2])));
        b.values[2] = m.store(m.mul(m.load(b.values[2]), m.load(b.values[3])));
        if (compare(m.load(stage.reals[0]), m.load(b.position.y)) < 0 &&
            compare(m.load(b.values[4]), m.load(b.values[1])) < 0) {
            b.values[0] = m.store(m.mul(m.load(b.values[0]), m.constant(0.92)));
            b.values[1] = m.store(m.mul(m.load(b.values[1]), m.constant(0.92)));
        }
        if (compare(m.constant(-8.0), m.load(b.position.x)) > 0 ||
            compare(m.constant(392.0), m.load(b.position.x)) < 0 ||
            compare(m.constant(456.0), m.load(b.position.y)) < 0)
            b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::SaltMill) {
        const auto dx = m.store(m.sub(m.load(player.position.x), m.load(b.position.x)));
        const auto dy = m.store(m.sub(m.load(player.position.y), m.load(b.position.y)));
        const auto angle = m.store(trig::atan2(dy, dx));
        const auto square = m.store(m.add(m.mul(m.load(dx), m.load(dx)), m.mul(m.load(dy), m.load(dy))));
        const auto distance = finite_square_root(square, m.precision);
        const auto speed = m.store(m.mul(distance, m.load(b.values[0])));
        const auto cosine = trig::cosine(angle);
        b.position.x = m.store(m.add(m.mul(cosine, m.load(speed)), m.load(b.position.x)));
        const auto sine = trig::sine(angle);
        b.position.y = m.store(m.add(m.mul(sine, m.load(speed)), m.load(b.position.y)));
        if (compare(m.constant(0.035), m.load(b.values[0])) > 0)
            b.values[0] = m.store(m.add(m.load(b.values[0]), m.constant(0.0001)));
        for (std::size_t i = 0; i < projectiles.bullets.size(); ++i) {
            const auto& other = projectiles.bullets[i];
            if (!other.flying() || other.kind != BulletKind::Pellet) continue;
            const auto x = m.store(m.sub(m.load(other.position.x), m.load(b.position.x)));
            const auto y = m.store(m.sub(m.load(other.position.y), m.load(b.position.y)));
            const auto s = m.store(m.add(m.mul(m.load(x), m.load(x)), m.mul(m.load(y), m.load(y))));
            if (compare(finite_square_root(s, m.precision), m.constant(96.0)) <= 0)
                projectiles.bullets[i].clear(BulletClear::All);
        }
        return;
    }
}

inline void secondHalf(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    auto& enemies = world.enemies;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    const auto c = [](double a) { return a; };
    const auto outside = [&]() {
        return fp::real(b.position.x) < c(-20.0) || fp::real(b.position.x) > c(404.0) ||
               fp::real(b.position.y) > c(468.0) || fp::real(b.position.y) < c(-20.0);
    };
    if (behavior == ProjectileBehavior::ExtraStream) {
        if (signedWord(b.age) <= 60) {
            b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.values[0])));
            b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.values[1])));
            b.values[0] = m.store(m.mul(m.load(b.values[0]), m.constant(0.95)));
            b.values[1] = m.store(m.mul(m.load(b.values[1]), m.constant(0.95)));
        } else {
            b.position.y = m.store(m.add(m.load(b.position.y), m.constant(2.5)));
            if (fp::real(b.position.y) > c(456.0)) b.phase = BulletPhase::Free;
        }
        return;
    }
    if (behavior == ProjectileBehavior::ExtraArc) {
        if (signedWord(b.age) >= 120) {
            b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.values[0])));
            b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.values[1])));
            if (outside()) b.phase = BulletPhase::Free;
        }
        return;
    }
    if (behavior == ProjectileBehavior::ExtraSpiral) {
        b.position.x = m.store(
            m.add(m.mul(m.sub(m.constant(1.0), m.load(b.values[0])), m.load(b.velocity.x)), m.load(b.position.x)));
        b.position.y = m.store(
            m.add(m.mul(m.sub(m.constant(1.0), m.load(b.values[0])), m.load(b.velocity.y)), m.load(b.position.y)));
        b.values[0] = m.store(m.mul(m.load(b.values[0]), m.constant(0.95)));
        if (b.age == 50) {
            const auto dx =
                m.store(m.sub(m.load(player.position.x), m.load(enemies.slot(stage.integers[0]).position.x)));
            const auto dy =
                m.store(m.sub(m.load(player.position.y), m.load(enemies.slot(stage.integers[0]).position.y)));
            const auto angle = m.store(trig::atan2(dy, dx));
            auto v = trig::cosine(angle);
            b.velocity.x = m.store(m.mul(v, m.constant(5.0)));
            v = trig::sine(angle);
            b.velocity.y = m.store(m.mul(v, m.constant(5.0)));
            b.angle = angle;
            b.values[0] = fp::bits(1.0);
            b.color = {255, 0, 0};
        }
        if (outside()) b.phase = BulletPhase::Free;
        return;
    }
    if (!enemies.slot(stage.integers[0]).active) {
        projectiles.bullets[index].clear(BulletClear::All);
        return;
    }
    if (signedWord(b.age) <= 59) {
        auto v = trig::cosine(b.values[4]);
        b.position.x = m.store(m.add(m.mul(m.sub(m.constant(200.0), m.load(b.values[2])), v), m.constant(192.0)));
        v = trig::sine(b.values[4]);
        b.position.y = m.store(m.add(m.mul(m.sub(m.constant(200.0), m.load(b.values[2])), v), m.load(b.values[3])));
        b.values[2] = m.store(m.mul(m.load(b.values[2]), m.constant(0.93)));
        return;
    }
    auto v = trig::cosine(b.values[4]);
    b.position.x = m.store(m.add(m.mul(v, m.constant(200.0)), m.constant(192.0)));
    v = trig::sine(b.values[4]);
    b.position.y = m.store(m.add(m.mul(v, m.constant(200.0)), m.load(b.values[3])));
    b.values[4] = m.store(m.add(m.load(b.values[4]), m.load(b.values[5])));
    b.values[5] = m.store(m.sub(m.load(b.values[5]), m.load(b.values[6])));
    b.values[6] = m.store(m.mul(m.load(b.values[6]), m.constant(0.9)));
    if (signedWord(b.age) >= 180 && signedRemainder(b.age, 20) == 0) {
        const auto dx = m.store(m.sub(m.load(player.position.x), m.load(b.position.x))),
                   dy = m.store(m.sub(m.load(player.position.y), m.load(b.position.y)));
        const auto angle = m.store(trig::atan2(dy, dx));
        const auto slot = allocate_enemy(enemies);
        if (slot != -1) {
            auto& e = enemies.enemies[slot];
            e.kind = b.counters[0];
            e.maxHp = stage.bossHpMultiplier * 100u;
            e.hp = e.maxHp;
            e.drops = 1;
            e.behavior = EnemyBehavior::ExtraTrajectory;
            e.position.x = b.position.x;
            e.position.y = b.position.y;
            v = trig::cosine(angle);
            e.parameters.values[0] = m.store(m.mul(v, m.constant(3.5)));
            v = trig::sine(angle);
            e.parameters.values[1] = m.store(m.mul(v, m.constant(3.5)));
            e.parameters.values[2] = fp::bits(1.0);
        }
        const auto y = b.position.y, x = b.position.x;
        const auto blue = b.counters[3], green = b.counters[2], red = b.counters[1];
        emit_projectiles(projectiles,
                         {{BulletKind::Petal, 0, {{red, green, blue}}, 0, 255, 1},
                          x,
                          y,
                          2,
                          fp::bits(angle::pi),
                          fp::bits(2.8),
                          0,
                          1,
                          LaunchPattern::Straight},
                         player, stage, random, battlePrecision);
    }
}

inline void openingNonspells(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto& stage = world.stage;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    if (behavior == ProjectileBehavior::OrbitAnchor) {
        b.angle = m.store(m.add(m.load(b.angle), m.load(b.values[1])));
        if (signedWord(b.age) <= 60)
            b.position.y = easeToward(b.position.y, fp::bits(20.0), fp::bits(15.0), m.precision);
        else if (signedWord(b.age) <= 120)
            b.position.x = easeToward(b.position.x, b.values[0], fp::bits(15.0), m.precision);
        else {
            b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
            if (fp::real(b.position.y) > fp::real(b.values[9])) b.phase = BulletPhase::Free;
        }
        return;
    }
    if (behavior == ProjectileBehavior::OrbitChild) {
        const auto anchor_index = b.counters[0];
        ProjectileLinks links(projectiles);
        auto& anchor = links[anchor_index];
        if (signedWord(b.age) >= 50 && !anchor.occupied()) {
            b.phase = BulletPhase::Free;
            return;
        }
        b.angle = m.store(m.add(m.load(anchor.angle), m.load(b.values[0])));
        auto value = trig::cosine(b.angle);
        b.position.x = m.store(m.add(m.mul(value, m.load(b.values[1])), m.load(anchor.position.x)));
        value = trig::sine(b.angle);
        b.position.y = m.store(m.add(m.mul(value, m.load(b.values[1])), m.load(anchor.position.y)));
        return;
    }
    if (behavior == ProjectileBehavior::OrbitLink) {
        const auto first = b.counters[0], second = b.counters[1];
        ProjectileLinks links(projectiles);
        const auto& a = links[first];
        const auto& c = links[second];
        if (signedWord(b.age) >= 50 && !a.occupied() && !c.occupied()) {
            b.phase = BulletPhase::Free;
            return;
        }
        b.position.x = m.store(m.add(m.mul(m.sub(m.load(c.position.x), m.load(a.position.x)), m.load(b.values[0])),
                                     m.load(a.position.x)));
        b.position.y = m.store(m.add(m.mul(m.sub(m.load(c.position.y), m.load(a.position.y)), m.load(b.values[0])),
                                     m.load(a.position.y)));
        return;
    }
    if (behavior == ProjectileBehavior::OrbitPivot) {
        b.angle = stage.reals[0];
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
        if (fp::real(b.position.y) > fp::real(b.values[9])) b.phase = BulletPhase::Free;
        return;
    }
}

inline void giftsAndAscension(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    auto& effects = world.effects;
    const auto& player = world.player;
    const auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    const auto c = [](double a) { return a; };
    if (behavior == ProjectileBehavior::SurpriseBurst) {
        b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x), m.load(b.values[0])), m.load(b.position.x)));
        b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y), m.load(b.values[0])), m.load(b.position.y)));
        b.values[0] = easeToward(b.values[0], fp::bits(0.2), fp::bits(30.0), m.precision);
        if (b.age == 350) projectiles.bullets[index].clear(BulletClear::RespectProtection);
        return;
    }
    if (behavior == ProjectileBehavior::SurpriseReturn) {
        b.position.x = easeToward(b.position.x, fp::bits(192.0), fp::bits(15.0), m.precision);
        b.position.y = easeToward(b.position.y, fp::bits(224.0), fp::bits(15.0), m.precision);
        const auto effect = [&](EffectKind kind) {
            const auto blue = 255u - stage.integers[4], green = 255u - stage.integers[3],
                       red = 255u - stage.integers[2];
            const auto color = packedColor(red, green, blue);
            allocate_effect(effects, projectiles.sounds, {kind, color, fp::bits(192.0), fp::bits(224.0)});
        };
        if (b.age == 60)
            effect(EffectKind::Charge);
        else if (b.age == 100) {
            effect(EffectKind::Flash);
            for (unsigned j = 0; j < 30; ++j) {
                for (unsigned slow = 0; slow < 2; ++slow) {
                    const auto angle =
                        m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
                    const auto v = m.mul(random.real_number(fp::bits(100.0), battlePrecision), m.constant(0.01));
                    const auto speed = m.store(m.add(v, slow ? m.constant(1.0) : m.constant(2.0)));
                    const auto blue = 255u - stage.integers[4], green = 255u - stage.integers[3],
                               red = 255u - stage.integers[2];
                    emit_projectiles(projectiles,
                                     {{BulletKind::Oval, 1, {{red, green, blue}}, 2, 255, 0},
                                      fp::bits(192.0),
                                      fp::bits(224.0),
                                      1,
                                      0,
                                      speed,
                                      angle,
                                      1,
                                      LaunchPattern::Straight},
                                     player, stage, random, battlePrecision);
                }
            }
        } else if (b.age == 101)
            projectiles.bullets[index].clear(BulletClear::All);
        return;
    }
    if (behavior == ProjectileBehavior::PandoraOrbit) {
        auto angle = m.store(m.add(m.load(stage.reals[2]), m.load(b.values[0])));
        auto v = trig::cosine(angle);
        b.position.x = m.store(m.add(m.mul(v, m.load(b.values[1])), m.load(stage.reals[0])));
        angle = m.store(m.add(m.load(stage.reals[2]), m.load(b.values[0])));
        v = trig::sine(angle);
        b.position.y = m.store(m.add(m.mul(v, m.load(b.values[1])), m.load(stage.reals[1])));
        return;
    }
    if (behavior == ProjectileBehavior::PandoraChild) {
        ProjectileLinks links(projectiles);
        for (auto axis : {&Position::x, &Position::y}) {
            const auto& start = links[stage.integers[b.counters[0]]];
            const auto& end = links[stage.integers[b.counters[1]]];
            b.position.*axis = m.store(
                m.add(m.mul(m.div(m.sub(m.load(end.position.*axis), m.load(start.position.*axis)), m.constant(5.0)),
                            m.integer(b.counters[2])),
                      m.load(start.position.*axis)));
        }
        return;
    }
    if (behavior == ProjectileBehavior::PandoraDrift) {
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.values[0])));
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.values[1])));
        if (signedWord(b.counters[0]) >= 0) {
            if (fp::real(b.position.x) < c(8.0) || fp::real(b.position.x) > c(376.0)) {
                b.values[0] = m.store(m.mul(m.load(b.values[0]), m.constant(-1.0)));
                b.counters[0] = b.counters[0] - 1;
            }
            if (fp::real(b.position.y) < c(8.0) || fp::real(b.position.y) > c(440.0)) {
                b.values[1] = m.store(m.mul(m.load(b.values[1]), m.constant(-1.0)));
                b.counters[0] = b.counters[0] - 1;
            }
        } else if (fp::real(b.position.y) > c(468.0) || fp::real(b.position.x) < c(-20.0) ||
                   fp::real(b.position.x) > c(404.0) || fp::real(b.position.y) < c(-20.0))
            b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::PandoraTurn) {
        b.values[0] = m.store(m.sub(m.load(b.values[0]), m.constant(0.07)));
        b.values[1] = m.store(m.add(m.load(b.values[1]), m.constant(0.03)));
        b.values[2] = m.store(m.add(m.load(b.values[2]), m.constant(0.013)));
        auto v = trig::sine(b.values[1]);
        const auto first = m.store(m.mul(v, m.constant(40.0)));
        v = trig::sine(b.values[2]);
        const auto radius = m.store(m.add(m.mul(v, m.constant(20.0)), m.load(first)));
        v = trig::cosine(b.values[0]);
        b.position.x = m.store(m.add(m.mul(v, m.load(radius)), m.load(stage.reals[0])));
        v = trig::sine(b.values[0]);
        b.position.y = m.store(m.add(m.mul(v, m.load(radius)), m.load(stage.reals[1])));
        return;
    }
    if (behavior == ProjectileBehavior::Projection) {
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
        b.velocity.x = m.store(m.mul(m.load(b.velocity.x), m.constant(0.96)));
        b.velocity.y = m.store(m.mul(m.load(b.velocity.y), m.constant(0.96)));
        if (b.age == 90) {
            if (!b.counters[2]) {
                projectiles.bullets[index].clear(BulletClear::All);
                return;
            }
            b.behavior = fp::real(b.values[0]) >= 0.
                             ? (fp::real(b.values[1]) >= 0. ? ProjectileBehavior::ProjectionDownRight
                                                            : ProjectileBehavior::ProjectionUpRight)
                             : (fp::real(b.values[1]) >= 0. ? ProjectileBehavior::ProjectionDownLeft
                                                            : ProjectileBehavior::ProjectionUpLeft);
            b.color[0] = 255;
            b.color[1] = 255;
            b.color[2] = 0;
            b.angle = m.store(m.add(m.load(b.angle), m.constant(angle::pi)));
        }
        return;
    }
    if (behavior == ProjectileBehavior::HigherSelf ||
        (behavior >= ProjectileBehavior::ProjectionUpLeft && behavior <= ProjectileBehavior::ProjectionDownRight)) {
        if (signedRemainder(b.age, b.counters[0]) != signedWord(b.counters[1])) return;
        b.position.x = m.store(m.add(
            m.load(b.position.x), m.load(behavior == ProjectileBehavior::HigherSelf ? b.velocity.x : b.values[0])));
        b.position.y = m.store(m.add(
            m.load(b.position.y), m.load(behavior == ProjectileBehavior::HigherSelf ? b.velocity.y : b.values[1])));
        bool outside = false;
        if (behavior == ProjectileBehavior::HigherSelf)
            outside = fp::real(b.position.x) < c(-32.0) || fp::real(b.position.y) < c(-32.0) ||
                      fp::real(b.position.x) > c(416.0) || fp::real(b.position.y) > c(480.0);
        else if (behavior == ProjectileBehavior::ProjectionUpLeft)
            outside = fp::real(b.position.x) < c(-32.0) || fp::real(b.position.y) < c(-32.0);
        else if (behavior == ProjectileBehavior::ProjectionDownLeft)
            outside = fp::real(b.position.x) < c(-32.0) || fp::real(b.position.y) > c(480.0);
        else if (behavior == ProjectileBehavior::ProjectionUpRight)
            outside = fp::real(b.position.x) > c(416.0) || fp::real(b.position.y) < c(-32.0);
        else
            outside = fp::real(b.position.x) > c(416.0) || fp::real(b.position.y) > c(480.0);
        if (outside) b.phase = BulletPhase::Free;
        return;
    }
}

inline void memory(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    auto& enemies = world.enemies;
    auto& effects = world.effects;
    auto& shake = world.shake;
    auto& player = world.player;
    auto& stage = world.stage;
    const auto& phase = world.boss.attack;
    auto& random = world.random;
    const PreciseMath m{battleBits};

    const auto c = [](double a) { return a; };
    const auto enemy = [&]() -> Enemy& { return enemies.slot(phase.enemyIndex); };
    auto& b = projectiles.bullets[index];
    if (behavior == ProjectileBehavior::AkashicRecord) {
        if (signedWord(b.age) <= 120) {
            b.position.x = easeToward(b.position.x, fp::bits(-20.0), fp::bits(40.0), m.precision);
            b.position.y = easeToward(b.position.y, fp::bits(50.0), fp::bits(40.0), m.precision);
            return;
        }
        if (signedWord(b.age) <= 200) {
            b.position.x = easeToward(b.position.x, fp::bits(-20.0), fp::bits(20.0), m.precision);
            b.position.y = easeToward(b.position.y, fp::bits(224.0), fp::bits(20.0), m.precision);
            if (b.age == 160) {
                const auto y = enemy().position.y, x = enemy().position.x;
                const auto color = packedColor(255, 255, 255);
                allocate_effect(effects, projectiles.sounds, {EffectKind::BossCharge, color, x, y});
            } else if (b.age == 200) {
                b.position.x = fp::bits(-20.0);
                b.position.y = fp::bits(224.0);
            }
            return;
        }
        enemy().position.x = m.store(m.sub(m.load(enemy().position.x), m.constant(0.0578)));
        enemy().position.y = m.store(m.add(m.load(enemy().position.y), m.constant(0.0228)));
        b.angle = m.store(m.add(m.load(b.angle), m.load(stage.reals[0])));
        const auto ring = [&](std::uint64_t radius, bool red) {
            for (std::uint32_t j = 0; j < 6; ++j) {
                const auto slot = allocate_projectile(
                    projectiles,
                    {BulletKind::Rice, 0, {{red ? 255u : 0u, red ? 0u : 255u, red ? 0u : 255u}}, 0, 255, 0});
                if (slot == -1) continue;
                auto& target = projectiles.bullets[slot];
                target.behavior = ProjectileBehavior::AkashicOrbit;
                target.values[0] = radius;
                auto angle =
                    m.sub(m.constant(-angle::halfPi),
                          m.mul(m.integer(j),
                                m.add(m.mul(m.sub(m.constant(211600.0), m.mul(m.load(radius), m.load(radius))),
                                            m.constant(3e-07)),
                                      m.constant(0.01))));
                target.values[1] = m.store(angle);
                auto trig = trig::cosine(target.values[1]);
                target.position.x = m.store(m.add(m.mul(trig, m.load(target.values[0])), m.constant(-20.0)));
                trig = trig::sine(target.values[1]);
                target.position.y = m.store(m.add(m.mul(trig, m.load(target.values[0])), m.constant(224.0)));
                target.angle = m.store(m.add(m.load(target.values[1]), m.constant(angle::halfPi)));
            }
        };
        if (!signedRemainder(b.age, 6)) {
            const auto radius =
                m.store(m.add(random.real_number(fp::bits(380.0), battlePrecision), m.constant(80.0)));
            ring(radius, false);
        }
        if (!signedRemainder(b.age, 36)) {
            const auto dx = m.sub(m.load(player.position.x), m.constant(-20.0)),
                       dy = m.sub(m.load(player.position.y), m.constant(224.0));
            auto radius = m.store(finite_square_root(m.store(m.add(m.mul(dx, dx), m.mul(dy, dy))), m.precision));
            if (fp::real(radius) < c(80.0))
                radius = m.store(m.add(random.real_number(fp::bits(380.0), battlePrecision), m.constant(80.0)));
            ring(radius, true);
        }
        return;
    }
    if (behavior == ProjectileBehavior::AkashicOrbit) {
        auto trig = trig::cosine(b.values[1]);
        b.position.x = m.store(m.add(m.mul(trig, m.load(b.values[0])), m.constant(-20.0)));
        trig = trig::sine(b.values[1]);
        b.position.y = m.store(m.add(m.mul(trig, m.load(b.values[0])), m.constant(224.0)));
        b.angle = m.store(m.add(m.load(b.values[1]), m.constant(angle::halfPi)));
        b.values[1] = m.store(m.add(m.load(b.values[1]), m.load(stage.reals[0])));
        if (fp::real(b.values[1]) > c(angle::halfPi)) b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::BroomStar) {
        const auto ellipse = [&]() {
            auto trig = trig::cosine(b.values[0]);
            auto a = m.store(m.mul(trig, m.load(stage.reals[0])));
            trig = trig::cosine(stage.reals[2]);
            auto left = m.store(m.mul(trig, m.load(a)));
            trig = trig::sine(b.values[0]);
            a = m.store(m.mul(trig, m.load(stage.reals[1])));
            trig = trig::sine(stage.reals[2]);
            b.position.x = m.store(m.add(m.sub(m.load(left), m.mul(trig, m.load(a))), m.load(stage.reals[3])));
            trig = trig::cosine(b.values[0]);
            a = m.store(m.mul(trig, m.load(stage.reals[0])));
            trig = trig::sine(stage.reals[2]);
            left = m.store(m.mul(trig, m.load(a)));
            trig = trig::sine(b.values[0]);
            a = m.store(m.mul(trig, m.load(stage.reals[1])));
            trig = trig::cosine(stage.reals[2]);
            b.position.y = m.store(m.add(m.add(m.mul(trig, m.load(a)), m.load(left)), m.load(stage.reals[4])));
        };
        if (signedWord(b.age) <= 200) {
            ellipse();
            b.values[0] = m.store(m.add(m.load(b.values[0]), m.load(b.values[1])));
            const auto dx = m.store(m.sub(m.load(b.position.x), m.load(enemy().position.x))),
                       dy = m.store(m.sub(m.load(b.position.y), m.load(enemy().position.y)));
            const auto angle = m.store(trig::atan2(dy, dx));
            const auto emit = [&](BulletKind kind, std::uint32_t red, std::uint32_t green, std::uint32_t blue,
                                  double speed, std::uint64_t direction) {
                const auto y = b.position.y, x = b.position.x;
                emit_projectiles(projectiles,
                                 {{kind, 0, {{red, green, blue}}, 0, 255, 1},
                                  x,
                                  y,
                                  1,
                                  0,
                                  fp::bits(speed),
                                  direction,
                                  1,
                                  LaunchPattern::Straight},
                                 player, stage, random, battlePrecision);
            };
            if (signedRemainder(b.age, 4) == 0) {
                constexpr double speeds[]{2.4, 3.0, 3.6, 4.2, 4.8};
                for (unsigned j = 0; j < 5; ++j)
                    emit(BulletKind::Oval, j * 32, j * 32, 255, speeds[j], angle);
            } else if (signedRemainder(b.age, 4) == 2) {
                constexpr double speeds[]{3.4, 4.1, 4.8, 5.5, 6.2};
                for (unsigned j = 0; j < 5; ++j)
                    emit(BulletKind::Oval, j * 32, j * 32, 255, speeds[j], angle);
            }
            if (!signedRemainder(b.age, 3))
                emit(BulletKind::Bead, 0, 255, 0, 2.0, m.store(m.add(m.load(angle), m.constant(angle::pi))));
            if (b.age == 200) {
                b.values[2] = b.position.x;
                b.values[3] = b.position.y;
            }
            return;
        }
        if (b.age == 201) {
            ellipse();
            const auto dx = m.store(m.sub(m.load(b.position.x), m.load(b.values[2]))),
                       dy = m.store(m.sub(m.load(b.position.y), m.load(b.values[3])));
            const auto angle = m.store(trig::atan2(dy, dx));
            auto trig = trig::cosine(angle);
            b.values[4] = m.store(m.mul(trig, m.constant(7.0)));
            trig = trig::sine(angle);
            b.values[5] = m.store(m.mul(trig, m.constant(7.0)));
        }
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.values[4])));
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.values[5])));
        if (fp::real(b.position.x) < c(-100.0) || fp::real(b.position.y) < c(-100.0) ||
            fp::real(b.position.x) > c(484.0) || fp::real(b.position.y) > c(548.0))
            b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::Rewind || behavior == ProjectileBehavior::RewindFragment) {
        if (signedWord(b.age) >= signedWord(b.counters[1])) {
            b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
            b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
            if (behavior == ProjectileBehavior::Rewind) {
                if (fp::real(b.position.y) >= c(428.0)) {
                    b.behavior = ProjectileBehavior::RewindBurst;
                    if (!shake.active) set_effect_screen_shake(shake, 4, 8);
                }
            } else if (fp::real(b.position.y) < c(-30.0))
                b.phase = BulletPhase::Free;
        } else if (signedWord(b.age) >= signedWord(b.counters[0])) {
            const auto scale =
                m.store(m.div(m.integer(b.age - b.counters[0]), m.integer(b.counters[1] - b.counters[0])));
            b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x), m.load(scale)), m.load(b.position.x)));
            b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y), m.load(scale)), m.load(b.position.y)));
        }
        return;
    }
    if (behavior == ProjectileBehavior::RewindBurst) {
        if (b.color[0] == 255) {
            for (std::uint32_t j = 0; j < 3000; ++j) {
                auto& other = projectiles.bullets[j];
                if (!other.flying() || other.kind != BulletKind::Pearl) continue;
                const auto dx = m.store(m.sub(m.load(other.position.x), m.load(b.position.x))),
                           dy = m.store(m.sub(m.load(other.position.y), m.load(b.position.y)));
                const auto distance = finite_square_root(
                    m.store(m.add(m.mul(m.load(dx), m.load(dx)), m.mul(m.load(dy), m.load(dy)))), m.precision);
                if (compare(distance, m.constant(80.0)) <= 0) b.color[0] = 254;
            }
            if ((fp::real(b.position.x) < c(-90.0) || fp::real(b.position.x) > c(474.0)) &&
                signedWord(b.age) >= 600)
                b.phase = BulletPhase::Free;
            return;
        }
        b.color[0] = b.color[0] - 4;
        if (signedWord(b.color[0]) > 3) return;
        for (unsigned j = 0; j < 5; ++j) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Oval, 0, {{0, 255, 0}}, 0, 255, 1});
            if (slot == -1) continue;
            auto& target = projectiles.bullets[slot];
            target.counters[0] = 0;
            target.counters[1] = 60;
            const auto angle =
                m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
            const auto radius = m.store(m.add(
                m.mul(random.real_number(fp::bits(200.0), battlePrecision), m.constant(0.1)), m.constant(40.0)));
            auto trig = trig::cosine(angle);
            target.position.x = m.store(m.add(m.mul(trig, m.load(radius)), m.load(b.position.x)));
            trig = trig::sine(angle);
            target.position.y = m.store(m.add(m.mul(trig, m.load(radius)), m.load(b.position.y)));
            auto velocity = b.velocity.x ^ fp::signMask;
            auto number = random.real_number(fp::bits(400.0), battlePrecision);
            target.velocity.x =
                m.store(m.mul(m.add(m.mul(number, m.constant(0.0012)), m.constant(0.2)), m.load(velocity)));
            velocity = b.velocity.y ^ fp::signMask;
            number = random.real_number(fp::bits(400.0), battlePrecision);
            target.velocity.y =
                m.store(m.mul(m.add(m.mul(number, m.constant(0.0012)), m.constant(0.2)), m.load(velocity)));
            target.angle = b.angle;
            target.behavior = ProjectileBehavior::RewindFragment;
        }
        projectiles.bullets[index].clear(BulletClear::All);
        return;
    }
}

inline void physicsAndDance(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    auto& enemies = world.enemies;
    auto& player = world.player;
    const auto& stage = world.stage;
    const auto& phase = world.boss.attack;
    auto& random = world.random;
    const PreciseMath m{battleBits};

    const auto c = [](double a) { return a; };
    auto& zero = projectiles.bubbles[0];
    auto& b = projectiles.bullets[index];
    if (behavior == ProjectileBehavior::ReverseOrbit) {
        b.angle =
            m.store(m.add(m.mul(m.integer(b.counters[0]), m.load(stage.reals[0])), m.constant(0.1963495408493625)));
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
        if (fp::real(b.position.y) > fp::real(b.values[9])) b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::NestedOrbit) {
        b.angle = m.store(m.add(m.mul(m.load(b.values[0]), m.load(b.values[2])), m.load(b.angle)));
        if (fp::real(b.values[2]) < 1.) b.values[2] = m.store(m.add(m.load(b.values[2]), m.constant(0.01)));
        const auto target = m.store(m.add(m.load(player.position.x), m.load(b.values[1])));
        b.position.x = easeToward(b.position.x, target, fp::bits(30.0), m.precision);
        return;
    }
    if (behavior == ProjectileBehavior::ChickenAndEgg) {
        const auto position = [&]() {
            auto angle = m.store(m.add(m.load(stage.reals[0]), m.load(b.values[0])));
            auto trig = trig::cosine(angle);
            b.position.x = m.store(m.add(m.mul(trig, m.load(b.values[2])), m.load(zero.position.x)));
            angle = m.store(m.add(m.load(stage.reals[0]), m.load(b.values[0])));
            trig = trig::sine(angle);
            b.position.y = m.store(m.add(m.mul(trig, m.load(b.values[2])), m.load(zero.position.y)));
        };
        if (b.counters[0] == 0) {
            b.values[2] = easeToward(b.values[2], stage.reals[2], fp::bits(15.0), m.precision);
            position();
            return;
        }
        if (b.counters[0] != 1) return;
        b.values[2] = easeToward(b.values[2], fp::bits(80.0), fp::bits(10.0), m.precision);
        if (fp::real(b.values[2]) <= c(150.0)) {
            b.values[2] = fp::bits(150.0);
            b.counters[0] = 0;
            const bool alternate = b.counters[1] != 0;
            for (unsigned j = 0; j < 6; ++j) {
                const auto direction =
                    m.store(m.add(m.add(m.load(stage.reals[0]), m.load(b.values[0])), m.constant(angle::pi)));
                auto angle = m.store(m.add(m.load(stage.reals[0]), m.load(b.values[0])));
                auto trig = trig::sine(angle);
                const auto y = m.store(m.add(m.mul(trig, m.constant(120.0)), m.load(zero.position.y)));
                angle = m.store(m.add(m.load(stage.reals[0]), m.load(b.values[0])));
                trig = trig::cosine(angle);
                const auto x = m.store(m.add(m.mul(trig, m.constant(120.0)), m.load(zero.position.x)));
                emit_projectiles(projectiles,
                                 {{BulletKind::Rice, 2, {{255, alternate ? 0u : 255u, 0}}, 0, 255, 1},
                                  x,
                                  y,
                                  alternate ? 7u : 8u,
                                  fp::bits(0.4),
                                  fp::bits(alternate ? 1.1 : 1.5),
                                  direction,
                                  1,
                                  LaunchPattern::Straight},
                                 player, stage, random, battlePrecision);
            }
            if (alternate) b.counters[1] = 0;
        }
        position();
        return;
    }
    if (behavior == ProjectileBehavior::EggHoming) {
        const auto dx = m.store(m.sub(m.load(zero.position.x), m.load(b.position.x))),
                   dy = m.store(m.sub(m.load(zero.position.y), m.load(b.position.y)));
        const auto angle = m.store(trig::atan2(dy, dx));
        const auto distance = finite_square_root(
            m.store(m.add(m.mul(m.load(dx), m.load(dx)), m.mul(m.load(dy), m.load(dy)))), m.precision);
        const auto speed = m.store(m.mul(distance, m.constant(0.01)));
        auto trig = trig::cosine(angle);
        b.position.x = m.store(m.add(m.mul(trig, m.load(speed)), m.load(b.position.x)));
        trig = trig::sine(angle);
        b.position.y = m.store(m.add(m.mul(trig, m.load(speed)), m.load(b.position.y)));
        return;
    }
    if (behavior == ProjectileBehavior::ParallelMaze || behavior == ProjectileBehavior::ParallelMazeReverse) {
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
        if (behavior == ProjectileBehavior::ParallelMaze) {
            if (fp::real(b.position.x) >= c(392.0))
                b.position.x = m.store(m.sub(m.load(b.position.x), m.constant(400.0)));
        } else if (fp::real(b.position.x) <= c(-8.0))
            b.position.x = m.store(m.add(m.load(b.position.x), m.constant(400.0)));
        if (fp::real(b.position.y) > c(464.0)) b.phase = BulletPhase::Free;
        b.contactDisabled = stage.integers[3] != b.counters[0];
        return;
    }
    if (behavior == ProjectileBehavior::GridBlack || behavior == ProjectileBehavior::GridWhite) {
        const bool ordinary = behavior == ProjectileBehavior::GridBlack
                                  ? b.gridCell() == 0xffffffffu
                                  : projectiles.bullets[index - 200u].gridCell() == 1;
        b.position.x = m.store(m.integer(b.counters[0] * 48u + (ordinary ? 24u : 0u - 2976u)));
        const auto& anchor = projectiles.bullets[1000];
        b.position.y =
            m.store(m.add(m.add(m.load(anchor.values[9]), m.constant(24.0)), m.integer(b.counters[1] * 48u)));
        return;
    }
    if (behavior == ProjectileBehavior::GravityOrbit || behavior == ProjectileBehavior::CosmicDance ||
        behavior == ProjectileBehavior::DanseDrift) {
        if (behavior == ProjectileBehavior::GravityOrbit)
            b.angle = m.store(m.add(m.load(stage.reals[0]), m.load(b.values[2])));
        auto enemy_index = phase.enemyIndex;
        auto angle = behavior == ProjectileBehavior::GravityOrbit
                         ? m.store(m.add(m.add(m.load(stage.reals[0]), m.load(b.values[2])), m.load(b.values[1])))
                         : b.values[0];
        auto trig = trig::cosine(angle);
        b.position.x =
            m.store(m.add(m.mul(trig, m.load(b.values[behavior == ProjectileBehavior::GravityOrbit ? 0 : 1])),
                          m.load(enemies.slot(enemy_index).position.x)));
        enemy_index = phase.enemyIndex;
        angle = behavior == ProjectileBehavior::GravityOrbit
                    ? m.store(m.add(m.add(m.load(stage.reals[0]), m.load(b.values[2])), m.load(b.values[1])))
                    : b.values[0];
        trig = trig::sine(angle);
        b.position.y =
            m.store(m.add(m.mul(trig, m.load(b.values[behavior == ProjectileBehavior::GravityOrbit ? 0 : 1])),
                          m.load(enemies.slot(enemy_index).position.y)));
        if (behavior == ProjectileBehavior::CosmicDance) {
            b.values[0] = m.store(m.add(m.load(b.values[0]), m.constant(0.0038)));
            b.values[1] = m.store(m.add(m.load(b.values[1]), m.constant(1.4)));
            if (fp::real(b.values[1]) > c(420.0)) b.phase = BulletPhase::Free;
        } else if (behavior == ProjectileBehavior::DanseDrift) {
            b.values[0] = m.store(m.sub(m.load(b.values[0]), m.constant(0.006)));
            b.values[1] = m.store(m.add(m.load(b.values[1]), m.constant(0.75)));
            if (fp::real(b.values[1]) > c(300.0)) b.phase = BulletPhase::Free;
        }
        return;
    }
    if (behavior == ProjectileBehavior::GravityDrift) {
        auto trig = trig::cosine(m.store(m.add(m.load(stage.reals[0]), m.load(b.values[0]))));
        b.position.x = m.store(m.add(m.mul(trig, m.load(stage.reals[1])), m.load(b.position.x)));
        trig = trig::sine(m.store(m.add(m.load(stage.reals[0]), m.load(b.values[0]))));
        b.position.y = m.store(m.add(m.mul(trig, m.load(stage.reals[1])), m.load(b.position.y)));
        if (b.age == 420) b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::DanseOrbit) {
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
        if (signedWord(b.age) <= 50) {
            b.velocity.x = m.store(m.mul(m.load(b.velocity.x), m.constant(0.97)));
            b.velocity.y = m.store(m.mul(m.load(b.velocity.y), m.constant(0.97)));
            return;
        }
        if (fp::real(b.velocity.y) >= 0.) {
            if (fp::real(b.position.y) > c(480.0)) b.phase = BulletPhase::Free;
        } else if (fp::real(b.position.y) < c(-32.0))
            b.phase = BulletPhase::Free;
        if (fp::real(b.velocity.x) >= 0.) {
            if (fp::real(b.position.x) > c(416.0)) b.phase = BulletPhase::Free;
        } else if (fp::real(b.position.x) < c(-32.0))
            b.phase = BulletPhase::Free;
        return;
    }
}

inline void spaceTimeLink(BattleWorld& world, std::uint32_t index) {
    auto& projectiles = world.projectiles;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    auto value = trig::cosine(b.values[0]);
    b.position.x = m.store(m.add(m.mul(value, m.load(b.values[1])), m.load(b.position.x)));
    value = trig::sine(b.values[0]);
    b.position.y = m.store(m.add(m.mul(value, m.load(b.values[1])), m.load(b.position.y)));
    const auto age = signedWord(b.age);
    if (age >= 30 && age <= 59) {
        b.values[0] = m.store(m.add(m.load(b.values[0]), m.load(b.values[2])));
        b.values[1] = m.store(m.mul(m.load(b.values[1]), m.constant(0.98)));
    }
    if (compare(m.constant(464.0), m.load(b.position.y)) < 0 ||
        compare(m.constant(-16.0), m.load(b.position.y)) > 0 ||
        compare(m.constant(400.0), m.load(b.position.x)) < 0 ||
        compare(m.constant(-16.0), m.load(b.position.x)) > 0)
        b.phase = BulletPhase::Free;
}

inline void spaceTime(BattleActions& actions, std::uint32_t index, ProjectileBehavior behavior) {
    auto& world = actions.world;
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    if (behavior == ProjectileBehavior::DialogueMarker) {
        if (b.counters[1] == 0) {
            b.position.x = easeToward(b.position.x, b.values[0], fp::bits(20.0), m.precision);
            b.position.y = easeToward(b.position.y, b.values[1], fp::bits(20.0), m.precision);
            return;
        }
        if (static_cast<std::uint32_t>(signedRemainder(b.age, 300)) == b.counters[0] * 100u + 90u) {
            b.values[0] = player.position.x;
            b.values[1] = player.position.y;
        }
        b.position.x = easeToward(b.position.x, b.values[0], fp::bits(80.0), m.precision);
        b.position.y = easeToward(b.position.y, b.values[1], fp::bits(80.0), m.precision);
        const auto y = colorInteger(m.load(b.position.y), true) + 16u;
        const auto x = colorInteger(m.load(b.position.x), true) + 32u;
        actions.output.drawCircle(x, y, 50, 0xeeeeee, 0);
        for (std::uint32_t i = 0; i < 3000; ++i) {
            auto& other = projectiles.bullets[i];
            if (!other.flying() || other.kind != BulletKind::Round) continue;
            const auto dx = m.store(m.sub(m.load(other.position.x), m.load(b.position.x)));
            const auto dy = m.store(m.sub(m.load(other.position.y), m.load(b.position.y)));
            const auto square = m.store(m.add(m.mul(m.load(dx), m.load(dx)), m.mul(m.load(dy), m.load(dy))));
            const auto distance = finite_square_root(square, m.precision);
            if (compare(distance, m.constant(50.0)) <= 0) {
                other.kind = BulletKind::Bead;
                other.blend = 0;
            }
        }
        return;
    }
    if (behavior == ProjectileBehavior::SpaceTimeFragment) {
        const auto prior = b.counters[0], limit = b.counters[1];
        b.counters[0] = prior + 1u;
        if (prior == limit) {
            b.counters[0] = 0;
            const auto next = random.integer_bits(60, battlePrecision, true);
            b.counters[1] = next + 180u;
            b.values[4] = fp::bits(100.0);
            const auto angle =
                m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
            const auto radius =
                m.store(m.mul(random.real_number(fp::bits(500.0), battlePrecision), m.constant(0.1)));
            auto value = trig::cosine(angle);
            b.values[5] = m.store(m.add(m.mul(value, m.load(radius)), m.load(player.position.x)));
            value = trig::sine(angle);
            b.values[6] = m.store(m.add(m.mul(value, m.load(radius)), m.load(player.position.y)));
        }
        b.position.x = easeToward(b.position.x, b.values[5], b.values[4], m.precision);
        b.position.y = easeToward(b.position.y, b.values[6], b.values[4], m.precision);
        b.values[4] = easeToward(b.values[4], fp::bits(40.0), fp::bits(200.0), m.precision);
        if (signedRemainder(b.age, 180) != 0) return;
        auto angle = m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
        for (unsigned i = 0; i < 16; ++i) {
            const auto slot =
                allocate_projectile(projectiles, {BulletKind::InsetPellet, 3, {{0, 0, 0}}, 0, 255, 0});
            if (slot != -1) {
                auto& child = projectiles.bullets[static_cast<std::uint32_t>(slot)];
                child.position.x = b.position.x;
                child.position.y = b.position.y;
                child.values[0] = angle;
                child.values[1] = fp::bits(1.3);
                child.values[2] = m.store(m.mul(m.integer(b.counters[2]), m.constant(0.024)));
                child.behavior = ProjectileBehavior::SpaceTimeLink;
            }
            angle = m.store(m.add(m.load(angle), m.constant(0.392699081698725)));
            b.counters[2] = 0u - b.counters[2];
        }
        return;
    }
}
}
