#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/stages/stage5/Stage5BossTimeline.hpp"
#include "simulation/stages/stage5/Stage5FirstTimeline.hpp"
#include "simulation/stages/stage5/Stage5MidbossTimeline.hpp"
#include "simulation/stages/stage5/Stage5ThirdTimeline.hpp"

namespace kaikeidou::stages {
inline void stepStage5(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0:
        stage5_first_segment(stage, world.enemies, world.projectiles, world.background, player, random,
                             battlePrecision, actions);
        break;
    case 1:
        stage5_midboss_segment(stage, world.enemies, world.projectiles, world.effects, world.boss.attack,
                               world.boss.actor, world.boss.animation, world.background, actions,
                               battleBits);
        break;
    case 2:
        stage5_third_segment(stage, world.enemies, world.projectiles, world.background, random, battlePrecision);
        break;
    case 3:
        stage5_boss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss.attack,
                            world.boss.actor, world.boss.animation, world.boss.clock, world.background,
                            random, battlePrecision, actions);
        break;
    }
}
}
