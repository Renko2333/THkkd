#include "../../shared_state.h"
extern double scratchValues[40];
#pragma once
#include "../enemy-lifecycle/abi_fixture.h"
// Graph row counts independently witnessed in original loader.
extern int fairyGraphs[6][4],bossGraphs[9][16];


extern int sequenceIndex,sequenceTable[1024];
int nextSequenceValue(int maximum);
void drawEnemies();
