#include "../../shared_state.h"
#include "../../fixtures/player_abi.h"
#pragma once
#include "../save-and-menu-state/save.h"
extern int whiteFlashActive,whiteFlashFrame,whiteFlashMode,whiteFlashDuration;
extern double whiteFlashAlpha;

extern int sceneMode,difficulty,playerCharacter,playerShot,practiceMode;

void updateWhiteFlash();
void updateStageTitle();
void startStageTitle();
void awardStageClearBonus();
