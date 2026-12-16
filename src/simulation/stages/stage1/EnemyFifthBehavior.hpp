// 恢复 0x0061f530..0x0061f689 的曲线移动，保持旧相位取正弦及逐次存储顺序。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/math/Trigonometry.hpp"

namespace kaikeidou {
inline void update_fifth_enemy(Enemy& enemy, unsigned precision) {
    using namespace binary_float;
    const auto store = [&](std::uint64_t& offset, Number value) { offset = to_binary64(value); };
    const auto real = [&](std::uint64_t offset) { return binary64(offset); };
    const auto constant = [](double value) { return binary64(fp::bits(value)); };
    store(enemy.position.x, add(multiply(trig::sine(enemy.parameters.values[1]), constant(20.), precision), real(enemy.parameters.values[0]), precision));
    const auto y = fp::real(enemy.position.y);
    if (y > 100. && y < 138.) {
        store(enemy.position.y, add(real(enemy.position.y), constant(.4), precision));
        auto displacement = multiply(real(enemy.parameters.values[2]), constant(80.), precision);
        displacement.negative = !displacement.negative;
        store(enemy.parameters.values[0], add(real(enemy.parameters.values[0]), displacement, precision));
    } else store(enemy.position.y, add(real(enemy.position.y), constant(.9), precision));
    store(enemy.parameters.values[1], add(real(enemy.parameters.values[1]), real(enemy.parameters.values[2]), precision));
    if (fp::real(enemy.position.y) > 468.) enemy.active = 0;
}
}
