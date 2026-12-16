#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/Stage4BossTimeline.hpp"
#include "core/stages/Stage4FirstTimeline.hpp"
#include "core/stages/Stage4MidbossTimeline.hpp"
#include "core/stages/Stage4ThirdTimeline.hpp"

namespace kaikeidou::stages {
template <class Events> void stepStage4(BattleWorld& world, Events& events) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0:
        stage4_first_segment(stage, world.enemies, world.projectiles, world.boss_stage, random, battlePrecision,
                             events.stage);
        break;
    case 1:
        stage4_midboss_segment(stage, world.enemies, world.projectiles, world.effects, world.boss_phase,
                               world.boss_stage, world.boss_allocation, stage.character, events.encounters,
                               battleBits);
        break;
    case 2: stage4_third_segment(stage, world.enemies, world.projectiles, random, battlePrecision); break;
    case 3:
        stage4_boss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss_phase,
                            world.boss_allocation, world.boss_stage, world.resources, stage.character, random,
                            battlePrecision, events.encounters, events.encounters);
        break;
    }
}
}
