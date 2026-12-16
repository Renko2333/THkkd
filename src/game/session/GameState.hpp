#pragma once
#include "game/session/Run.hpp"
#include "presentation/audio/MusicState.hpp"
#include "presentation/animation/StageTitle.hpp"
#include "game/progression/Progress.hpp"
#include "simulation/BattleWorld.hpp"
#include "game/menu/MenuState.hpp"
#include "resources/GameAssets.hpp"

namespace kaikeidou {
enum class Screen { Startup, Title, Battle, Ending, Credits };

struct ReplayState {
    InputSource source = InputSource::Live;
    std::uint32_t cursor = 0;
    bool playing() const { return source == InputSource::Replay; }
};

struct InputState {
    std::array<std::uint32_t, 256> keyboard{};
    std::array<std::uint32_t, 16> buttons{};
};

enum class PausePhase { Fade, Choose, Confirm };

struct PauseState {
    PausePhase phase = PausePhase::Fade;
    unsigned cursor = 0;
    unsigned ticks = 0;
    bool endOfReplay = false;
};

struct GameState : BattleWorld {
    PauseState pause;
    MusicState music;
    GameAssets assets;
    std::array<std::uint32_t, 7> layers{};
    StageTitle title;
    Progress savedata;
    Screen screen = Screen::Startup;
    MenuState menu;
    InputState controls;
    ReplayState replay;
};
}
