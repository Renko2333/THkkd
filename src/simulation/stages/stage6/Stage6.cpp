#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/stages/stage6/Stage6Boss.hpp"
#include "simulation/stages/stage6/Stage6FirstTimeline.hpp"
#include "simulation/stages/stage6/Stage6MidbossTimeline.hpp"

namespace kaikeidou::stages {
void stepStage6(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0: stage6_first_segment(stage, world.enemies, world.projectiles, random, actions, battlePrecision); break;
    case 1:
        stage6_midboss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss.attack,
                               world.boss.actor, world.boss.clock, stage.character, random, battlePrecision,
                               actions);
        break;
    case 2:
    case 3: stepStage6Boss(actions); break;
    }
}
}
