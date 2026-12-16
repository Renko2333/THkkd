#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/BinaryFloat.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/BattleInput.hpp"
#include "simulation/Rules.hpp"
#include <cstdint>

namespace kaikeidou {
inline void faceMovement(PlayerState& player, bool left, bool right) {
    if (left)
        player.sprite += 8u;
    else if (right)
        player.sprite += 4u;
}

inline void movePlayer(PlayerState& player, const BattleInput& input) {
    if (player.state == 1) return;
    const int horizontal = int(input.down(BattleKey::Right)) - int(input.down(BattleKey::Left));
    const int vertical = int(input.down(BattleKey::Down)) - int(input.down(BattleKey::Up));
    faceMovement(player, horizontal < 0, horizontal > 0);
    const bool diagonal = horizontal && vertical;
    const auto speed = input.down(BattleKey::Focus) ? (diagonal ? player.slowDiagonal : player.slowSpeed)
                                                    : (diagonal ? player.fastDiagonal : player.fastSpeed);
    const auto move = [](std::uint64_t position, std::uint64_t delta, int direction) {
        if (direction < 0) delta ^= std::uint64_t(1) << 63;
        return binary_float::to_binary64(
            binary_float::add(binary_float::binary64(position), binary_float::binary64(delta), battleBits));
    };
    if (horizontal) player.position.x = move(player.position.x, speed, horizontal);
    if (vertical) player.position.y = move(player.position.y, speed, vertical);
    using fp::real;
    if (real(player.position.x) < 8.)
        player.position.x = fp::bits(8.0);
    else if (real(player.position.x) > 376.)
        player.position.x = fp::bits(376.0);
    if (real(player.position.y) < 16.)
        player.position.y = fp::bits(16.0);
    else if (real(player.position.y) > 432. &&
             (player.state != 2 || (!(player.stateTicks >> 31) && player.stateTicks > 39)))
        player.position.y = fp::bits(432.0);
}
}
