// 从 0x005f9360、0x005f92b0、0x005f9200、0x005f9150 恢复四象限直线弹。
#pragma once
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/math/BinaryFloat.hpp"
#include "simulation/math/CrtSse2Trig.hpp"

namespace kaikeidou {
inline void update_basic_projectile(Projectile& projectile, std::uint32_t behavior, unsigned precision) {
    if (behavior > 3) THKKD_THROW((std::out_of_range("Basic projectile behavior outside range")));
    for (const auto axis : {&Position::x, &Position::y}) projectile.position.*axis = binary_float::to_binary64(binary_float::add(binary_float::binary64(projectile.position.*axis),
            binary_float::binary64(projectile.velocity.*axis), precision));
    const auto x = crt_sse2::real(projectile.position.x), y = crt_sse2::real(projectile.position.y);
    if ((behavior < 2 ? x < -32. : x > 416.) || (behavior % 2 == 0 ? y < -32. : y > 480.)) projectile.state = 0;
}
}
