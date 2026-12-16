#pragma once
#include "simulation/enemy/EnemyBehavior.hpp"
#include "simulation/Position.hpp"
#include <array>

namespace kaikeidou {
struct EnemyParameters {
    std::array<std::uint32_t, 10> counters{};
    std::array<std::uint64_t, 10> values{};
};

struct Enemy {
    std::uint32_t active = 0, kind = 0;
    EnemyBehavior behavior = EnemyBehavior::Idle;
    std::uint32_t age = 0;
    std::uint32_t facing = 0, hp = 0, maxHp = 0, drops = 0;
    std::uint32_t sprite = 0, id = 0, contactDisabled = 0;
    std::uint32_t animation = 0, animationTicks = 0, animationFrame = 0;
    Position position, velocity;
    struct {
        std::uint32_t phase = 0, timer = 0, selection = 0;
        std::array<std::uint32_t, 3> reserved{};
    } transition;
    std::uint64_t bossPreviousX = 0, previousX = 0;
    EnemyParameters parameters;

    void setup(std::uint32_t type, std::uint32_t health, std::uint32_t items, EnemyBehavior pattern) {
        kind = type;
        maxHp = health;
        hp = health;
        drops = items;
        behavior = pattern;
    }
};
static_assert(sizeof(Enemy) == 248);
struct EnemyPool {
    std::array<Enemy, 80> enemies{};
    std::uint32_t next_id = 0;
    Enemy overflow;

    Enemy& slot(std::uint32_t index) { return index == UINT32_MAX ? overflow : enemies[index]; }
    const Enemy& slot(std::uint32_t index) const { return index == UINT32_MAX ? overflow : enemies[index]; }

    std::uint32_t indexOf(const Enemy* enemy) const { return static_cast<std::uint32_t>(enemy - enemies.data()); }

    Enemy* spawn();
    Enemy* spawn(std::uint32_t kind, std::uint32_t hp, std::uint32_t drops, EnemyBehavior behavior) {
        auto* enemy = spawn();
        if (enemy) enemy->setup(kind, hp, drops, behavior);
        return enemy;
    }

    void reset() {
        enemies.fill({});
        next_id = 0;
        overflow.active = overflow.kind = overflow.age = 0;
        overflow.behavior = EnemyBehavior::Idle;
    }
};
inline std::int32_t allocate_enemy(EnemyPool& pool) {
    for (std::size_t i = 0; i < pool.enemies.size(); ++i) {
        auto& enemy = pool.enemies[i];
        if (enemy.active) continue;
        enemy.active = 1;
        enemy.age = 0;
        enemy.kind = 0;
        enemy.maxHp = 60;
        enemy.hp = 60;
        enemy.drops = 1;
        enemy.id = pool.next_id;
        enemy.contactDisabled = 0;
        ++pool.next_id;
        if (pool.next_id == 1000) pool.next_id = 0;
        return static_cast<std::int32_t>(i);
    }
    return -1;
}

inline Enemy* EnemyPool::spawn() {
    const auto index = allocate_enemy(*this);
    return index < 0 ? nullptr : &enemies[index];
}
}
