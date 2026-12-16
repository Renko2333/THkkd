// 完整恢复 63fe10/63fbd0/63f9a0/63f7b0 的敌人18..21，保留触发、共享参数和出界判断顺序。
#pragma once
#include "simulation/math/Angles.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/player/OptionsMotion.hpp"

namespace kaikeidou {
struct EnemyLaterDivisionByZero : std::domain_error {
    EnemyLaterDivisionByZero() : std::domain_error("Enemy 21 firing period is zero") {}
};
inline void update_later_enemy(EnemyBehavior behavior, Enemy& enemy, ProjectilePools& projectiles,
    std::uint64_t player_x, std::uint64_t player_y, StageState& parameters,
    Random& random, RandomPrecision precision) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);
    const auto subtract = [&](Number a, Number b) { b.negative = !b.negative; return add(a, b, working); };
    const auto age = signedWord(enemy.age);
    const auto difficulty = parameters.difficulty < 6 ? parameters.difficulty : 3;
    const auto emit = [&](std::uint32_t kind, std::array<std::uint32_t, 3> color, std::uint32_t opacity,
        std::uint32_t count, double spacing, double speed, std::uint64_t angle, std::uint32_t absolute,
        LaunchPattern pattern, std::uint32_t delayed) {
        ProjectileEmission e;
        e.allocation.kind = kind; e.allocation.group = 0; e.allocation.color = color;
        e.allocation.blend = behavior == EnemyBehavior::StationaryGuard ? 0 : 2; e.allocation.opacity = opacity;
        e.allocation.delayed = delayed; e.allocation.sound = 41;
        e.x = enemy.position.x; e.y = enemy.position.y; e.count = count;
        e.spacing = fp::bits(spacing); e.speed = fp::bits(speed); e.angle = angle;
        e.absolute = absolute; e.pattern = pattern;
        emit_projectiles(projectiles, e, player_x, player_y, parameters, random, precision);
    };
    if (behavior == EnemyBehavior::StationaryGuard) {
        if (age <= 30 || age >= 900) {
            enemy.position.y = easeToward(enemy.position.y, fp::bits(age <= 30 ? 120. : -40.), fp::bits(20.), working);
            if (age >= 900 && fp::real(enemy.position.y) < -30.) enemy.active = 0;
        } else {
            const auto period = signedWord(parameters.integers[0]);
            if (!period) THKKD_THROW((EnemyLaterDivisionByZero()));
            if (age % period == 0) {
                constexpr std::array<std::uint32_t, 6> counts{{5, 7, 15, 19, 0, 0}};
                constexpr std::array<double, 6> spacing{{.31, .25, .11, .08, 0., 0.}}, speed{{1.1, 1.4, 2., 2.2, 0., 0.}};
                emit(10, {{0, 0, 255}}, 255, counts[difficulty], spacing[difficulty], speed[difficulty], 0, 0, LaunchPattern::Accelerating, 1);
            }
        }
        return;
    }
    if (behavior < EnemyBehavior::CrossingFormation || behavior > EnemyBehavior::DepartingFormation) THKKD_THROW((std::out_of_range("Enemy behavior outside 18..21")));
    enemy.position.x = to_binary64(add(binary64(enemy.position.x), binary64(enemy.velocity.x), working));
    if (age < (behavior == EnemyBehavior::CrossingFormation ? 8 : 20)) return;
    const auto opacity = [&](std::uint32_t i) {
        auto value = subtract(integer(255), divide(integer(i * 255u), integer(7), working));
        return truncate(rounded(value, 0, 53));
    };
    if (behavior == EnemyBehavior::CrossingFormation && age == 8 && enemy.parameters.counters[0] != 0) {
        constexpr std::array<double, 6> speed{{1.3, 1.6, 2.7, 3.2, 0., 0.}};
        parameters.reals[0] = to_binary64(multiply(subtract(random.real_number(fp::bits(100.), precision), integer(50)), binary64(fp::bits(.001)), working));
        for (std::uint32_t i = 0; i < 8; ++i) {
            parameters.integers[0] = 0u - i * 2u;
            emit(10, enemy.kind == 1 ? std::array<std::uint32_t, 3>{{0, 0, 255}} : std::array<std::uint32_t, 3>{{0, 255, 0}},
                opacity(i), 1, 0., speed[difficulty], fp::bits(angle::halfPi), 1, LaunchPattern::CurvingShot, 0);
        }
    } else if (behavior == EnemyBehavior::CenterVolley && enemy.parameters.counters[1] == 0 && fp::real(enemy.position.x) >= 192.) {
        enemy.parameters.counters[1] = 1;
        constexpr std::array<double, 6> speed{{1.5, 1.9, 4., 5., 0., 0.}}, spacing{{.25, .2, .14, .1, 0., 0.}};
        constexpr std::array<std::uint32_t, 6> counts{{1, 1, 5, 7, 0, 0}};
        parameters.reals[0] = 0;
        for (std::uint32_t i = 0; i < 8; ++i) {
            parameters.integers[0] = 0u - i;
            emit(10, {{255, 0, 0}}, opacity(i), counts[difficulty], spacing[difficulty], speed[difficulty], 0, 0, LaunchPattern::CurvingShot, 0);
        }
    } else if (behavior == EnemyBehavior::DepartingFormation && age == 30 && ((parameters.difficulty <= 2 && signedWord(enemy.kind) <= std::int64_t(parameters.difficulty) + 1) || parameters.difficulty == 3)) {
        constexpr std::array<double, 6> speed{{1.5, 1.9, 3., 3.8, 0., 0.}};
        constexpr std::array<std::uint32_t, 6> counts{{4, 8, 18, 28, 0, 0}};
        parameters.reals[0] = random.integer_bits(1, precision, true) == 0 ? fp::bits(angle::pi) : 0;
        for (std::uint32_t i = 0; i <= counts[difficulty]; ++i) {
            parameters.integers[0] = 0u - i;
            emit(15, {{255, 32, 255}}, 255, 1, 0., speed[difficulty], 0, 0, LaunchPattern::SineShot, 0);
        }
    }
    const auto x = fp::real(enemy.position.x);
    if (x > 404. || x < -20.) enemy.active = 0;
}
}
