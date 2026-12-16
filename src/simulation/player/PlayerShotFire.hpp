#pragma once
#include "simulation/player/OptionsPool.hpp"
#include "simulation/player/Loadout.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/player/PlayerShotPools.hpp"
#include "simulation/BattleInput.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteDivide.hpp"
#include "simulation/math/Random.hpp"

namespace kaikeidou {
namespace player_fire_detail {

inline std::uint32_t floor_integer(binary_float::Number number) {
    using namespace binary_float;
    number = binary64(to_binary64(number));
    auto value = truncate(number);
    if (number.negative && number.mantissa &&
        (number.exponent < 0 ||
         (number.exponent < 63 && (number.mantissa & ((std::uint64_t(1) << (63 - number.exponent)) - 1)))))
        --value;
    return value;
}
inline std::uint32_t scaled_integer(std::uint32_t value, std::uint64_t scale, unsigned precision) {
    return floor_integer(
        binary_float::multiply(binary_float::integer(value), binary_float::binary64(scale), precision));
}
inline std::uint32_t phase(std::uint32_t value, std::uint32_t period, std::uint32_t divisor, unsigned precision) {
    const auto remainder = static_cast<std::uint32_t>(signedWord(value) % period);
    return floor_integer(
        binary_float::divide(binary_float::integer(remainder), binary_float::integer(divisor), precision));
}
inline std::uint64_t subtract(std::uint64_t left, std::uint64_t right, unsigned precision) {
    auto other = binary_float::binary64(right);
    other.negative = !other.negative;
    return binary_float::to_binary64(binary_float::add(binary_float::binary64(left), other, precision));
}
template <class Shot, std::size_t Count>
inline std::int32_t first_empty(const std::array<Shot, Count>& pool, std::size_t count) {
    for (std::size_t index = 0; index < count; ++index)
        if (!pool[index].active) return static_cast<std::int32_t>(index);
    return -1;
}
// 0x5c2a90/2ad0/2b10/2b50/2b90/2bd0/2c10 的搜索范围分别保留。
inline std::int32_t allocate_sanae_c(const PlayerShotPools& pool) {
    return first_empty(pool.weapon, 16);
}
inline std::int32_t allocate_sanae_a(const PlayerShotPools& pool) {
    return first_empty(pool.weapon, 80);
}
inline std::int32_t allocate_marisa_c(const PlayerShotPools& pool) {
    return first_empty(pool.weapon, 40);
}
inline std::int32_t allocate_marisa_a(const PlayerShotPools& pool) {
    return first_empty(pool.weapon, 40);
}
inline std::int32_t allocate_reimu_c(const PlayerShotPools& pool) {
    return first_empty(pool.weapon, 40);
}
inline std::int32_t allocate_reimu_a(const PlayerShotPools& pool) {
    return first_empty(pool.weapon, 40);
}
inline std::int32_t allocate_common(const PlayerShotPools& pool) {
    return first_empty(pool.common, 20);
}
// 0x643be0 只检查坐标；state==1 由调用方检查。
inline std::uint32_t target_inside(const EnemyPool& enemies, std::uint32_t index) {
    const auto& enemy = enemies.enemies[index];
    const auto x = fp::real(enemy.position.x), y = fp::real(enemy.position.y);
    return x > 0. && x < 384. && y > 0. && y < 448.;
}
inline std::uint32_t count_targets(const EnemyPool& enemies) {
    std::uint32_t count = 0;
    for (std::uint32_t index = 0; index < 80; ++index)
        if (enemies.enemies[index].active == 1 && target_inside(enemies, index)) ++count;
    return count;
}
inline void common_shots(PlayerShotPools& pool, PlayerState& player, const Loadout& loadout, SoundRequests& sounds,
                         unsigned precision) {
    player.shotTicks = player.shotTicks + 1u;
    if (signedWord(player.shotTicks) % 3) return;
    const auto level = scaled_integer(player.power, fp::bits(0.01), precision);
    for (unsigned index = 0; index < 2; ++index) {
        const auto slot = allocate_common(pool);
        if (slot == -1) continue;
        auto& shot = pool.common[static_cast<std::size_t>(slot)];
        shot.active = 1;
        shot.position.x =
            binary_float::to_binary64(binary_float::add(binary_float::integer(index ? 12u : 0xfffffff4u),
                                                        binary_float::binary64(player.position.x), precision));
        shot.position.y = subtract(player.position.y, fp::bits(36.0), precision);
        shot.damage = loadout.character == 2 ? 36u - 4u * level : 30u - 3u * level;
    }
    sounds.raise(SoundCue::PlayerShot);
}
inline void option_shots(PlayerShotPools& pool, const PlayerState& player, const OptionsPool& options,
                         ShotType type, SoundRequests& sounds, unsigned precision) {
    const auto divisor = type == ShotType::ReimuC ? 5 : 3;
    if (signedWord(player.shotTicks) % divisor != 1) return;
    const auto level = scaled_integer(player.power, fp::bits(0.01), precision);
    const auto angle = type == ShotType::MarisaC
                           ? binary_float::to_binary64(binary_float::add(
                                 binary_float::binary64(fp::bits(4.7123889803847)),
                                 binary_float::binary64(options.options[0].trail.angle[0]), precision))
                           : 0;
    for (std::uint32_t index = 0; index < level; ++index) {
        const auto slot = type == ShotType::ReimuA
                              ? allocate_reimu_a(pool)
                              : (type == ShotType::ReimuC ? allocate_reimu_c(pool)
                                                          : (type == ShotType::MarisaA ? allocate_marisa_a(pool)
                                                                                       : allocate_marisa_c(pool)));
        if (slot == -1) continue;
        auto& shot = pool.weapon[static_cast<std::size_t>(slot)];
        const auto& option = options.options[index];
        shot.active = 1;
        if (type == ShotType::ReimuC)
            shot.angle = binary_float::to_binary64(binary_float::multiply(
                binary_float::integer(player.animationTicks), binary_float::binary64(fp::bits(0.08)), precision));
        shot.position.x = option.position.x;
        shot.position.y =
            type == ShotType::ReimuA ? subtract(option.position.y, fp::bits(24.0), precision) : option.position.y;
        if (type == ShotType::MarisaC) {
            shot.angle = angle;
            shot.speed = fp::bits(24.0);
        }
        shot.damage = type == ShotType::ReimuC ? 10 : 6;
    }
    sounds.raise(SoundCue::PlayerShot);
}
inline void reimu_b(PlayerShotPools& pool, const PlayerState& player, OptionsPool& options,
                    const EnemyPool& enemies, SoundRequests& sounds, unsigned precision) {
    if (signedWord(player.animationTicks) % 20) return;
    const auto level = scaled_integer(player.power, fp::bits(0.01), precision);
    const auto group = phase(player.animationTicks, 80, 20, precision);
    if (signedWord(group) >= signedWord(level)) return;
    const auto first = group * 20u;
    for (auto index = first; index < first + 20u; ++index)
        if (pool.weapon[index].active) return;
    for (auto index = first; index < first + 20u; ++index) {
        auto& shot = pool.weapon[index];
        auto& option = options.options[group];
        shot.active = 1;
        shot.damage = 7;
        shot.speed = fp::bits(8.0);
        shot.phase = index - first;
        if (index == first) {
            std::int32_t target = group == 1 || group == 3 ? 79 : 0;
            const auto direction = group == 1 || group == 3 ? -1 : 1;
            const auto middle = group >= 2 ? count_targets(enemies) / 2u : 0u;
            std::uint32_t found = 0;
            for (; target >= 0 && target < 80; target += direction) {
                if (enemies.enemies[static_cast<std::size_t>(target)].active != 1 ||
                    !target_inside(enemies, target))
                    continue;
                if (group < 2 || ++found >= middle) break;
            }
            shot.position.x = option.position.x;
            shot.position.y = option.position.y;
            if (target < 0 || target >= 80) {
                shot.angle = fp::bits(-angle::halfPi);
                option.targetId = 0xffffffffu;
            } else {
                const auto& enemy = enemies.enemies[static_cast<std::size_t>(target)];
                const auto y = subtract(enemy.position.y, shot.position.y, precision);
                const auto x = subtract(enemy.position.x, shot.position.x, precision);
                shot.angle = binary_float::to_binary64(trig::atan2(y, x));
                option.targetId = enemy.id;
            }
            option.target = static_cast<std::uint32_t>(target);
            option.trail.x[0] = shot.position.x;
            option.trail.y[0] = shot.position.y;
            option.trail.angle[0] = shot.angle;
        } else {
            shot.position.x = option.trail.x[0];
            shot.position.y = option.trail.y[0];
            shot.angle = option.trail.angle[0];
        }
    }
    sounds.raise(SoundCue::PlayerShot);
}
inline void sanae_a(PlayerShotPools& pool, const PlayerState& player, bool focused, SoundRequests& sounds,
                    unsigned precision) {
    if (!focused || signedWord(player.shotTicks) % 3 != 1) return;
    const auto level = scaled_integer(player.power, fp::bits(0.01), precision);
    auto spread =
        level >= 4 ? fp::bits(-0.36) : (level == 3 ? fp::bits(-0.24) : (level == 2 ? fp::bits(-0.12) : 0ull));
    for (std::uint32_t index = 0; index < level; ++index) {
        const auto slot = allocate_sanae_a(pool);
        if (slot == -1) continue;
        auto& shot = pool.weapon[static_cast<std::size_t>(slot)];
        shot.active = 1;
        shot.position.x = player.position.x;
        shot.position.y = subtract(player.position.y, fp::bits(16.0), precision);
        shot.speed = spread;
        spread = binary_float::to_binary64(
            binary_float::add(binary_float::binary64(spread), binary_float::binary64(fp::bits(0.24)), precision));
        shot.damage = 5;
        shot.phase = phase(player.shotTicks, 180, 60, precision);
    }
    sounds.raise(SoundCue::PlayerShot);
}
inline void sanae_c(PlayerShotPools& pool, const PlayerState& player, const OptionsPool& options, bool focused,
                    SoundRequests& sounds, unsigned precision) {
    if (!focused) {
        if (signedWord(player.shotTicks) % 12) return;
        const auto level = scaled_integer(player.power, fp::bits(0.01), precision);
        const auto option_index = phase(player.animationTicks, 48, 12, precision);
        if (signedWord(level) <= signedWord(option_index)) return;
        const auto slot = allocate_sanae_c(pool);
        if (slot != -1) {
            auto& shot = pool.weapon[static_cast<std::size_t>(slot)];
            const auto& option = options.options[option_index];
            shot.active = 1;
            shot.position.x = option.position.x;
            shot.position.y = option.position.y;
            shot.speed = fp::bits(10.0);
            shot.damage = 3;
            shot.scale = fp::bits(0.16);
            shot.phase = 0;
        }
    } else {
        if (signedWord(player.shotTicks) % 60 || signedWord(player.power) < 100) return;
        const auto slot = allocate_sanae_c(pool);
        if (slot != -1) {
            auto& shot = pool.weapon[static_cast<std::size_t>(slot)];
            shot.active = 1;
            shot.position.x = player.position.x;
            shot.position.y = player.position.y;
            shot.speed = 0;
            shot.damage = player.bombTicks ? scaled_integer(player.power, fp::bits(0.01), precision)
                                           : scaled_integer(player.power, fp::bits(0.1), precision) + 10u;
            shot.scale = fp::bits(0.16);
            shot.phase = 0;
        }
    }
    sounds.raise(SoundCue::PlayerShot);
}
}
inline void fire_player_shots(PlayerShotPools& pool, PlayerState& player, OptionsPool& options,
                              const EnemyPool& enemies, const Loadout& loadout, bool locked, BattleInput& input,
                              SoundRequests& sounds, RandomPrecision precision) {
    if (locked || !input.record(BattleKey::Shoot)) {
        player.shotTicks = 0;
        return;
    }
    const auto working = static_cast<unsigned>(precision);
    player_fire_detail::common_shots(pool, player, loadout, sounds, working);
    switch (loadout.type()) {
    case ShotType::ReimuA:
    case ShotType::ReimuC:
    case ShotType::MarisaA:
    case ShotType::MarisaC:
        player_fire_detail::option_shots(pool, player, options, loadout.type(), sounds, working);
        break;
    case ShotType::ReimuB: player_fire_detail::reimu_b(pool, player, options, enemies, sounds, working); break;
    case ShotType::SanaeA:
        player_fire_detail::sanae_a(pool, player, input.down(BattleKey::Focus), sounds, working);
        break;
    case ShotType::SanaeC:
        player_fire_detail::sanae_c(pool, player, options, input.down(BattleKey::Focus), sounds, working);
        break;
    default: break;
    }
}
}
