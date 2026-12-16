#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/Stage5BossTimeline.hpp"
#include "core/stages/Stage5FirstTimeline.hpp"
#include "core/stages/Stage5MidbossTimeline.hpp"
#include "core/stages/Stage5ThirdTimeline.hpp"

namespace kaikeidou::stages {
template <class Events> void stepStage5(BattleWorld& world, Events& events) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0:
        stage5_first_segment(stage, world.enemies, world.projectiles, world.boss_stage, world.resources, player,
                             random, battlePrecision, events.stage);
        break;
    case 1:
        stage5_midboss_segment(stage, world.enemies, world.projectiles, world.effects, world.boss_phase,
                               world.boss_stage, world.boss_allocation, world.boss_presentation, world.resources,
                               events.encounters, battleBits);
        break;
    case 2:
        stage5_third_segment(stage, world.enemies, world.projectiles, world.resources, random, battlePrecision);
        break;
    case 3:
        stage5_boss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss_phase,
                            world.boss_allocation, world.boss_presentation, world.protection, world.boss_stage,
                            world.resources, random, battlePrecision, events.encounters, events.encounters);
        break;
    }
}
}
