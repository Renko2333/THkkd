#pragma once
#include "../bullet-lifecycle/abi_fixture.h"
extern int bulletGraphs[30][4];
#include "../../graphics-data.h"
extern int sequenceIndex,sequenceTable[1024];
void drawDisappearingBullet(int i);
void drawAppearingBullet(int i);
void drawLiveBullet(int i);
void drawBullets();
int nextSequenceValue(int maximum);
extern int sceneMode,subMode,sceneProgress;
extern double scratchValues[40];
extern int playerGraphs[3][12],itemGraphs[8];
