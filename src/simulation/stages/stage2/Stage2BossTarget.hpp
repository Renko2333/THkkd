#pragma once
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/player/PlayerState.hpp"

namespace kaikeidou {
struct Stage2BossTarget {
    struct Coordinate {
        std::uint32_t& low;
        std::uint32_t& high;

        std::uint64_t read() const { return low | (std::uint64_t(high) << 32); }
        void set(std::uint64_t value) const {
            low = std::uint32_t(value);
            high = std::uint32_t(value >> 32);
        }
    };
    Coordinate x, y;

    static Stage2BossTarget after(std::uint32_t boss, EnemyPool& enemies, PlayerState& player) {
        const std::uint32_t slot = boss + 1;
        if (slot == enemies.enemies.size())
            return {{player.state, player.stateTicks}, {player.power, player.bossTargetYHigh}};
        auto& e = enemies.enemies[slot];
        return {{e.active, e.kind}, {e.behavior, e.age}};
    }
};
}
