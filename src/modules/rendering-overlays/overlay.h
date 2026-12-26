#include "../../fixtures/player_abi.h"
#pragma once
// Physical evidence only. Reset span exactly 30*112; unidentified bytes not source padding.
struct BombEffect
{
    int active, stripeColumn, stripeRow, unknown12;
    double x,y, scaleOrAngle, radiusOrScale, unknown48, brightnessGreen, alpha, angle, commonScale;
    double centerX,centerY;
    unsigned char unresolved104to111[8];
};
extern BombEffect bombEffects[30];
extern int whiteFlashActive,playerCharacter,playerShot;
extern double whiteFlashAlpha;

extern int bombNameFont,bombDuration[9];
#include "../../graphics-data.h"
void drawWhiteFlash();
void drawBombCaption();
void drawBombEffect();
