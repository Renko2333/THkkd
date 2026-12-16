#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/stages/stage2/Stage2BossTimeline.hpp"
#include "simulation/stages/stage2/Stage2FirstTimeline.hpp"
#include "simulation/stages/stage2/Stage2SecondTimeline.hpp"
#include "simulation/stages/stage2/Stage2ThirdTimeline.hpp"

namespace kaikeidou::stages {
void stepStage2(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0: stage2_first_segment(stage, world.enemies, world.background, actions, battleBits); break;
    case 1:
        stage2_second_segment(stage, world.enemies, world.projectiles, world.effects, world.boss.attack, random,
                              battlePrecision, actions);
        break;
    case 2: stage2_third_segment(stage, world.enemies, world.projectiles, random, battlePrecision); break;
    case 3:
        stage2_boss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss.attack,
                            world.background, battlePrecision, actions);
        break;
    }
}
}
