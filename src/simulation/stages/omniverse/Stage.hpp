#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/OmniverseTimeline.hpp"

namespace kaikeidou::stages {
inline void stepOmniverse(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    update_omniverse_timeline(world, world.random, battlePrecision, actions, world.input);
    stage.scene_phase = world.boss_stage.enemy_prefix.transition.phase;
    stage.scene_selection = world.boss_stage.enemy_prefix.transition.selection;
}
}
