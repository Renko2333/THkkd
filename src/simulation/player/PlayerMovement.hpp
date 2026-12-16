// 依据 0x006604c0 恢复移动、动画标志与边界处理；输入计数由平台层或 Replay 提供。
#pragma once
#include "simulation/math/BinaryFloat.hpp"
#include "simulation/player/PlayerState.hpp"
#include <array>
#include <cstdint>
#include <cstring>

namespace kaikeidou {
struct MovementInput {
    // 原输入层返回按住的帧数；四项依次为左、右、上、下。
    std::array<std::uint32_t, 4> directions{};
    std::uint32_t slow = 0;
};
inline void faceMovement(PlayerState& player, bool left, bool right) {
    if (left) player.sprite += 8u;
    else if (right) player.sprite += 4u;
}

inline void update_movement(PlayerState& player, MovementInput input, unsigned precision) {
    if (player.state == 1) return;
    auto& left = input.directions[0];
    auto& right = input.directions[1];
    auto& up = input.directions[2];
    auto& down = input.directions[3];
    if (left && right) left = right = 0;
    if (up && down) up = down = 0;
    const auto positive = [](std::uint32_t value) { return value && !(value >> 31); };
    faceMovement(player, positive(left), positive(right));
    const auto horizontal = left ? -1 : (right ? 1 : 0);
    const auto vertical = up ? -1 : (down ? 1 : 0);
    const bool diagonal = horizontal && vertical;
    const auto speed = positive(input.slow) ? (diagonal ? player.slowDiagonal : player.slowSpeed) :
                                             (diagonal ? player.fastDiagonal : player.fastSpeed);
    const auto move = [precision](std::uint64_t position, std::uint64_t delta, int direction) {
        if (direction < 0) delta ^= std::uint64_t(1) << 63;
        return binary_float::to_binary64(binary_float::add(
            binary_float::binary64(position), binary_float::binary64(delta), precision));
    };
    if (horizontal) player.position.x = move(player.position.x, speed, horizontal);
    if (vertical) player.position.y = move(player.position.y, speed, vertical);
    const auto real = [](std::uint64_t bits) { double value; std::memcpy(&value, &bits, 8); return value; };
    if (real(player.position.x) < 8.) player.position.x = 0x4020000000000000ull;
    else if (real(player.position.x) > 376.) player.position.x = 0x4077800000000000ull;
    if (real(player.position.y) < 16.) player.position.y = 0x4030000000000000ull;
    else if (real(player.position.y) > 432. && (player.state != 2 ||
        (!(player.stateTicks >> 31) && player.stateTicks > 39))) player.position.y = 0x407b000000000000ull;
}
}
