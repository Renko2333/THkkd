// 恢复完整 0x6596c0 掉落和 0x65a950 死亡；阶段推进与像素颜色由调用方服务提供。
#pragma once
#include "simulation/math/Angles.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/boss/BossState.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/Color.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/item/ItemPool.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"

namespace kaikeidou {
namespace enemy_death_detail {

inline bool special_five(const StageState& c) {
    return c.index == 5 && c.part == 3 && c.phase<Stage6Attack>() == Stage6Attack::MarineBenefit;
}
inline std::uint64_t sum(std::uint64_t left, std::uint64_t right, unsigned precision) {
    return binary_float::to_binary64(
        binary_float::add(binary_float::binary64(left), binary_float::binary64(right), precision));
}
// 固定三件只给坐标加有限常数；原FLD/FSTP安静化NaN并保留符号和载荷。
inline std::uint64_t coordinate_offset(std::uint64_t value, std::uint64_t offset, unsigned precision) {
    if ((value & fp::magnitudeMask) >= fp::infinity) return fp::stored(value);
    return sum(value, offset, precision);
}
inline std::uint64_t degrees(binary_float::Number value, unsigned precision) {
    using namespace binary_float;
    return to_binary64(divide(multiply(binary64(to_binary64(value)), binary64(fp::bits(angle::pi)), precision),
                              integer(180), precision));
}
inline void set_item_base(Item& item, std::uint32_t reward, std::uint32_t kind) {
    item.active = 1;
    item.reward = reward;
    item.kind = kind;
    item.age = 0;
    item.homing = 0;
}
inline void fixed_three(ItemPool& items, std::uint64_t x, std::uint64_t y, std::uint32_t reward,
                        unsigned precision) {
    using namespace binary_float;
    x = fp::stored(x);
    y = fp::stored(y);
    for (std::uint32_t index = 0; index < 3; ++index) {
        const auto slot = find_free_item(items);
        if (slot == -1) continue;
        auto& item = items.items[static_cast<std::size_t>(slot)];
        item.active = 1;
        item.reward = reward;
        item.age = 0;
        item.homing = 0;
        if (!index) {
            item.kind = 7;
            item.position.x = x;
            item.position.y = coordinate_offset(y, fp::bits(-4.0), precision);
        } else {
            item.kind = 5;
            if ((x & fp::magnitudeMask) >= fp::infinity)
                item.position.x = x;
            else {
                const auto shifted = add(integer(index * 48u), binary64(x), precision);
                item.position.x = to_binary64(add(shifted, integer(0xffffffb8u), precision));
            }
            item.position.y = coordinate_offset(y, fp::bits(20.0), precision);
        }
        item.drift.x = 0;
        item.drift.y = 0;
        item.fallSpeed = fp::bits(-3.0);
    }
}
inline std::uint64_t clamped_x(std::uint64_t x) {
    if (fp::real(x) < 0.) return 0;
    return fp::real(x) > 384. ? fp::bits(384.0) : x;
}
inline void scatter(ItemPool& items, std::uint32_t count, std::uint32_t kind, std::uint32_t reward, std::uint64_t x,
                    std::uint64_t y, bool boss, Random& random, RandomPrecision precision) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);
    for (std::uint32_t element = 0; signedWord(element) < signedWord(count); ++element) {
        const auto slot = find_free_item(items);
        if (slot == -1) continue;
        auto& item = items.items[static_cast<std::size_t>(slot)];
        set_item_base(item, reward, kind);
        item.position.x = fp::stored(x);
        if (fp::real(item.position.x) < 0.)
            item.position.x = 0;
        else if (fp::real(item.position.x) > 384.)
            item.position.x = fp::bits(384.0);
        item.position.y = fp::stored(y);
        std::uint64_t angle = 0, speed = 0;
        if (boss || count != 1) {
            angle = degrees(random.real_number(fp::bits(359.0), precision), working);
            auto velocity = random.real_number(boss ? fp::bits(32.0) : fp::bits(60.0), precision);
            if (boss) velocity = add(velocity, integer(48), working);
            speed = to_binary64(divide(velocity, integer(20), working));
        }
        item.drift.x = to_binary64(multiply(trig::cosine(angle), binary64(speed), working));
        item.drift.y = to_binary64(multiply(trig::sine(angle), binary64(speed), working));
        item.fallSpeed = fp::bits(-3.0);
    }
}
}
inline void drop_enemy_items(ItemPool& items, const EnemyPool& enemies, std::uint32_t index,
                             const PlayerState& player, const StageState& stage, Random& random,
                             RandomPrecision precision) {
    using namespace enemy_death_detail;
    const auto& enemy = enemies.enemies[index];
    const auto kind = enemy.kind;
    const auto working = static_cast<unsigned>(precision);
    if (signedWord(kind) >= 10) {
        auto x = enemy.position.x, y = enemy.position.y;
        if (stage.index == 6 && stage.part == 3 &&
            (stage.phase<ExtraAttack>() == ExtraAttack::Light ||
             stage.phase<ExtraAttack>() == ExtraAttack::Split)) {
            x = fp::bits(192.0);
            y = fp::bits(100.0);
        } else if (stage.index == 7 && stage.part == 7) {
            if (stage.loadout.character == 1) {
                const auto& other = enemies.enemies[stage.integers[0]];
                x = other.position.x;
                y = other.position.y;
            } else {
                x = fp::bits(192.0);
                y = stage.loadout.character == 0 ? fp::bits(80.0) : fp::bits(224.0);
            }
        }
        fixed_three(items, x, y, 0, working);
        scatter(items, 20, 3, 0, x, y, true, random, precision);
        scatter(items, 10, 0, 0, x, y, true, random, precision);
    }
    if (kind == 5) {
        if (signedWord(enemy.drops) > 0)
            fixed_three(items, enemy.position.x, enemy.position.y, special_five(stage) ? 1 : 0, working);
        return;
    }
    std::uint32_t item_kind;
    switch (kind) {
    case 0: item_kind = special_five(stage) || signedWord(player.power) < 400 ? 0u : 4u; break;
    case 1: item_kind = 3; break;
    case 2: item_kind = 4; break;
    case 3: item_kind = 5; break;
    case 4: item_kind = 7; break;
    default: return;
    }
    scatter(items, enemy.drops, item_kind, special_five(stage) ? 1 : 0, enemy.position.x, enemy.position.y, false,
            random, precision);
}
inline void resolve_enemy_death(EnemyPool& enemies, std::uint32_t index, ItemPool& items, EffectPool& effects,
                                EffectShake& shake, ProjectilePools& projectiles, const PlayerState& player,
                                StageState& stage, const BossAttack& attack, Random& random,
                                RandomPrecision precision, BattleActions& actions) {
    using namespace binary_float;
    using namespace enemy_death_detail;
    auto& enemy = enemies.enemies[index];
    if (signedWord(enemy.hp) >= 1) return;
    const auto kind = enemy.kind;
    const auto working = static_cast<unsigned>(precision);
    const auto effect = [&](std::uint32_t effect_kind, std::uint32_t r, std::uint32_t g, std::uint32_t b) {
        const auto y = enemy.position.y, x = enemy.position.x;
        const auto color = packedColor(r, g, b);
        allocate_effect(effects, projectiles.sounds, {effect_kind, color, x, y});
    };
    const auto ordinary_effect = [&](std::uint32_t color_index) {
        const std::array<std::array<std::uint32_t, 3>, 6> colors{
            {{{255, 0, 0}}, {{0, 0, 255}}, {{0, 255, 0}}, {{0, 255, 255}}, {{255, 128, 0}}, {{255, 0, 255}}}};
        if (color_index < colors.size())
            effect(0, colors[color_index][0], colors[color_index][1], colors[color_index][2]);
    };
    if (signedWord(kind) >= 100) {
        enemy.active = 0;
        ordinary_effect(kind - 100u);
        return;
    }
    if (signedWord(kind) < 10) {
        enemy.active = 0;
        ordinary_effect(kind);
        if (special_five(stage) && enemy.drops) {
            if (kind <= 5) {
                const std::array<std::array<std::uint32_t, 3>, 6> colors{{{{255, 0, 0}},
                                                                          {{0, 0, 255}},
                                                                          {{0, 255, 0}},
                                                                          {{0, 255, 255}},
                                                                          {{255, 255, 0}},
                                                                          {{255, 0, 255}}}};
                const std::array<std::uint64_t, 6> spacing{{fp::bits(0.02), fp::bits(0.07), fp::bits(0.12),
                                                            fp::bits(0.05), fp::bits(0.05), fp::bits(0.75)}};
                ProjectileEmission emission;
                emission.allocation = {kind < 3 ? 4u : kind - 3u, 0, colors[kind], kind == 5 ? 2u : 0u, 255, 1, 41};
                emission.x = enemy.position.x;
                emission.y = enemy.position.y;
                emission.count = kind < 3 ? stage.integers[2]
                                          : (kind == 3 ? stage.integers[3]
                                                       : (kind == 4 ? stage.integers[4] : stage.integers[5]));
                emission.spacing = spacing[kind];
                emission.speed = stage.reals[0];
                emit_projectiles(projectiles, emission, player.position.x, player.position.y, stage, random,
                                 precision);
            }
            if (!player.bombTicks) drop_enemy_items(items, enemies, index, player, stage, random, precision);
        } else
            drop_enemy_items(items, enemies, index, player, stage, random, precision);
        return;
    }
    if (stage.index == 6 && stage.part == 3 && stage.phase<ExtraAttack>() == ExtraAttack::SpaceTime) {
        ++stage.integers[5];
        if (stage.integers[5] == 3) {
            for (unsigned field = 2; field <= 4; ++field)
                enemies.enemies[stage.integers[field]].behavior = EnemyBehavior::Idle;
            for (unsigned field = 2; field <= 4; ++field)
                enemies.enemies[stage.integers[field]].contactDisabled = 1;
            for (unsigned field = 2; field <= 4; ++field)
                enemies.enemies[stage.integers[field]].animation = 0;
            actions.endAttack(AttackEnd::Defeated);
        } else {
            const auto slot = allocate_projectile(projectiles, {18, 1, {{0, 0, 0}}, 0, 255, 0, 41});
            if (slot != -1) {
                auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
                bullet.position.x = enemy.position.x;
                bullet.position.y = enemy.position.y;
                bullet.behavior = ProjectileBehavior::SpaceTimeFragment;
                for (unsigned field = 0; field < 4; ++field)
                    bullet.values[field] = enemy.parameters.values[field];
                bullet.values[4] = fp::bits(100.0);
                bullet.values[5] = player.position.x;
                bullet.values[6] = player.position.y;
                bullet.counters[0] = 0;
                bullet.counters[1] = 180;
                bullet.counters[2] = random.integer_bits(1, precision, true) * 2u - 1u;
                bullet.clearProtected = 1;
            }
            set_effect_screen_shake(shake, 10, 8);
            effect(1, 0, 0, 0);
            enemy.active = 0;
        }
    } else if (stage.index == 7 && stage.part == 7 && stage.loadout.character == 1) {
        for (unsigned iteration = 0; iteration < 10; ++iteration) {
            const auto angle = to_binary64(
                multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
            Number radius;
            if (!random.integer_bits(1, precision, true))
                radius =
                    add(multiply(random.real_number(fp::bits(300.0), precision), binary64(fp::bits(0.1)), working),
                        integer(20), working);
            else
                radius = multiply(random.real_number(fp::bits(500.0), precision), binary64(fp::bits(0.1)), working);
            const auto distance = binary64(to_binary64(radius));
            const auto slot =
                allocate_projectile(projectiles, {iteration < 5 ? 35u : 36u, 3, {{255, 255, 255}}, 0, 255, 0, 41});
            if (slot == -1) continue;
            auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
            bullet.position.x = to_binary64(
                add(multiply(trig::cosine(angle), distance, working), binary64(enemy.position.x), working));
            bullet.position.y = to_binary64(
                add(multiply(trig::sine(angle), distance, working), binary64(enemy.position.y), working));
            for (unsigned i = 0; i < 2; ++i)
                bullet.values[i] = to_binary64(
                    multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
            bullet.values[2] = to_binary64(
                add(multiply(random.real_number(fp::bits(100.0), precision), binary64(fp::bits(1e-05)), working),
                    binary64(fp::bits(0.009)), working));
            bullet.values[3] = to_binary64(
                multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
            bullet.values[4] =
                to_binary64(add(multiply(integer(stage.integers[1]), integer(60), working), integer(30), working));
            Number turn;
            if (!random.integer_bits(1, precision, true)) {
                auto amount =
                    multiply(random.real_number(fp::bits(200.0), precision), binary64(fp::bits(0.0001)), working);
                amount.negative = !amount.negative;
                turn = add(binary64(fp::bits(-0.01)), amount, working);
            } else
                turn = add(
                    multiply(random.real_number(fp::bits(200.0), precision), binary64(fp::bits(0.0001)), working),
                    binary64(fp::bits(0.01)), working);
            bullet.values[5] = to_binary64(turn);
            bullet.values[6] = to_binary64(
                multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
            bullet.values[7] = to_binary64(
                add(multiply(random.real_number(fp::bits(300.0), precision), binary64(fp::bits(0.0001)), working),
                    binary64(fp::bits(0.01)), working));
            bullet.values[8] = fp::bits(4.0);
            bullet.counters[0] = 0xffffffffu;
            bullet.behavior = ProjectileBehavior::DeathBurst;
            bullet.clearProtected = 1;
        }
        ++stage.integers[1];
        stage.integers[2] = 90;
        set_effect_screen_shake(shake, 10, 8);
        effect(1, 0, 0, 0);
        enemy.active = 0;
    } else if (attack.active() && enemy.maxHp)
        actions.endAttack(AttackEnd::Defeated);
}
}
