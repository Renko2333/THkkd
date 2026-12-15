// 恢复 0x005c2fe0 的完整子机运动与 0x005e4bb0 的缓动，有限数按原指令顺序舍入。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/player/OptionsPool.hpp"
#include "core/math/GameMath.hpp"
#include "core/math/FiniteDivide.hpp"
#include <cmath>
#include <vector>

namespace kaikeidou {
struct OptionsMotionInput {
    // 依次为 0x00a733dc、0x00a733e0、0x00a733e8、0x00a733f4。
    std::array<std::uint32_t, 4> bindings{};
    std::array<std::uint32_t, 16> logical_input{};
    std::vector<std::array<std::uint32_t, 2>>* reads = nullptr;
};
namespace options_motion_detail {
struct Arithmetic {
    unsigned precision;
    using Number = binary_float::Number;
    Number n(double value) const { return binary_float::binary64(crt_sse2::bits(value)); }
    Number q(std::uint64_t value) const { return binary_float::binary64(value); }
    Number i(std::uint32_t value) const { return binary_float::integer(value); }
    Number add(Number a, Number b) const { return binary_float::add(a, b, precision); }
    Number sub(Number a, Number b) const { b.negative = !b.negative; return add(a, b); }
    Number mul(Number a, Number b) const { return binary_float::multiply(a, b, precision); }
    Number div(Number a, Number b) const { return binary_float::divide(a, b, precision); }
    std::uint64_t store(Number value) const { return binary_float::to_binary64(value); }
};
}
inline std::uint64_t ease_option_value(std::uint64_t current, std::uint64_t target, std::uint64_t divisor, unsigned precision) {
    const options_motion_detail::Arithmetic m{precision};
    return m.store(m.add(m.div(m.sub(m.q(target), m.q(current)), m.q(divisor)), m.q(current)));
}
inline void update_player_options(OptionsPool& pool, const PlayerState& player, const OptionsContext& context,
    const OptionsMotionInput& input, unsigned precision, GameMath& functions) {
    const options_motion_detail::Arithmetic m{precision};
    const auto power = m.store(m.mul(m.i(player.power), m.q(0x3f847ae147ae147bull)));
    const auto count = static_cast<std::int64_t>(std::floor(crt_sse2::real(power)));
    const auto selector = context.character * 10u + context.weapon;
    const auto key = [&](unsigned binding) {
        const auto index = input.bindings.at(binding);
        const auto value = input.logical_input.at(index);
        if (input.reads) input.reads->push_back({{index, value}});
        return value;
    };
    const auto ease = [&](std::uint64_t& value, std::uint64_t target, double divisor) {
        value = ease_option_value(value, target, crt_sse2::bits(divisor), precision);
    };
    const auto add_position = [&](PlayerOption& option) {
        option.position.x = m.store(m.add(m.q(player.position.x), m.q(option.offset.x)));
        option.position.y = m.store(m.add(m.q(player.position.y), m.q(option.offset.y)));
    };
    const auto polar = [&](PlayerOption& option, std::uint64_t angle, std::uint64_t radius) {
        option.position.x = m.store(m.add(m.mul(functions.cosine(angle), m.q(radius)), m.q(player.position.x)));
        option.position.y = m.store(m.add(m.mul(functions.sine(angle), m.q(radius)), m.q(player.position.y)));
    };
    if (selector == 0 || selector == 1 || selector == 11) {
        const bool slow = key(3) != 0;
        for (std::int64_t index = 0; index < count; ++index) {
            auto& option = pool.options.at(static_cast<std::size_t>(index));
            ease(option.offset.x, option.formation(slow).x, 5.);
            ease(option.offset.y, option.formation(slow).y, 5.);
            add_position(option);
        }
    } else if (selector == 2) {
        const bool slow = key(3) != 0;
        for (std::int64_t index = 0; index < count; ++index) {
            auto& option = pool.options.at(static_cast<std::size_t>(index));
            const auto frame = m.mul(m.i(player.animationTicks), m.n(.02));
            const auto phase = m.mul(m.mul(m.i(static_cast<std::uint32_t>(index)), m.q(0x400921fb54442d28ull)), m.q(pool.options[0].normal.x));
            const auto angle = m.store(m.add(frame, phase));
            const auto horizontal = crt_sse2::real(option.offset.x);
            if (slow ? horizontal > 48. : horizontal < 192.)
                option.offset.x = m.store(slow ? m.sub(m.q(option.offset.x), m.n(1.)) : m.add(m.q(option.offset.x), m.n(1.)));
            if (crt_sse2::real(option.offset.y) < 32.) option.offset.y = m.store(m.add(m.q(option.offset.y), m.n(1.)));
            option.position.x = m.store(m.add(m.mul(functions.cosine(angle), m.q(option.offset.x)), m.q(player.position.x)));
            const auto absolute_sine = m.store(functions.sine(angle)) & 0x7fffffffffffffffull;
            option.position.y = m.store(m.sub(m.q(player.position.y), m.mul(m.q(absolute_sine), m.q(option.offset.y))));
        }
    } else if (selector == 10) {
        if (key(3) == 0) for (std::int64_t index = 0; index < count; ++index) {
            auto& option = pool.options.at(static_cast<std::size_t>(index));
            const auto x = index == 0 ? player.position.x : pool.options.at(static_cast<std::size_t>(index - 1)).position.x;
            ease(option.position.x, x, 40.);
            const auto y = index == 0 ? player.position.y : pool.options.at(static_cast<std::size_t>(index - 1)).position.y;
            const auto target = m.store(m.add(m.q(y), m.n(index == 0 ? 32. : 16.)));
            ease(option.position.y, target, 40.);
        }
    } else if (selector == 12) {
        const bool slow = key(3) != 0;
        if (!slow) {
            if (key(2) != 0) {
                if (key(0) != 0) ease(pool.options[0].trail.angle[0], crt_sse2::bits(.6), 20.);
                else if (key(1) != 0) ease(pool.options[0].trail.angle[0], crt_sse2::bits(-.6), 20.);
                else ease(pool.options[0].trail.angle[0], 0, 10.);
            } else if (key(0) != 0) ease(pool.options[0].trail.angle[0], crt_sse2::bits(1.2), 35.);
            else if (key(1) != 0) ease(pool.options[0].trail.angle[0], crt_sse2::bits(-1.2), 35.);
        }
        for (std::int64_t index = 0; index < count; ++index) {
            auto& option = pool.options.at(static_cast<std::size_t>(index));
            ease(option.offset.x, option.formation(slow).x, 5.);
            ease(option.offset.y, option.formation(slow).y, 5.);
            const auto angle = m.store(m.add(m.add(m.q(0x3ff921fb54442d28ull), m.q(pool.options[0].trail.angle[0])), m.q(option.offset.x)));
            polar(option, angle, option.offset.y);
        }
    } else if (selector == 20) {
        auto& special = pool.options[0];
        special.trail.angle[0] = m.store(m.add(m.q(special.trail.angle[0]), m.n(.018)));
        const auto advance = m.add(m.add(m.mul(functions.sine(special.trail.angle[2]), m.n(.015)), m.n(.025)), m.q(special.trail.angle[1]));
        special.trail.angle[1] = m.store(advance);
        special.trail.angle[2] = m.store(m.add(m.q(special.trail.angle[2]), m.n(.01)));
        const auto radius = m.store(m.mul(functions.sine(special.trail.angle[1]), m.n(256.)));
        for (unsigned index = 0; index < 3; ++index) {
            const auto phase = m.mul(m.i(index), m.q(0x400921fb54442d28ull));
            const auto angle = m.store(m.add(m.div(m.add(phase, phase), m.n(3.)), m.q(special.trail.angle[0])));
            const auto x = m.store(m.add(m.n(32.), m.q(player.position.x)));
            pool.options[index].position.x = m.store(m.add(m.mul(functions.cosine(angle), m.q(radius)), m.q(x)));
            const auto y = m.store(m.add(m.n(16.), m.q(player.position.y)));
            pool.options[index].position.y = m.store(m.add(m.mul(functions.sine(angle), m.q(radius)), m.q(y)));
        }
    } else if (selector == 21) {
        const bool slow = key(3) != 0;
        for (std::int64_t index = 0; index < count; ++index) {
            auto& option = pool.options.at(static_cast<std::size_t>(index));
            ease(option.offset.y, option.formation(slow).y, 5.);
        }
    } else if (selector == 22) {
        const bool slow = key(3) != 0;
        for (std::int64_t index = 0; index < count; ++index) {
            auto& option = pool.options.at(static_cast<std::size_t>(index));
            const auto angle = m.store(m.add(m.mul(m.i(player.animationTicks), m.q(option.focused.x)), m.q(0x3ff921fb54442d28ull)));
            ease(option.offset.x, slow ? 0 : option.normal.x, 5.);
            polar(option, angle, option.offset.x);
        }
    }
}
}
