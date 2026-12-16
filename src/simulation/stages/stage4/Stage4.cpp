#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/stages/stage4/Stage4BossTimeline.hpp"
#include "simulation/stages/stage4/Stage4FirstTimeline.hpp"
#include "simulation/stages/stage4/Stage4MidbossTimeline.hpp"
#include "simulation/stages/stage4/Stage4ThirdTimeline.hpp"

namespace kaikeidou::stages {
void stepStage4(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0: stage4_first_segment(stage, world.enemies, world.projectiles, random, battlePrecision, actions); break;
    case 1:
        stage4_midboss_segment(stage, world.enemies, world.projectiles, world.effects, world.boss.attack,
                               world.boss.actor, stage.character, actions, battleBits);
        break;
    case 2: stage4_third_segment(stage, world.enemies, world.projectiles, random, battlePrecision); break;
    case 3:
        stage4_boss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss.attack,
                            world.boss.actor, stage.character, random, battlePrecision, actions);
        break;
    }
}
}
