#include "game/session/GameHost.hpp"
#include "game/menu/Title.hpp"
#include "game/input/Bindings.hpp"
#include "simulation/Rules.hpp"

namespace kaikeidou {
void GameHost::movePlayer() {
    move_player(direct_motion, world_.player, world_.scene.logical_input, logicalBindings, world_.input, samples_,
                world_.replay.cursor, world_.replay.mode != 0);
}

void GameHost::advanceMusic() {
    update_music_presentation(world_.music, battleBits);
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
    return_and_initialize_menu_title(world_.menu, world_.scene.title, world_.music, world_.stage.scene,
                                     world_.savedata, battleBits, *this, true);
}
}
