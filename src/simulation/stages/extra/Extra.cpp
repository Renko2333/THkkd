#include "simulation/Systems.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/stages/extra/ExBossEarlyTimeline.hpp"
#include "simulation/stages/extra/ExBossLateTimeline.hpp"
#include "simulation/stages/extra/ExBossMiddleTimeline.hpp"
#include "simulation/stages/extra/ExFirstTimeline.hpp"
#include "simulation/stages/extra/ExMidbossTimeline.hpp"
#include "simulation/stages/extra/ExThirdTimeline.hpp"

namespace kaikeidou::stages {
void stepExtra(BattleWorld& world, BattleActions& actions) {
    auto& stage = world.stage;
    auto& player = world.player;
    auto& random = world.random;
    auto& input = world.input;
    switch (stage.part) {
    case 0:
        ex_first_segment(stage, world.enemies, world.projectiles, random, battlePrecision, actions, input);
        break;
    case 1:
        ex_midboss_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss.attack,
                           random, battlePrecision, actions);
        break;
    case 2: ex_third_segment(stage, world.enemies, world.projectiles, random, battlePrecision); break;
    case 3:
        if (stage.phase<ExtraAttack>() <= ExtraAttack::PhysicsBubble)
            ex_boss_early_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss.attack,
                                  world.boss.actor, world.boss.clock, stage.character, random, battlePrecision,
                                  actions, input);
        else if (stage.phase<ExtraAttack>() <= ExtraAttack::SeventhNonspell)
            ex_boss_middle_segment(stage, world.enemies, world.projectiles, world.effects, player,
                                   world.boss.attack, world.boss.actor, world.boss.clock, stage.character, random,
                                   battlePrecision, actions, world.ex_vectors);
        else
            ex_boss_late_segment(stage, world.enemies, world.projectiles, world.effects, player, world.boss.attack,
                                 world.boss.actor, world.boss.clock, stage.character, random, battlePrecision,
                                 actions, world.items, world.boss.animation, world.background, world.shake,
                                 world.ending, input);
        break;
    }
}
}
