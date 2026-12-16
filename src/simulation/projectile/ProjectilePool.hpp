#pragma once
#include "simulation/projectile/BulletKind.hpp"
#include "simulation/projectile/ProjectileBehavior.hpp"
#include "simulation/projectile/BubbleBehavior.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/Position.hpp"
#include <array>
#include <optional>

namespace kaikeidou {
enum class BulletClear { RespectProtection, All };

enum class BulletLayer { Base, Additive, Overlay };
enum class BulletPhase : std::uint32_t { Free, Flying, Appearing, Clearing };

struct Projectile {
    BulletPhase phase = BulletPhase::Free;
    BulletKind kind = BulletKind::Pellet;
    ProjectileBehavior behavior = ProjectileBehavior::StraightUpLeft;
    std::uint32_t age = 0;
    std::uint32_t transitionTicks = 0, grazeCooldown = 0;
    std::array<std::uint32_t, 3> color{};
    std::uint32_t blend = 0, opacity = 0, clearProtected = 0, slot = 0, contactDisabled = 0;
    Position position, velocity;
    std::uint64_t angle = 0, speed = 0, scale = 0;
    std::array<std::uint32_t, 8> counters{};
    std::uint32_t animationTicks = 0, animationFrame = 0;
    std::array<std::uint64_t, 10> values{};

    bool flying() const { return phase == BulletPhase::Flying; }
    bool occupied() const { return phase != BulletPhase::Free; }

    BulletLayer layer() const {
        if (!flying()) return BulletLayer::Overlay;
        if (!blend) return BulletLayer::Base;
        if (blend == 2 && opacity == 255) return BulletLayer::Additive;
        return BulletLayer::Overlay;
    }

    void clear(BulletClear mode) {
        if (!flying() && phase != BulletPhase::Appearing) return;
        if (mode == BulletClear::RespectProtection && clearProtected) return;
        phase = BulletPhase::Clearing;
        transitionTicks = 0;
        behavior = ProjectileBehavior::StraightUpLeft;
        if (!blend) blend = 1;
    }
    std::uint32_t& gridCell() { return animationFrame; }
    std::uint32_t& linkedSlot() { return animationFrame; }
    std::uint32_t& beamOrigin() { return animationFrame; }
    std::uint32_t& beamLength() { return animationTicks; }
};

struct Bubble {
    std::uint32_t active = 0;
    BubbleBehavior behavior = BubbleBehavior::Inactive;
    std::uint32_t age = 0, touching = 0;
    Position position;
    std::uint64_t radius = 0, targetRadius = 0;
    std::array<std::uint64_t, 3> color{};
    BubblePhase phase = BubblePhase::Forming;
    std::array<std::uint32_t, 9> counters{};
    std::array<std::uint64_t, 10> values{};
};

struct ProjectilePools {
    static constexpr unsigned groupSize = 1000;
    static constexpr unsigned groupCount = 3;
    std::array<Projectile, groupSize * groupCount> bullets{};
    std::array<Bubble, 32> bubbles{};
    std::array<std::uint32_t, groupCount + 1> cursors{};
    SoundRequests sounds{};

    const Position& linkPosition(std::uint32_t slot) const {
        return slot == UINT32_MAX ? bubbles.back().position : bullets[slot].position;
    }
    void clearBullets(BulletClear mode) {
        for (auto& bullet : bullets)
            bullet.clear(mode);
    }
    void clearBubbles() {
        for (auto& bubble : bubbles)
            bubble.phase = BubblePhase::Clearing;
    }
};
class ProjectileLinks {
    ProjectilePools& pools;
    std::optional<Projectile> overflow;

    Projectile& missing();
    void storeMissing();

public:
    explicit ProjectileLinks(ProjectilePools& pools) : pools(pools) {}
    ProjectileLinks(const ProjectileLinks&) = delete;
    ProjectileLinks& operator=(const ProjectileLinks&) = delete;

    Projectile& operator[](std::uint32_t index) { return index == UINT32_MAX ? missing() : pools.bullets[index]; }
    ~ProjectileLinks() {
        if (overflow) storeMissing();
    }
};

struct ProjectileAllocation {
    BulletKind kind = BulletKind::Pellet;
    std::int32_t group = 0;
    std::array<std::uint32_t, 3> color{};
    std::uint32_t blend = 0, opacity = 0, delayed = 0;
    SoundCue sound = SoundCue::Volley;
};

inline std::int32_t allocate_projectile(ProjectilePools& pools, const ProjectileAllocation& input) {
    const auto group = input.group > 0 ? static_cast<std::uint32_t>(input.group) : 0u;
    const auto start = group ? (group - 1) * ProjectilePools::groupSize : 0u;
    const auto end = group ? group * ProjectilePools::groupSize : static_cast<unsigned>(pools.bullets.size());
    const auto begin = pools.cursors[group];
    const auto initialize = [&](std::uint32_t index) {
        auto& bullet = pools.bullets[index];
        bullet.phase = input.delayed ? BulletPhase::Appearing : BulletPhase::Flying;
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
        if (!pools.bullets[i].occupied()) return initialize(i);
    for (auto i = start; i < begin; ++i)
        if (!pools.bullets[i].occupied()) return initialize(i);
    return -1;
}
}
