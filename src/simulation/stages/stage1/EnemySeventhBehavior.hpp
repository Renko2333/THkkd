// 恢复完整 0x00641310..0x006415d8 行为7，包含移除后继续发射和两组原栈参数顺序。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"

namespace kaikeidou {
inline void update_seventh_enemy(Enemy& enemy, ProjectilePools& projectiles, std::uint64_t player_x, std::uint64_t player_y,
    StageState& parameters, Random& random, RandomPrecision precision) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);
    enemy.position.x = to_binary64(add(binary64(enemy.position.x), binary64(enemy.velocity.x), working));
    enemy.position.y = to_binary64(add(binary64(enemy.position.y), binary64(fp::bits(1.8)), working));
    if (fp::real(enemy.position.y) >= 468.) enemy.active = 0;
    if (enemy.age != 92) return;
    const std::array<double, 6> speeds{{1.7, 1.9, 1.9, 2.1, 0., 0.}};
    const std::array<double, 6> spacings{{.78, .52, .26, .17, 0., 0.}};
    const auto emit = [&](LaunchPattern pattern, const std::array<std::uint32_t, 6>& counts) {
        const auto difficulty = parameters.difficulty < 6 ? parameters.difficulty : 3;
        ProjectileEmission emission;
        emission.allocation.kind = 3; emission.allocation.group = 0;
        emission.allocation.color = {{0, 204, 204}};
        emission.allocation.blend = 0; emission.allocation.opacity = 255;
        emission.allocation.delayed = 1; emission.allocation.sound = 41;
        emission.speed = fp::bits(speeds[difficulty]); emission.spacing = fp::bits(spacings[difficulty]);
        emission.count = counts[difficulty]; emission.x = enemy.position.x; emission.y = enemy.position.y;
        emission.angle = 0; emission.absolute = 0; emission.pattern = pattern;
        emit_projectiles(projectiles, emission, player_x, player_y, parameters, random, precision);
    };
    const auto signed_difficulty = parameters.difficulty >> 31 ? static_cast<std::int64_t>(parameters.difficulty) - 0x100000000ll : parameters.difficulty;
    if (signed_difficulty >= 2) {
        parameters.reals[0] = fp::bits(2.); parameters.reals[1] = fp::bits(.93);
        emit(LaunchPattern::Accelerating, {{2, 2, 4, 6, 0, 0}});
    }
    emit(LaunchPattern::Straight, {{2, 4, 3, 5, 0, 0}});
}
}
