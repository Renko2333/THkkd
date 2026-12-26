#include "../../shared_state.h"
#include "../../fixtures/player_abi.h"
extern int scratchCounters[40];
#pragma once
#include "dialogue.h"
#include "../enemy-lifecycle/abi_fixture.h"
#include "../bullet-lifecycle/abi_fixture.h" // this module requires common physical Bullet/Bubble definitions
#include "../entity-primitives/entity.h"
#include "../../pad-config.h"
extern int playerCharacter, sceneMode, sceneProgress, sceneFrame, suppressMusicBanner;
#include "../../graphics-data.h"
extern int dialogueFont;
extern int portraitGraphs[3][8],bossPortraitGraphs[8][5],stageNameGraphs[7];


extern int allocateSpecialEnemy(int kind);
extern int findItemSlot();
extern double characterScale(int character,double scale);
extern void playMusic(int index,int fromStart);
extern int markBubblesContainingPlayer();
extern double nextSequenceValue(double maximum);
extern int allocateProjectile(int kind,int pool,int red,int green,int blue,int blendMode,int blendParam,int animated,int effect);
extern int CheckStatePadOrKey(unsigned int key);


