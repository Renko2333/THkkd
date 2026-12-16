#pragma once
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/math/Random.hpp"

namespace kaikeidou {
inline void advanceProjectileAnimation(ProjectilePools& pools, Random& random, RandomPrecision precision) {
    constexpr auto groupSize = ProjectilePools::groupSize;
    std::array<std::uint16_t, groupSize> deferred;
    const auto restart = [&](Projectile& shot) { shot.animationTicks = random.integer_bits(5, precision, true); };
    for (unsigned base = 0; base < pools.bullets.size(); base += groupSize) {
        unsigned additiveEnd = 0, overlayBegin = groupSize;
        for (unsigned i = base; i < base + groupSize; ++i) {
            auto& shot = pools.bullets[i];
            if (!shot.occupied()) continue;
            if (shot.kind == BulletKind::DarkHalo && shot.flying()) shot.opacity = 255;
            if (shot.kind != BulletKind::Familiar || ++shot.animationTicks != 10) continue;
            if (++shot.animationFrame == 4) shot.animationFrame = 0;
            switch (shot.layer()) {
            case BulletLayer::Base: restart(shot); break;
            case BulletLayer::Additive: deferred[additiveEnd++] = static_cast<std::uint16_t>(i); break;
            case BulletLayer::Overlay: deferred[--overlayBegin] = static_cast<std::uint16_t>(i); break;
            }
        }
        for (unsigned i = 0; i < additiveEnd; ++i)
            restart(pools.bullets[deferred[i]]);
        for (unsigned i = groupSize; i > overlayBegin; --i)
            restart(pools.bullets[deferred[i - 1]]);
    }
}
}
