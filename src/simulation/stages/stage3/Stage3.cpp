#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/stages/stage3/Stage3BossTimeline.hpp"
#include "simulation/stages/stage3/Stage3FirstTimeline.hpp"
#include "simulation/stages/stage3/Stage3SecondTimeline.hpp"
#include "simulation/stages/stage3/Stage3ThirdTimeline.hpp"

namespace kaikeidou::stages {
void stepStage3(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0: stage3_first_segment(stage, world.enemies, world.projectiles, random, battlePrecision, actions); break;
    case 1:
        stage3_second_segment(stage, world.enemies, world.projectiles, world.effects, world.boss.attack, actions);
        break;
    case 2: stage3_third_segment(stage, world.enemies, world.projectiles, random, battlePrecision); break;
    case 3:
        stage3_boss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss.attack,
                            random, battlePrecision, actions);
        break;
    }
}
}
