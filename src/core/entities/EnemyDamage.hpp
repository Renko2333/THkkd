// 恢复 0x0065b830..0x0065b8d4，保持声音、保护判断、扣血、加分与死亡检查的顺序。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/entities/EnemyPool.hpp"

namespace kaikeidou {
struct EnemyDamageContext {
    std::uint32_t immunity = 0, secondsRemaining = 0, duration = 0, graceSeconds = 0;
};
struct EnemyDamageServices {
    virtual ~EnemyDamageServices() = default;
    virtual void check_enemy_death(std::uint32_t slot) = 0;
};
inline void apply_enemy_damage(EnemyPool& enemies, PlayerState& player, std::array<std::uint32_t, 100>& sounds,
    const EnemyDamageContext& context, std::uint32_t slot, std::uint32_t damage, EnemyDamageServices& services) {
    sounds[22] = 1;
    auto& enemy = enemies.enemies.at(slot);
    const auto signed_word = [](std::uint32_t value) {
        return value >> 31 ? static_cast<std::int64_t>(value) - 0x100000000ll : static_cast<std::int64_t>(value);
    };
    const auto kind = enemy.kind;
    const auto elapsed = context.duration - context.secondsRemaining;
    if (kind >= 10 && kind <= 99 &&
        (signed_word(elapsed) <= signed_word(context.graceSeconds) || signed_word(context.immunity) >= 1)) {
        if (context.immunity != 2) player.score = player.score + 10u;
        return;
    }
    enemy.hp = enemy.hp - damage;
    player.score = player.score + 10u;
    services.check_enemy_death(slot);
}
}
