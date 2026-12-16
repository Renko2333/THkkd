// 恢复 0x006415e0..0x00641b45，保留移动、退场、曲线推进和发射的原顺序。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"

namespace kaikeidou {
inline void update_sixth_enemy(Enemy& enemy, ProjectilePools& projectiles, std::uint64_t player_x, std::uint64_t player_y,
    StageState& parameters, Random& random, RandomPrecision precision) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);
    const auto n = [](std::uint64_t bits) { return binary64(bits); };
    auto displacement = multiply(n(enemy.parameters.values[2]), n(fp::bits(50.)), working);
    displacement.negative = !displacement.negative;
    enemy.position.x = to_binary64(add(n(enemy.position.x), displacement, working));
    enemy.position.y = to_binary64(add(multiply(trig::sine(enemy.parameters.values[1]), n(fp::bits(20.)), working),
        n(enemy.parameters.values[0]), working));
    if (signedWord(enemy.age) > 100) {
        const auto x = fp::real(enemy.position.x);
        if (x < -20. || x > 404.) enemy.active = 0;
    }
    enemy.parameters.values[1] = to_binary64(add(n(enemy.parameters.values[1]), n(enemy.parameters.values[2]), working));
    enemy.parameters.values[0] = to_binary64(add(n(enemy.parameters.values[0]), n(fp::bits(.4)), working));
    const bool low = signedWord(parameters.difficulty) <= 1;
    if (enemy.age == (low ? 76u : 36u)) {
        parameters.reals[0] = fp::bits(2.); parameters.reals[1] = fp::bits(.95);
        const auto difficulty = parameters.difficulty < 6 ? parameters.difficulty : 3;
        const std::array<double, 6> speeds{{1.1, 1.3, 1.8, 2., 0., 0.}};
        const std::array<double, 6> low_spacings{{.55, .4, 0., 0., 0., 0.}};
        const std::array<double, 6> high_spacings{{0., 0., .2, .18, 0., 0.}};
        ProjectileEmission emission;
        emission.allocation.kind = 10; emission.allocation.group = 0;
        emission.allocation.color = enemy.kind == 0 ? std::array<std::uint32_t, 3>{{255, 34, 34}} : std::array<std::uint32_t, 3>{{0, 255, 0}};
        emission.allocation.blend = 0; emission.allocation.opacity = 255;
        emission.allocation.delayed = 1; emission.allocation.sound = 41;
        emission.x = enemy.position.x; emission.y = enemy.position.y; emission.count = low ? 2u : 5u;
        emission.spacing = fp::bits(low ? low_spacings[difficulty] : high_spacings[difficulty]);
        emission.speed = fp::bits(speeds[difficulty]); emission.angle = 0; emission.absolute = 0; emission.pattern = LaunchPattern::Accelerating;
        emit_projectiles(projectiles, emission, player_x, player_y, parameters, random, precision);
    }
}
}
