#include "../../shared_state.h"
#pragma once
#include "DxLib.h"
// Temporary physical binding only; unidentified source grouping not asserted.
#include "../../fixtures/enemy_abi.h"
extern Enemy enemies[80];




extern int sceneMode,difficulty,sceneGraphs[8];


void pauseSceneMovies();
void beginBossPhase(int spell,int duration,int hp,int record);
void beginBossIntro();
void updateBossEffects();
void updateBossPhaseTimer();
void finishBossPhase(int outcome);
