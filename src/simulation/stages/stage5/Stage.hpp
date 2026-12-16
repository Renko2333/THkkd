#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/Stage5BossTimeline.hpp"
#include "core/stages/Stage5FirstTimeline.hpp"
#include "core/stages/Stage5MidbossTimeline.hpp"
#include "core/stages/Stage5ThirdTimeline.hpp"

namespace kaikeidou::stages {
inline void stepStage5(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0:
        stage5_first_segment(stage, world.enemies, world.projectiles, world.boss_stage, world.background, player,
                             random, battlePrecision, actions);
        break;
    case 1:
        stage5_midboss_segment(stage, world.enemies, world.projectiles, world.effects, world.boss_phase,
                               world.boss_stage, world.boss_allocation, world.boss_presentation, world.background,
                               actions, battleBits);
        break;
    case 2:
        stage5_third_segment(stage, world.enemies, world.projectiles, world.background, random, battlePrecision);
        break;
    case 3:
        stage5_boss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss_phase,
                            world.boss_allocation, world.boss_presentation, world.protection, world.boss_stage,
                            world.background, random, battlePrecision, actions);
        break;
    }
}
}
