#pragma once
#include "simulation/player/PlayerState.hpp"
#include "simulation/enemy/EnemyPool.hpp"

namespace kaikeidou {
struct PlayerShotEnemyView {
    std::uint32_t active = 0, id = 0;
    EnemyKind kind = EnemyKind::Red;
    Position position;

    PlayerShotEnemyView(const EnemyPool& pool, std::uint32_t index, const PlayerState& player) {
        if (index == pool.enemies.size()) {
            active = unsigned(player.life);
            kind = static_cast<EnemyKind>(player.stateTicks);
            id = player.continues;
            position.x = player.bombCaption.y;
            position.y = player.shotFallbackY;
        } else {
            const auto& enemy = pool.slot(index);
            active = enemy.active;
            kind = enemy.kind;
            id = enemy.id;
            position = enemy.position;
        }
    }
};
}
