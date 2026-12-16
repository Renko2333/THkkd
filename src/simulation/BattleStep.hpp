#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "core/shared/ThrowGuard.hpp"
#include "core/player/PlayerMovement.hpp"
#include "core/player/PlayerLifecycle.hpp"
#include "core/player/PlayerCollision.hpp"
#include "core/player/ItemDrop.hpp"
#include "core/shared/EffectUpdate.hpp"
#include "core/shared/GameColor.hpp"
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
#include "core/stages/StageResources.hpp"
#include "core/stages/StageBackground.hpp"
#include "core/entities/ProjectilePresentation.hpp"
#include "core/shared/BackgroundMeshPresentation.hpp"
#include "core/stages/Stage6RuntimeContext.hpp"
#include "simulation/dialogue/Dialogue.hpp"
#include "core/shared/BackgroundMoviePause.hpp"
#include "core/shared/MusicPresentation.hpp"
#include "core/stages/StageTitlePresentation.hpp"
#include "simulation/stages/StageUpdate.hpp"
#include "simulation/enemy/Update.hpp"
#include "simulation/projectile/Update.hpp"

namespace kaikeidou {
template <class Events> void updatePlayer(BattleWorld& world, Events& events) {
    auto& player = world.player;
    auto& stage = world.stage;
    auto& input = world.input;
    const auto& loadout = world.options_context;
    update_player_lifecycle(player, stage, world.projectiles.secondary[0].targetRadius, world.random,
                            battlePrecision, events.player);
    events.movePlayer();
    const bool locked = world.dialogue.fields.line != 0;
    update_player_options(world.options, player, loadout, input, battleBits);
    update_player_shots(world.shots, world.options, world.enemies, loadout, battlePrecision,
                        &world.boss_stage.enemy_prefix, &player);
    fire_player_shots(world.shots, player, world.options, world.enemies, loadout, locked, input,
                      world.projectiles.sound_triggers, battlePrecision);
    update_player_bombs(player, world.bombs, locked, stage.flash, loadout, world.boss_phase, world.protection,
                        world.enemies, world.shake, world.random, input, battleBits);
}

template <class Events> void resolveHits(BattleWorld& world, Events& events, bool matchless) {
    auto& player = world.player;
    const auto& loadout = world.options_context;
    hit_player_bombs(world.bombs, player, loadout, world.enemies, world.projectiles, events.damage, battleBits);
    hit_player_shots(world.shots, world.options, world.enemies, player, loadout, world.dialogue.fields.line != 0,
                     world.stage.boss_state, world.input, events.damage, battlePrecision,
                     &world.boss_stage.enemy_prefix);
    update_player_collision(player, world.enemies, world.projectiles, world.stage, matchless, battleBits);
    update_item_pickup(world.items, player, world.options, world.stage, loadout.weapon,
                       world.projectiles.secondary[0].targetRadius, world.projectiles.sound_triggers,
                       battlePrecision);
    update_effect_frame(world.effects, world.shake, world.random, battlePrecision);
    update_boss_timer(world.boss_phase, world.stage, world.protection, world.boss_presentation, events.encounters,
                      battleBits);
    update_item_motion(world.items, player, world.input.down(BattleKey::Focus), battlePrecision);
}

template <class Events> void advanceScene(BattleWorld& world, Events& events, bool backgrounds) {
    auto& stage = world.stage;
    update_stage_title(world.title, stage.index, events.stageTitle);
    events.encounters.sync_background();
    update_stage_background(world.resources, stage, stage.frame, world.player, world.random, battlePrecision,
                            events.encounters);
    if (background_mesh_presentation_enabled(backgrounds, stage.index, stage.part, stage.subphase,
                                             stage.boss_state))
        advanceBackgroundMeshes(world.meshes, stage.scene, battleBits);
    if (!stage.scene) update_boss_visuals(world.enemies, world.boss_phase, world.boss_presentation, battleBits);
    events.present();
    if (stage.scene != 1 || stage.practice) {
        advanceBossAnimations(world.enemies, world.random, battleBits);
        update_projectile_presentation(world.projectiles, world.random, battlePrecision, true);
    }
    dialogue::update(world.dialogue, world.input, world.enemies, world.boss_stage.enemy_prefix,
                     world.boss_allocation, world.projectiles, world.player, events.encounters, battleBits, stage,
                     world.items, world.random);
    update_stage_clear_presentation(world.player);
    events.advanceMusic();
}

template <class Events> std::uint32_t stepBattle(BattleWorld& world, Events& events, BattleRules rules) {
    updatePlayer(world, events);
    updateStage(world, events);
    updateEnemies(world, events);
    updateProjectiles(world, events);
    resolveHits(world, events, rules.matchless);
    advanceScene(world, events, rules.backgrounds);
    auto& fade = world.runtime.ending.fade;
    const auto previous = fade;
    if (static_cast<std::int32_t>(fade) > 0) ++fade;
    return previous;
}

}
