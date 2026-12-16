// 完整恢复弹行为15（5f8500..5f8685）与16（5f8330..5f84f3），保留延迟、转向和逐次写回顺序。
#pragma once
#include "simulation/ThrowGuard.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteDivide.hpp"

namespace kaikeidou {
inline void update_later_projectile_motion(Projectile& projectile, std::uint32_t behavior, unsigned precision) {
    using namespace binary_float;
    if (behavior != 15 && behavior != 16) THKKD_THROW((std::out_of_range("Later projectile behavior outside15..16")));
    const auto raw_age = projectile.age;
    const auto age = raw_age >> 31 ? std::int64_t(raw_age) - 0x100000000ll : raw_age;
    if (behavior == 15 && age >= 30 && age <= 45)
        projectile.angle = to_binary64(add(binary64(projectile.angle), binary64(projectile.values[0]), precision));
    if (age >= 0) {
        if (behavior == 16) {
            const auto wave = multiply(trig::sine(projectile.values[0]), binary64(0x3fd3333333333333ull), precision);
            const auto scaled = divide(multiply(wave, binary64(projectile.speed), precision), binary64(0x400c000000000000ull), precision);
            projectile.angle = to_binary64(add(scaled, binary64(projectile.values[1]), precision));
            const auto advance = divide(multiply(binary64(0x3fc999999999999aull), binary64(projectile.speed), precision), binary64(0x400c000000000000ull), precision);
            projectile.values[0] = to_binary64(add(advance, binary64(projectile.values[0]), precision));
        }
        const auto cos = trig::cosine(projectile.angle);
        projectile.position.x = to_binary64(add(multiply(cos, binary64(projectile.speed), precision), binary64(projectile.position.x), precision));
        const auto sin = trig::sine(projectile.angle);
        projectile.position.y = to_binary64(add(multiply(sin, binary64(projectile.speed), precision), binary64(projectile.position.y), precision));
    }
    const auto x = crt_sse2::real(projectile.position.x), y = crt_sse2::real(projectile.position.y);
    if (x < -32. || y < -32. || x > 416. || y > 480.) projectile.state = 0;
}
}
