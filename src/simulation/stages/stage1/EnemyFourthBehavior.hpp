// 恢复完整 0x00641b50..0x006420cb 一面敌人行为4；移除后仍继续发射判断和随机推进。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"

namespace kaikeidou {
inline void update_fourth_enemy(Enemy& enemy, ProjectilePools& projectiles, std::uint64_t player_x, std::uint64_t player_y,
    StageState& parameters, Random& random, RandomPrecision precision) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);
    const auto horizontal = multiply(trig::sine(enemy.parameters.values[1]), binary64(fp::bits(20.)), working);
    enemy.position.x = to_binary64(add(horizontal, binary64(enemy.parameters.values[0]), working));
    auto drift = multiply(binary64(enemy.parameters.values[2]), binary64(fp::bits(30.)), working);
    drift.negative = !drift.negative;
    enemy.parameters.values[0] = to_binary64(add(binary64(enemy.parameters.values[0]), drift, working));
    enemy.position.y = to_binary64(add(binary64(enemy.position.y), binary64(fp::bits(.9)), working));
    enemy.parameters.values[1] = to_binary64(add(binary64(enemy.parameters.values[1]), binary64(enemy.parameters.values[2]), working));
    const auto x = fp::real(enemy.position.x);
    if (x < -50. || x > 434.) enemy.active = 0;
    const bool low_difficulty = signedWord(parameters.difficulty) <= 1;
    const auto age = enemy.age;
    if ((low_difficulty && age == 120) || (!low_difficulty && (age == 14 || age == 80))) {
        parameters.reals[0] = fp::bits(2.); parameters.reals[1] = fp::bits(.95);
        const bool nonpositive = fp::real(enemy.parameters.values[2]) <= 0.;
        const std::array<double, 6> speeds{{1.1, 1.3, 1.8, 2., 0., 0.}};
        const std::array<double, 6> low_spacing{{.8, .7, 0., 0., 0., 0.}};
        const std::array<double, 6> high_spacing{{0., 0., .2, .18, 0., 0.}};
        const auto difficulty = parameters.difficulty < 6 ? parameters.difficulty : 3;
        ProjectileEmission emission;
        emission.allocation.kind = 0; emission.allocation.group = 0;
        emission.allocation.color = nonpositive ? std::array<std::uint32_t, 3>{{34, 255, 34}} : std::array<std::uint32_t, 3>{{255, 119, 0}};
        emission.allocation.blend = 0; emission.allocation.opacity = 255;
        emission.allocation.delayed = 1; emission.allocation.sound = 41;
        emission.x = enemy.position.x; emission.y = enemy.position.y;
        emission.count = low_difficulty ? (nonpositive ? 2u : 1u) : (nonpositive ? 6u : 7u);
        emission.spacing = fp::bits(low_difficulty ? low_spacing[difficulty] : high_spacing[difficulty]);
        emission.speed = fp::bits(speeds[difficulty]); emission.angle = 0;
        emission.absolute = 0; emission.pattern = LaunchPattern::Accelerating;
        emit_projectiles(projectiles, emission, player_x, player_y, parameters, random, precision);
    }
    random.integer_bits(1, precision, true);
}
}
