#pragma once
#include "simulation/BattleInput.hpp"
#include "simulation/player/PlayerState.hpp"

namespace kaikeidou {
struct AnalogMotion {
    enum class Mode { Limited, Unlimited, Joystick, Absolute };
    Mode mode = Mode::Limited;
    bool pointer = false, reanchor = false, blocked = false, positioned = false, moved = false;
    double targetX = 0, targetY = 0, joystickX = 0, joystickY = 0;
    double playerX = 0, playerY = 0, fastSpeed = 0, slowSpeed = 0;
    Position applied;

    void reset() { reanchor = blocked = positioned = moved = false; }
    void apply(PlayerState& player, BattleInput& input, Position previous);

private:
    bool aim(double x, double y, double oldX, double oldY, double speed, bool respawning);
};
}
