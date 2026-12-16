#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/Rules.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/TurnRate.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/stages/stage5/WaterDance.hpp"
#include <array>

namespace kaikeidou::stages::stage5::enemies {

struct SprayPoint {
    std::array<std::uint32_t, 3> color;
    double x, y;
};
inline constexpr std::array<SprayPoint, 52> spray{{
    {{{128, 128, 128}}, -2.0, 0.0},   {{{128, 128, 128}}, -2.0, 0.25},  {{{128, 128, 128}}, -2.0, -0.25},
    {{{128, 128, 128}}, -2.0, 0.5},   {{{128, 128, 128}}, -2.0, -0.5},  {{{128, 128, 128}}, -2.0, 0.75},
    {{{128, 128, 128}}, -2.0, -0.75}, {{{128, 128, 128}}, -2.0, 1.0},   {{{128, 128, 128}}, -2.0, -1.0},
    {{{128, 128, 128}}, -2.0, 1.25},  {{{128, 128, 128}}, -2.0, -1.25}, {{{128, 128, 128}}, 2.0, 0.0},
    {{{128, 128, 128}}, 2.0, 0.25},   {{{128, 128, 128}}, 2.0, -0.25},  {{{128, 128, 128}}, 2.0, 0.5},
    {{{128, 128, 128}}, 2.0, -0.5},   {{{128, 128, 128}}, 2.0, 0.75},   {{{128, 128, 128}}, 2.0, -0.75},
    {{{128, 128, 128}}, 2.0, 1.0},    {{{128, 128, 128}}, 2.0, -1.0},   {{{128, 128, 128}}, 2.0, 1.25},
    {{{128, 128, 128}}, 2.0, -1.25},  {{{0, 0, 255}}, 1.75, 1.25},      {{{0, 0, 255}}, 1.5, 1.25},
    {{{0, 0, 255}}, 1.25, 1.25},      {{{0, 0, 255}}, 1.0, 1.25},       {{{0, 0, 255}}, 0.75, 1.25},
    {{{0, 255, 0}}, 0.5, 1.25},       {{{0, 255, 0}}, 0.25, 1.25},      {{{0, 255, 0}}, 0.0, 1.25},
    {{{0, 255, 0}}, -0.25, 1.25},     {{{0, 255, 0}}, -0.5, 1.25},      {{{255, 0, 0}}, -0.75, 1.25},
    {{{255, 0, 0}}, -1.0, 1.25},      {{{255, 0, 0}}, -1.25, 1.25},     {{{255, 0, 0}}, -1.5, 1.25},
    {{{255, 0, 0}}, -1.75, 1.25},     {{{255, 0, 0}}, -1.75, -1.25},    {{{255, 0, 0}}, -1.5, -1.25},
    {{{255, 0, 0}}, -1.25, -1.25},    {{{255, 0, 0}}, -1.0, -1.25},     {{{255, 0, 0}}, -0.75, -1.25},
    {{{0, 255, 0}}, -0.5, -1.25},     {{{0, 255, 0}}, -0.25, -1.25},    {{{0, 255, 0}}, 0.0, -1.25},
    {{{0, 255, 0}}, 0.25, -1.25},     {{{0, 255, 0}}, 0.5, -1.25},      {{{0, 0, 255}}, 0.75, -1.25},
    {{{0, 0, 255}}, 1.0, -1.25},      {{{0, 0, 255}}, 1.25, -1.25},     {{{0, 0, 255}}, 1.5, -1.25},
    {{{0, 0, 255}}, 1.75, -1.25},
}};

inline void opening(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& stage = world.stage;
    const auto& background = world.background;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto c = [](double a) { return fp::bits(a); };
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto put = [&](std::uint64_t& o, binary_float::Number n) { o = m.store(n); };
    const auto age = [&]() { return signedWord(enemy.age); };
    const auto pick = [&](std::array<std::uint32_t, 6> v) {
        return selectRank<std::uint32_t>(stage.difficulty, v);
    };
    const auto real = [&](std::array<std::uint64_t, 6> v) {
        return selectRank<std::uint64_t>(stage.difficulty, v);
    };
    const auto emit = [&](std::uint32_t kind, std::array<std::uint32_t, 3> color, std::uint32_t blend,
                          std::uint32_t count, std::uint64_t spacing, std::uint64_t speed, std::uint64_t angle,
                          std::uint32_t absolute, LaunchPattern pattern, std::uint32_t delayed) {
        const auto y = enemy.position.y, x = enemy.position.x;
        emit_projectiles(
            projectiles,
            {{kind, 2, color, blend, 255, delayed, 41}, x, y, count, spacing, speed, angle, absolute, pattern},
            player, stage, random, battlePrecision);
    };
    const auto spawn69 = [&](std::uint32_t kind, std::array<std::uint32_t, 3> color, std::uint32_t last) {
        auto index = allocate_projectile(projectiles, {kind, 1, color, 0, 255, 1, 41});
        if (index != -1) {
            auto& b = projectiles.bullets[static_cast<std::size_t>(index)];
            b.position.x = enemy.position.x;
            b.position.y = enemy.position.y;
            b.behavior = ProjectileBehavior::VortexPair;
            b.counters[1] = enemy.age + last;
            b.clearProtected = 1;
        }
    };
    if (behavior == EnemyBehavior::VortexTrio) {
        if (age() >= 1900) {
            enemy.position.x = easeToward(enemy.position.x, background.reals[5], c(30.0), m.precision);
            enemy.position.y = easeToward(enemy.position.y, background.reals[6], c(30.0), m.precision);
            if (enemy.age == 1990) enemy.active = 0;
        } else if (age() >= 50) {
            if (signedRemainder(enemy.age, stage.integers[3]) == 0) {
                auto index = allocate_projectile(
                    projectiles,
                    {2,
                     1,
                     {{enemy.parameters.counters[0], enemy.parameters.counters[1], enemy.parameters.counters[2]}},
                     2,
                     255,
                     1,
                     41});
                if (index != -1) {
                    auto& b = projectiles.bullets[static_cast<std::size_t>(index)];
                    b.position.x = enemy.position.x;
                    b.position.y = enemy.position.y;
                    b.behavior = ProjectileBehavior::VortexTrio;
                    b.counters[0] = 180;
                    b.counters[1] = 2360;
                    b.values[0] = m.store(
                        m.div(m.sub(m.load(player.position.x), q(enemy.position.x)), m.integer(b.counters[0])));
                    b.values[1] = m.store(
                        m.div(m.sub(m.load(player.position.y), q(enemy.position.y)), m.integer(b.counters[0])));
                    b.clearProtected = 1;
                }
            }
            if (signedRemainder(enemy.age, stage.integers[4]) == 0 && signedWord(stage.difficulty) >= 1) {
                const auto spacing = real({{c(0.5), c(0.5), c(0.4), c(0.35), 0, 0}});
                const auto count = pick({{4, 4, 5, 7, 0, 0}});
                emit(10,
                     {{enemy.parameters.counters[0], enemy.parameters.counters[1], enemy.parameters.counters[2]}},
                     0, count, spacing, c(1.4), 0, 0, LaunchPattern::Accelerating, 1);
            }
        } else {
            enemy.position.x = easeToward(enemy.position.x, enemy.parameters.values[0], c(20.0), m.precision);
            enemy.position.y = easeToward(enemy.position.y, enemy.parameters.values[1], c(20.0), m.precision);
        }
        return;
    }
    if (behavior == EnemyBehavior::VortexPair) {
        auto sine = trig::sine(enemy.parameters.values[0]);
        put(enemy.position.x, m.add(m.mul(sine, m.constant(32.0)), m.load(background.reals[5])));
        put(enemy.position.y,
            m.add(m.mul(m.integer(enemy.parameters.counters[1]), m.constant(0.8)), q(enemy.position.y)));
        put(enemy.parameters.values[0], m.add(m.mul(m.integer(enemy.parameters.counters[1]), m.constant(0.035)),
                                              q(enemy.parameters.values[0])));
        const auto y = fp::real(enemy.position.y);
        if (y < -80. || y > 528.)
            enemy.active = 0;
        else if (signedRemainder(enemy.age, enemy.parameters.counters[0]) == 8)
            spawn69(1, {{0, 255, 0}}, 3250);
        return;
    }
    if (behavior == EnemyBehavior::VortexDrift) {
        put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
        put(enemy.position.y, m.sub(q(enemy.position.y), m.constant(1.3)));
        const auto x = fp::real(enemy.position.x);
        if (x < -20. || x > 404.) {
            enemy.active = 0;
            return;
        }
        if (enemy.age != 40 && (enemy.age != 100 || signedWord(stage.difficulty) < 1)) return;
        const auto speed = real({{c(2.7), c(2.7), c(3.15), c(3.6), 0, 0}});
        stage.reals[0] = c(random.integer_bits(1, battlePrecision, true) ? angle::halfPi : -angle::halfPi);
        const auto count = pick({{11, 11, 15, 19, 0, 0}});
        for (std::uint32_t i = 0; signedWord(i) <= signedWord(count); ++i) {
            stage.integers[0] = 0u - i;
            emit(15, {{128, 24, 8}}, 2, 1, 0, speed, 0, 0, LaunchPattern::VortexWave, 0);
        }
        stage.reals[0] = m.store(m.add(m.load(stage.reals[0]), m.constant(angle::pi)));
        for (std::uint32_t i = 0; signedWord(i) <= signedWord(count); ++i) {
            stage.integers[0] = 0u - i;
            emit(15, {{8, 24, 128}}, 2, 1, 0, speed, 0, 0, LaunchPattern::VortexWave, 0);
        }
        return;
    }
    if (behavior == EnemyBehavior::VortexRing || behavior == EnemyBehavior::VortexFan) {
        put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
        put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[1])));
        if (behavior == EnemyBehavior::VortexRing) {
            put(enemy.parameters.values[0], m.mul(q(enemy.parameters.values[0]), m.constant(1.005)));
            put(enemy.parameters.values[1], m.mul(q(enemy.parameters.values[1]), m.constant(1.005)));
        }
        const auto x = fp::real(enemy.position.x), y = fp::real(enemy.position.y);
        if (x < -80. || x > 464. || y < -80. || y > 528.)
            enemy.active = 0;
        else {
            const auto rem = signedRemainder(enemy.age, enemy.parameters.counters[0]);
            if (behavior == EnemyBehavior::VortexRing
                    ? rem == 0
                    : static_cast<std::uint32_t>(rem) == enemy.parameters.counters[1])
                spawn69(behavior == EnemyBehavior::VortexRing ? 1u : 0u,
                        behavior == EnemyBehavior::VortexRing ? std::array<std::uint32_t, 3>{{255, 0, 0}}
                                                              : std::array<std::uint32_t, 3>{{0, 0, 255}},
                        behavior == EnemyBehavior::VortexRing ? 4300u : 9000u);
        }
        return;
    }
    if (behavior == EnemyBehavior::VortexGuard) {
        enemy.position.x = background.reals[5];
        enemy.position.y = background.reals[6];
        if (stage.frame == 5540)
            enemy.active = 0;
        else if (signedRemainder(enemy.age, 2) == 0) {
            emit(9, {{255, 16, 16}}, 2, 1, 0, c(3.5),
                 m.store(m.sub(q(enemy.parameters.values[0]), m.constant(2.0943951023932))), 1,
                 LaunchPattern::Straight, 0);
            emit(9, {{16, 255, 16}}, 2, 1, 0, c(3.5), enemy.parameters.values[0], 1, LaunchPattern::Straight, 0);
            emit(9, {{16, 16, 255}}, 2, 1, 0, c(3.5),
                 m.store(m.add(q(enemy.parameters.values[0]), m.constant(2.0943951023932))), 1,
                 LaunchPattern::Straight, 0);
            put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(0.032)));
        }
        return;
    }
}

inline void midboss(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    auto& effects = world.effects;
    const auto& player = world.player;
    auto& stage = world.stage;
    const auto& background = world.background;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto put = [&](std::uint64_t& o, binary_float::Number v) { o = m.store(v); };
    if (behavior == EnemyBehavior::FollowVortex) {
        enemy.position.x = background.reals[5];
        enemy.position.y = background.reals[6];
        if (enemy.parameters.counters[0] != 1) return;
        if (!signedRemainder(enemy.age, 120))
            for (const auto& point : spray) {
                const auto index = allocate_projectile(projectiles, {1, 1, point.color, 0, 255, 1, 41});
                if (index >= 0) {
                    auto& b = projectiles.bullets[static_cast<std::size_t>(index)];
                    b.position.x = enemy.position.x;
                    b.position.y = enemy.position.y;
                    b.behavior = ProjectileBehavior::ChorusSpray;
                    b.values[0] = fp::bits(point.x);
                    b.values[1] = fp::bits(point.y);
                }
            }
        if (signedWord(stage.difficulty) >= 1) {
            if (!signedRemainder(enemy.age, enemy.parameters.counters[1]))
                emit_projectiles(projectiles,
                                 {{0, 2, {{0, 0, 0}}, 0, 255, 1, 41},
                                  enemy.position.x,
                                  enemy.position.y,
                                  5,
                                  fp::bits(1.2566370614359201),
                                  fp::bits(1.2),
                                  enemy.parameters.values[0],
                                  1,
                                  LaunchPattern::Straight},
                                 player.position.x, player.position.y, stage, random, battlePrecision);
            if (!signedRemainder(enemy.age, enemy.parameters.counters[2]))
                emit_projectiles(projectiles,
                                 {{0, 2, {{200, 200, 200}}, 0, 255, 1, 41},
                                  enemy.position.x,
                                  enemy.position.y,
                                  5,
                                  fp::bits(1.2566370614359201),
                                  fp::bits(1.6),
                                  enemy.parameters.values[1],
                                  1,
                                  LaunchPattern::Straight},
                                 player.position.x, player.position.y, stage, random, battlePrecision);
        }
        put(enemy.parameters.values[0], m.sub(q(enemy.parameters.values[0]), m.constant(0.015)));
        put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), m.constant(0.016)));
        return;
    }
    enemy.position.x = easeToward(enemy.position.x, enemy.parameters.values[0], fp::bits(20.0), m.precision);
    enemy.position.y = easeToward(enemy.position.y, enemy.parameters.values[1], fp::bits(20.0), m.precision);
    if (enemy.age == 40) {
        const auto y = player.position.y, x = player.position.x;
        const auto color = packedColor(255, 255, 255);
        allocate_effect(effects, projectiles.sounds, {13, color, x, y});
        enemy.animation = 3;
        enemy.animationTicks = 0;
        enemy.animationFrame = 0;
        return;
    }
    if (enemy.age == 80) {
        const auto angle = m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
        for (std::uint32_t i = 0; i <= 8; ++i) {
            std::array<std::uint32_t, 3> color{};
            color[i % 3] = 255;
            const auto direction =
                m.store(m.add(m.mul(m.integer(i), m.constant(0.6981317007977333)), m.load(angle)));
            const auto index = allocate_projectile(projectiles, {2, 1, color, 2, 255, 1, 41});
            if (index < 0) continue;
            auto& b = projectiles.bullets[static_cast<std::size_t>(index)];
            b.values[0] = player.position.x;
            b.values[1] = player.position.y;
            b.values[2] = direction;
            b.values[3] = fp::bits(224.0);
            b.values[4] = enemy.parameters.values[2];
            b.values[5] = direction;
            b.counters[0] = i * 100;
            b.counters[1] = color[0];
            b.counters[2] = color[1];
            b.counters[3] = color[2];
            const auto cosine = trig::cosine(b.values[2]);
            b.position.x = m.store(m.add(m.mul(cosine, m.load(b.values[3])), m.load(b.values[0])));
            const auto sine = trig::sine(b.values[2]);
            b.position.y = m.store(m.add(m.mul(sine, m.load(b.values[3])), m.load(b.values[1])));
            b.behavior = ProjectileBehavior::ChorusRing;
            b.clearProtected = 1;
        }
        return;
    }
    if (enemy.age == enemy.parameters.counters[0]) {
        enemy.age = 0;
        enemy.parameters.values[0] = player.position.x;
        const auto height = random.real_number(fp::bits(400.0), battlePrecision);
        put(enemy.parameters.values[1], m.add(m.mul(height, m.constant(0.1)), m.constant(80.0)));
        put(enemy.parameters.values[2], m.mul(q(enemy.parameters.values[2]), m.constant(-1.0)));
    }
}

inline void secondHalf(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& stage = world.stage;
    const auto& background = world.background;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t at) { return m.load(at); };
    const auto put = [&](std::uint64_t& at, binary_float::Number value) { at = m.store(value); };
    const auto age = [&]() { return signedWord(enemy.age); };
    const auto emit = [&](std::uint32_t kind, std::int32_t group, std::array<std::uint32_t, 3> color,
                          std::uint32_t count, std::uint64_t spacing, std::uint64_t speed, std::uint64_t angle,
                          std::uint32_t absolute) {
        const auto y = enemy.position.y, x = enemy.position.x;
        emit_projectiles(projectiles,
                         {{kind, group, color, 0, 255, 1, 41},
                          x,
                          y,
                          count,
                          spacing,
                          speed,
                          angle,
                          absolute,
                          LaunchPattern::Ramp},
                         player, stage, random, battlePrecision);
    };
    if (behavior == EnemyBehavior::VortexCross || behavior == EnemyBehavior::VortexSpray) {
        put(enemy.position.x, m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
        put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[1])));
        const auto x = fp::real(enemy.position.x), y = fp::real(enemy.position.y);
        if (x < -30. || x > 414. || y < -30. || y > 478.) {
            enemy.active = 0;
            return;
        }
        const auto divisor = behavior == EnemyBehavior::VortexCross ? stage.integers[2] : stage.integers[2] << 1;
        if (signedRemainder(enemy.age, divisor) != 0 || age() > signedWord(stage.integers[3])) return;
        if (behavior == EnemyBehavior::VortexCross)
            emit(10, 0, {{0, 0, 255}}, 4, fp::bits(angle::halfPi), stage.reals[1], fp::bits(angle::quarterPi), 0);
        else {
            const auto angle =
                m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
            const auto speed = stage.reals[1];
            const auto denominator = selectRank<std::uint32_t>(stage.difficulty, {{8, 9, 10, 11, 0, 0}});
            const auto spacing = turnStep(denominator, m.precision);
            const auto count = selectRank<std::uint32_t>(stage.difficulty, {{8, 9, 10, 11, 0, 0}});
            emit(10, 0, {{0, 255, 0}}, count, spacing, speed, angle, 1);
        }
        return;
    }
    if (behavior == EnemyBehavior::VortexSpiral) {
        const auto cosine = trig::cosine(enemy.parameters.values[0]);
        put(enemy.position.x, m.add(m.mul(cosine, q(enemy.parameters.values[1])), m.load(background.reals[5])));
        const auto sine = trig::sine(enemy.parameters.values[0]);
        put(enemy.position.y, m.add(m.mul(sine, q(enemy.parameters.values[1])), m.load(background.reals[6])));
        put(enemy.parameters.values[1], m.sub(q(enemy.parameters.values[1]), m.constant(1.9)));
        if (fp::real(enemy.parameters.values[1]) <= 0.) {
            enemy.active = 0;
            return;
        }
        if (signedRemainder(enemy.age, stage.integers[2] + 20u) != 0) return;
        const auto x = fp::real(enemy.position.x), y = fp::real(enemy.position.y);
        if (x < 0. || x > 384. || y < 0. || y > 448.) return;
        if (stage.difficulty == 0) {
            emit(4, 1, {{255, 255, 0}}, 1, 0, fp::bits(0.3), fp::bits(angle::pi), 0);
            emit(10, 2, {{255, 0, 0}}, 3, fp::bits(2.0943951023932), stage.reals[1], 0, 0);
        } else if (stage.difficulty == 1) {
            emit(4, 1, {{255, 255, 0}}, 3, fp::bits(2.0943951023932), fp::bits(0.3), fp::bits(angle::pi), 0);
            emit(10, 2, {{255, 0, 0}}, 3, fp::bits(2.0943951023932), stage.reals[1], 0, 0);
        } else if (stage.difficulty == 1) {
            emit(4, 1, {{255, 255, 0}}, 3, fp::bits(2.0943951023932), fp::bits(0.3), fp::bits(angle::pi), 0);
            emit(10, 2, {{255, 0, 0}}, 5, fp::bits(1.2566370614359201), stage.reals[1], 0, 0);
        } else {
            emit(4, 1, {{255, 255, 0}}, 5, fp::bits(1.2566370614359201), fp::bits(0.3), 0, 0);
            emit(10, 2, {{255, 0, 0}}, 5, fp::bits(1.2566370614359201), stage.reals[1], 0, 0);
        }
        return;
    }
}

inline void earlyBoss(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace waterDance;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t o) { return m.load(o); };
    const auto put = [&](std::uint64_t& o, binary_float::Number v) { o = m.store(v); };
    const auto approach = [&](std::uint64_t& o, std::uint64_t target, std::uint64_t divisor) {
        o = easeAllowZero(o, target, divisor, m.precision);
    };
    if (behavior == EnemyBehavior::ApproachWithDamping) {
        approach(enemy.position.x, enemy.parameters.values[0], enemy.parameters.values[2]);
        approach(enemy.position.y, enemy.parameters.values[1], enemy.parameters.values[2]);
        approach(enemy.parameters.values[2], fp::bits(20.0), fp::bits(30.0));
        return;
    }
    if (behavior == EnemyBehavior::SwingAroundCenter) {
        const auto first = trig::cosine(enemy.parameters.values[0]);
        const auto x_angle = m.store(m.add(m.mul(first, m.constant(1.5)), m.constant(-angle::halfPi)));
        const auto x_cosine = trig::cosine(x_angle);
        put(enemy.position.x, m.add(m.mul(x_cosine, m.constant(160.0)), m.constant(192.0)));
        const auto second = trig::cosine(enemy.parameters.values[0]);
        const auto y_angle = m.store(m.add(m.mul(second, m.constant(1.5)), m.constant(-angle::halfPi)));
        const auto y_sine = trig::sine(y_angle);
        put(enemy.position.y, m.add(m.mul(y_sine, m.constant(160.0)), m.constant(180.0)));
        put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(0.02)));
        return;
    }
    if (behavior == EnemyBehavior::StepAroundCenter) {
        const auto cosine = trig::cosine(enemy.parameters.values[0]);
        put(enemy.position.x, m.add(m.mul(cosine, m.constant(160.0)), m.constant(192.0)));
        const auto sine = trig::sine(enemy.parameters.values[0]);
        put(enemy.position.y, m.add(m.mul(sine, m.constant(160.0)), m.constant(224.0)));
        approach(enemy.parameters.values[0], enemy.parameters.values[1], fp::bits(40.0));
        if (!signedRemainder(enemy.age, 60))
            put(enemy.parameters.values[1], m.sub(q(enemy.parameters.values[1]), m.constant(0.6283185307179601)));
        return;
    }
    const bool low = signedWord(stage.difficulty) <= 1;
    const auto state = enemy.parameters.counters[0];
    if (state >= (low ? 4u : 8u)) return;
    const auto index = low ? state : stage.difficulty == 2 ? 4u + state : 12u + state;
    const auto& phase = waveRoute[index];
    approach(enemy.position.x, fp::bits(phase.x), enemy.parameters.values[2]);
    approach(enemy.position.y, fp::bits(phase.y), enemy.parameters.values[3]);
    approach(enemy.parameters.values[2], fp::bits(phase.horizontalTarget), fp::bits(phase.horizontalEasing));
    approach(enemy.parameters.values[3], fp::bits(phase.verticalTarget), fp::bits(phase.verticalEasing));
    if (enemy.age != phase.duration) return;
    enemy.parameters.counters[0] = phase.next;
    enemy.parameters.values[2] = fp::bits(phase.nextHorizontal);
    enemy.parameters.values[3] = fp::bits(phase.nextVertical);
    enemy.age = 0;
    if (phase.spawn) {
        const auto child = allocate_projectile(projectiles, {0, 0, {{0, 0, 0}}, 0, 255, 0, 41});
        if (child >= 0)
            spawnWave(index, projectiles.bullets[static_cast<std::size_t>(child)], random, battlePrecision, m);
    }
}

inline void finalBoss(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath m{battleBits};
    const auto q = [&](std::uint64_t off) { return m.load(off); };
    const auto put = [&](std::uint64_t& off, binary_float::Number v) { off = m.store(v); };
    const auto value = [&](std::uint64_t off) { return fp::real(off); };
    const auto emit = [&](std::uint32_t kind, std::array<std::uint32_t, 3> color, std::uint32_t count,
                          std::uint64_t spacing, std::uint64_t speed, std::uint64_t angle, std::uint32_t absolute,
                          std::uint32_t delayed, std::uint64_t x, std::uint64_t y) {
        emit_projectiles(projectiles,
                         {{kind, 0, color, 0, 255, delayed, 41},
                          x,
                          y,
                          count,
                          spacing,
                          speed,
                          angle,
                          absolute,
                          LaunchPattern::Straight},
                         player, stage, random, battlePrecision);
    };
    if (behavior == EnemyBehavior::SeasonalDanceEasy) {
        auto sine = trig::sine(enemy.parameters.values[2]);
        put(enemy.position.x, m.add(m.mul(sine, m.constant(170.0)), m.constant(192.0)));
        sine = trig::sine(enemy.parameters.values[1]);
        put(enemy.position.y, m.add(m.mul(sine, m.constant(80.0)), m.constant(100.0)));
        put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(0.002)));
        sine = trig::sine(enemy.parameters.values[0]);
        put(enemy.parameters.values[2],
            m.add(m.add(m.mul(sine, m.constant(0.0045)), m.constant(0.007)), q(enemy.parameters.values[2])));
        put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), m.constant(0.008)));
        if (signedRemainder(enemy.age, 24) == 0) {
            const auto angle =
                m.store(m.mul(random.real_number(fp::bits(6283.0), battlePrecision), m.constant(0.001)));
            for (unsigned side = 0; side < 2; ++side) {
                const auto slot = allocate_projectile(projectiles, {0, 0, {{128, 255, 128}}, 0, 255, 0, 41});
                if (slot == -1) continue;
                auto& b = projectiles.bullets[static_cast<std::size_t>(slot)];
                b.values[0] = side ? m.store(m.add(m.load(angle), m.constant(angle::pi))) : angle;
                b.values[1] =
                    m.store(m.add(random.real_number(fp::bits(512.0), battlePrecision), m.constant(-64.0)));
                sine = trig::sine(b.values[0]);
                b.position.x = m.store(m.mul(sine, m.constant(64.0)));
                b.position.y = fp::bits(-8.0);
                b.behavior = ProjectileBehavior::SeasonalWave;
            }
        }
        return;
    }
    if (behavior == EnemyBehavior::SeasonalDanceNormal) {
        auto direction = trig::sine(enemy.parameters.values[0]);
        auto angle_value = m.mul(direction, m.constant(angle::pi));
        const auto angle = m.store(m.add(angle_value, angle_value));
        direction = trig::sine(angle);
        put(enemy.position.x, m.add(m.mul(direction, m.constant(180.0)), m.constant(192.0)));
        direction = trig::cosine(angle);
        put(enemy.position.y, m.sub(m.constant(224.0), m.mul(direction, m.constant(180.0))));
        put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(0.01512)));
        if (signedRemainder(enemy.age, 3) == 0) {
            const auto slot = allocate_projectile(projectiles, {3, 2, {{255, 255, 0}}, 0, 255, 1, 41});
            if (slot != -1) {
                auto& b = projectiles.bullets[static_cast<std::size_t>(slot)];
                b.position.x = enemy.position.x;
                b.position.y = enemy.position.y;
                const auto dx = m.store(m.sub(m.constant(192.0), m.load(b.position.x))),
                           dy = m.store(m.sub(m.constant(224.0), m.load(b.position.y)));
                const auto target = m.store(trig::atan2(dy, dx));
                direction = trig::cosine(target);
                b.velocity.x = m.store(m.mul(direction, m.constant(1.2)));
                direction = trig::sine(target);
                b.velocity.y = m.store(m.mul(direction, m.constant(1.2)));
                b.counters[0] = 120;
                b.counters[1] = 180;
                b.behavior = ProjectileBehavior::SeasonalDelay;
            }
        }
        return;
    }
    if (behavior == EnemyBehavior::SeasonalDanceHard) {
        auto direction = trig::cosine(enemy.parameters.values[0]);
        auto base = m.store(
            m.add(m.mul(direction, m.add(m.load(stage.reals[0]), m.load(stage.reals[1]))), m.constant(192.0)));
        auto angle =
            m.store(m.mul(m.div(m.add(m.load(stage.reals[0]), m.load(stage.reals[1])), m.load(stage.reals[1])),
                          q(enemy.parameters.values[1])));
        direction = trig::cosine(angle);
        put(enemy.position.x, m.sub(m.load(base), m.mul(direction, m.load(stage.reals[2]))));
        direction = trig::sine(enemy.parameters.values[0]);
        base = m.store(
            m.add(m.mul(direction, m.add(m.load(stage.reals[0]), m.load(stage.reals[1]))), m.constant(112.0)));
        angle = m.store(m.mul(m.div(m.add(m.load(stage.reals[0]), m.load(stage.reals[1])), m.load(stage.reals[1])),
                              q(enemy.parameters.values[1])));
        direction = trig::sine(angle);
        put(enemy.position.y, m.sub(m.load(base), m.mul(direction, m.load(stage.reals[2]))));
        put(enemy.parameters.values[0],
            m.add(m.mul(m.constant(0.011), q(enemy.parameters.values[2])), q(enemy.parameters.values[0])));
        put(enemy.parameters.values[1],
            m.add(m.mul(m.constant(0.024), q(enemy.parameters.values[2])), q(enemy.parameters.values[1])));
        if (value(enemy.parameters.values[2]) < 1.)
            put(enemy.parameters.values[2], m.add(q(enemy.parameters.values[2]), m.constant(0.0015)));
        if (signedRemainder(enemy.age, 3) == 0) {
            const auto slot = allocate_projectile(projectiles, {12, 0, {{255, 64, 64}}, 0, 255, 1, 41});
            if (slot != -1) {
                auto& b = projectiles.bullets[static_cast<std::size_t>(slot)];
                b.position.x = enemy.position.x;
                b.position.y = enemy.position.y;
                direction = trig::cosine(stage.reals[3]);
                b.velocity.x = m.store(m.mul(direction, m.constant(2.2)));
                direction = trig::sine(stage.reals[3]);
                b.velocity.y = m.store(m.mul(direction, m.constant(2.2)));
                b.angle = stage.reals[3];
                b.counters[0] = 500;
                b.counters[1] = 540;
                b.behavior = ProjectileBehavior::SeasonalDelay;
            }
        }
        stage.reals[3] = m.store(m.sub(m.load(stage.reals[3]), m.constant(0.06)));
        if (signedWord(enemy.age) >= 300 && signedRemainder(enemy.age, 40) == 0)
            emit(10, {{0, 200, 30}}, 5, fp::bits(1.2566370614359201), fp::bits(2.0), 0, 0, 1, fp::bits(192.0),
                 fp::bits(112.0));
        return;
    }
    if (behavior == EnemyBehavior::SeasonalDanceLunatic) {
        const auto random_shot = [&](double maximum, double bias, std::array<std::uint32_t, 3> color,
                                     std::uint32_t absolute) {
            const auto angle = m.store(m.add(
                m.mul(random.real_number(fp::bits(maximum), battlePrecision), m.constant(0.01)), m.constant(bias)));
            const auto speed = m.store(m.add(
                m.mul(random.real_number(fp::bits(200.0), battlePrecision), m.constant(0.001)), m.constant(1.0)));
            const auto y = enemy.position.y, x = enemy.position.x;
            emit(4, color, 1, fp::bits(0.2), speed, angle, absolute, 1, x, y);
        };
        if (enemy.parameters.counters[0] == 0) {
            put(enemy.position.y, m.sub(q(enemy.position.y), q(enemy.parameters.values[1])));
            put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), m.constant(0.08)));
            random_shot(200.0, -1.0, {{0, 0, 255}}, 0);
            random_shot(160.0, -0.8, {{0, 0, 255}}, 0);
            if (value(enemy.position.y) < -150.) {
                enemy.parameters.counters[0] = 1;
                enemy.position.x = fp::bits(534.0);
                enemy.position.y = fp::bits(20.0);
                enemy.parameters.values[0] = fp::bits(2.5);
                enemy.parameters.values[1] = 0;
            }
            return;
        }
        if (enemy.parameters.counters[0] == 1 || enemy.parameters.counters[0] == 2) {
            const bool left = enemy.parameters.counters[0] == 1;
            put(enemy.position.x, left ? m.sub(q(enemy.position.x), q(enemy.parameters.values[0]))
                                       : m.add(q(enemy.position.x), q(enemy.parameters.values[0])));
            put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[1])));
            put(enemy.parameters.values[0], m.add(q(enemy.parameters.values[0]), m.constant(0.032)));
            put(enemy.parameters.values[1], m.add(q(enemy.parameters.values[1]), m.constant(0.05)));
            const std::array<std::uint32_t, 3> color =
                left ? std::array<std::uint32_t, 3>{{0, 255, 0}} : std::array<std::uint32_t, 3>{{255, 0, 0}};
            random_shot(180.0, left ? -0.9 : 2.2415926535898003, color, 1);
            if (signedRemainder(stage.frame, 4) == 0)
                random_shot(220.0, left ? -1.1 : 2.0415926535898, color, 1);
            else if (signedRemainder(stage.frame, 4) == 2)
                random_shot(140.0, left ? -0.7 : 2.4415926535898, color, 1);
            if (left && value(enemy.position.x) < -150.) {
                enemy.parameters.counters[0] = 2;
                enemy.position.x = fp::bits(-150.0);
                enemy.position.y = fp::bits(20.0);
                enemy.parameters.values[0] = fp::bits(2.5);
                enemy.parameters.values[1] = 0;
            } else if (!left && value(enemy.position.x) > 534.) {
                enemy.parameters.counters[0] = 3;
                enemy.position.x = fp::bits(192.0);
                enemy.position.y = fp::bits(-150.0);
                enemy.parameters.values[0] = 0;
                enemy.parameters.values[1] = fp::bits(10.0);
                emit(1, {{255, 255, 0}}, 25, fp::bits(0.13), fp::bits(1.35), fp::bits(angle::halfPi), 1, 0,
                     fp::bits(192.0), fp::bits(-16.0));
                emit(1, {{255, 255, 0}}, 26, fp::bits(0.11), fp::bits(1.58), fp::bits(angle::halfPi), 1, 0,
                     fp::bits(192.0), fp::bits(-64.0));
            }
            return;
        }
        if (enemy.parameters.counters[0] == 3) {
            put(enemy.position.y, m.add(q(enemy.position.y), q(enemy.parameters.values[1])));
            put(enemy.parameters.values[1], m.mul(q(enemy.parameters.values[1]), m.constant(0.96)));
            if (value(enemy.parameters.values[1]) <= .02) {
                enemy.parameters.counters[0] = 0;
                enemy.parameters.values[0] = 0;
                enemy.parameters.values[1] = 0;
            }
        }
        return;
    }
    if (behavior == EnemyBehavior::Cider) {
        const auto phase = enemy.parameters.counters[0];
        const auto approach = [&](std::uint64_t target, double divisor) {
            enemy.position.x = easeToward(enemy.position.x, target, fp::bits(divisor), m.precision);
        };
        const auto signal = [&](std::uint32_t column) {
            auto& target = projectiles.bubbles[enemy.parameters.counters[1] * 4u + column];
            target.phase = BubblePhase::Burst;
        };
        const auto create_secondaries = [&](bool reverse) {
            for (unsigned row = 0; row < 4; ++row)
                for (unsigned column = 0; column < 4; ++column) {
                    auto& b = projectiles.bubbles[column + row * 4];
                    b.values[0] = m.store(m.sub(m.load(b.values[0]), m.constant(82.0)));
                }
            if (signedWord(stage.difficulty) < 1) return;
            for (unsigned i = 0; i < 3; ++i) {
                if (i == 1 && signedWord(stage.difficulty) < 2) break;
                if (i == 2 && stage.difficulty != 3) break;
                auto& b = projectiles.bubbles[20 + i];
                b.active = 1;
                if (i == 0) projectiles.sounds.raise(SoundCue::Bubble);
                b.position.x = fp::bits(i == 0   ? 192.0
                                        : i == 1 ? (reverse ? 128.0 : 256.0)
                                                 : (reverse ? 64.0 : 320.0));
                b.position.y = fp::bits(418.0);
                b.radius = 0;
                b.targetRadius = fp::bits(48.0);
                b.behavior = BubbleBehavior::CiderBurst;
                b.touching = 0;
                b.phase = BubblePhase::Forming;
                b.color[0] = fp::bits(0.9);
                b.color[1] = fp::bits(0.9);
                b.color[2] = fp::bits(0.9);
            }
        };
        if (phase == 0) {
            approach(fp::bits(-160.0), 10.0);
            if (value(enemy.position.x) <= -150.) {
                enemy.parameters.counters[0] = 1;
                enemy.position.y = fp::bits(64.0);
                enemy.parameters.values[0] = fp::bits(96.0);
                signal(0);
            }
            return;
        }
        if (phase >= 1 && phase <= 3) {
            approach(enemy.parameters.values[0], 10.0);
            if (compare(q(enemy.position.x), m.sub(q(enemy.parameters.values[0]), m.constant(0.1))) > 0) {
                enemy.parameters.counters[0] = phase + 1;
                if (phase < 3) {
                    enemy.parameters.values[0] = fp::bits(phase == 1 ? 192.0 : 288.0);
                    signal(phase);
                }
            }
            return;
        }
        if (phase == 4) {
            approach(fp::bits(544.0), 10.0);
            if (value(enemy.position.x) > 534.) {
                enemy.parameters.counters[0] = 5;
                enemy.position.y = fp::bits(408.0);
                create_secondaries(false);
            }
            return;
        }
        if (phase == 5) {
            approach(fp::bits(192.0), 20.0);
            if (value(enemy.position.x) <= 193.) {
                enemy.parameters.counters[0] = 10;
                enemy.parameters.counters[1] = enemy.parameters.counters[1] + 1u;
                if (enemy.parameters.counters[1] == 4) enemy.parameters.counters[1] = 0;
            }
            return;
        }
        if (phase == 10) {
            approach(fp::bits(544.0), 10.0);
            if (value(enemy.position.x) > 534.) {
                enemy.parameters.counters[0] = 11;
                enemy.position.y = fp::bits(64.0);
                enemy.parameters.values[0] = fp::bits(336.0);
                signal(3);
            }
            return;
        }
        if (phase >= 11 && phase <= 14) {
            approach(enemy.parameters.values[0], 10.0);
            if (compare(q(enemy.position.x), m.add(q(enemy.parameters.values[0]), m.constant(0.1))) <= 0) {
                enemy.parameters.counters[0] = phase + 1;
                if (phase < 14) {
                    enemy.parameters.values[0] = fp::bits(phase == 11 ? 240.0 : phase == 12 ? 144.0 : 48.0);
                    signal(13 - phase);
                }
            }
            return;
        }
        if (phase == 15) {
            approach(fp::bits(-160.0), 10.0);
            if (value(enemy.position.x) <= -150.) {
                enemy.parameters.counters[0] = 16;
                enemy.position.y = fp::bits(408.0);
                create_secondaries(true);
            }
            return;
        }
        if (phase == 16) {
            approach(fp::bits(192.0), 20.0);
            if (value(enemy.position.x) > 191.) {
                enemy.parameters.counters[0] = 0;
                enemy.parameters.counters[1] = enemy.parameters.counters[1] + 1u;
                if (enemy.parameters.counters[1] == 4) enemy.parameters.counters[1] = 0;
            }
            return;
        }
        return;
    }
}
}
