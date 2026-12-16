#pragma once
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/player/PlayerState.hpp"

namespace kaikeidou {
class Stage2BossTarget {
    Enemy* next;
    PlayerState& player;
    Stage2BossTarget(Enemy* next, PlayerState& player) : next(next), player(player) {}
    static std::uint64_t pair(std::uint32_t low, std::uint32_t high) { return low | (std::uint64_t(high) << 32); }

public:
    static Stage2BossTarget after(std::uint32_t boss, EnemyPool& enemies, PlayerState& player) {
        const auto slot = boss + 1;
        return {slot == enemies.enemies.size() ? nullptr : &enemies.enemies[slot], player};
    }
    std::uint64_t x() const {
        return next ? pair(next->active, unsigned(next->kind)) : pair(unsigned(player.life), player.stateTicks);
    }
    std::uint64_t y() const {
        return next ? pair(static_cast<std::uint32_t>(next->behavior), next->age)
                    : pair(player.power, player.bossTargetYHigh);
    }
    void setX(std::uint64_t value) const {
        if (next) {
            next->active = std::uint32_t(value);
            next->kind = static_cast<EnemyKind>(std::uint32_t(value >> 32));
        } else {
            player.life = static_cast<PlayerLife>(std::uint32_t(value));
            player.stateTicks = std::uint32_t(value >> 32);
        }
    }
    void setY(std::uint64_t value) const {
        if (next) {
            next->behavior = static_cast<EnemyBehavior>(std::uint32_t(value));
            next->age = std::uint32_t(value >> 32);
        } else {
            player.power = std::uint32_t(value);
            player.bossTargetYHigh = std::uint32_t(value >> 32);
        }
    }
};
}
