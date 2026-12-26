#include "stage.h"
#include <math.h>
#include "../../shared_state.h"

void stageThreeMiddleEncounter()
{
    int enemy=bossState.specialIndex;
    switch(sceneProgress) {
    case 0:
        if(sceneFrame==1) {
            scratchCounters[0]=selectCharacter(255,64,64);
            scratchCounters[1]=selectCharacter(64,64,255);
            scratchCounters[2]=selectCharacter(64,255,64);
            scratchCounters[10]=selectCharacter(64,64,255);
            scratchCounters[11]=selectCharacter(64,255,64);
            scratchCounters[12]=selectCharacter(255,64,64);
            scratchCounters[20]=selectCharacter(64,255,64);
            scratchCounters[21]=selectCharacter(255,64,64);
            scratchCounters[22]=selectCharacter(64,64,255);
            enemy=allocateSpecialEnemy(4);
            enemies[enemy].update=17;
            enemies[enemy].x=192.0;
            enemies[enemy].y=488.0;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=80.0;
            enemies[enemy].value[2]=100.0;
            enemies[enemy].value[3]=100.0;
            bossState.specialDisplayValue=0;
        }
        else if(sceneFrame==190) beginBossIntro();
        else if(sceneFrame==230) {
            sceneProgress=1;
            sceneFrame=0;
        }
        if(sceneFrame>=2) {
            enemies[enemy].value[2]-=0.4;
            enemies[enemy].value[3]-=0.4;
            bossState.specialDisplayValue++;
        }
        break;
    case 1:
        if(sceneFrame==1) {
            createEffect(12,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),enemies[enemy].x,enemies[enemy].y);
        }
        else if(sceneFrame==21) {
            createEffect(12,GetColor(scratchCounters[20],scratchCounters[21],scratchCounters[22]),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].unknown44=3;
            enemies[enemy].unknown48=0;
            enemies[enemy].unknown52=0;
        }
        else if(sceneFrame==61) {
            beginBossPhase(0,40,12000,-10);
            enemies[enemy].update=68;
            enemies[enemy].value[0]=0.0;
            enemies[enemy].value[1]=0.0;
            enemies[enemy].counter[0]=selectDifficulty(59,69,74,79,0,0);
            enemies[enemy].counter[1]=selectDifficulty(5,5,4,3,0,0);
            enemies[enemy].counter[2]=selectDifficulty(3,2,2,2,0,0);
            scratchCounters[3]=0;
        }
        if(bossState.specialDisplayValue<=254) bossState.specialDisplayValue++;
        break;
    case 2:
        if(sceneFrame==1) {
            enemies[enemy].update=17;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=0.0;
            enemies[enemy].value[2]=100.0;
            enemies[enemy].value[3]=100.0;
            bossState.specialDisplayValue=255;
        }
        else if(sceneFrame==160) removeBoss(2);
        else if(sceneFrame==220) {
            subMode++;
            sceneProgress=0;
            sceneFrame=0;
        }
        if(sceneFrame>=2) {
            enemies[enemy].value[1]+=6.5;
            enemies[enemy].value[2]-=0.4;
            enemies[enemy].value[3]-=0.4;
            bossState.specialDisplayValue--;
        }
        break;
    }
}

void stageThreeLaterWaves()
{
    int enemy;
    if(sceneFrame==50) {
        for(int i=-1;i<=1;i+=2) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=5;
                enemies[enemy].maxHealth=8000;
                enemies[enemy].health=8000;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=69;
                enemies[enemy].x=i*185+192;
                enemies[enemy].y=-30.0;
                enemies[enemy].value[0]=i*1.5707963267949+1.5707963267949;
                enemies[enemy].counter[0]=selectDifficulty(150,130,110,90,0,0);
                enemies[enemy].count=(i==-1?0:selectDifficulty(75,65,55,45,0,0));
            }
        }
    }
    else if(sceneFrame==200) {
        for(int i=0;i<=11;i++) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=160;
                enemies[enemy].health=160;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=70;
                enemies[enemy].x=-30.0;
                enemies[enemy].y=0.0;
                enemies[enemy].value[0]=i*0.13+0.8;
                enemies[enemy].value[1]=i*0.06+0.07;
                enemies[enemy].value[2]=i*0.2+0.5;
                enemies[enemy].counter[0]=selectDifficulty(150,130,110,90,0,0);
                enemies[enemy].counter[1]=selectDifficulty(1-i%2,1,1,1,0,0);
            }
        }
    }
    else if(sceneFrame==400) {
        for(int i=0;i<=11;i++) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=160;
                enemies[enemy].health=160;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=70;
                enemies[enemy].x=414.0;
                enemies[enemy].y=30.0;
                enemies[enemy].value[0]=-0.8-i*0.13;
                enemies[enemy].value[1]=i*0.06+0.07;
                enemies[enemy].value[2]=i*0.11+0.5;
                enemies[enemy].counter[0]=selectDifficulty(150,130,110,90,0,0);
                enemies[enemy].counter[1]=selectDifficulty(1-i%2,1,1,1,0,0);
            }
        }
    }
    else if(sceneFrame>=1000 && sceneFrame<=1600) {
        if(sceneFrame==1000) {
            scratchValues[0]=0.12;
            scratchValues[1]=192.0;
        }
        if(sceneFrame%40==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=0;
                enemies[enemy].maxHealth=200;
                enemies[enemy].health=200;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=71;
                enemies[enemy].x=scratchValues[1];
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=5.0;
                enemies[enemy].counter[0]=selectDifficulty(90,85,70,60,0,0);
            }
            scratchValues[1]+=64.0;
            if(scratchValues[1]>352.0) scratchValues[1]-=320.0;
        }
    }
    else if(sceneFrame==1800) {
        scratchCounters[3]=60;
        scratchCounters[4]=90;
        for(int i=-1;i<=1;i+=2) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=i==-1?3:4;
                enemies[enemy].maxHealth=6000;
                enemies[enemy].health=6000;
                enemies[enemy].unknown28=3;
                enemies[enemy].update=72;
                enemies[enemy].x=192.0;
                enemies[enemy].y=-30.0;
                enemies[enemy].value[0]=-1.5707963267949;
                enemies[enemy].value[1]=i*0.02;
                enemies[enemy].counter[0]=selectDifficulty(44,36,28,24,0,0);
                enemies[enemy].counter[1]=i;
            }
        }
    }
    else if(sceneFrame==3500) clearAllProjectiles(100);
    else if(sceneFrame==3540) {
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
