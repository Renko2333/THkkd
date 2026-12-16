// 恢复 0x00658f10 的擦弹与受击，以及 0x00657e90 的敌人接触半径选择。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/projectile/BubbleContact.hpp"
#include "simulation/projectile/ProjectileCollisionRadii.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/ThrowGuard.hpp"
#include "simulation/math/CircleCollision.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include <stdexcept>

namespace kaikeidou {
inline std::uint32_t enemy_contact_radius(std::uint32_t kind_bits) {
    const auto kind = signedWord(kind_bits);
    if (kind <= 4) return 16;
    if (kind == 5) return 24;
    if (kind <= 19) return 32;
    return 16;
}
inline void update_player_collision(PlayerState& player, EnemyPool& enemies, ProjectilePools& projectiles,
                                    StageState& state, bool casting, bool practiceInvincibility,
                                    unsigned precision) {
    if (practiceInvincibility && state.practice != 0) return;
    const auto hit = [&]() {
        player.state = 1;
        player.stateTicks = 0;
        projectiles.sounds.raise(SoundCue::PlayerDeath);
    };
    const auto overlap = [&](std::uint64_t x, std::uint64_t y, std::uint64_t radius) {
        return circles_overlap(x, y, player.position.x, player.position.y, radius, player.hitRadius, precision);
    };
    for (std::size_t index = 0; index < projectiles.bullets.size(); ++index) {
        auto& bullet = projectiles.bullets[index];
        if (bullet.state != 1 || bullet.contactDisabled != 0) continue;
        const auto kind = bullet.kind;
        const auto& radii = projectileRadii[kind];
        if (!overlap(bullet.position.x, bullet.position.y, fp::bits(radii.graze))) continue;
        if (kind == 34) {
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
                        state.scene = 5;
                        state.scene_phase = 0;
                        state.scene_selection = 0;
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
                const auto numerator = signedWord(player.graze), denominator = signedWord(player.grazePerOxygen);
                if (denominator == 0 || (numerator == -0x80000000ll && denominator == -1))
                    THKKD_THROW(
                        (std::domain_error("Collision graze division raises original x86 divide exception")));
                if (numerator % denominator == 0) player.oxygen = player.oxygen + 1u;
            }
        }
        if (overlap(bullet.position.x, bullet.position.y, fp::bits(radii.hit))) {
            projectiles.bullets[index].clear(BulletClear::RespectProtection);
            if (player.state == 0 && player.invincibility == 0) {
                hit();
                return;
            }
        }
    }
    if (player.state != 0 || player.invincibility != 0) return;
    for (const auto& enemy : enemies.enemies) {
        if (enemy.active != 1 || enemy.contactDisabled != 0) continue;
        const auto radius = binary_float::to_binary64(binary_float::integer(enemy_contact_radius(enemy.kind) - 8u));
        if (overlap(enemy.position.x, enemy.position.y, radius)) {
            hit();
            return;
        }
    }
    const auto stage = state.index, part = state.part;
    const bool special = (stage == 4 && part == 3) ||
                         (stage == 5 && part == 1 && state.phase<Stage6Midboss>() == Stage6Midboss::SilentSiren) ||
                         (stage == 5 && part == 3 && state.phase<Stage6Attack>() == Stage6Attack::MarineBenefit) ||
                         (stage == 6 && part == 3 &&
                          (state.phase<ExtraAttack>() == ExtraAttack::Physics ||
                           state.phase<ExtraAttack>() == ExtraAttack::Dance)) ||
                         (stage == 7 && static_cast<Challenge>(part) == Challenge::Origin &&
                          state.phase<ChallengePhase>() == ChallengePhase::Attack && state.character != 2);
    if (special && casting && markBubbleContacts(projectiles, player, precision) == 0) hit();
}
}
