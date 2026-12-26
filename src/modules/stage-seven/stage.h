#include "../../shared_state.h"
#pragma once
#include "../enemy-lifecycle/abi_fixture.h"
#include "../bullet-lifecycle/abi_fixture.h"
#include "../dialogue/dialogue.h"
extern int sceneFrame, difficulty;
extern int scratchCounters[40];
extern double scratchValues[40];
 // original A7EAB8, next bossDisplayName bounds
extern int allocateBasicEnemy();
extern int allocateSpecialEnemy(int kind);
extern int selectDifficulty(int,int,int,int,int,int);
extern double selectDifficulty(double,double,double,double,double,double);
extern void playMusic(int,int);
extern void startStageTitle();
extern void clearAllProjectiles(int);
extern void beginBossIntro();
extern void beginBossPhase(int,int,int,int);
extern void removeBoss(int);
extern int createEffect(int,int,double,double);
extern int allocateProjectile(int,int,int,int,int,int,int,int,int);
extern int nextSequenceValue(int);
extern double nextSequenceValue(double);
extern double degreesToRadians(double);
extern int sceneMultiplier;
extern void awardStageClearBonus();
extern void loadSceneGraphics(int);
extern void startSceneMovies(int);
extern double radiansToDegrees(double);
extern void createProjectileSpread(int,int,int,int,int,int,int,double,double,int,double,double,double,int,int,int,int);
extern double backgroundValues[20];

extern void approachValue(double*,double,double);
extern int markBubblesContainingPlayer();
extern int soundRequests[100];

#include "../../pad-config.h"
extern int CheckStatePadOrKey(unsigned int);
extern void checkEnemyDeath(int); // 65A950, actual caller supplies enemy index; current stage-successor real candidate
extern int playerCharacter;
void updateSpecialChallenge();
#include "../../fixtures/player_abi.h"
#include "../entity-primitives/entity.h"
extern int playerShot;
#include "../effects-and-shake/abi_fixture.h"
extern int createEnemyMarker(int,int,int,int,double,double);
extern int selectCharacter(int,int,int);
#include "../pool-primitives/pool.h"
#include "../ending/ending.h"
#include "../../shared_state.h"
extern int suppressMusicBanner;
extern void pauseSceneMovies();
