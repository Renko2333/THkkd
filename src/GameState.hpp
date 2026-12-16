#pragma once
#include "presentation/audio/MusicState.hpp"
#include "presentation/animation/StageTitle.hpp"
#include "game/progression/Progress.hpp"
#include "simulation/BattleWorld.hpp"
#include "core/frontend/MenuSceneRuntimeContext.hpp"
#include "resources/GameAssets.hpp"

namespace kaikeidou {
struct ReplayState {
    std::uint32_t mode = 0, cursor = 0, count = 0;
    bool ended = false;
};

struct GameState : BattleWorld {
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
