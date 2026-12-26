#pragma once
#include <stddef.h>
struct Player {
    int state,stateFrame,power,unknown12,score,lives,bombs,fieldMeterPosition,fieldMeterLength,continueCount,invulnerabilityTimer,bombTimer;
    double bombNameX,bombNameY;
    char bombName[72];
    int animationIndex;
    unsigned char unrecovered140[4];
    double x,y;
    int shotFrame,animationFrame;
    int graze,unknown172;
    double fastSpeed,fastDiagonalSpeed,slowSpeed,slowDiagonalSpeed;
    double itemDistance,optionRate;
    int optionPeriod,initialResource,clearBonusFrame,clearBonus;
}
;
struct Option {
    unsigned char unrecovered0[8];
    double x,y,distance,secondDistance,rate,secondRate,currentOffsetX,currentOffsetY;
    int targetEnemy,targetSerial;
    double historyX[20],historyY[20],historyAux[20];
}
;
extern Player player;
extern Option options[4];
typedef char PlayerSizeCheck[sizeof(Player)==240?1:-1];
typedef char OptionSizeCheck[sizeof(Option)==560?1:-1];
