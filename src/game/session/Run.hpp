#pragma once
#include "simulation/player/Loadout.hpp"
#include <cstdint>

namespace kaikeidou {
enum class InputSource { Live, Replay };
enum class SessionState { Playing, Paused, Defeated, Cleared, Finished };
enum class GameMode : std::uint32_t { Story, Extra, Omniverse, Practice, Training };

struct RunSpec {
    GameMode mode = GameMode::Story;
    Loadout loadout;
    std::uint32_t difficulty = 1, stage = 0, challenge = 0;
    std::uint32_t section = 0, attack = 0;
    std::uint32_t lives = 8, bombs = 8, power = 400, oxygen = 0, hydrogen = 0;
    bool matchless = false;
};

}
