#include "game/session/GameHost.hpp"
#include "game/menu/Title.hpp"

namespace kaikeidou {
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
    if (world_.replay.playing()) return;
    playMusic(15);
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
