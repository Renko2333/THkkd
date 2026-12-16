#include "simulation/projectile/ProjectilePool.hpp"
#include <type_traits>

namespace kaikeidou {
namespace {
template <bool load> void shareLink(Projectile& shot, ProjectilePools& pool) {
    auto& link = pool.bubbles[pool.bubbles.size() - 2].values;
    auto& bubble = pool.bubbles.back();
    const auto assign = [](auto& a, auto& b) {
        if constexpr (load)
            a = static_cast<std::remove_reference_t<decltype(a)>>(b);
        else
            b = static_cast<std::remove_reference_t<decltype(b)>>(a);
    };
    const auto pair = [](auto& low, auto& high, std::uint64_t& value) {
        if constexpr (load) {
            low = static_cast<std::remove_reference_t<decltype(low)>>(std::uint32_t(value));
            high = static_cast<std::remove_reference_t<decltype(high)>>(value >> 32);
        } else
            value = std::uint32_t(low) | (std::uint64_t(high) << 32);
    };
    pair(shot.phase, shot.kind, link[4]);
    pair(shot.behavior, shot.age, link[5]);
    pair(shot.transitionTicks, shot.grazeCooldown, link[6]);
    pair(shot.color[0], shot.color[1], link[7]);
    if constexpr (load) {
        shot.color[2] = std::uint32_t(link[8]);
        shot.blend = std::uint32_t(link[9] >> 32);
    } else {
        link[8] = (link[8] & 0xffffffff00000000ull) | shot.color[2];
        link[9] = std::uint32_t(link[9]) | (std::uint64_t(shot.blend) << 32);
    }
    assign(shot.opacity, bubble.active);
    assign(shot.clearProtected, bubble.behavior);
    assign(shot.slot, bubble.age);
    assign(shot.contactDisabled, bubble.touching);
    assign(shot.position, bubble.position);
    assign(shot.velocity.x, bubble.radius);
    assign(shot.velocity.y, bubble.targetRadius);
    assign(shot.angle, bubble.color[0]);
    assign(shot.speed, bubble.color[1]);
    assign(shot.scale, bubble.color[2]);
    assign(shot.counters[0], bubble.phase);
    for (unsigned i = 1; i < shot.counters.size(); ++i)
        assign(shot.counters[i], bubble.counters[i - 1]);
    assign(shot.animationTicks, bubble.counters[7]);
    assign(shot.animationFrame, bubble.counters[8]);
    assign(shot.values, bubble.values);
}
}
Projectile& ProjectileLinks::missing() {
    if (!overflow) shareLink<true>(overflow.emplace(), pools);
    return *overflow;
}
void ProjectileLinks::storeMissing() {
    shareLink<false>(*overflow, pools);
}
}
