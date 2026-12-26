#pragma once
// Current-round physical ABI fixtures; names are descriptive, not original-source proof.
#include "../bullet-lifecycle/abi_fixture.h"
#include "../enemy-lifecycle/abi_fixture.h"
#include "../../fixtures/player_abi.h"
extern double bulletRadius[40][2];
extern int soundRequests[100];
#include "../../save-data.h"
#include "../../shared_state.h"
extern int practiceMode, suppressMusicBanner;
extern int playerCharacter;
int circlesOverlap(double,double,double,double,double,double);
int enemyCollisionExtent(int);
void clearProjectile(int,int);
int markBubblesContainingPlayer();
void processPlayerHits();
