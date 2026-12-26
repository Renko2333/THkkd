#pragma once
// 420-byte reset span from 657310 and independently observed input/script/draw
// accesses. Original type/name spelling unknown, no invented padding.
struct EndingScene
{
    int frame;
    int line;
    int storyKind;
    int picture;
    unsigned int color[4];
    int fade;
    char text[4][96];
};
extern EndingScene ending;
extern int endingGraphs[3][5], sceneGraphs[8];
#include "../../graphics-data.h"
extern int playerCharacter, storyFont, scene;
#include "../../pad-config.h"
extern int CheckStatePadOrKey(unsigned int key);
extern void playMusic(int index,int fromStart);
extern void stopMusic();
extern void returnToTitle();
extern void initializeTitle();
void drawEndingStory();
void drawStaffRoll();
