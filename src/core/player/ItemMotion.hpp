// 恢复 0x005e2c70..0x005e3368 的完整道具移动，保留吸附触发、逐槽输入读取与 double 写回顺序。
#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/player/ItemPool.hpp"
#include "core/math/GameMath.hpp"
#include "core/math/Random.hpp"

namespace kaikeidou {
struct ItemMotionContext { std::uint32_t slow_binding = 0; };
struct ItemMotionInput {
    virtual ~ItemMotionInput() = default;
    virtual std::uint32_t read_counter(std::uint32_t binding) = 0;
};
inline constexpr std::array<std::uint64_t, 8> item_absorption_radius_bits{{
    0x4018000000000000ull, 0x4020000000000000ull, 0x4020000000000000ull, 0x4018000000000000ull,
    0x4018000000000000ull, 0x4028000000000000ull, 0x4024000000000000ull, 0x4036000000000000ull}};
namespace item_motion_detail {
inline std::int64_t signed_word(std::uint32_t value) {
    return value >> 31 ? static_cast<std::int64_t>(value) - 0x100000000ll : value;
}
inline bool nonnegative_at_least(binary_float::Number left, binary_float::Number right) {
    if (!right.mantissa) return true;
    if (!left.mantissa) return false;
    return left.exponent > right.exponent || (left.exponent == right.exponent && left.mantissa >= right.mantissa);
}
inline std::uint64_t difference(std::uint64_t left, std::uint64_t right, unsigned precision) {
    auto second = binary_float::binary64(right); second.negative = !second.negative;
    return binary_float::to_binary64(binary_float::add(binary_float::binary64(left), second, precision));
}
inline void homing(Item& item, const PlayerState& player, std::uint64_t speed, GameMath& functions, unsigned precision) {
    using namespace binary_float;
    const auto dx = difference(player.position.x, item.position.x, precision);
    const auto dy = difference(player.position.y, item.position.y, precision);
    const auto angle = to_binary64(functions.atan2(dy, dx));
    const auto horizontal = multiply(functions.cosine(angle), binary64(speed), precision);
    item.position.x = to_binary64(add(horizontal, binary64(item.position.x), precision));
    const auto vertical = multiply(functions.sine(angle), binary64(speed), precision);
    item.position.y = to_binary64(add(vertical, binary64(item.position.y), precision));
}
inline void free_motion(Item& item, unsigned precision) {
    using namespace binary_float;
    item.position.x = to_binary64(add(binary64(item.position.x), binary64(item.drift.x), precision));
    const auto vertical = add(binary64(item.drift.y), binary64(item.fallSpeed), precision);
    item.position.y = to_binary64(add(vertical, binary64(item.position.y), precision));
    item.age = item.age + 1u;
    if (signed_word(item.age) < 40) {
        const auto drag = binary64(0x3fee666666666666ull);
        item.drift.x = to_binary64(multiply(binary64(item.drift.x), drag, precision));
        item.drift.y = to_binary64(multiply(binary64(item.drift.y), drag, precision));
    } else if (item.age == 40) {
        item.drift.x = 0; item.drift.y = 0;
    }
    if (crt_sse2::real(item.fallSpeed) <= 1.4) item.fallSpeed = to_binary64(add(binary64(item.fallSpeed), binary64(0x3fb999999999999aull), precision));
    if (crt_sse2::real(item.position.y) > 480.) item.active = 0;
}
}
inline void update_item_motion(ItemPool& pool, const PlayerState& player, const ItemMotionContext& context,
    ItemMotionInput& input, GameMath& functions, RandomPrecision precision) {
    using namespace binary_float;
    const auto working = static_cast<unsigned>(precision);
    const bool respawn = player.state == 2 && item_motion_detail::signed_word(player.stateTicks) < 40;
    for (auto& item : pool.items) {
        if (item.active == 0) continue;
        if (!respawn && item.homing == 0) {
            const auto threshold = item_motion_detail::signed_word(player.oxygen + player.hydrogen);
            if (static_cast<double>(threshold) < crt_sse2::real(player.position.y)) {
                const auto dx = binary64(item_motion_detail::difference(player.position.x, item.position.x, working));
                const auto dy = binary64(item_motion_detail::difference(player.position.y, item.position.y, working));
                const auto kind = item.kind;
                if (kind >= item_absorption_radius_bits.size()) THKKD_THROW((std::out_of_range("Item absorption kind outside recovered radius table")));
                const auto radius = binary64(to_binary64(add(binary64(player.attractionRadius), binary64(item_absorption_radius_bits[kind]), working)));
                const auto slow = input.read_counter(context.slow_binding);
                const auto distance_squared = add(multiply(dx, dx, working), multiply(dy, dy, working), working);
                auto radius_squared = multiply(radius, radius, working);
                if (item_motion_detail::signed_word(slow) < 1) radius_squared = multiply(radius_squared, binary64(0x3fd3333333333333ull), working);
                if (item_motion_detail::nonnegative_at_least(radius_squared, distance_squared)) item.homing = 2;
            } else if (crt_sse2::real(item.position.y) > 0.) item.homing = 1;
        }
        if (item.homing == 2) item_motion_detail::homing(item, player, 0x4014666666666666ull, functions, working);
        else if (item.homing == 1) item_motion_detail::homing(item, player, 0x4020000000000000ull, functions, working);
        else item_motion_detail::free_motion(item, working);
    }
}
}
