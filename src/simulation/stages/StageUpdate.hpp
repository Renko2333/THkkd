#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/stages/stage1/Stage.hpp"
#include "simulation/stages/stage2/Stage.hpp"
#include "simulation/stages/stage3/Stage.hpp"
#include "simulation/stages/stage4/Stage.hpp"
#include "simulation/stages/stage5/Stage.hpp"
#include "simulation/stages/stage6/Stage.hpp"
#include "simulation/stages/extra/Stage.hpp"
#include "simulation/stages/omniverse/Stage.hpp"

namespace kaikeidou {
template <class Events> void updateStage(BattleWorld& world, Events& events) {
    switch (world.stage.index) {
    case 0: stages::stepStage1(world, events); break;
    case 1: stages::stepStage2(world, events); break;
    case 2: stages::stepStage3(world, events); break;
    case 3: stages::stepStage4(world, events); break;
    case 4: stages::stepStage5(world, events); break;
    case 5: stages::stepStage6(world, events); break;
    case 6: stages::stepExtra(world, events); break;
    case 7: stages::stepOmniverse(world, events); break;
    }
}
}
