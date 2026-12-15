#pragma once
#include "simulation/player/PlayerState.hpp"
#include "core/entities/ProjectilePattern.hpp"
#include "core/player/ItemPool.hpp"
#include "core/player/PlayerBomb.hpp"
#include "core/player/PlayerShotPools.hpp"
#include "core/player/PlayerLifecycle.hpp"
#include "simulation/dialogue/State.hpp"
#include "core/shared/DialogueContext.hpp"
#include "core/stages/StageResources.hpp"
#include "core/stages/Stage3BossTimelineContext.hpp"
#include "core/stages/Stage4PatternContext.hpp"
#include "core/stages/Stage6RuntimeContext.hpp"
#include "core/entities/BossAllocationContext.hpp"
#include "core/entities/BossPresentationContext.hpp"
#include "core/entities/BossStageContext.hpp"
#include "core/stages/StagePatternContext.hpp"
#include "core/shared/MusicPresentationContext.hpp"
#include "core/stages/StageTitleContext.hpp"
#include "core/player/PlayerCollision.hpp"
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
    PlayerShotFireContext fire;
    PlayerBombContext bomb_context;
    DialogueState dialogue;
    DialogueContext dialogue_context;
    LifecycleContext lifecycle;
    PatternParameters patterns;
    EnemyDeathContext death;
    StagePatternContext stage_patterns;
    Stage3BossTimelineContext extended_patterns;
    Stage4PatternContext stage4_patterns;
    BossAllocationContext boss_allocation;
    BossPhaseContext boss_phase;
    BossPresentationContext boss_presentation;
    BossStageContext boss_stage;
    EnemyDamageContext protection;
    Stage6RuntimeContext runtime;
    StageTitleContext title;
    StageResourceContext resources;
    BackgroundMeshPool meshes;
    CollisionContext collision;
    ExtraPoints ex_vectors;
    Random random{0};
};
}
