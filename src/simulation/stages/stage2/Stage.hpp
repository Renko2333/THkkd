#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/Stage2BossTimeline.hpp"
#include "core/stages/Stage2FirstTimeline.hpp"
#include "core/stages/Stage2SecondTimeline.hpp"
#include "core/stages/Stage2ThirdTimeline.hpp"

namespace kaikeidou::stages {
inline void stepStage2(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0: stage2_first_segment(stage, world.enemies, world.background, actions, battleBits); break;
    case 1:
        stage2_second_segment(stage, world.enemies, world.projectiles, world.effects, world.boss_phase,
                              world.boss_stage, random, battlePrecision, actions);
        break;
    case 2: stage2_third_segment(stage, world.enemies, world.projectiles, random, battlePrecision); break;
    case 3:
        stage2_boss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss_phase,
                            world.boss_stage, world.background, battlePrecision, actions);
        break;
    }
}
}
