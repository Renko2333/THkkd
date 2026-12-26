#include "../../shared_state.h"
#pragma once
#include "../enemy-lifecycle/abi_fixture.h"
#include "../../fixtures/player_abi.h"
#include "../audio-control/audio.h" // same visual MusicBanner state only


extern int difficulty,playerCharacter,playerShot;


#include "../../graphics-data.h"
extern int bombNameFont, scoreFont, historyFont, timerIntegerFont, timerFractionFont;
#include "../../save-data.h"
void drawBossHud();
