#include "simulation/BattleStep.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/player/PlayerLifecycle.hpp"
#include "core/player/PlayerCollision.hpp"
#include "core/player/ItemDrop.hpp"
#include "core/shared/EffectUpdate.hpp"
#include "core/player/PlayerOptions.hpp"
#include "core/player/ItemMotion.hpp"
#include "core/player/ItemPickup.hpp"
#include "core/player/OptionsMotion.hpp"
#include "core/player/PlayerShotUpdate.hpp"
#include "core/player/PlayerShotFire.hpp"
#include "core/player/PlayerShotHit.hpp"
#include "core/entities/EnemyDamage.hpp"
#include "core/entities/EnemyDeath.hpp"
#include "core/entities/BossAllocation.hpp"
#include "core/entities/BossPhase.hpp"
#include "core/entities/BossPresentation.hpp"
#include "core/entities/BossTimer.hpp"
#include "core/entities/BossSprite.hpp"
#include "core/entities/BossVisualUpdate.hpp"
#include "core/player/PlayerBomb.hpp"
#include "core/player/PlayerBombHit.hpp"
#include "core/stages/StageClear.hpp"
#include "core/stages/StageClearPresentation.hpp"
#include "core/stages/StageBackground.hpp"
#include "core/entities/ProjectilePresentation.hpp"
#include "core/shared/BackgroundMeshPresentation.hpp"
#include "simulation/dialogue/Dialogue.hpp"
#include "simulation/stages/StageUpdate.hpp"
#include "simulation/enemy/Update.hpp"
#include "simulation/projectile/Update.hpp"

namespace kaikeidou {
void BattleActions::damage(U slot, U amount) {
    apply_enemy_damage(world.enemies, world.player, world.projectiles.sound_triggers, world.protection, slot,
                       amount, *this);
}

void BattleActions::defeatEnemy(U slot) {
    resolve_enemy_death(world.enemies, slot, world.items, world.effects, world.shake, world.projectiles,
                        world.player, world.stage, world.random, battlePrecision, *this);
}

void BattleActions::advancePhase(U mode) {
    advance_boss_phase(mode, world.enemies, world.player, world.items, world.effects, world.shake,
                       world.projectiles, world.stage, world.boss_phase, world.random, battlePrecision, *this);
}

std::int32_t BattleActions::spawnBoss(U kind) {
    return allocate_boss(world.enemies, world.boss_allocation, world.boss_phase, world.stage, world.protection,
                         kind);
}

void BattleActions::beginAttack(U seconds, U hp, SpellCard spell) {
    configure_boss_phase(world.enemies, world.boss_allocation, world.boss_phase, world.stage, world.protection,
                         world.boss_presentation, *this, battlePrecision, seconds, hp, spell);
}

void BattleActions::beginBossEffect() {
    begin_boss_effect(world.boss_presentation);
}

void BattleActions::retireBoss(U mode) {
    retire_boss(mode, world.enemies, world.items, world.effects, world.shake, world.projectiles.sound_triggers,
                world.boss_allocation, world.boss_phase, world.boss_presentation);
}

void BattleActions::startDialogue(U mode) {
    initialize_dialogue(world.dialogue, mode);
}
void BattleActions::clearProjectiles(std::int32_t mode) {
    clear_projectiles(world.projectiles, mode);
}

void BattleActions::awardStageClear() {
    awardClearBonus(world.player, world.stage.index);
    if (!world.stage.practice) output.stageCleared();
}

void BattleActions::dropItems() {
    drop_death_items(world.items, world.player, world.stage.character, battlePrecision);
}

void BattleActions::effect(U kind, U ink, std::uint64_t x, std::uint64_t y) {
    allocate_effect(world.effects, world.projectiles.sound_triggers, {kind, ink, x, y});
}

void BattleActions::resetOptions(U first, U last) {
    reset_player_options(world.options, world.player, world.options_context, first, last);
}

void BattleActions::resetSpeed(std::uint64_t scale) {
    reset_player_bomb_speed(world.player, world.stage.character, scale, battleBits);
}

inline void updatePlayer(BattleWorld& world, BattleActions& actions) {
    auto& player = world.player;
    auto& stage = world.stage;
    auto& input = world.input;
    const auto& loadout = world.options_context;
    update_player_lifecycle(player, stage, world.projectiles.secondary[0].targetRadius, world.random,
                            battlePrecision, actions);
    actions.output.movePlayer();
    const bool locked = world.dialogue.fields.line != 0;
    update_player_options(world.options, player, loadout, input, battleBits);
    update_player_shots(world.shots, world.options, world.enemies, loadout, battlePrecision,
                        &world.boss_stage.enemy_prefix, &player);
    fire_player_shots(world.shots, player, world.options, world.enemies, loadout, locked, input,
                      world.projectiles.sound_triggers, battlePrecision);
    update_player_bombs(player, world.bombs, locked, stage.flash, loadout, world.boss_phase, world.protection,
                        world.enemies, world.shake, world.random, input, battleBits);
}

inline void resolveHits(BattleWorld& world, BattleActions& actions, bool matchless) {
    auto& player = world.player;
    const auto& loadout = world.options_context;
    hit_player_bombs(world.bombs, player, loadout, world.enemies, world.projectiles, actions, battleBits);
    hit_player_shots(world.shots, world.options, world.enemies, player, loadout, world.dialogue.fields.line != 0,
                     world.stage.boss_state, world.input, actions, battlePrecision, &world.boss_stage.enemy_prefix);
    update_player_collision(player, world.enemies, world.projectiles, world.stage, matchless, battleBits);
    update_item_pickup(world.items, player, world.options, world.stage, loadout.weapon,
                       world.projectiles.secondary[0].targetRadius, world.projectiles.sound_triggers,
                       battlePrecision);
    update_effect_frame(world.effects, world.shake, world.random, battlePrecision);
    update_boss_timer(world.boss_phase, world.stage, world.protection, world.boss_presentation, actions,
                      battleBits);
    update_item_motion(world.items, player, world.input.down(BattleKey::Focus), battlePrecision);
}

inline void advanceScene(BattleWorld& world, BattleActions& actions, bool backgrounds) {
    auto& stage = world.stage;
    actions.output.updateTitle();
    update_stage_background(world.resources, stage, stage.frame, world.player, world.random, battlePrecision,
                            actions.output.background());
    if (background_mesh_presentation_enabled(backgrounds, stage.index, stage.part, stage.subphase,
                                             stage.boss_state))
        advanceBackgroundMeshes(world.meshes, stage.scene, battleBits);
    if (!stage.scene) update_boss_visuals(world.enemies, world.boss_phase, world.boss_presentation, battleBits);
    actions.output.present();
    if (stage.scene != 1 || stage.practice) {
        advanceBossAnimations(world.enemies, world.random, battleBits);
        update_projectile_presentation(world.projectiles, world.random, battlePrecision, true);
    }
    dialogue::update(world.dialogue, world.input, world.enemies, world.boss_stage.enemy_prefix,
                     world.boss_allocation, world.projectiles, world.player, actions, battleBits, stage,
                     world.items, world.random);
    update_stage_clear_presentation(world.player);
    actions.output.advanceMusic();
}

std::uint32_t stepBattle(BattleWorld& world, BattleEvents& events, BattleRules rules) {
    BattleActions actions{world, events};
    updatePlayer(world, actions);
    updateStage(world, actions);
    updateEnemies(world, actions);
    updateProjectiles(world, actions);
    resolveHits(world, actions, rules.matchless);
    advanceScene(world, actions, rules.backgrounds);
    auto& fade = world.runtime.ending.fade;
    const auto previous = fade;
    if (static_cast<std::int32_t>(fade) > 0) ++fade;
    return previous;
}

}
