#include "game/session/GameHost.hpp"
#include "game/menu/Title.hpp"
#include "game/input/Bindings.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/StageResources.hpp"
#include "core/shared/BackgroundMoviePause.hpp"

namespace kaikeidou {
void GameHost::movePlayer() {
    move_player(direct_motion, world_.player, world_.scene.logical_input, logicalBindings, world_.input, samples_,
                world_.replay.cursor, world_.replay.mode != 0);
}

void GameHost::advanceMusic() {
    update_music_presentation(world_.music, battleBits);
}
StageBackgroundServices& GameHost::background() {
    world_.resources.stage = world_.stage.index;
    world_.resources.part = world_.stage.part;
    world_.resources.character = world_.stage.character;
    return *this;
}

void GameHost::pauseBackground() {
    pause_stage_background(world_.resources, background());
}

void GameHost::controlMovies(U mode) {
    control_stage_movies(mode, world_.resources, background());
}

void GameHost::changeStage(U stage) {
    change_stage_resources(stage, world_.resources, world_.meshes, world_.player, world_.random, battlePrecision,
                           background());
}

void GameHost::recordSpell(bool timeout, bool captured) {
    world_.savedata.finishSpell(world_.stage.character * 3 + world_.options_context.weapon,
                                world_.boss_phase.spell_index, captured, timeout, world_.replay.mode != 0);
    saveProgress();
}

void GameHost::stageCleared() {
    const auto& stage = world_.stage;
    world_.savedata.finishStage(stage.difficulty, stage.character, world_.options_context.weapon, stage.index,
                                world_.player.score, world_.player.continues != 0);
    saveProgress();
}

void GameHost::beginEnding(U character, bool continued) {
    world_.menu.outer_scene = 101;
    world_.runtime.ending.begin(character, continued);
}

void GameHost::returnToTitle() {
    return_and_initialize_menu_title(world_.menu, world_.scene.title, world_.resources, world_.music,
                                     world_.stage.scene, world_.savedata, battleBits, *this, true);
}
}
