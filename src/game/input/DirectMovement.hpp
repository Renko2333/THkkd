#pragma once
#include "simulation/BattleInput.hpp"
#include "game/input/Movement.hpp"
#include "game/input/DirectInput.hpp"
#include <cmath>
namespace kaikeidou {
bool apply_direct_movement(DirectMotionState& motion, std::uint64_t& x, std::uint64_t& y, std::uint64_t old_x,
                           std::uint64_t old_y, std::uint64_t speed, std::uint32_t state, std::uint32_t cursor,
                           bool replay);
void sync_direct_speeds(DirectMotionState& motion, std::uint64_t fast_bits, std::uint64_t slow_bits);
namespace movement_detail {
inline double real_quad(std::uint64_t bits) {
    double out;
    std::memcpy(&out, &bits, 8);
    return out;
}
struct DirectionFlags {
    bool left = false, right = false, up = false, down = false;
};
inline DirectionFlags direction_from_delta(double dx, double dy) noexcept {
    const double ax = std::abs(dx), ay = std::abs(dy);
    if (std::hypot(ax, ay) <= 0.05) return {};
    constexpr double kTan22_5 = 0.41421356237309505;
    DirectionFlags out;
    if (ax > ay * kTan22_5) {
        out.left = dx < 0.0;
        out.right = dx > 0.0;
    }
    if (ay > ax * kTan22_5) {
        out.up = dy < 0.0;
        out.down = dy > 0.0;
    }
    return out;
}
}
void move_player(DirectMotionState& motion, PlayerState& player, std::array<std::uint32_t, 16>& counters,
                 const std::array<std::uint32_t, 9>& bindings, BattleInput& controls,
                 const std::vector<std::uint8_t>& samples, std::uint32_t cursor, bool playback);
}
