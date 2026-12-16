#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/ExBossEarlyTimeline.hpp"
#include "core/stages/ExBossLateTimeline.hpp"
#include "core/stages/ExBossMiddleTimeline.hpp"
#include "core/stages/ExFirstTimeline.hpp"
#include "core/stages/ExMidbossTimeline.hpp"
#include "core/stages/ExThirdTimeline.hpp"

namespace kaikeidou::stages {
template <class Events> void stepExtra(BattleWorld& world, Events& events) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    auto& input = world.input;
    switch (stage.part) {
    case 0:
        ex_first_segment(stage, world.enemies, world.projectiles, world.boss_stage, random, battlePrecision,
                         events.stage, input);
        break;
    case 1:
        ex_midboss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss_phase,
                           world.boss_stage, random, battlePrecision, events.encounters);
        break;
    case 2:
        ex_third_segment(stage, world.enemies, world.projectiles, world.boss_stage, random, battlePrecision);
        break;
    case 3:
        if (stage.subphase <= 8)
            ex_boss_early_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss_phase,
                                  world.boss_allocation, world.protection, world.boss_stage, stage.character,
                                  random, battlePrecision, events.extraOpening, input);
        else if (stage.subphase <= 15)
            ex_boss_middle_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss_phase,
                                   world.boss_allocation, world.protection, world.boss_stage, stage.character,
                                   random, battlePrecision, events.extraMiddle, world.ex_vectors,
                                   world.runtime.effect_prefix);
        else
            ex_boss_late_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss_phase,
                                 world.boss_allocation, world.protection, world.boss_stage, stage.character, random,
                                 battlePrecision, events.extraClosing, world.items, world.boss_presentation,
                                 world.resources, world.shake, world.runtime, input);
        break;
    }
}
}
