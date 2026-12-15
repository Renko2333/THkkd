// 恢复 0x005c2fe0 的完整子机运动与 0x005e4bb0 的缓动，有限数按原指令顺序舍入。
#pragma once
#include "simulation/BattleInput.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/player/OptionsPool.hpp"
#include "core/math/GameMath.hpp"
#include "core/math/FiniteDivide.hpp"
#include <cmath>

namespace kaikeidou {
inline void update_player_options(OptionsPool& pool, const PlayerState& player, const OptionsContext& context,
                                  const BattleInput& input, unsigned precision, GameMath& functions) {
    const PreciseMath m{precision};
    const auto power = m.store(m.mul(m.integer(player.power), m.load(0x3f847ae147ae147bull)));
    const auto count = static_cast<std::int64_t>(std::floor(crt_sse2::real(power)));
    const auto selector = context.character * 10u + context.weapon;
    const auto ease = [&](std::uint64_t& value, std::uint64_t target, double divisor) {
        value = easeToward(value, target, crt_sse2::bits(divisor), precision);
    };
    const auto add_position = [&](PlayerOption& option) {
        option.position.x = m.store(m.add(m.load(player.position.x), m.load(option.offset.x)));
        option.position.y = m.store(m.add(m.load(player.position.y), m.load(option.offset.y)));
    };
    const auto polar = [&](PlayerOption& option, std::uint64_t angle, std::uint64_t radius) {
        option.position.x =
            m.store(m.add(m.mul(functions.cosine(angle), m.load(radius)), m.load(player.position.x)));
        option.position.y = m.store(m.add(m.mul(functions.sine(angle), m.load(radius)), m.load(player.position.y)));
    };
    if (selector == 0 || selector == 1 || selector == 11) {
        const bool slow = input.down(BattleKey::Focus);
        for (std::int64_t index = 0; index < count; ++index) {
            auto& option = pool.options.at(static_cast<std::size_t>(index));
            ease(option.offset.x, option.formation(slow).x, 5.);
            ease(option.offset.y, option.formation(slow).y, 5.);
            add_position(option);
        }
    } else if (selector == 2) {
        const bool slow = input.down(BattleKey::Focus);
        for (std::int64_t index = 0; index < count; ++index) {
            auto& option = pool.options.at(static_cast<std::size_t>(index));
            const auto frame = m.mul(m.integer(player.animationTicks), m.constant(.02));
            const auto phase =
                m.mul(m.mul(m.integer(static_cast<std::uint32_t>(index)), m.load(0x400921fb54442d28ull)),
                      m.load(pool.options[0].normal.x));
            const auto angle = m.store(m.add(frame, phase));
            const auto horizontal = crt_sse2::real(option.offset.x);
            if (slow ? horizontal > 48. : horizontal < 192.)
                option.offset.x = m.store(slow ? m.sub(m.load(option.offset.x), m.constant(1.))
                                               : m.add(m.load(option.offset.x), m.constant(1.)));
            if (crt_sse2::real(option.offset.y) < 32.)
                option.offset.y = m.store(m.add(m.load(option.offset.y), m.constant(1.)));
            option.position.x =
                m.store(m.add(m.mul(functions.cosine(angle), m.load(option.offset.x)), m.load(player.position.x)));
            const auto absolute_sine = m.store(functions.sine(angle)) & 0x7fffffffffffffffull;
            option.position.y =
                m.store(m.sub(m.load(player.position.y), m.mul(m.load(absolute_sine), m.load(option.offset.y))));
        }
    } else if (selector == 10) {
        if (!input.down(BattleKey::Focus))
            for (std::int64_t index = 0; index < count; ++index) {
                auto& option = pool.options.at(static_cast<std::size_t>(index));
                const auto x = index == 0 ? player.position.x
                                          : pool.options.at(static_cast<std::size_t>(index - 1)).position.x;
                ease(option.position.x, x, 40.);
                const auto y = index == 0 ? player.position.y
                                          : pool.options.at(static_cast<std::size_t>(index - 1)).position.y;
                const auto target = m.store(m.add(m.load(y), m.constant(index == 0 ? 32. : 16.)));
                ease(option.position.y, target, 40.);
            }
    } else if (selector == 12) {
        const bool slow = input.down(BattleKey::Focus);
        if (!slow) {
            if (input.down(BattleKey::Down)) {
                if (input.down(BattleKey::Left))
                    ease(pool.options[0].trail.angle[0], crt_sse2::bits(.6), 20.);
                else if (input.down(BattleKey::Right))
                    ease(pool.options[0].trail.angle[0], crt_sse2::bits(-.6), 20.);
                else
                    ease(pool.options[0].trail.angle[0], 0, 10.);
            } else if (input.down(BattleKey::Left))
                ease(pool.options[0].trail.angle[0], crt_sse2::bits(1.2), 35.);
            else if (input.down(BattleKey::Right))
                ease(pool.options[0].trail.angle[0], crt_sse2::bits(-1.2), 35.);
        }
        for (std::int64_t index = 0; index < count; ++index) {
            auto& option = pool.options.at(static_cast<std::size_t>(index));
            ease(option.offset.x, option.formation(slow).x, 5.);
            ease(option.offset.y, option.formation(slow).y, 5.);
            const auto angle =
                m.store(m.add(m.add(m.load(0x3ff921fb54442d28ull), m.load(pool.options[0].trail.angle[0])),
                              m.load(option.offset.x)));
            polar(option, angle, option.offset.y);
        }
    } else if (selector == 20) {
        auto& special = pool.options[0];
        special.trail.angle[0] = m.store(m.add(m.load(special.trail.angle[0]), m.constant(.018)));
        const auto advance =
            m.add(m.add(m.mul(functions.sine(special.trail.angle[2]), m.constant(.015)), m.constant(.025)),
                  m.load(special.trail.angle[1]));
        special.trail.angle[1] = m.store(advance);
        special.trail.angle[2] = m.store(m.add(m.load(special.trail.angle[2]), m.constant(.01)));
        const auto radius = m.store(m.mul(functions.sine(special.trail.angle[1]), m.constant(256.)));
        for (unsigned index = 0; index < 3; ++index) {
            const auto phase = m.mul(m.integer(index), m.load(0x400921fb54442d28ull));
            const auto angle =
                m.store(m.add(m.div(m.add(phase, phase), m.constant(3.)), m.load(special.trail.angle[0])));
            const auto x = m.store(m.add(m.constant(32.), m.load(player.position.x)));
            pool.options[index].position.x =
                m.store(m.add(m.mul(functions.cosine(angle), m.load(radius)), m.load(x)));
            const auto y = m.store(m.add(m.constant(16.), m.load(player.position.y)));
            pool.options[index].position.y =
                m.store(m.add(m.mul(functions.sine(angle), m.load(radius)), m.load(y)));
        }
    } else if (selector == 21) {
        const bool slow = input.down(BattleKey::Focus);
        for (std::int64_t index = 0; index < count; ++index) {
            auto& option = pool.options.at(static_cast<std::size_t>(index));
            ease(option.offset.y, option.formation(slow).y, 5.);
        }
    } else if (selector == 22) {
        const bool slow = input.down(BattleKey::Focus);
        for (std::int64_t index = 0; index < count; ++index) {
            auto& option = pool.options.at(static_cast<std::size_t>(index));
            const auto angle = m.store(m.add(m.mul(m.integer(player.animationTicks), m.load(option.focused.x)),
                                             m.load(0x3ff921fb54442d28ull)));
            ease(option.offset.x, slow ? 0 : option.normal.x, 5.);
            polar(option, angle, option.offset.x);
        }
    }
}
}
