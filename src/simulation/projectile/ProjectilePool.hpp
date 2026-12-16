#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/Position.hpp"
#include <array>
#include <optional>
#include <cstring>
#include <stdexcept>

namespace kaikeidou {
enum class BulletClear { RespectProtection, All };

struct Projectile {
    std::uint32_t state = 0, kind = 0, behavior = 0, age = 0;
    std::uint32_t transitionTicks = 0, grazeCooldown = 0;
    std::array<std::uint32_t, 3> color{};
    std::array<std::uint32_t, 2> reserved{};
    std::uint32_t blend = 0, opacity = 0, clearProtected = 0, slot = 0, contactDisabled = 0;
    Position position, velocity;
    std::uint64_t angle = 0, speed = 0, scale = 0;
    std::array<std::uint32_t, 8> counters{};
    std::uint32_t animationTicks = 0, animationFrame = 0;
    std::array<std::uint64_t, 10> values{};

    void clear(BulletClear mode) {
        if (state != 1 && state != 2) return;
        if (mode == BulletClear::RespectProtection && clearProtected) return;
        state = 3;
        transitionTicks = 0;
        behavior = 0;
        if (!blend) blend = 1;
    }
    std::uint32_t& gridCell() { return animationFrame; }
    std::uint32_t& linkedSlot() { return animationFrame; }
    std::uint32_t& beamOrigin() { return animationFrame; }
    std::uint32_t& beamLength() { return animationTicks; }
};
static_assert(sizeof(Projectile) == 240);

struct SecondaryProjectile {
    std::uint32_t active = 0, behavior = 0, age = 0, touching = 0;
    Position position;
    std::uint64_t radius = 0, targetRadius = 0;
    std::array<std::uint64_t, 3> color{};
    std::uint32_t phase = 0;
    std::array<std::uint32_t, 9> counters{};
    std::array<std::uint64_t, 10> values{};
};
static_assert(sizeof(SecondaryProjectile) == 192);

struct ProjectilePools {
    std::array<Projectile, 3000> bullets{};
    std::array<SecondaryProjectile, 32> secondary{};
    std::array<std::uint32_t, 4> cursors{};
    SoundRequests sounds{};

    void clearBullets(BulletClear mode) {
        for (auto& bullet : bullets)
            bullet.clear(mode);
    }
    void clearBubbles() {
        for (auto& bubble : secondary)
            bubble.phase = UINT32_MAX;
    }
};
class ProjectileLinks {
    ProjectilePools& pools;
    std::optional<Projectile> overflow;

    std::uint8_t* tail() const {
        return reinterpret_cast<std::uint8_t*>(&pools.secondary) + sizeof(pools.secondary) - sizeof(Projectile);
    }

public:
    explicit ProjectileLinks(ProjectilePools& pools) : pools(pools) {}
    ProjectileLinks(const ProjectileLinks&) = delete;
    ProjectileLinks& operator=(const ProjectileLinks&) = delete;

    Projectile& operator[](std::uint32_t index) {
        if (index != 0xffffffffu) return pools.bullets[index];
        if (!overflow) std::memcpy(&overflow.emplace(), tail(), sizeof(Projectile));
        return *overflow;
    }

    ~ProjectileLinks() {
        if (overflow) std::memcpy(tail(), &*overflow, sizeof(Projectile));
    }
};

struct ProjectileAllocation {
    std::uint32_t kind = 0;
    std::int32_t group = 0;
    std::array<std::uint32_t, 3> color{};
    std::uint32_t blend = 0, opacity = 0, delayed = 0, sound = 0;
};

inline std::int32_t allocate_projectile(ProjectilePools& pools, const ProjectileAllocation& input) {
    if (input.group > 3 || input.sound >= SoundRequests::channels)
        THKKD_THROW((std::out_of_range("Projectile allocation arguments outside recovered ranges")));
    const auto group = input.group > 0 ? static_cast<std::uint32_t>(input.group) : 0u;
    const auto start = group ? (group - 1) * 1000u : 0u;
    const auto end = group ? group * 1000u : 3000u;
    const auto begin = pools.cursors[group];
    if (begin < start || begin > end) THKKD_THROW((std::out_of_range("Projectile cursor outside group")));
    const auto initialize = [&](std::uint32_t index) {
        auto& bullet = pools.bullets[index];
        bullet.state = input.delayed ? 2u : 1u;
        bullet.age = 0;
        bullet.transitionTicks = 0;
        bullet.grazeCooldown = 0;
        bullet.kind = input.kind;
        bullet.blend = input.blend;
        bullet.opacity = input.opacity;
        bullet.clearProtected = 0;
        bullet.contactDisabled = 0;
        bullet.scale = fp::bits(1.0);
        bullet.slot = index;
        pools.cursors[group] = index + 1;
        if (pools.cursors[group] == end) {
            // 原分组分配路径在到达组尾时写的是总游标；保留这一行为。
            pools.cursors[0] = group ? start : 0u;
        }
        bullet.color = input.color;
        pools.sounds.raise(input.sound);
        return static_cast<std::int32_t>(index);
    };
    for (auto i = begin; i < end; ++i)
        if (!pools.bullets[i].state) return initialize(i);
    for (auto i = start; i < begin; ++i)
        if (!pools.bullets[i].state) return initialize(i);
    return -1;
}

template <class Dispatch> void update_projectiles(ProjectilePools& pools, Dispatch&& dispatch) {
    for (std::size_t i = 0; i < pools.bullets.size(); ++i) {
        auto& bullet = pools.bullets[i];
        const auto state = bullet.state;
        const auto kind = bullet.kind;
        if (state == 1) {
            dispatch(bullet.behavior, static_cast<std::uint32_t>(i));
            bullet.age = bullet.age + 1u;
        } else if (state == 2 || state == 3) {
            const auto time = bullet.transitionTicks + 1u;
            bullet.transitionTicks = time;
            if (state == 2) {
                const auto boundary = kind == 22 ? 89u : (kind == 18 || kind == 26 || kind == 30 ? 29u : 9u);
                if (time == boundary) bullet.state = 1;
            } else if (time == (kind == 22 ? 90u : 10u))
                bullet.state = 0;
        }
    }
    for (std::size_t i = 0; i < pools.secondary.size(); ++i) {
        auto& item = pools.secondary[i];
        if (item.active == 1) {
            dispatch(item.behavior, static_cast<std::uint32_t>(i));
            item.age = item.age + 1u;
        }
    }
}
}
