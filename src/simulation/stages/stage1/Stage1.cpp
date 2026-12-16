#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/stages/stage1/Stage1BossTimeline.hpp"
#include "simulation/stages/stage1/Stage1Timeline.hpp"
#include "simulation/stages/stage1/Stage1SecondTimeline.hpp"
#include "simulation/stages/stage1/Stage1ThirdTimeline.hpp"

namespace kaikeidou::stages {
void stepStage1(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0: stage1_first_segment(stage, world.enemies, actions, battleBits); break;
    case 1:
        stage1_second_segment(stage, world.enemies, world.projectiles, world.effects, world.boss.attack, random,
                              battlePrecision, actions);
        break;
    case 2: stage1_third_segment(stage, world.enemies, actions, battleBits); break;
    case 3:
        stage1_boss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss.attack,
                            random, battlePrecision, actions);
        break;
    }
}
}
