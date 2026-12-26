#include "../../shared_state.h"
#include "../../fixtures/player_abi.h"
#include "../../fixtures/enemy_abi.h"
#pragma once
// Same current coherent state; A78E2C is currently named suppressMusicBanner but
// also gates gameplay/background draw. One physical dword, not mirrored state.
#include "../../save-data.h"
#include "../../pad-config.h"
extern int suppressMusicBanner, practiceMode, playerShot, sceneMode, subMode, sceneProgress;
extern unsigned char drawBrightness;

extern int focusGraphs[10];
void drawScene();
void drawScenery();
void drawEffectsEarly();
void drawPlayerAttacks();
void drawItems();
void drawEnemies();
void drawBombEffect();
void drawPlayerSprite();
void drawBullets();
void drawEffectsLate();
int CheckStatePadOrKey(unsigned int key);
void drawFieldRotaGraph(double,double,double,double,int,int,int);
void drawSpecialSceneVisuals(); // 644bb0, deliberately unresolved
void drawBossHud();
void drawBombCaption();
void drawStageBanners();
void drawFieldFrame();
void drawWhiteFlash();
void drawFPS(int x,int y);
// Provisional route names bound to actual original called entry, not original identifiers.
void drawBossBackground0();
void drawBossBackground1();
void drawBossBackground2Variant();
void drawBossBackground2Default();
void drawBossBackground3();
void drawBossBackground4();
void drawBossBackground5First();
void drawBossBackground5Later();
void drawBossBackground5Default();
void drawBossBackground6Variant();
void drawBossBackground6Phase17();
void drawBossBackground6Default();
void drawBossBackground7Sub3();
void drawBossBackground7Sub6();
void drawBossBackground7Sub7();
void drawStageBackground0();
void drawStageBackground1();
void drawStageBackground2();
void drawStageBackground3();
void drawStageBackground4();
void drawStageBackground5();
void drawStageBackground6();
void updateBossEffects();
void drawBackgroundOverlay();
extern int backgroundCounters[10],sceneGraphs[8],scratchCounters[40];
extern double backgroundValues[20],scratchValues[40];
extern int sceneFrame, playerCharacter;


extern int bossColorGraphs[2],bulletGraphs[30][4],bossPortraitGraphs[8][5];
extern Enemy enemies[80];
void setScaledDrawBright(double,double,double);
void drawFieldGraph(int,int,int,int);
void startSceneMovies(int);
void drawBackgroundPanels();
void setFieldViewport(double,double);
void approachValue(double*,double,double);
int nextSequenceValue(int);
double degreesToRadians(double);
void updateScenery();
