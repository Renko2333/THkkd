#include "game/input/DirectMovement.hpp"
#include "simulation/math/FloatBits.hpp"
#include <cmath>

namespace kaikeidou {
namespace {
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

void sync_direct_speeds(DirectMotionState& motion, std::uint64_t fast_bits, std::uint64_t slow_bits) {
    const auto fast = fp::real(fast_bits), slow = fp::real(slow_bits);
    if (std::isfinite(fast) && fast > 0.0) motion.buf.fast_speed = fast;
    if (std::isfinite(slow) && slow > 0.0) motion.buf.slow_speed = slow;
}

bool apply_direct_movement(DirectMotionState& motion, std::uint64_t& x, std::uint64_t& y, std::uint64_t old_x,
                           std::uint64_t old_y, std::uint64_t speed, std::uint32_t state, std::uint32_t cursor,
                           bool replay) {
    using fp::real;
    double rx = 0.0, ry = 0.0;
    if (!motion.compute_motion(real(x), real(y), real(old_x), real(old_y), real(speed), state, cursor, replay, rx,
                               ry)) {
        return false;
    }
    auto roundCoordinate = [](double coordinate) {
        const auto value = binary_float::binary64(fp::bits(coordinate));
        return binary_float::to_binary64(binary_float::rounded(value, 0, 24));
    };
    x = roundCoordinate(rx);
    y = roundCoordinate(ry);
    motion.record_motion(real(x), real(y), cursor, replay);
    return true;
}

}

void move_player(DirectMotionState& motion, PlayerState& player, std::array<std::uint32_t, 16>& counters,
                 const std::array<std::uint32_t, 9>& bindings, BattleInput& controls,
                 const std::vector<std::uint8_t>& samples, std::uint32_t cursor, bool playback) {
    auto& buttons = controls.recorded;
    MovementInput input;
    if (playback) {
        buttons = samples[cursor];
        controls.buttons = buttons;
        input = replay_movement(buttons);
    } else {
        input = live_movement(counters, bindings, buttons);
        sampleActions(controls, counters, bindings);
    }

    const auto previous = player.position;
    update_movement(player, input, 24);
    if (!motion.buf.touch_enabled && !motion.buf.replay_has_motion) return;
    if (motion.buf.touch_enabled) sync_direct_speeds(motion, player.fastSpeed, player.slowSpeed);
    auto& at = player.position;
    const auto speed = input.slow ? player.slowSpeed : player.fastSpeed;
    if (!apply_direct_movement(motion, at.x, at.y, previous.x, previous.y, speed, player.state == 1, cursor,
                               playback))
        return;

    if (playback) return;
    const auto dir =
        direction_from_delta(fp::real(at.x) - fp::real(previous.x), fp::real(at.y) - fp::real(previous.y));
    if (!(buttons & 6u) && (dir.left || dir.right)) {
        counters[bindings[dir.left ? 0 : 1]] = 1;
        const auto movement = dir.left ? 2u : 4u;
        controls.buttons |= movement;
        buttons |= movement;
        faceMovement(player, dir.left, dir.right);
    }
    if (!(buttons & 9u) && (dir.up || dir.down)) {
        counters[bindings[dir.up ? 2 : 3]] = 1;
        const auto movement = dir.up ? 8u : 1u;
        controls.buttons |= movement;
        buttons |= movement;
    }
}

}
