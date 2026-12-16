#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/OmniverseTimeline.hpp"

namespace kaikeidou::stages {
inline void stepOmniverse(BattleWorld& world, BattleActions& actions) {
    update_omniverse_timeline(world, world.random, battlePrecision, actions, world.input);
}
}
