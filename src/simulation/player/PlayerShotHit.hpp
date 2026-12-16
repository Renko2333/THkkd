#pragma once
#include "simulation/player/Loadout.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/player/PlayerShotEnemyView.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/BattleInput.hpp"
#include "simulation/player/PlayerShotPools.hpp"
#include "simulation/player/PlayerShotUpdate.hpp"
#include "simulation/player/PlayerCollision.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/FiniteDivide.hpp"
#include <cmath>

namespace kaikeidou {
namespace player_shot_hit_detail {

inline std::uint32_t count_visible(const EnemyPool& enemies) {
    std::uint32_t count = 0;
    for (const auto& enemy : enemies.enemies)
        if (enemy.active == 1 && player_shot_target_in_view(enemy)) ++count;
    return count;
}
template <class Target>
inline bool rectangle(const WeaponShot& shot, const Target& enemy, const std::array<std::uint32_t, 4>& extents,
                      unsigned precision) {
    const PreciseMath m{precision};
    const auto radius = [&]() { return m.integer(enemy_contact_radius(enemy.kind)); };
    const auto left = m.store(m.sub(m.load(shot.position.x), m.integer(extents[0])));
    if (!m.lessEqual(m.load(left), m.add(radius(), m.load(enemy.position.x)))) return false;
    const auto right = m.store(m.add(m.integer(extents[1]), m.load(shot.position.x)));
    if (!m.lessEqual(m.sub(m.load(enemy.position.x), radius()), m.load(right))) return false;
    const auto top = m.store(m.sub(m.load(shot.position.y), m.integer(extents[2])));
    if (!m.lessEqual(m.load(top), m.add(radius(), m.load(enemy.position.y)))) return false;
    const auto bottom = m.store(m.add(m.integer(extents[3]), m.load(shot.position.y)));
    return m.lessEqual(m.sub(m.load(enemy.position.y), radius()), m.load(bottom));
}
inline std::uint64_t distance(const PreciseMath& m, std::uint64_t ax, std::uint64_t ay, std::uint64_t bx,
                              std::uint64_t by) {
    const auto dx = m.load(m.store(m.sub(m.load(ax), m.load(bx))));
    const auto dy = m.load(m.store(m.sub(m.load(ay), m.load(by))));
    return m.store(finite_square_root(m.store(m.add(m.mul(dx, dx), m.mul(dy, dy))), m.precision));
}
}
inline void hit_player_shots(PlayerShotPools& pools, const OptionsPool& options, EnemyPool& enemies,
                             const PlayerState& player, const Loadout& loadout, bool locked,
                             const BossAttack& attack, const BattleInput& input, BattleActions& actions,
                             RandomPrecision precision) {
    using namespace player_shot_hit_detail;
    const auto working = static_cast<unsigned>(precision);
    const PreciseMath m{working};
    const auto eligible = [](const auto& enemy) { return enemy.active == 1 && player_shot_target_in_view(enemy); };
    const auto radius = [&](const Enemy& enemy) { return m.integer(enemy_contact_radius(enemy.kind)); };
    for (auto& shot : pools.common)
        if (shot.active == 1) {
            for (std::uint32_t slot = 0; slot < 80; ++slot) {
                const auto& enemy = enemies.enemies[slot];
                if (!eligible(enemy)) continue;
                if (!m.lessEqual(m.sub(m.load(shot.position.y), m.constant(32.)),
                                 m.add(radius(enemy), m.load(enemy.position.y))))
                    continue;
                if (!m.lessEqual(m.sub(m.load(shot.position.x), m.constant(6.)),
                                 m.add(radius(enemy), m.load(enemy.position.x))))
                    continue;
                const auto right = m.store(m.add(m.load(shot.position.x), m.constant(6.)));
                if (!m.lessEqual(m.sub(m.load(enemy.position.x), radius(enemy)), m.load(right))) continue;
                const auto bottom = m.store(m.add(m.load(shot.position.y), m.constant(32.)));
                if (!m.lessEqual(m.sub(m.load(enemy.position.y), radius(enemy)), m.load(bottom))) continue;
                shot.active = 0;
                actions.damage(slot, shot.damage);
                break;
            }
        }
    const auto type = loadout.type();
    const auto entity_shots = [&](std::size_t count, std::array<std::uint32_t, 4> extents) {
        for (std::size_t index = 0; index < count; ++index) {
            auto& shot = pools.weapon[index];
            if (shot.active != 1) continue;
            for (std::uint32_t slot = 0; slot < 80; ++slot) {
                if (!eligible(enemies.enemies[slot]) || !rectangle(shot, enemies.enemies[slot], extents, working))
                    continue;
                shot.active = 0;
                actions.damage(slot, shot.damage);
                break;
            }
        }
    };
    const bool firing = !locked && input.down(BattleKey::Shoot);
    const auto option_count = [&]() {
        return signedWord(m.roundedInteger(m.mul(m.integer(player.power), m.constant(.01)), false));
    };
    switch (type) {
    case ShotType::ReimuA: entity_shots(40, {{4, 4, 32, 32}}); break;
    case ShotType::ReimuB:
        for (std::size_t group = 0; group < 4; ++group) {
            const auto slot = options.options[group].target;
            const PlayerShotEnemyView target(enemies, slot, player);
            if (!eligible(target)) continue;
            for (std::size_t index = 0; index < 20; ++index) {
                auto& shot = pools.weapon[group * 20 + index];
                if (shot.active != 1 || !rectangle(shot, target, {{2, 2, 2, 2}}, working)) continue;
                shot.active = 0;
                actions.damage(slot, shot.damage);
            }
        }
        break;
    case ShotType::ReimuC: entity_shots(40, {{16, 16, 16, 16}}); break;
    case ShotType::MarisaA:
    case ShotType::MarisaC: entity_shots(40, {{8, 8, 8, 8}}); break;
    case ShotType::MarisaB:
        if (firing)
            for (std::int64_t index = 0, count = option_count(); index < count; ++index) {
                const auto& option = options.options[static_cast<std::size_t>(index)];
                for (std::uint32_t slot = 0; slot < 80; ++slot) {
                    const auto& enemy = enemies.enemies[slot];
                    if (!eligible(enemy)) continue;
                    if (!m.lessEqual(m.sub(m.load(option.position.x), m.constant(2.)),
                                     m.add(radius(enemy), m.load(enemy.position.x))))
                        continue;
                    const auto right = m.store(m.add(m.load(option.position.x), m.constant(2.)));
                    if (!m.lessEqual(m.sub(m.load(enemy.position.x), radius(enemy)), m.load(right))) continue;
                    const auto bottom = m.store(m.add(m.load(option.position.y), m.constant(8.)));
                    if (m.lessEqual(m.sub(m.load(enemy.position.y), radius(enemy)), m.load(bottom)))
                        actions.damage(slot, 2);
                }
            }
        break;
    case ShotType::SanaeA:
        if (firing && !input.down(BattleKey::Focus) && signedWord(player.power) >= 100) {
            const auto divisor = m.add(m.mul(m.integer(count_visible(enemies)), m.constant(.2)), m.constant(1.));
            auto amount = m.roundedInteger(m.div(m.load(options.options[0].trail.x[0]), divisor), true);
            if (player.bombTicks != 0) amount = m.roundedInteger(m.mul(m.integer(amount), m.constant(.5)), true);
            for (std::size_t index = 0; index < 3; ++index)
                for (std::uint32_t slot = 0; slot < 80; ++slot) {
                    const auto& enemy = enemies.enemies[slot];
                    if (!eligible(enemy)) continue;
                    const auto& option = options.options[index];
                    if (circles_overlap(option.position.x, option.position.y, enemy.position.x, enemy.position.y,
                                        fp::bits(60.), m.store(radius(enemy)), working))
                        actions.damage(slot, amount);
                }
        }
        entity_shots(80, {{8, 8, 8, 8}});
        break;
    case ShotType::SanaeB:
        if (firing)
            for (std::int64_t index = 0, count = option_count(); index < count; ++index) {
                const auto& option = options.options[static_cast<std::size_t>(index)];
                const bool alternate = attack.active();
                const auto divisor = m.add(
                    m.mul(m.integer(count_visible(enemies)), m.constant(alternate ? .2 : .1)), m.constant(1.));
                const auto amount =
                    m.roundedInteger(m.add(m.div(m.load(option.trail.x[alternate ? 1 : 0]), divisor),
                                           m.constant(alternate ? .1 : 1.)),
                                     true);
                for (std::uint32_t slot = 0; slot < 80; ++slot) {
                    const auto& enemy = enemies.enemies[slot];
                    if (!eligible(enemy)) continue;
                    const auto range = m.load(
                        distance(m, player.position.x, player.position.y, enemy.position.x, enemy.position.y));
                    if (!m.lessEqual(m.sub(m.load(option.offset.y), radius(enemy)), range)) continue;
                    if (m.lessEqual(range, m.add(radius(enemy), m.load(option.offset.y))))
                        actions.damage(slot, amount);
                }
            }
        break;
    case ShotType::SanaeC:
        for (std::size_t index = 0; index < 16; ++index) {
            const auto& shot = pools.weapon[index];
            if (shot.active != 1) continue;
            for (std::uint32_t slot = 0; slot < 80; ++slot) {
                const auto& enemy = enemies.enemies[slot];
                if (!eligible(enemy)) continue;
                const auto range =
                    m.load(distance(m, shot.position.x, shot.position.y, enemy.position.x, enemy.position.y));
                const auto size = m.load(m.store(m.mul(m.load(shot.scale), m.constant(50.))));
                if (m.lessEqual(range, m.add(radius(enemy), size))) actions.damage(slot, shot.damage);
            }
        }
        break;
    default: break;
    }
}
}
