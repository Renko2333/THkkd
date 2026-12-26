#ifndef CHARACTER_RANK_MENU_H
#define CHARACTER_RANK_MENU_H
#include "../special-menu/special.h"
#include "../../shared_state.h"
extern int portraitGraphs[3][8];
void drawPortraits(int a,int b,int c);
void updatePortraits();
void openRankSelect();
int extraUnlocked(int character,int shot);
int omniverseUnlocked();
const char *characterDescription(int character,int category,int line);
void updateCharacterSelect();
#endif
