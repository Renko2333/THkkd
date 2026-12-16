#pragma once
#include "simulation/player/Loadout.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/player/PlayerBomb.hpp"
#include "simulation/player/PlayerShotHit.hpp"
#include "simulation/math/PolygonCircleCollision.hpp"
namespace kaikeidou {
inline bool player_bomb_projectile_visible(const Projectile& projectile) {
    const auto x = fp::real(projectile.position.x), y = fp::real(projectile.position.y);
    return x > 0. && x < 384. && y > 0. && y < 448.;
}
inline void hit_player_bombs(const PlayerBombPool& pool, const PlayerState& player, const Loadout& loadout,
                             EnemyPool& enemies, ProjectilePools& projectiles, BattleActions& actions,
                             unsigned precision) {
    if (player.bombTicks == 0) return;
    using player_shot_hit_detail::distance;
    const PreciseMath m{precision};
    const auto type = loadout.type();
    if (type == ShotType::ReimuA) {
        std::array<std::array<std::uint64_t, 2>, 4> vertices{};
        for (std::uint32_t i = 0; i < 4; ++i) {
            const auto angle =
                m.store(m.add(m.add(m.div(m.mul(m.integer(i), m.constant(angle::pi)), m.constant(2.)),
                                    m.load(pool.bombs[0].spin)),
                              m.constant(angle::quarterPi)));
            const auto scale = m.store(m.mul(m.load(pool.bombs[0].scale), m.constant(50.)));
            const auto radius = m.store(m.mul(finite_square_root(fp::bits(2.), precision), m.load(scale)));
            vertices[i][0] =
                m.store(m.add(m.mul(trig::cosine(angle), m.load(radius)), m.load(pool.bombs[0].position.x)));
            vertices[i][1] =
                m.store(m.add(m.mul(trig::sine(angle), m.load(radius)), m.load(pool.bombs[0].position.y)));
        }
        for (std::uint32_t i = 0; i < enemies.enemies.size(); ++i) {
            const auto& e = enemies.enemies[i];
            if (e.active != 1 || !player_bomb_enemy_visible(e)) continue;
            const auto x = fp::stored(e.position.x), y = fp::stored(e.position.y);
            const auto radius = m.store(m.mul(m.integer(enemy_contact_radius(e.kind)), m.constant(.5)));
            if (polygon_circle_overlap(vertices, x, y, radius, precision)) actions.damage(i, 24);
        }
        for (std::size_t i = 0; i < projectiles.bullets.size(); ++i) {
            const auto& bullet = projectiles.bullets[i];
            if (bullet.state != 1 || !player_bomb_projectile_visible(bullet)) continue;
            if (polygon_circle_overlap(vertices, fp::stored(bullet.position.x), fp::stored(bullet.position.y), 0,
                                       precision))
                projectiles.bullets[i].clear(BulletClear::RespectProtection);
        }
        return;
    }
    if (type == ShotType::MarisaC) {
        const auto centerColumn = pool.bombs[0].column();
        const auto centerRow = pool.bombs[0].row;
        const auto strength = [](std::uint32_t center, std::uint32_t cell) {
            const auto difference = center - cell;
            return 7u - (difference >> 31 ? 0u - difference : difference);
        };
        for (std::uint32_t i = 0; i < enemies.enemies.size(); ++i) {
            const auto& e = enemies.enemies[i];
            if (e.active != 1 || !player_bomb_enemy_visible(e)) continue;
            const auto column =
                floor_to_int32(m.store(m.div(m.add(m.load(e.position.x), m.constant(32.)), m.constant(64.))));
            const auto row = floor_to_int32(m.store(m.div(m.load(e.position.y), m.constant(64.))));
            actions.damage(i, strength(centerColumn, column) + strength(centerRow, row));
        }
        projectiles.clearBullets(BulletClear::RespectProtection);
        return;
    }
    std::size_t count = 0;
    std::uint64_t PlayerBomb::*radiusField = &PlayerBomb::scale;
    double factor = 1.;
    std::uint32_t amount = 0;
    bool enemy_radius = false, active_enemy_bomb = false;
    switch (type) {
    case ShotType::ReimuB:
        count = 8;
        radiusField = &PlayerBomb::orbScale;
        factor = 32.;
        amount = 20;
        enemy_radius = true;
        break;
    case ShotType::ReimuC:
        count = 1;
        radiusField = &PlayerBomb::radius;
        factor = 128.;
        amount = 24;
        enemy_radius = true;
        break;
    case ShotType::MarisaA:
        count = 2;
        factor = 64.;
        amount = 48;
        enemy_radius = true;
        break;
    case ShotType::MarisaB:
        count = 30;
        factor = 128.;
        amount = 2;
        active_enemy_bomb = true;
        break;
    case ShotType::SanaeA:
        count = 30;
        factor = 16.;
        amount = 8;
        active_enemy_bomb = true;
        break;
    case ShotType::SanaeB:
        count = 30;
        radiusField = &PlayerBomb::radius;
        amount = 12;
        active_enemy_bomb = true;
        break;
    case ShotType::SanaeC:
        count = 1;
        factor = 100.;
        enemy_radius = true;
        break;
    default: return;
    }
    for (std::size_t index = 0; index < count; ++index) {
        const auto& b = pool.bombs[index];
        for (std::uint32_t i = 0; i < enemies.enemies.size(); ++i) {
            const auto& e = enemies.enemies[i];
            if (e.active != 1 || !player_bomb_enemy_visible(e)) continue;
            if (active_enemy_bomb && b.active != 1) continue;
            const auto d = distance(m, b.position.x, b.position.y, e.position.x, e.position.y);
            auto radius = type == ShotType::SanaeB ? m.load(b.*radiusField)
                                                   : m.mul(m.load(b.*radiusField), m.constant(factor));
            if (enemy_radius) {
                radius = m.load(m.store(radius));
                radius = m.add(m.mul(m.integer(enemy_contact_radius(e.kind)), m.constant(.5)), radius);
            }
            if (m.lessEqual(m.load(d), radius)) actions.damage(i, type == ShotType::SanaeC ? b.strength : amount);
        }
        for (std::size_t i = 0; i < projectiles.bullets.size(); ++i) {
            const auto& bullet = projectiles.bullets[i];
            if (bullet.state != 1 || !player_bomb_projectile_visible(bullet)) continue;
            const auto d = distance(m, b.position.x, b.position.y, bullet.position.x, bullet.position.y);
            const auto radius = type == ShotType::SanaeB ? m.load(b.*radiusField)
                                                         : m.mul(m.load(b.*radiusField), m.constant(factor));
            if (m.lessEqual(m.load(d), radius)) projectiles.bullets[i].clear(BulletClear::RespectProtection);
        }
    }
}
}
