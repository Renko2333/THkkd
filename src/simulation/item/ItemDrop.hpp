// 恢复完整 0x006593f0 死亡掉落，保持七次空槽搜索、字段写入与角度换算的 double 写回。
#pragma once
#include "simulation/math/Angles.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/FiniteDivide.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/item/ItemPool.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Random.hpp"

namespace kaikeidou {
inline void drop_death_items(ItemPool& pool, const PlayerState& player, std::uint32_t character,
    RandomPrecision precision) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);
    auto player_x = binary64(player.position.x); player_x.negative = !player_x.negative;
    const auto dx = to_binary64(add(binary64(fp::bits(192.0)), player_x, working));
    const auto radians = to_binary64(trig::atan2(fp::bits(-128.0), dx));
    const auto pi = binary64(fp::bits(angle::pi));
    const auto degrees_180 = binary64(fp::bits(180.0));
    const auto base_degrees = to_binary64(divide(multiply(binary64(radians), degrees_180, working), pi, working));
    for (std::uint32_t element = 0; element < 7; ++element) {
        const auto power_bits = player.power;
        const auto power = power_bits >> 31 ? static_cast<std::int64_t>(power_bits) - 0x100000000ll : power_bits;
        std::uint32_t kind = 0;
        if (character == 2) {
            if (power < 130) kind = 0;
            else if (power < 225) kind = element == 3 ? 1u : 0u;
            else if (power < 320) kind = element == 2 || element == 4 ? 1u : 0u;
            else if (power < 400) kind = element == 1 || element == 3 || element == 5 ? 1u : 0u;
            else kind = element == 3 ? 2u : (element == 1 || element == 5 ? 1u : 0u);
        } else {
            if (power < 200) kind = 0;
            else if (power < 300) kind = element == 3 ? 1u : 0u;
            else if (power < 400) kind = element == 2 || element == 4 ? 1u : 0u;
            else kind = element == 1 || element == 3 || element == 5 ? 1u : 0u;
        }
        const auto index = find_free_item(pool);
        if (index == -1) continue;
        auto& item = pool.items[static_cast<std::size_t>(index)];
        item.active = 1; item.reward = 0; item.kind = kind; item.age = 0; item.homing = 0;
        item.position.x = player.position.x; item.position.y = player.position.y;
        const auto degree_offset = integer((element - 3u) * 12u);
        const auto degrees = to_binary64(add(degree_offset, binary64(base_degrees), working));
        const auto angle = to_binary64(divide(multiply(binary64(degrees), pi, working), degrees_180, working));
        item.drift.x = to_binary64(multiply(trig::cosine(angle), binary64(fp::bits(8.0)), working));
        item.drift.y = to_binary64(multiply(trig::sine(angle), binary64(fp::bits(8.0)), working));
        item.fallSpeed = fp::bits(-3.0);
    }
}
}
