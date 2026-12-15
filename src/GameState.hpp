#pragma once
#include "simulation/BattleWorld.hpp"
#include "core/frontend/MenuSceneRuntimeContext.hpp"
#include "resources/GameAssets.hpp"

namespace kaikeidou {
struct ReplayState {
    std::uint32_t mode = 0, cursor = 0, count = 0;
    bool ended = false;
};

struct GameState : BattleWorld {
    MusicPresentationContext music;
    GameAssets assets;
    SaveData savedata;
    MenuStartContext menu;
    MenuSceneRuntimeContext scene;
    ReplayState replay;
};
}
