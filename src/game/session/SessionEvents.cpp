#include "game/session/GameHost.hpp"
#include "game/menu/Title.hpp"
#include "game/input/Bindings.hpp"

namespace kaikeidou {
void GameHost::movePlayer() {
    move_player(direct_motion, world_.player, world_.controls.buttons, logicalBindings, world_.input, samples_,
                world_.replay.cursor, world_.replay.playing());
}

void GameHost::advanceMusic() {
    world_.music.banner.advance();
}
void GameHost::recordSpell(bool timeout, bool captured) {
    world_.savedata.finishSpell(world_.stage.loadout, world_.boss.attack.spell, captured, timeout,
                                world_.replay.playing());
    saveProgress();
}

void GameHost::stageCleared() {
    const auto& stage = world_.stage;
    world_.savedata.finishStage(stage.difficulty, stage.loadout, stage.index, world_.player.score,
                                world_.player.continues != 0);
    saveProgress();
}

void GameHost::beginEnding(U character, bool continued) {
    world_.screen = Screen::Ending;
    world_.ending.begin(character, continued);
}

void GameHost::returnToTitle() {
    world_.pause = {};
    world_.screen = Screen::Title;
    resetScenery();
    initializeTitle(world_.menu.title, *this);
}
}
