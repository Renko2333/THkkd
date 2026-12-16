#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/projectile/BubbleContact.hpp"
#include "simulation/projectile/ProjectileCollisionRadii.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/math/CircleCollision.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectilePool.hpp"

namespace kaikeidou {
inline std::uint32_t enemyContactRadius(EnemyKind type) {
    const auto kind = signedWord(unsigned(type));
    if (kind <= unsigned(EnemyKind::Orange)) return 16;
    if (type == EnemyKind::Large) return 24;
    if (kind <= 19) return 32;
    return 16;
}
inline void update_player_collision(PlayerState& player, EnemyPool& enemies, ProjectilePools& projectiles,
                                    StageState& state, bool casting, bool practiceInvincibility,
                                    unsigned precision) {
    if (practiceInvincibility && state.practice != 0) return;
    const auto hit = [&]() {
        player.life = PlayerLife::Hit;
        player.stateTicks = 0;
        projectiles.sounds.raise(SoundCue::PlayerDeath);
    };
    const auto overlap = [&](std::uint64_t x, std::uint64_t y, std::uint64_t radius) {
        return circles_overlap(x, y, player.position.x, player.position.y, radius, player.hitRadius, precision);
    };
    for (std::size_t index = 0; index < projectiles.bullets.size(); ++index) {
        auto& bullet = projectiles.bullets[index];
        if (!bullet.flying() || bullet.contactDisabled != 0) continue;
        const auto kind = bullet.kind;
        const auto& radii = projectileRadii[unsigned(kind)];
        if (!overlap(bullet.position.x, bullet.position.y, fp::bits(radii.graze))) continue;
        if (kind == BulletKind::Oxygen) {
            if (bullet.animationFrame == 0) {
                bullet.animationFrame = 1;
                player.graze = player.graze + 1u;
                player.score = player.score + 10u;
                projectiles.sounds.raise(SoundCue::Graze);
                const auto resource = player.oxygen;
                player.oxygen = resource - 1u;
                if (signedWord(resource) <= 0) {
                    const auto lives = player.lives;
                    player.lives = lives - 1u;
                    if (signedWord(lives) <= 0) {
                        state.status = BattleStatus::ChallengeDefeated;
                    } else
                        player.oxygen = player.oxygen + 64u;
                }
            }
        } else {
            const auto timer = bullet.grazeCooldown;
            bullet.grazeCooldown = timer - 1u;
            if (timer == 0) {
                bullet.grazeCooldown = 60;
                player.graze = player.graze + 1u;
                player.score = player.score + 10u;
                projectiles.sounds.raise(SoundCue::Graze);
                if (signedRemainder(player.graze, player.grazePerOxygen) == 0) player.oxygen = player.oxygen + 1u;
            }
        }
        if (overlap(bullet.position.x, bullet.position.y, fp::bits(radii.hit))) {
            projectiles.bullets[index].clear(BulletClear::RespectProtection);
            if (player.vulnerable()) {
                hit();
                return;
            }
        }
    }
    if (!player.vulnerable()) return;
    for (const auto& enemy : enemies.enemies) {
        if (enemy.active != 1 || enemy.contactDisabled != 0) continue;
        const auto radius = binary_float::to_binary64(binary_float::integer(enemyContactRadius(enemy.kind) - 8u));
        if (overlap(enemy.position.x, enemy.position.y, radius)) {
            hit();
            return;
        }
    }
    const auto stage = state.index, part = state.part;
    const bool special = (stage == 4 && part == 3) ||
                         (stage == 5 && part == 1 && state.phase<Stage6Midboss>() == Stage6Midboss::SilentSiren) ||
                         state.marineBenefit() ||
                         (stage == 6 && part == 3 &&
                          (state.phase<ExtraAttack>() == ExtraAttack::Physics ||
                           state.phase<ExtraAttack>() == ExtraAttack::Dance)) ||
                         (stage == 7 && static_cast<Challenge>(part) == Challenge::Origin &&
                          state.phase<ChallengePhase>() == ChallengePhase::Attack && state.loadout.character != 2);
    if (special && casting && markBubbleContacts(projectiles, player, precision) == 0) hit();
}
}
