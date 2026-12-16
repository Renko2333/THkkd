#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/stages/omniverse/OmniverseTimeline.hpp"

namespace kaikeidou::stages {
void stepOmniverse(BattleActions& actions) {
    auto& world = actions.world;
    update_omniverse_timeline(world, world.random, battlePrecision, actions, world.input);
}
}
