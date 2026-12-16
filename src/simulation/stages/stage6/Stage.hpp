#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/Stage6BossTimeline.hpp"
#include "core/stages/Stage6FirstTimeline.hpp"
#include "core/stages/Stage6MidbossTimeline.hpp"

namespace kaikeidou::stages {
template <class Events> void stepStage6(BattleWorld& world, Events& events) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    switch (stage.part) {
    case 0:
        stage6_first_segment(stage, world.enemies, world.projectiles, world.boss_stage, random, events.stage,
                             battlePrecision);
        break;
    case 1:
        stage6_midboss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss_phase,
                               world.boss_stage, world.boss_allocation, world.protection, stage.character, random,
                               battlePrecision, events.encounters);
        break;
    case 2:
    case 3:
        stage6_boss_segment(stage, world.enemies, world.projectiles, world.effects, world.items, player,
                            world.boss_phase, world.boss_allocation, world.protection, world.boss_stage,
                            world.runtime, world.resources, stage.character, random, battlePrecision,
                            events.encounters);
        break;
    }
}
}
