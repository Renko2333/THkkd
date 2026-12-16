#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/Stage3BossTimeline.hpp"
#include "core/stages/Stage3FirstTimeline.hpp"
#include "core/stages/Stage3SecondTimeline.hpp"
#include "core/stages/Stage3ThirdTimeline.hpp"

namespace kaikeidou::stages {
inline void stepStage3(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0:
        stage3_first_segment(stage, world.enemies, world.projectiles, world.boss_stage, random, battlePrecision,
                             actions);
        break;
    case 1:
        stage3_second_segment(stage, world.enemies, world.projectiles, world.effects, world.boss_phase,
                              world.boss_stage, actions);
        break;
    case 2: stage3_third_segment(stage, world.enemies, world.projectiles, random, battlePrecision); break;
    case 3:
        stage3_boss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss_phase,
                            world.boss_stage, random, battlePrecision, actions);
        break;
    }
}
}
