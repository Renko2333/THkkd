#include "../../../shared_state.h"
#pragma once
#include "../stage.h"
#include "../../ending/ending.h"
#include "../../entity-primitives/entity.h"
#include <stddef.h>

#include "../../../fixtures/player_abi.h"
#include "../../effects-and-shake/abi_fixture.h"
extern VECTOR stageVectors[12];

extern int soundRequests[100];
extern int createEnemyMarker(int,int,int,int,double,double);
extern void approachValue(double*,double,double);
extern int countEnemiesInsidePlayfield();
extern int markBubblesContainingPlayer();
extern void checkEnemyDeath(int);
extern void pauseSceneMovies();
