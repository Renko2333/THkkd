#pragma once
#include "simulation/dialogue/Animation.hpp"
#include "simulation/dialogue/Scenes.hpp"
#include "core/shared/DialogueContext.hpp"
#include "core/entities/BossAllocationContext.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/stages/Stage5BossTimelineSecondaryContact.hpp"
#include "core/player/ItemPool.hpp"
#include "core/math/GameMath.hpp"
#include "core/math/Random.hpp"

namespace kaikeidou::dialogue {
inline std::uint64_t quiet(std::uint64_t bits) {
    if ((bits & 0x7fffffffffffffffull) > 0x7ff0000000000000ull) bits |= 0x8000000000000ull;
    return bits;
}
inline Enemy& enemy_at(EnemyPool& enemies, Enemy& prefix, std::uint32_t slot) {
    return slot == 0xffffffffu ? prefix : enemies.enemies.at(slot);
}
inline const Position& projectile_position(const ProjectilePools& pool, std::uint32_t slot) {
    return slot == 0xffffffffu ? pool.secondary.back().position : pool.bullets[slot].position;
}
inline void initialize_boss_pose(Enemy& enemy, std::uint64_t x, std::uint64_t y, std::uint64_t target_x,
                                 std::uint64_t target_y) {
    enemy.behavior = 14;
    enemy.position.x = x;
    enemy.position.y = y;
    enemy.parameters.values[0] = target_x;
    enemy.parameters.values[1] = target_y;
}
inline void item_at_projectile(ItemPool& items, ProjectilePools& projectiles, PatternParameters& parameters,
                               std::int32_t slot, unsigned source, std::uint32_t kind, std::uint64_t angle,
                               std::uint64_t speed, GameMath& math, unsigned precision) {
    auto& item = items.items[static_cast<std::size_t>(slot)];
    item.active = 1;
    item.reward = 0;
    item.kind = kind;
    item.age = 0;
    item.homing = 0;
    item.position.x = quiet(projectile_position(projectiles, parameters.integers[source]).x);
    const auto x = crt_sse2::real(item.position.x);
    if (x < 0)
        item.position.x = 0;
    else if (x > crt_sse2::real(crt_sse2::bits(384.0)))
        item.position.x = crt_sse2::bits(384.0);
    item.position.y = quiet(projectile_position(projectiles, parameters.integers[source]).y);
    item.drift.x = binary_float::to_binary64(
        binary_float::multiply(math.cosine(angle), binary_float::binary64(speed), precision));
    item.drift.y = binary_float::to_binary64(
        binary_float::multiply(math.sine(angle), binary_float::binary64(speed), precision));
    item.fallSpeed = crt_sse2::bits(-3.0);
}
inline void drop_items(ItemPool& items, ProjectilePools& projectiles, PatternParameters& parameters, Random& random,
                       GameMath& math, unsigned precision) {
    using namespace binary_float;
    for (unsigned source = 0; source < 2; ++source) {
        for (std::uint32_t ring = 0; ring < 2; ++ring) {
            const auto base = to_binary64(
                multiply(random.real_number(crt_sse2::bits(6283.0), static_cast<RandomPrecision>(precision)),
                         binary64(crt_sse2::bits(0.001)), precision));
            for (std::uint32_t element = 0; element < 20; ++element) {

                const auto slot = find_free_item(items);
                if (slot == -1) continue;
                const auto half = multiply(integer(element), binary64(crt_sse2::bits(3.1415926535898)), precision);
                const auto angle =
                    to_binary64(add(divide(add(half, half, precision), binary64(crt_sse2::bits(20.0)), precision),
                                    binary64(base), precision));
                const auto speed =
                    to_binary64(divide(integer(ring * 12u + 48u), binary64(crt_sse2::bits(20.0)), precision));
                item_at_projectile(items, projectiles, parameters, slot, source, source ? 4u : 0u, angle, speed,
                                   math, precision);
            }
        }
        const auto slot = find_free_item(items);
        if (slot != -1)
            item_at_projectile(items, projectiles, parameters, slot, source, source ? 7u : 2u, 0, 0, math,
                               precision);
    }
}

inline bool animate(DialogueState& state, DialogueContext& context, unsigned precision) {
    using crt_sse2::bits;
    using crt_sse2::real;
    auto& f = state.fields;
    animatePortraits(f, precision);
    if (f.speaker == 3) {
        if ((f.players[0] != keep && real(f.left[0].x) < -200.0) ||
            (f.opponents[0] != keep && real(f.right[0].x) > 584.0)) {
            f.line = 0;
            ++context.subphase;
            context.game_frame = 0;
        }
        return false;
    }
    if (state.titleTicks) {
        if (static_cast<std::int32_t>(state.titleTicks) >= 240) {
            if (static_cast<std::int32_t>(state.titleOpacity) < 255) state.titleOpacity += 15;
        } else if (static_cast<std::int32_t>(state.titleTicks) <= 60)
            state.titleOpacity -= 5;
        --state.titleTicks;
    }
    if (!context.scene && f.wait) {
        if (!--f.wait)
            ++f.line;
        else {
            if (f.leftOffset != bits(999.0) && real(f.leftOffset) < 100.0)
                f.leftOffset = sum(f.leftOffset, bits(5.0), precision);
            if (f.rightOffset != bits(999.0) && real(f.rightOffset) < 100.0) {
                f.rightOffset = sum(f.rightOffset, bits(5.0), precision);
                f.rightScale = difference(f.rightScale, bits(0.005), precision);
            }
            return false;
        }
    }
    return true;
}

inline void update(DialogueState& state, DialogueContext& context, EnemyPool& enemies, Enemy& prefix,
                   BossAllocationContext& allocation, ProjectilePools& projectiles, const PlayerState& player,
                   DialogueServices& services, unsigned precision, PatternParameters& parameters, ItemPool& items,
                   Random& random, GameMath& math) {
    using crt_sse2::bits;
    auto& f = state.fields;
    if (!f.line || !animate(state, context, precision)) return;
    const auto character = context.character;
    const auto& line = dialogue::line(f.mode, character, f.line, context.scene);
    show(state, line);
    if (line.cue == Cue::Bubble) {
        const auto number = f.line;
        if (stage5_boss_secondary_contact(projectiles, player, precision) != 0) {
            f.speaker = 3;
            f.line = 0;
        }
        if (number == 3) f.line = 2;
    }
    const auto spawn = [&](unsigned kind, unsigned behavior) -> Enemy& {
        const auto slot = static_cast<std::uint32_t>(services.allocate_boss(kind));
        auto& e = enemy_at(enemies, prefix, slot);
        const auto pose = entrance(line.event);
        e.behavior = behavior;
        e.position = {bits(pose.x), bits(pose.y)};
        e.parameters.values[0] = bits(pose.targetX);
        e.parameters.values[1] = bits(pose.targetY);
        return e;
    };
    if (line.event == Event::Stage1) {
        spawn(0, 14);
    } else if (line.event == Event::Stage2) {
        spawn(1, 36).parameters.counters[0] = 0;
    } else if (line.event == Event::Stage4) {
        auto& e = spawn(4, 73);
        e.parameters.values[2] = bits(160.0);
        e.parameters.values[3] = bits(40.0);
        allocation.field_a7ea5c = 0;
    } else if (line.event == Event::Stage6) {
        spawn(6, 14);
    } else if (line.event == Event::Title && !line.music) {
        state.titleTicks = 400;
        state.titleOpacity = 0;
    }
    if (line.event == Event::Extra) {
        spawn(7, 14);
    } else if (line.event == Event::ExtraTrio) {
        const auto left = static_cast<std::uint32_t>(services.allocate_boss(7));
        auto& a = enemy_at(enemies, prefix, left);
        initialize_boss_pose(a, crt_sse2::bits(232.0), crt_sse2::bits(-30.0), crt_sse2::bits(272.0),
                             crt_sse2::bits(50.0));
        a.parameters.counters[0] = (character + 1) % 3;
        parameters.integers[3] = left;
        const auto right = static_cast<std::uint32_t>(services.allocate_boss(7));
        auto& b = enemy_at(enemies, prefix, right);
        initialize_boss_pose(b, crt_sse2::bits(152.0), crt_sse2::bits(-30.0), crt_sse2::bits(112.0),
                             crt_sse2::bits(50.0));
        b.parameters.counters[0] = (character + 2) % 3;
        parameters.integers[4] = right;
        const auto center = static_cast<std::uint32_t>(services.allocate_boss(7));
        auto& c = enemy_at(enemies, prefix, center);
        const auto pose = entrance(line.event);
        initialize_boss_pose(c, bits(pose.x), bits(pose.y), bits(pose.targetX), bits(pose.targetY));
        c.parameters.counters[0] = character;
        parameters.integers[2] = center;
        c.maxHp = 9999999;
        enemy_at(enemies, prefix, parameters.integers[2]).hp = 9999999;
        for (unsigned index = 3; index <= 4; ++index) {
            enemy_at(enemies, prefix, parameters.integers[index]).maxHp = 9999999;
            enemy_at(enemies, prefix, parameters.integers[index]).hp = 9999999;
        }
    } else if (line.event == Event::ExtraOrbs) {
        for (unsigned side = 0; side < 2; ++side) {
            const auto slot = allocate_projectile(projectiles, {32, 1, {{0, 0, 0}}, 0, 255, 0, 41});
            if (slot == -1) continue;
            auto& bullet = projectiles.bullets.at(static_cast<std::size_t>(slot));
            bullet.counters[0] = (character + side + 1) % 3;
            bullet.counters[1] = 0;
            bullet.position.x = bits(side ? 152.0 : 232.0);
            bullet.position.y = crt_sse2::bits(478.0);
            bullet.values[0] = bits(side ? 112.0 : 272.0);
            bullet.values[1] = crt_sse2::bits(224.0);
            bullet.behavior = 189;
            bullet.clearProtected = 1;
            bullet.contactDisabled = 1;
            parameters.integers[side] = static_cast<std::uint32_t>(slot);
        }
    } else if (line.event == Event::ExtraRewards)
        drop_items(items, projectiles, parameters, random, math, precision);

    if (line.music && !f.elapsed) services.music(line.music, 1);
    if (line.event == Event::Title && line.music) {
        state.titleTicks = 400;
        state.titleOpacity = 0;
    }
    if (!context.scene && !f.wait) {
        bool advance = false;
        if (context.replay_variant) {
            const auto counter = services.read_counter(context.skip_binding);
            if (context.replay_mode)
                advance = ((context.replay_buttons >> 6) & 1) != 0;
            else {
                context.replay_buttons |= counter == 1 ? 64u : 0u;
                advance = counter == 1;
            }
        } else
            advance = services.read_counter(context.confirm_binding) == 1 ||
                      services.read_counter(context.skip_binding) != 0;
        if (advance) {
            ++f.line;
            f.elapsed = 0;
        } else
            ++f.elapsed;
    }
}
}
