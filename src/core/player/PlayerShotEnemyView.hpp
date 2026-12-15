#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/entities/EnemyPool.hpp"
#include <cstring>

namespace kaikeidou {
struct PlayerShotEnemyView {
    std::uint32_t active = 0, kind = 0, id = 0;
    Position position;

    PlayerShotEnemyView(const EnemyPool& pool, std::uint32_t index, const Enemy* prefix, const PlayerState* player) {
        if (index == pool.enemies.size()) {
            active = player->state;
            kind = player->stateTicks;
            id = player->continues;
            position.x = player->bombCaption.y;
            std::memcpy(&position.y, player->bombName.data(), sizeof(position.y));
        } else {
            const auto& enemy = index == 0xffffffffu ? *prefix : pool.enemies[index];
            active = enemy.active;
            kind = enemy.kind;
            id = enemy.id;
            position = enemy.position;
        }
    }
};
}
