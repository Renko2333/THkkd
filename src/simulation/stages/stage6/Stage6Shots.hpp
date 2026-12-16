#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/TurnRate.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/stages/Selection.hpp"

namespace kaikeidou::stages::stage6::shots {

inline void opening(BattleWorld& world, std::uint32_t index) {
    auto& projectiles = world.projectiles;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];

    if (signedRemainder(b.age, b.counters[0]) <= signedWord(b.counters[1])) {
        const auto cosine = trig::cosine(b.values[2]);
        b.position.x = m.store(m.add(m.mul(cosine, m.load(b.values[3])), m.load(b.values[0])));
        const auto sine = trig::sine(b.values[2]);
        b.position.y = m.store(m.add(m.mul(sine, m.load(b.values[3])), m.load(b.values[1])));
        b.values[3] = m.store(m.add(m.load(b.values[3]), m.load(b.values[4])));
        if (signedRemainder(b.age, b.counters[0]) == signedWord(b.counters[1]))
            b.values[3] = m.store(m.add(m.load(b.values[3]), m.load(b.values[5])));
    }
    const auto x = fp::real(b.position.x), y = fp::real(b.position.y);
    if (x < -24. || y < -24. || x > 408. || y > 472.) b.phase = BulletPhase::Free;
}

inline void midboss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    auto& stage = world.stage;
    const PreciseMath m{battleBits};
    const auto real = [](std::uint64_t v) { return fp::real(v); };
    auto& b = projectiles.bullets[index];
    if (behavior == ProjectileBehavior::SirenFall) {
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.values[0])));
        if (real(b.position.y) > real(fp::bits(456.0))) b.phase = BulletPhase::Free;
        b.contactDisabled = stage.integers[3] != b.counters[0];
    } else if (behavior == ProjectileBehavior::SirenLine) {
        b.position.x = m.store(m.add(m.mul(m.integer(b.counters[1]), m.load(stage.reals[1])), m.load(b.values[2])));
        b.values[1] = m.store(m.add(m.load(b.values[1]), m.load(b.values[0])));
        b.position.y = m.store(m.add(m.mul(m.integer(b.counters[1]), m.load(stage.reals[0])), m.load(b.values[1])));
        if (real(b.values[1]) > real(fp::bits(506.0))) b.phase = BulletPhase::Free;
        b.contactDisabled = stage.integers[3] != b.counters[0];
    } else if (behavior == ProjectileBehavior::SirenOrbit) {
        const auto cosine = trig::cosine(m.store(m.add(m.load(stage.reals[0]), m.load(b.values[0]))));
        b.position.x = m.store(m.add(m.mul(cosine, m.load(b.values[1])), m.constant(192.0)));
        const auto sine = trig::sine(m.store(m.add(m.load(stage.reals[0]), m.load(b.values[0]))));
        b.position.y = m.store(m.add(m.mul(sine, m.load(b.values[1])), m.constant(224.0)));
        b.values[1] = m.store(m.add(m.load(b.values[1]), m.load(b.values[2])));
        if (real(b.values[1]) > real(fp::bits(310.0))) b.phase = BulletPhase::Free;
    }
}

inline void earlyBoss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    auto& b = projectiles.bullets[index];

    const auto selector = [&]() {
        return selectRank<std::uint64_t>(stage.difficulty,
                                         {{fp::bits(0.7), fp::bits(0.8), fp::bits(0.9), fp::bits(1.0), 0, 0}});
    };
    const auto random_shot = [&](bool green) {
        const auto position_angle =
            m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
        const auto direction =
            m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
        const auto radius = m.store(m.mul(random.real_number(fp::bits(4000.0), battlePrecision), m.constant(0.01)));
        const bool blue = !green && b.counters[0] == 1;
        const auto speed = stage.reals[0];
        const auto sine = trig::sine(position_angle);
        const auto y = m.store(m.add(m.mul(sine, m.load(radius)), m.load(b.position.y)));
        const auto cosine = trig::cosine(position_angle);
        const auto x = m.store(m.add(m.mul(cosine, m.load(radius)), m.load(b.position.x)));
        emit_projectiles(projectiles,
                         {{BulletKind::Pearl,
                           0,
                           {{green  ? 32u
                             : blue ? 32u
                                    : 255u,
                             green ? 255u : 32u, blue ? 255u : 32u}},
                           2,
                           255,
                           1},
                          x,
                          y,
                          1,
                          0,
                          speed,
                          direction,
                          1,
                          LaunchPattern::Ramp},
                         player, stage, random, battlePrecision);
    };
    if (behavior == ProjectileBehavior::BirthArc) {
        const auto cosine = trig::cosine(b.values[0]);
        b.position.x = m.store(m.add(m.mul(cosine, m.load(b.values[1])), m.load(b.position.x)));
        const auto sine = trig::sine(b.values[0]);
        b.position.y = m.store(m.add(m.mul(sine, m.load(b.values[1])), m.load(b.position.y)));
        b.values[0] = m.store(m.add(m.load(b.values[0]), m.load(b.values[2])));
        if (signedWord(b.age) <= 60) {
            b.values[1] = m.store(m.mul(m.load(b.values[1]), m.constant(0.97)));
            b.values[2] = m.store(m.mul(m.load(b.values[2]), m.constant(0.99)));
        } else {
            b.values[1] = easeToward(b.values[1], fp::bits(4.0), fp::bits(40.0), m.precision);
            b.values[2] = m.store(m.mul(m.load(b.values[2]), m.constant(0.99)));
        }
        if (signedRemainder(b.age, stage.integers[2]) == 0) random_shot(false);
        if (signedRemainder(b.age, stage.integers[4]) == 0) random_shot(false);
        if (fp::real(b.position.x) < -80. || fp::real(b.position.x) > 464. || fp::real(b.position.y) < -80. ||
            fp::real(b.position.y) > 528.)
            b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::Ribbon) {
        if (signedWord(b.age) <= 60) {
            const auto cosine = trig::cosine(b.values[4]);
            b.position.x = m.store(m.add(m.mul(cosine, m.load(b.values[0])), m.constant(192.0)));
            const auto sine = trig::sine(b.values[4]);
            b.position.y = m.store(m.add(m.mul(sine, m.load(b.values[0])), m.constant(224.0)));
            b.values[0] = easeToward(b.values[0], b.values[1], fp::bits(20.0), m.precision);
        } else {
            const auto cosine = trig::cosine(b.values[4]);
            b.position.x = m.store(m.add(m.mul(cosine, m.load(b.values[1])), m.constant(192.0)));
            const auto sine = trig::sine(b.values[4]);
            b.position.y = m.store(m.add(m.mul(sine, m.load(b.values[1])), m.constant(224.0)));
            b.values[4] = m.store(m.add(m.load(b.values[4]), m.load(b.values[2])));
            b.values[2] = easeToward(b.values[2], b.values[3], fp::bits(40.0), m.precision);
        }
        if (signedRemainder(b.age, stage.integers[2]) == 0) random_shot(false);
        if (signedRemainder(b.age, stage.integers[3]) == 0) random_shot(false);
        return;
    }
    if (behavior == ProjectileBehavior::Spiral) {
        if (signedWord(b.age) <= 59) {
            b.position.x = easeToward(b.position.x, b.values[0], fp::bits(20.0), m.precision);
            b.position.y = easeToward(b.position.y, b.values[1], fp::bits(20.0), m.precision);
            return;
        }
        if (signedRemainder(b.age, stage.integers[2]) == 0 || signedRemainder(b.age, stage.integers[3]) == 0) {
            const bool blue = b.counters[0] == 0;
            const auto angle = b.values[2], speed = b.values[4], y = b.position.y, x = b.position.x;
            emit_projectiles(projectiles,
                             {{BulletKind::Pearl, 0, {{blue ? 32u : 255u, 32, blue ? 255u : 32u}}, 2, 255, 1},
                              x,
                              y,
                              1,
                              0,
                              speed,
                              angle,
                              1,
                              LaunchPattern::DelayRamp},
                             player, stage, random, battlePrecision);
        }
        b.values[2] = m.store(m.add(m.load(b.values[2]), m.load(b.values[3])));
        if (b.age != 200) return;
        const auto offset = fp::bits(random.integer_bits(1, battlePrecision, true) ? 0.9 : -0.9);
        for (std::uint32_t i = 0; signedWord(i) <= signedWord(stage.integers[5]); ++i) {
            const auto angle =
                m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
            const bool blue = b.counters[0] == 0;
            const auto direction = m.store(m.add(m.load(angle), m.load(offset)));
            const auto selected = selector();
            const auto speed = m.store(m.mul(m.load(selected), m.load(stage.reals[0])));
            const auto sine = trig::sine(angle);
            const auto y = m.store(m.add(m.mul(sine, m.constant(40.0)), m.load(b.position.y)));
            const auto cosine = trig::cosine(angle);
            const auto x = m.store(m.add(m.mul(cosine, m.constant(40.0)), m.load(b.position.x)));
            emit_projectiles(projectiles,
                             {{BulletKind::Pearl, 0, {{blue ? 32u : 255u, 32, blue ? 255u : 32u}}, 2, 255, 1},
                              x,
                              y,
                              1,
                              0,
                              speed,
                              direction,
                              1,
                              LaunchPattern::Ramp},
                             player, stage, random, battlePrecision);
        }
        if (stage.difficulty == 2 || stage.difficulty == 3) {
            const bool third = stage.difficulty == 3;
            const bool blue = b.counters[0] == 0;
            const auto y = b.position.y, x = b.position.x;
            emit_projectiles(projectiles,
                             {{BulletKind::Round, 0, {{blue ? 0u : 255u, 0, blue ? 255u : 0u}}, 2, 255, 1},
                              x,
                              y,
                              third ? 13u : 5u,
                              fp::bits(third ? 0.4833219467061231 : 0.6981317007977333),
                              fp::bits(1.0),
                              0,
                              0,
                              LaunchPattern::Ramp},
                             player, stage, random, battlePrecision);
        }
        projectiles.bullets[index].clear(BulletClear::All);
        return;
    }
    if (behavior == ProjectileBehavior::DelayRamp) {
        if (signedWord(b.age) >= signedWord(b.counters[1])) {
            b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
            b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
        } else if (signedWord(b.age) >= signedWord(b.counters[0])) {
            if (b.age == b.counters[0]) {
                const auto x = selector();
                b.velocity.x = m.store(m.mul(m.load(x), m.load(b.velocity.x)));
                const auto y = selector();
                b.velocity.y = m.store(m.mul(m.load(y), m.load(b.velocity.y)));
            }
            const auto factor =
                m.store(m.div(m.integer(b.age - b.counters[0]), m.integer(b.counters[1] - b.counters[0])));
            b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x), m.load(factor)), m.load(b.position.x)));
            b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y), m.load(factor)), m.load(b.position.y)));
        } else {
            b.position.x = m.store(m.add(m.mul(m.load(b.velocity.x), m.load(b.values[0])), m.load(b.position.x)));
            b.position.y = m.store(m.add(m.mul(m.load(b.velocity.y), m.load(b.values[0])), m.load(b.position.y)));
            b.values[0] = m.store(m.mul(m.load(b.values[0]), m.load(stage.reals[1])));
        }
        if (fp::real(b.position.x) < -8. || fp::real(b.position.y) < -8. || fp::real(b.position.x) > 392. ||
            fp::real(b.position.y) > 456.)
            b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::OceanArc) {
        const auto x_angle = m.store(m.add(m.load(stage.reals[1]), m.load(b.values[1])));
        const auto cosine = trig::cosine(x_angle);
        b.position.x = m.store(m.add(m.mul(cosine, m.constant(140.0)), m.constant(192.0)));
        const auto base = m.add(m.load(stage.reals[1]), m.load(b.values[1]));
        const auto y_angle = m.store(m.add(base, base));
        const auto sine = trig::sine(y_angle);
        b.position.y = m.store(m.add(m.mul(sine, m.constant(80.0)), m.constant(130.0)));
        if (signedRemainder(b.age, stage.integers[2]) == 0) random_shot(false);
        if (signedRemainder(b.age, stage.integers[3]) == 0) random_shot(false);
        return;
    }
    if (behavior == ProjectileBehavior::OceanHoming) {
        const auto dx = m.store(m.sub(m.load(player.position.x), m.load(b.position.x))),
                   dy = m.store(m.sub(m.load(player.position.y), m.load(b.position.y)));
        const auto angle = m.store(trig::atan2(dy, dx));
        const auto distance2 = m.store(m.add(m.mul(m.load(dx), m.load(dx)), m.mul(m.load(dy), m.load(dy))));
        const auto root = finite_square_root(distance2, m.precision);
        const auto speed = m.store(m.mul(root, m.constant(0.007)));
        const auto cosine = trig::cosine(angle);
        b.position.x = m.store(m.add(m.mul(cosine, m.load(speed)), m.load(b.position.x)));
        const auto sine = trig::sine(angle);
        b.position.y = m.store(m.add(m.mul(sine, m.load(speed)), m.load(b.position.y)));
        if (stage.difficulty == 0) return;
        if (signedRemainder(b.age, stage.integers[2]) == 0) random_shot(true);
        if (signedRemainder(b.age, stage.integers[3]) == 0) random_shot(true);
        return;
    }
    if (behavior == ProjectileBehavior::BirthTarget) {
        b.position.x = easeToward(b.position.x, b.values[0], b.values[1], m.precision);
        if (compare(m.integer(b.age), m.load(b.values[2])) == 0) projectiles.bullets[index].clear(BulletClear::All);
        const auto absolute = magnitudeBits(m.store(m.sub(m.load(b.position.x), m.load(b.values[0]))));
        if (fp::real(absolute) <= 30.) b.color = {255, 0, 0};
        return;
    }
}

inline void finalBoss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto real = [](std::uint64_t v) { return fp::real(v); };
    auto& b = projectiles.bullets[index];
    if (behavior == ProjectileBehavior::TrenchStream) {
        b.position.y = easeAllowZero(b.position.y, b.values[0], b.values[1], m.precision);
        if (compare(m.integer(b.age), m.load(b.values[2])) == 0) projectiles.bullets[index].clear(BulletClear::All);
        const auto y = b.position.y;
        const auto difference = ((y >> 52) & 2047u) == 2047u ? y : m.store(m.sub(m.load(y), m.load(b.values[0])));
        const auto magnitude = magnitudePreservingNaN(difference);
        if (real(magnitude) <= real(fp::bits(30.0))) final_projectile_recolor(projectiles, index, 255, 0, 0);
        return;
    }
    if (behavior == ProjectileBehavior::Animal) {
        if (!signedRemainder(b.age, b.counters[0])) {
            const auto angle = b.values[1], speed = b.values[0], y = b.position.y, x = b.position.x;
            emit_projectiles(projectiles,
                             {{BulletKind::Pearl, 0, {{255, 0, 0}}, 2, 255, 1},
                              x,
                              y,
                              1,
                              0,
                              speed,
                              angle,
                              1,
                              LaunchPattern::Ramp},
                             player, stage, random, battlePrecision);
            b.values[1] = m.store(m.add(m.load(b.values[1]), m.constant(0.111)));
        }
        return;
    }
    if (behavior == ProjectileBehavior::Mineral) {
        const auto first = b.counters[0], second = b.counters[1];
        ProjectileLinks links(projectiles);
        auto& a = links[first];
        auto& z = links[second];
        b.position.x = m.store(m.add(m.mul(m.sub(m.load(z.position.x), m.load(a.position.x)), m.load(b.values[0])),
                                     m.load(a.position.x)));
        b.position.y = m.store(m.add(m.mul(m.sub(m.load(z.position.y), m.load(a.position.y)), m.load(b.values[0])),
                                     m.load(a.position.y)));
        const auto difference = z.opacity - a.opacity;
        const auto scaled = colorInteger(m.mul(m.integer(difference), m.load(b.values[0])));
        b.opacity = scaled + a.opacity;
        return;
    }
    if (behavior == ProjectileBehavior::PlantSeed) {
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
        if (real(b.position.x) > real(fp::bits(414.0)) || real(b.position.x) < real(fp::bits(-30.0)))
            b.phase = BulletPhase::Free;
        return;
    }
    if (behavior == ProjectileBehavior::PlantLeaf) {
        b.position.x = m.store(m.add(m.load(b.position.x), m.load(b.velocity.x)));
        b.position.y = m.store(m.add(m.load(b.position.y), m.load(b.velocity.y)));
        for (auto& other : projectiles.bullets) {
            if (!other.flying() || other.kind != BulletKind::Oval) continue;
            const auto dx = magnitudePreservingNaN(m.store(m.sub(m.load(b.position.x), m.load(other.position.x))));
            if (real(dx) > real(fp::bits(8.0))) continue;
            const auto dy = magnitudePreservingNaN(m.store(m.sub(m.load(b.position.y), m.load(other.position.y))));
            if (real(dy) > real(fp::bits(8.0))) continue;
            const auto speed = m.store(m.add(m.load(stage.reals[0]), m.constant(0.1)));
            const auto y = b.position.y, x = b.position.x;
            emit_projectiles(projectiles,
                             {{BulletKind::Pearl, 2, {{0, 255, 0}}, 2, 255, 1},
                              x,
                              y,
                              1,
                              0,
                              speed,
                              0,
                              0,
                              LaunchPattern::Straight},
                             player, stage, random, battlePrecision);
            projectiles.bullets[index].clear(BulletClear::All);
        }
        if (real(b.position.y) > real(fp::bits(480.0))) b.phase = BulletPhase::Free;
        return;
    }
}
}
