#pragma once
#include "game/menu/TitleState.hpp"
#include "presentation/audio/MusicState.hpp"
#include "presentation/animation/StageTitle.hpp"
#include "game/progression/Progress.hpp"
#include "simulation/BattleWorld.hpp"
#include "game/menu/MenuState.hpp"
#include "resources/GameAssets.hpp"

namespace kaikeidou {
struct ReplayState {
    std::uint32_t mode = 0, cursor = 0, count = 0;
    bool ended = false;
};

enum class PausePhase { Fade, Choose, Confirm };

struct PauseState {
    PausePhase phase = PausePhase::Fade;
    unsigned cursor = 0;
    unsigned ticks = 0;
};

struct GameState : BattleWorld {
    PauseState pause;
    MusicState music;
    GameAssets assets;
    std::array<std::uint32_t, 7> layers{};
    StageTitle title;
    Progress savedata;
    MenuStartContext menu;
    MenuSceneRuntimeContext scene;
    ReplayState replay;
};
}
