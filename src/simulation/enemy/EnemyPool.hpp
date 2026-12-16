#pragma once
#include "simulation/enemy/EnemyKind.hpp"
#include "simulation/enemy/EnemyBehavior.hpp"
#include "simulation/Position.hpp"
#include <array>

namespace kaikeidou {
struct AxisDivisors {
    std::uint64_t x, y;
};

struct EnemyMotion {
    std::uint64_t& targetX;
    std::uint64_t& targetY;
    std::uint64_t& divisorX;
    std::uint64_t& divisorY;
    void target(Position p) const {
        targetX = p.x;
        targetY = p.y;
    }
    void easeBy(AxisDivisors divisors) const {
        divisorX = divisors.x;
        divisorY = divisors.y;
    }
};

struct EnemyParameters {
    std::array<std::uint32_t, 10> counters{};
    std::array<std::uint64_t, 10> values{};
};

struct Enemy {
    std::uint32_t active = 0;
    EnemyKind kind = EnemyKind::Red;
    EnemyBehavior behavior = EnemyBehavior::Idle;
    std::uint32_t age = 0;
    EnemyFacing facing = EnemyFacing::Still;
    std::uint32_t hp = 0, maxHp = 0, drops = 0;
    std::uint32_t sprite = 0, id = 0, contactDisabled = 0;
    BossPose pose = BossPose::Idle;
    std::uint32_t poseTicks = 0, poseFrame = 0;
    Position position, velocity;
    std::uint64_t bossPreviousX = 0, previousX = 0;
    EnemyParameters parameters;

    bool isBoss() const { return kind >= EnemyKind::FirstBoss && kind < EnemyKind::SummonedRed; }
    bool summoned() const { return kind >= EnemyKind::SummonedRed; }
    unsigned color() const { return summoned() ? summonedColor(kind) : unsigned(kind); }
    BossId bossId() const { return static_cast<BossId>(unsigned(kind) - unsigned(EnemyKind::FirstBoss)); }

    void startPose(BossPose next) {
        pose = next;
        poseTicks = 0;
        poseFrame = 0;
    }
    bool movingPose() const { return pose == BossPose::MoveRight || pose == BossPose::MoveLeft; }
    bool castingPose() const {
        return pose == BossPose::Cast || pose == BossPose::Loop || pose == BossPose::LoopMirrored;
    }

    EnemyMotion motion() {
        auto& values = parameters.values;
        return {values[0], values[1], values[2], values[3]};
    }
    void approach(Position destination) {
        behavior = EnemyBehavior::Approach;
        motion().target(destination);
    }
    void approach(Position destination, AxisDivisors divisors) {
        behavior = EnemyBehavior::ApproachByAxis;
        auto path = motion();
        path.target(destination);
        path.easeBy(divisors);
    }
    void approachDamped(Position destination, std::uint64_t divisor) {
        behavior = EnemyBehavior::DampedApproach;
        auto path = motion();
        path.target(destination);
        path.divisorX = divisor;
    }
    void setup(EnemyKind type, std::uint32_t health, std::uint32_t items, EnemyBehavior pattern) {
        kind = type;
        maxHp = health;
        hp = health;
        drops = items;
        behavior = pattern;
    }
};
struct EnemyPool {
    std::array<Enemy, 80> enemies{};
    std::uint32_t next_id = 0;
    Enemy overflow;

    Enemy& slot(std::uint32_t index) { return index == UINT32_MAX ? overflow : enemies[index]; }
    const Enemy& slot(std::uint32_t index) const { return index == UINT32_MAX ? overflow : enemies[index]; }

    std::uint32_t indexOf(const Enemy* enemy) const { return static_cast<std::uint32_t>(enemy - enemies.data()); }

    std::uint32_t claim() {
        for (unsigned index = 0; index < enemies.size(); ++index) {
            auto& enemy = enemies[index];
            if (enemy.active) continue;
            enemy.active = 1;
            return index;
        }
        return UINT32_MAX;
    }
    std::uint32_t spawnSlot() {
        const auto index = claim();
        if (index == UINT32_MAX) return index;
        auto& enemy = enemies[index];
        enemy.age = 0;
        enemy.kind = EnemyKind::Red;
        enemy.maxHp = 60;
        enemy.hp = 60;
        enemy.drops = 1;
        enemy.id = next_id;
        enemy.contactDisabled = 0;
        if (++next_id == 1000) next_id = 0;
        return index;
    }
    Enemy* spawn() {
        const auto index = spawnSlot();
        return index == UINT32_MAX ? nullptr : &enemies[index];
    }
    Enemy* spawn(EnemyKind kind, std::uint32_t hp, std::uint32_t drops, EnemyBehavior behavior) {
        auto* enemy = spawn();
        if (enemy) enemy->setup(kind, hp, drops, behavior);
        return enemy;
    }

    void reset() {
        enemies.fill({});
        next_id = 0;
        overflow.active = overflow.age = 0;
        overflow.kind = EnemyKind::Red;
        overflow.behavior = EnemyBehavior::Idle;
    }
};
}
