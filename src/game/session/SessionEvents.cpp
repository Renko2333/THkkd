#include "game/session/SessionEvents.hpp"
#include "game/menu/Title.hpp"
#include "game/input/Bindings.hpp"
#include "simulation/Rules.hpp"
#include "core/stages/StageTitlePresentation.hpp"
#include "core/stages/StageResources.hpp"
#include "core/shared/BackgroundMoviePause.hpp"

namespace kaikeidou {
void SessionEvents::movePlayer() {
    move_player(host.direct_motion, game.player, game.scene.logical_input, logicalBindings, game.input, samples,
                game.replay.cursor, game.replay.mode != 0);
}

void SessionEvents::advanceMusic() {
    update_music_presentation(game.music, battleBits);
}
void SessionEvents::startTitle() {
    start_stage_title(game.title, game.stage.index, host);
}
void SessionEvents::updateTitle() {
    update_stage_title(game.title, game.stage.index, host);
}

StageBackgroundServices& SessionEvents::background() {
    game.resources.stage = game.stage.index;
    game.resources.part = game.stage.part;
    game.resources.character = game.stage.character;
    return host;
}

void SessionEvents::pauseBackground() {
    pause_stage_background(game.resources, background());
}

void SessionEvents::controlMovies(U mode) {
    control_stage_movies(mode, game.resources, background());
}

void SessionEvents::changeStage(U stage) {
    change_stage_resources(stage, game.resources, game.meshes, game.player, game.random, battlePrecision,
                           background());
}

void SessionEvents::recordSpell(bool timeout, bool captured) {
    game.savedata.finishSpell(game.stage.character * 3 + game.options_context.weapon, game.boss_phase.spell_index,
                              captured, timeout, game.replay.mode != 0);
    host.saveProgress();
}

void SessionEvents::stageCleared() {
    const auto& stage = game.stage;
    game.savedata.finishStage(stage.difficulty, stage.character, game.options_context.weapon, stage.index,
                              game.player.score, game.player.continues != 0);
    host.saveProgress();
}

void SessionEvents::beginEnding(U character, bool continued) {
    game.menu.outer_scene = 101;
    game.runtime.ending.begin(character, continued);
}

void SessionEvents::returnToTitle() {
    return_and_initialize_menu_title(game.menu, game.scene.title, game.resources, game.music, game.stage.scene,
                                     game.savedata, battleBits, host, true);
}
}
