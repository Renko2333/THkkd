#ifndef SPECIAL_MENU_CANDIDATE_H
#define SPECIAL_MENU_CANDIDATE_H
#include "../menu-interaction/menu.h"
struct RankTitle {
    double position, scale, alpha;
    double targetPosition, targetScale, targetAlpha;
};
struct CharacterPortrait {
    double x,y,scale,alpha;
    double targetX,targetY,targetScale,targetAlpha;
};
struct ShotChoice { double position,targetPosition,alpha,targetAlpha; };
extern RankTitle rankTitle[6];
extern CharacterPortrait characterPortrait[3];
extern ShotChoice shotChoice[3];
extern double shotPanelAlpha, shotPanelTargetAlpha;
#include "../../shared_state.h"
extern int extraTitleGraph, omniverseTitleGraph;
void approachValue(double *value,double target,double divisor);
double characterScale(int character,double scale);
void setPortraitTarget(int character,double x,double y,double scale,double alpha);
void openCharacterSelect();
void updateMusicRoom();
void drawMusicRoomScene();
void updateOmniverseStart();
void drawOmniverseStartScene();
void updateExtraStart();
void drawExtraStartScene();
#endif
