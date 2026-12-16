#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/OmniverseTimeline.hpp"

namespace kaikeidou::stages {
template <class Events> void stepOmniverse(BattleWorld& world, Events& events) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    auto& input = world.input;
    OmniverseTimelineState omni_state{stage,
                                      world.enemies,
                                      world.projectiles,
                                      world.effects,
                                      player,
                                      world.options,
                                      world.shots,
                                      world.items,
                                      world.boss_phase,
                                      world.boss_allocation,
                                      world.protection,
                                      world.boss_stage,
                                      world.boss_presentation,
                                      world.runtime,
                                      world.shake,
                                      world.options_context.weapon};
    update_omniverse_timeline(omni_state, random, battlePrecision, events.omniverse, input);
    stage.scene_phase = world.boss_stage.enemy_prefix.transition.phase;
    stage.scene_selection = world.boss_stage.enemy_prefix.transition.selection;
}
}
