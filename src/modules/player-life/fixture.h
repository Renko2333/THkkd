#include "../../shared_state.h"
#pragma once
#include "../../fixtures/player_abi.h"
#include "../../fixtures/bullet_abi.h"
#include "../entity-primitives/entity.h"
#include "../input-state/source-informed/input.h"
#include "../parameter-selection/selection.h"
#include "../scalar-helpers/scalar.h"
#include "../audio-control/audio.h"
#include "DxLib.h"
#include <math.h>
extern unsigned char drawBrightness;
#include "../../shared_state.h"
extern int sceneMode, subMode, sceneProgress, suppressMusicBanner, practiceMode, playerShot;
extern int sceneGraphs[8],backgroundCounters[10];
void scatterPlayerPowerItems();
int createEffect(int,int,double,double);
void initializeOptions(int,int);
void setMovementScale(double);
void movePlayer();
void updatePlayerLife();
void startSceneMovies(int);
void setOptionParameters(Option *,double,double,double,double);
