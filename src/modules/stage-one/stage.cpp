#include "../../shared_state.h"
#include "stage.h"
#include <math.h>
#include <string.h>

void stageOneOpening()
{
    int enemy;
    if (sceneFrame==1) {
        playMusic(3,1);
        startStageTitle();
        backgroundCounters[0]=0;
        scratchCounters[0]=0;
    }
    else if(sceneFrame>=180 && sceneFrame<=189) {
        enemy=allocateBasicEnemy();
        if(enemy!=-1) {
            enemies[enemy].kind=sceneFrame%2==0?2:0;
            enemies[enemy].maxHealth=40;
            enemies[enemy].health=40;
            enemies[enemy].unknown28=1;
            enemies[enemy].update=24;
            enemies[enemy].x=(sceneFrame-180)*38.4+19.2;
            enemies[enemy].y=-10.0;
            enemies[enemy].unknown80=3.0;
            enemies[enemy].counter[0]=0;
            enemies[enemy].counter[1]=scratchCounters[0];
        }
        scratchCounters[0]++;
    }
    else if(sceneFrame>=320 && sceneFrame<=329) {
        enemy=allocateBasicEnemy();
        if(enemy!=-1) {
            enemies[enemy].kind=sceneFrame%2==0?1:0;
            enemies[enemy].maxHealth=40;
            enemies[enemy].health=40;
            enemies[enemy].unknown28=1;
            enemies[enemy].update=24;
            enemies[enemy].x=(329-sceneFrame)*38.4+19.2;
            enemies[enemy].y=-10.0;
            enemies[enemy].unknown80=3.0;
            enemies[enemy].counter[0]=1;
            enemies[enemy].counter[1]=scratchCounters[0];
        }
        scratchValues[0]=0.0;
        scratchCounters[0]++;
    }
    else if(sceneFrame>=420 && sceneFrame<=490) {
        if(sceneFrame%10==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=0;
                enemies[enemy].maxHealth=40;
                enemies[enemy].health=40;
                enemies[enemy].unknown28=3;
                enemies[enemy].update=25;
                enemies[enemy].x=192.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=scratchValues[0];
                scratchValues[0]-=0.62;
            }
        }
    }
    else if(sceneFrame==620 || sceneFrame==650) {
        for(int i=0;i<=1;i++) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=40;
                enemies[enemy].health=40;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=26;
                enemies[enemy].value[0]=120-i*60;
                enemies[enemy].value[1]=i*2.5+(-1.25);
                enemies[enemy].value[2]=i*300+42;
                double angle=degreesToRadians(enemies[enemy].value[0]);
                enemies[enemy].x=enemies[enemy].value[2]+cos(angle)*128.0;
                enemies[enemy].y=sin(angle)*128.0+(-10.0);
            }
        }
    }
    else if(sceneFrame==680 || sceneFrame==710) {
        for(int i=0;i<=1;i++) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=40;
                enemies[enemy].health=40;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=27;
                enemies[enemy].value[0]=i*240-30;
                enemies[enemy].value[1]=1.0-i*2.0;
                enemies[enemy].value[2]=i*240+72;
                double angle=degreesToRadians(enemies[enemy].value[0]);
                enemies[enemy].x=enemies[enemy].value[2]+cos(angle)*128.0;
                enemies[enemy].y=sin(angle)*128.0+(-10.0);
            }
        }
    }
    else if(sceneFrame==780) {
        enemy=allocateBasicEnemy();
        if(enemy!=-1) {
            enemies[enemy].kind=5;
            enemies[enemy].maxHealth=150000;
            enemies[enemy].health=150000;
            enemies[enemy].unknown28=1;
            enemies[enemy].update=28;
            enemies[enemy].value[0]=3.0;
            enemies[enemy].counter[0]=0;
            enemies[enemy].x=192.0;
            enemies[enemy].y=-15.0;
        }
    }
    else if(sceneFrame==1300) {
        clearAllProjectiles(100);
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
