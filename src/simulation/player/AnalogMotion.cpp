#include "simulation/player/AnalogMotion.hpp"
#include "simulation/player/PlayerMovement.hpp"
#include "simulation/math/FloatBits.hpp"
#include <algorithm>
#include <cmath>

namespace kaikeidou {
namespace {
struct DirectionFlags {
    bool left = false, right = false, up = false, down = false;
};
inline DirectionFlags directionFromDelta(double dx, double dy) noexcept {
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

std::uint64_t coordinate(double value) {
    return binary_float::to_binary64(binary_float::rounded(binary_float::binary64(fp::bits(value)), 0, battleBits));
}
}
bool AnalogMotion::aim(double x, double y, double oldX, double oldY, double speed, bool respawning) {
    const bool hadPosition = positioned;
    const double previousX = playerX, previousY = playerY;
    positioned = true;
    playerX = x;
    playerY = y;
    if (respawning) {
        blocked = true;
        if (pointer) {
            targetX = x;
            targetY = y;
        }
        return false;
    }
    if (blocked) {
        blocked = false;
        if (pointer && (!hadPosition || oldX != previousX || oldY != previousY)) {
            reanchor = true;
        }
    }
    if (y > 432.0 || oldY > 432.0) {
        if (pointer) {
            targetX = x;
            targetY = y;
            reanchor = true;
        }
        return false;
    }
    if (reanchor) {
        targetX = x;
        targetY = y;
        return false;
    }

    double dx = 0.0, dy = 0.0;
    bool active = false;
    if (pointer) {
        dx = targetX - oldX;
        dy = targetY - oldY;
        active = true;
    } else if (mode == Mode::Joystick) {
        const double jx = joystickX, jy = joystickY;
        const double h = std::hypot(jx, jy);
        const double mag = std::min(1.0, h);
        if (mag > 0.12 && h > 0.0) {
            dx = (jx / h) * speed * mag;
            dy = (jy / h) * speed * mag;
            active = true;
        }
    }
    if (!active) return false;
    dx += x - oldX;
    dy += y - oldY;
    const bool unlimited = (mode == Mode::Unlimited);
    const double dist = std::hypot(dx, dy);
    if (!unlimited && dist > speed && dist > 0.0) {
        dx *= speed / dist;
        dy *= speed / dist;
    }
    const double rx = std::min(376.0, std::max(8.0, oldX + dx));
    const double ry = std::min(432.0, std::max(16.0, oldY + dy));
    if (rx == x && ry == y) return false;

    applied = {coordinate(rx), coordinate(ry)};
    return true;
}
void AnalogMotion::apply(PlayerState& player, BattleInput& input, Position previous) {
    if (mode == Mode::Absolute) {
        player.position = {coordinate(targetX), coordinate(targetY)};
        return;
    }
    const double fast = fp::real(player.fastSpeed), slow = fp::real(player.slowSpeed);
    if (std::isfinite(fast) && fast > 0.0) fastSpeed = fast;
    if (std::isfinite(slow) && slow > 0.0) slowSpeed = slow;
    const auto speed = input.down(BattleKey::Focus) ? slow : fast;
    moved = aim(fp::real(player.position.x), fp::real(player.position.y), fp::real(previous.x),
                fp::real(previous.y), speed, player.life == PlayerLife::Hit);
    if (!moved) return;
    player.position = applied;
    const auto direction =
        directionFromDelta(fp::real(applied.x) - fp::real(previous.x), fp::real(applied.y) - fp::real(previous.y));
    if (!input.down(BattleKey::Left) && !input.down(BattleKey::Right) && (direction.left || direction.right)) {
        input.move(direction.left ? BattleKey::Left : BattleKey::Right);
        faceMovement(player, direction.left, direction.right);
    }
    if (!input.down(BattleKey::Up) && !input.down(BattleKey::Down) && (direction.up || direction.down))
        input.move(direction.up ? BattleKey::Up : BattleKey::Down);
}
}
