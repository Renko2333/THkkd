#pragma once
#include "simulation/Float3.hpp"
#include "core/frontend/MenuSceneWorld.hpp"
#include "core/player/PlayerCollision.hpp"
#include "core/runtime/GameplayHudTailContext.hpp"
#include "resources/GameAssets.hpp"

namespace kaikeidou {
struct GameState : MenuSceneWorld {
    CollisionContext collision;
    GameAssets assets;
    GameplayHudTailContext hud;
    ExtraPoints ex_vectors;
};
}
