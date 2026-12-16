#include "simulation/boss/BossState.hpp"
#include "simulation/BattleStep.hpp"
#include "simulation/player/PlayerMovement.hpp"
#include "simulation/player/AnalogMotion.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/player/PlayerLifecycle.hpp"
#include "simulation/player/PlayerCollision.hpp"
#include "simulation/item/ItemDrop.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/player/PlayerOptions.hpp"
#include "simulation/item/ItemMotion.hpp"
#include "simulation/item/ItemPickup.hpp"
#include "simulation/player/OptionsMotion.hpp"
#include "simulation/player/PlayerShotUpdate.hpp"
#include "simulation/player/PlayerShotFire.hpp"
#include "simulation/player/PlayerShotHit.hpp"
#include "simulation/enemy/EnemyDamage.hpp"
#include "simulation/enemy/EnemyDeath.hpp"
#include "simulation/boss/BossAllocation.hpp"
#include "simulation/boss/BossPhase.hpp"
#include "simulation/boss/BossPresentation.hpp"
#include "simulation/boss/BossTimer.hpp"
#include "simulation/boss/BossSprite.hpp"
#include "simulation/boss/BossVisualUpdate.hpp"
#include "simulation/player/PlayerBomb.hpp"
#include "simulation/player/PlayerBombHit.hpp"
#include "simulation/stages/StageClear.hpp"
#include "simulation/stages/StageClearPresentation.hpp"
#include "simulation/background/Animation.hpp"
#include "simulation/projectile/ProjectilePresentation.hpp"
#include "simulation/background/AnimateMesh.hpp"
#include "simulation/dialogue/Dialogue.hpp"
#include "simulation/Systems.hpp"

namespace kaikeidou {
void BattleActions::damage(U slot, U amount) {
    apply_enemy_damage(world.enemies, world.player, world.projectiles.sounds, world.boss.clock, slot, amount,
                       *this);
}

void BattleActions::defeatEnemy(U slot) {
    resolve_enemy_death(world.enemies, slot, world.items, world.effects, world.shake, world.projectiles,
                        world.player, world.stage, world.boss.attack, world.random, battlePrecision, *this);
}

void BattleActions::endAttack(AttackEnd reason) {
    advance_boss_phase(reason, world.enemies, world.player, world.items, world.effects, world.projectiles,
                       world.stage, world.boss.attack, world.random, battlePrecision, *this);
}

std::uint32_t BattleActions::spawnBoss(BossId id) {
    return allocate_boss(world.enemies, world.boss.actor, world.boss.attack, world.stage, world.boss.clock, id);
}

void BattleActions::beginAttack(U seconds, U hp, SpellCard spell) {
    configure_boss_phase(world.enemies, world.boss.actor, world.boss.attack, world.stage, world.boss.clock,
                         world.boss.animation, *this, battlePrecision, seconds, hp, spell);
}

void BattleActions::beginBossEffect() {
    begin_boss_effect(world.boss.animation);
}

void BattleActions::retireBoss(BossExit mode) {
    retire_boss(mode, world.enemies, world.items, world.effects, world.shake, world.projectiles.sounds,
                world.boss.actor, world.boss.attack, world.boss.animation);
}

void BattleActions::startDialogue(U mode) {
    initialize_dialogue(world.dialogue, mode);
}
void BattleActions::awardStageClear() {
    awardClearBonus(world.player, world.stage.index);
    if (!world.stage.practice) output.stageCleared();
}

void BattleActions::dropItems() {
    drop_death_items(world.items, world.player, world.stage.loadout.character, battlePrecision);
}

void BattleActions::effect(U kind, U ink, std::uint64_t x, std::uint64_t y) {
    allocate_effect(world.effects, world.projectiles.sounds, {kind, ink, x, y});
}

void BattleActions::resetOptions(U first, U last) {
    reset_player_options(world.options, world.player, world.stage.loadout, first, last);
}

void BattleActions::resetSpeed(std::uint64_t scale) {
    reset_player_bomb_speed(world.player, world.stage.loadout.character, scale, battleBits);
}

inline void updateStage(BattleWorld& world, BattleActions& actions) {
    switch (world.stage.index) {
    case 0: stages::stepStage1(actions); break;
    case 1: stages::stepStage2(actions); break;
    case 2: stages::stepStage3(actions); break;
    case 3: stages::stepStage4(actions); break;
    case 4: stages::stepStage5(actions); break;
    case 5: stages::stepStage6(actions); break;
    case 6: stages::stepExtra(actions); break;
    case 7: stages::stepOmniverse(actions); break;
    }
}

inline void updatePlayer(BattleWorld& world, BattleActions& actions, AnalogMotion* motion) {
    auto& player = world.player;
    auto& stage = world.stage;
    auto& input = world.input;
    const auto& loadout = world.stage.loadout;
    update_player_lifecycle(player, stage, world.boss.attack, world.projectiles.bubbles[0].targetRadius,
                            world.random, battlePrecision, actions);
    const auto previous = player.position;
    movePlayer(player, input);
    if (motion) motion->apply(player, input, previous);
    const bool locked = world.dialogue.fields.line != 0;
    update_player_options(world.options, player, loadout, input, battleBits);
    update_player_shots(world.shots, world.options, world.enemies, loadout, battlePrecision, player);
    fire_player_shots(world.shots, player, world.options, world.enemies, loadout, locked, input,
                      world.projectiles.sounds, battlePrecision);
    update_player_bombs(player, world.bombs, locked, stage.flash, loadout, world.boss.attack, world.boss.clock,
                        world.enemies, world.shake, world.random, input, battleBits);
}

inline void resolveHits(BattleWorld& world, BattleActions& actions, bool matchless) {
    auto& player = world.player;
    const auto& loadout = world.stage.loadout;
    hit_player_bombs(world.bombs, player, loadout, world.enemies, world.projectiles, actions, battleBits);
    hit_player_shots(world.shots, world.options, world.enemies, player, loadout, world.dialogue.fields.line != 0,
                     world.boss.attack, world.input, actions, battlePrecision);
    update_player_collision(player, world.enemies, world.projectiles, world.stage, world.boss.attack.casting(),
                            matchless, battleBits);
    update_item_pickup(world.items, player, world.options, world.stage, world.projectiles.bubbles[0].targetRadius,
                       world.projectiles.sounds, battlePrecision);
    update_effect_frame(world.effects, world.shake, world.random, battlePrecision);
    update_boss_timer(world.boss.attack, world.boss.clock, world.boss.animation, actions, battleBits);
    update_item_motion(world.items, player, world.input.down(BattleKey::Focus), battlePrecision);
}

inline void advanceScene(BattleWorld& world, BattleActions& actions, bool backgrounds) {
    auto& stage = world.stage;
    advanceScenery(world.background, stage, world.boss.attack.casting(), world.player, world.random,
                   battlePrecision, actions.output);
    if (stage.running()) {
        if (background_mesh_presentation_enabled(backgrounds, stage.index, stage.part, stage.subphase,
                                                 world.boss.attack.casting()))
            advanceBackgroundMeshes(world.meshes, battleBits);
        update_boss_visuals(world.enemies, world.boss.attack, world.boss.animation, battleBits);
    }
    actions.output.present();
    if (!stage.paused() || stage.practice) {
        advanceBossAnimations(world.enemies, world.random, battleBits);
        update_projectile_presentation(world.projectiles, world.random, battlePrecision, true);
    }
    dialogue::update(world.dialogue, world.input, world.enemies, world.boss.actor, world.projectiles, world.player,
                     actions, battleBits, stage, world.items, world.random);
    update_stage_clear_presentation(world.player);
    actions.output.advanceMusic();
}

std::uint32_t stepBattle(BattleWorld& world, BattleEvents& events, BattleRules rules, AnalogMotion* motion) {
    BattleActions actions{world, events};
    updatePlayer(world, actions, motion);
    updateStage(world, actions);
    updateEnemies(world, actions);
    updateProjectiles(world, actions);
    resolveHits(world, actions, rules.matchless);
    advanceScene(world, actions, rules.backgrounds);
    auto& fade = world.ending.fade;
    const auto previous = fade;
    if (static_cast<std::int32_t>(fade) > 0) ++fade;
    return previous;
}

}
