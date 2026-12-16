#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"

namespace kaikeidou::stages::stage5::shots {

inline void opening(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto& background = world.background;
    const auto& frame = world.stage.frame;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    if (behavior == ProjectileBehavior::VortexTrio) {
        if (signedWord(b.age) < signedWord(b.counters[0])) {
            b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.values[0])));
            b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.values[1])));
            if (b.age == b.counters[0] - 1u) {
                b.values[0] = m.store(m.sub(m.load(b.position.x), m.load(background.center.x)));
                b.values[1] = m.store(m.sub(m.load(b.position.y), m.load(background.center.y)));
            }
        } else {
            b.position.x = m.store(m.add(m.load(background.center.x), m.load(b.values[0])));
            b.position.y = m.store(m.add(m.load(background.center.y), m.load(b.values[1])));
        }
        if (frame == b.counters[1]) projectiles.bullets[index].clear(BulletClear::All);
        return;
    }
    if (behavior == ProjectileBehavior::VortexPair) {
        if (b.age == 0) {
            b.values[0] = m.store(m.sub(m.load(b.position.x), m.load(background.center.x)));
            b.values[1] = m.store(m.sub(m.load(b.position.y), m.load(background.center.y)));
        } else {
            b.position.x = m.store(m.add(m.load(background.center.x), m.load(b.values[0])));
            b.position.y = m.store(m.add(m.load(background.center.y), m.load(b.values[1])));
        }
        if (frame == b.counters[1]) projectiles.bullets[index].clear(BulletClear::All);
        return;
    }
    if (behavior == ProjectileBehavior::VortexWave) {
        if (signedWord(b.age) < 0) return;
        auto sine = trig::sine(b.values[0]);
        b.angle = m.store(m.add(m.div(m.mul(m.mul(sine, m.constant(0.5)), m.load(b.speed)), m.constant(4.0)),
                                m.load(b.values[1])));
        b.values[0] =
            m.store(m.add(m.div(m.mul(m.constant(0.09), m.load(b.speed)), m.constant(4.0)), m.load(b.values[0])));
        auto cosine = trig::cosine(b.angle);
        b.position.x = m.store(m.add(m.mul(cosine, m.load(b.speed)), m.load(b.position.x)));
        sine = trig::sine(b.angle);
        b.position.y = m.store(m.add(m.mul(sine, m.load(b.speed)), m.load(b.position.y)));
        const auto x = fp::real(b.position.x), y = fp::real(b.position.y);
        if (x < -40. || y < -40. || x > 424. || y > 488.) b.phase = BulletPhase::Free;
        return;
    }
}

inline void midboss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& stage = world.stage;
    const auto& background = world.background;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    if (behavior == ProjectileBehavior::ChorusSpray) {
        b.position.x =
            m.store(m.add(m.add(m.mul(m.integer(b.age), m.load(b.values[0])), m.load(background.center.x)),
                          m.mul(m.sub(m.constant(192.0), m.load(background.center.x)), m.constant(0.01))));
        b.position.y =
            m.store(m.add(m.add(m.mul(m.integer(b.age), m.load(b.values[1])), m.load(background.center.y)),
                          m.mul(m.sub(m.constant(224.0), m.load(background.center.y)), m.constant(0.01))));
        const auto x = fp::real(b.position.x), y = fp::real(b.position.y);
        if (x < -80.0 || y < -80.0 || x > 464.0 || y > 528.0) b.phase = BulletPhase::Free;
        return;
    }
    if (fp::real(b.values[3]) > 0.) {
        const auto cosine = trig::cosine(b.values[2]);
        b.position.x = m.store(m.add(m.mul(cosine, m.load(b.values[3])), m.load(b.values[0])));
        const auto sine = trig::sine(b.values[2]);
        b.position.y = m.store(m.add(m.mul(sine, m.load(b.values[3])), m.load(b.values[1])));
        b.values[2] = m.store(m.add(m.load(b.values[2]), m.load(b.values[4])));
        b.values[3] = m.store(m.sub(m.load(b.values[3]), m.load(stage.reals[0])));
        if (fp::real(b.values[3]) < 0.) b.values[3] = 0;
        return;
    }
    if (signedWord(stage.difficulty) >= 2) {
        if (signedRemainder(b.age, 900) == signedWord(b.counters[0]))
            emit_projectiles(projectiles,
                             {{BulletKind::Petal, 2, {{b.counters[1], b.counters[2], b.counters[3]}}, 0, 255, 1},
                              b.values[0],
                              b.values[1],
                              stage.integers[0],
                              stage.reals[1],
                              fp::bits(1.4),
                              b.values[5],
                              1,
                              LaunchPattern::Straight},
                             player.position.x, player.position.y, stage, random, battlePrecision);
    } else if (stage.difficulty == 0 && b.age == 800)
        projectiles.bullets[index].clear(BulletClear::All);
}

inline void earlyBoss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto& enemies = world.enemies;
    const auto& phase = world.boss.attack;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];
    if (behavior == ProjectileBehavior::AimArrow) {
        const auto enemy = [&](std::uint32_t at) -> const Enemy& { return enemies.slot(at); };
        b.angle = stage.reals[0];
        const auto x_boss = phase.enemyIndex;
        const auto x_argument = m.store(m.add(m.load(stage.reals[0]), m.load(b.values[1])));
        const auto cosine = trig::cosine(x_argument);
        b.position.x = m.store(m.add(m.mul(cosine, m.load(b.values[0])), m.load(enemy(x_boss).position.x)));
        const auto y_boss = phase.enemyIndex;
        const auto y_argument = m.store(m.add(m.load(stage.reals[0]), m.load(b.values[1])));
        const auto sine = trig::sine(y_argument);
        b.position.y = m.store(m.add(m.mul(sine, m.load(b.values[0])), m.load(enemy(y_boss).position.y)));
        return;
    }
    if (behavior == ProjectileBehavior::AimRing) {
        const auto cosine = trig::cosine(stage.reals[0]);
        b.position.x = m.store(m.add(m.mul(cosine, m.load(stage.reals[1])), m.load(b.position.x)));
        const auto sine = trig::sine(stage.reals[0]);
        b.position.y = m.store(m.add(m.mul(sine, m.load(stage.reals[1])), m.load(b.position.y)));
        if (b.age == 420) b.phase = BulletPhase::Free;
        return;
    }
    const auto speed = [&](double scale, double base, double second_scale) {
        const auto first_sine = trig::sine(stage.reals[2]);
        const auto first = m.store(m.add(m.mul(first_sine, m.constant(scale)), m.constant(base)));
        const auto second_sine = trig::sine(stage.reals[3]);
        return m.store(m.add(m.mul(second_sine, m.constant(second_scale)), m.load(first)));
    };
    const auto emit = [&](BulletKind kind, std::int32_t group, std::array<std::uint32_t, 3> color,
                          std::uint64_t x, std::uint64_t y, std::uint64_t velocity, std::uint64_t angle) {
        emit_projectiles(
            projectiles,
            {{kind, group, color, 0, 255, 1}, x, y, 1, 0, velocity, angle, 1, LaunchPattern::Accelerating},
            player.position.x, player.position.y, stage, random, battlePrecision);
    };
    const auto phase_step = [&](double first, double second) {
        stage.reals[2] = m.store(m.add(m.load(stage.reals[2]), m.constant(first)));
        stage.reals[3] = m.store(m.add(m.load(stage.reals[3]), m.constant(second)));
    };
    if (behavior == ProjectileBehavior::WaterDanceHorizontal || behavior == ProjectileBehavior::WaterDanceStream) {
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.values[0])));
        const auto first_period = behavior == ProjectileBehavior::WaterDanceHorizontal ? 8u : b.counters[0];
        if (!signedRemainder(stage.frame, first_period)) {
            const auto velocity = speed(behavior == ProjectileBehavior::WaterDanceHorizontal ? 0.6 : 0.7,
                                        behavior == ProjectileBehavior::WaterDanceHorizontal ? 1.1 : 1.18,
                                        behavior == ProjectileBehavior::WaterDanceHorizontal ? 0.4 : 0.45);
            bool odd = false;
            if (behavior == ProjectileBehavior::WaterDanceStream) {
                odd = (b.counters[1] & 1u) != 0;
                b.counters[1] = b.counters[1] + 1;
            }
            emit(odd ? BulletKind::Pellet : BulletKind::Round, odd ? 2 : 1,
                 odd ? std::array<std::uint32_t, 3>{{0, 230, 230}} : std::array<std::uint32_t, 3>{{0, 255, 255}},
                 b.position.x, 0, velocity, fp::bits(angle::halfPi));
            phase_step(0.28, behavior == ProjectileBehavior::WaterDanceHorizontal ? 0.45 : 0.57);
        }
        if ((behavior == ProjectileBehavior::WaterDanceStream || stage.difficulty == 1) &&
            !signedRemainder(stage.frame,
                             behavior == ProjectileBehavior::WaterDanceHorizontal ? 10u : b.counters[2])) {
            emit(BulletKind::Bead, 3, {{255, 190, 64}}, b.position.x, 0, b.values[1], fp::bits(angle::halfPi));
            b.values[1] = m.store(m.add(m.load(b.values[1]), m.constant(0.037)));
        }
        const auto x = fp::real(b.position.x);
        if (x <= -25. || x >= 409.) b.phase = BulletPhase::Free;
        return;
    }
    const auto raw_side = b.counters[3];
    const auto side = raw_side < 3 ? raw_side : 3u;
    const bool horizontal = (side & 1u) == 0;
    auto& coordinate = horizontal ? b.position.x : b.position.y;
    coordinate = m.store(side < 2 ? m.add(m.load(coordinate), m.constant(horizontal ? 2.2 : 2.7))
                                  : m.sub(m.load(coordinate), m.constant(horizontal ? 2.2 : 2.7)));
    const auto angle = side == 0   ? fp::bits(angle::halfPi)
                       : side == 1 ? fp::bits(angle::pi)
                       : side == 2 ? fp::bits(-angle::halfPi)
                                   : 0;
    const auto x = [&]() { return horizontal ? b.position.x : side == 1 ? fp::bits(384.0) : 0; };
    const auto y = [&]() { return horizontal ? (side == 2 ? fp::bits(448.0) : 0) : b.position.y; };
    if (!signedRemainder(stage.frame, horizontal ? 6u : 5u)) {
        const auto velocity = speed(0.55, 1.02, 0.45);
        const bool odd = (b.counters[1] & 1u) != 0;
        b.counters[1] = b.counters[1] + 1;
        emit(odd ? BulletKind::Pellet : BulletKind::Round, odd ? 2 : 1,
             odd ? std::array<std::uint32_t, 3>{{0, 230, 230}} : std::array<std::uint32_t, 3>{{0, 255, 255}}, x(),
             y(), velocity, angle);
        phase_step(0.21, 0.52);
    }
    if (!signedRemainder(stage.frame, horizontal ? 8u : 7u)) {
        emit(BulletKind::Bead, 3, {{255, 190, 64}}, x(), y(), b.values[1], angle);
        b.values[1] = m.store(m.add(m.load(b.values[1]), m.constant(0.037)));
    }
    const auto v = fp::real(coordinate);
    if (side < 2 ? v >= (horizontal ? 409. : 473.) : v <= -25.) b.phase = BulletPhase::Free;
}

inline void finalBoss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];

    if (behavior == ProjectileBehavior::SeasonalWave) {
        const auto sine = trig::sine(b.values[0]);
        b.position.x = m.store(m.add(m.mul(sine, m.constant(64.0)), m.load(b.values[1])));
        b.position.y = m.store(m.add(m.load(b.position.y), m.constant(1.0)));
        b.values[0] = m.store(m.add(m.load(b.values[0]), m.constant(0.0195)));
        if (fp::real(b.position.y) >= 456.) b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::SeasonalDelay) {
        if (signedWord(b.age) >= signedWord(b.counters[1])) {
            b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
            b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
            if (fp::real(b.position.x) < -8. || fp::real(b.position.x) > 392. || fp::real(b.position.y) < -8. ||
                fp::real(b.position.y) > 456.)
                b.phase = BulletPhase::Free;
        } else if (signedWord(b.age) >= signedWord(b.counters[0])) {
            const auto factor =
                m.store(m.div(m.integer(b.age - b.counters[0]), m.integer(b.counters[1] - b.counters[0])));
            b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x), m.load(factor)), m.load(b.position.x)));
            b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y), m.load(factor)), m.load(b.position.y)));
        }
        return;
    }
    if (behavior == ProjectileBehavior::RisingRain) {
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
        b.velocity.x = m.store(m.mul(m.load(b.velocity.x), m.constant(0.99)));
        if (fp::real(b.position.y) < -8. || fp::real(b.position.y) > 456.) b.phase = BulletPhase::Free;
        return;
    }
}
}
