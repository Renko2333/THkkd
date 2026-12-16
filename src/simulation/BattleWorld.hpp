#pragma once
#include "simulation/boss/BossState.hpp"
#include "simulation/BattleInput.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/player/ItemPool.hpp"
#include "core/player/PlayerBomb.hpp"
#include "core/player/PlayerShotPools.hpp"
#include "core/player/PlayerLifecycle.hpp"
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
