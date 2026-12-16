#pragma once
#include "simulation/player/PlayerState.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
namespace kaikeidou {
inline std::uint32_t markBubbleContacts(ProjectilePools& pools, const PlayerState& player, unsigned precision) {
    using namespace binary_float;
    std::uint32_t count = 0;
    const auto subtract = [&](std::uint64_t a, std::uint64_t b) {
        auto right = binary64(b);
        right.negative = !right.negative;
        return to_binary64(add(binary64(a), right, precision));
    };
    for (std::size_t i = 0; i < 32; ++i) {
        auto& circle = pools.secondary[i];
        if (circle.active != 1) continue;
        const auto dx = subtract(player.position.x, circle.position.x);
        const auto dy = subtract(player.position.y, circle.position.y);
        const auto square = to_binary64(add(multiply(binary64(dx), binary64(dx), precision),
                                            multiply(binary64(dy), binary64(dy), precision), precision));
        const auto distance = to_binary64(finite_square_root(square, precision));
        if (crt_sse2::real(circle.radius) > crt_sse2::real(distance)) {
            circle.touching = 1;
            ++count;
        }
    }
    return count;
}
}
