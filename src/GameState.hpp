#pragma once
#include "core/frontend/MenuSceneWorld.hpp"
#include "core/frontend/EndingCreditsAssets.hpp"
#include "core/player/PlayerCollision.hpp"
#include "core/runtime/GameplayHudTailContext.hpp"
#include "resources/GameAssets.hpp"

namespace kaikeidou {
struct GameState : MenuSceneWorld {
    CollisionContext collision;
    EndingCreditsAssets ending;
    GameAssets assets;
    GameplayHudTailContext hud;
    ObjectRecord<1200> ex_vectors;
};
}
