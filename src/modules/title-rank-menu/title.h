#ifndef TITLE_RANK_MENU_H
#define TITLE_RANK_MENU_H
#include "../character-rank-menu/character.h"
struct TitleLetter {
    int settled;
    double x,y,velocity,acceleration,angle,angleStep;
};
extern TitleLetter titleLetters[5];
extern int titleLetterGraphs[5], titleMenuFont, rankGraphs[6];
void drawTitleLetters();
void drawCharacterSelectScene();
const char *titleMenuLabel(int index);
int updateTitleMenu();
int drawTitleScene();
void initializeTitle();
void updateRankSelect();
void drawRankSelectScene();
#endif
