#pragma once
#include "simulation/boss/BossState.hpp"
#include "simulation/BattleInput.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/effects/EffectPool.hpp"
#include "simulation/math/Random.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/item/ItemPool.hpp"
#include "simulation/player/PlayerBombPool.hpp"
#include "simulation/player/OptionsPool.hpp"
#include "simulation/player/PlayerShotPools.hpp"
#include "simulation/dialogue/State.hpp"
#include "simulation/background/State.hpp"
#include "simulation/background/Mesh.hpp"
#include "simulation/EndingState.hpp"
#include "simulation/Float3.hpp"

namespace kaikeidou {
struct BattleWorld {
    PlayerState player;
    EnemyPool enemies;
    ProjectilePools projectiles;
    ItemPool items;
    EffectPool effects;
    EffectShake shake;
    OptionsPool options;
    OptionsContext options_context;
    PlayerShotPools shots;
    PlayerBombPool bombs;
    BattleInput input;
    DialogueState dialogue;
    StageState stage;
    BossState boss;
    OrbitalPoints orbits;
    EndingState ending;
    BackgroundState background;
    BackgroundMeshPool meshes;
    ExtraPoints ex_vectors;
    Random random{0};
};
}
