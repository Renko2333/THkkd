#include "stage.h"
#include <math.h>
#include "../../shared_state.h"
#include <DxLib.h>
#include <string.h>

void stageFourMiddleEncounter()
{
    backgroundValues[0] += sin(backgroundValues[1])*0.003+0.004;
    backgroundValues[2] += sin(backgroundValues[3])*0.003+0.006;
    backgroundValues[4]=sin(backgroundValues[2])*60.0;
    backgroundValues[5]=cos(backgroundValues[0])*backgroundValues[4]+192.0;
    backgroundValues[6]=sin(backgroundValues[0])*backgroundValues[4]+224.0;
    int boss=bossState.specialIndex;
    switch(sceneProgress) {
    case 0:
        if(sceneFrame==1) {
            boss=allocateSpecialEnemy(5);
            enemies[boss].update=85;
            enemies[boss].x=backgroundValues[5];
            enemies[boss].y=backgroundValues[6];
            enemies[boss].counter[0]=0;
            bossState.specialDisplayValue=0;
        }
        else if(sceneFrame==200) initializeDialogue(9);
        if(bossState.specialDisplayValue<=254) bossState.specialDisplayValue++;
        break;
    case 1:
        if(sceneFrame==1) beginBossIntro();
        else if(sceneFrame==41) {
            createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
            bossState.specialDisplayValue=255;
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==81) {
            beginBossPhase(0,30,sceneMultiplier*12000,-10);
            enemies[boss].counter[0]=1;
            enemies[boss].counter[1]=selectDifficulty(22,22,14,12,0,0);
            enemies[boss].counter[2]=selectDifficulty(28,28,20,14,0,0);
            enemies[boss].value[0]=-3.1415926535898/2;
            enemies[boss].value[1]=-3.1415926535898/2;
        }
        break;
    case 2:
        if(sceneFrame==41) {
            switch(difficulty) {
            case 0: strcpy(bossState.phaseDisplayName,"呪歌「ルインドコーラス」"); break;
            case 1: strcpy(bossState.phaseDisplayName,"呪歌「ルインドコーラス」"); break;
            case 2: strcpy(bossState.phaseDisplayName,"呪歌「呪言の合唱」"); break;
            case 3: strcpy(bossState.phaseDisplayName,"呪歌「呪言の合唱」"); break;
            }
            beginBossPhase(1,48,selectDifficulty(16000,18000,18000,18000,0,0),67);
            enemies[boss].update=86;
            enemies[boss].counter[0]=selectDifficulty(220,190,160,150,0,0);
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=90.0;
            enemies[boss].value[2]=selectDifficulty(-0.016,-0.017,-0.018,-0.019,0.0,0.0);
            scratchCounters[0]=selectDifficulty(1,1,1,3,0,0);
            scratchValues[0]=selectDifficulty(0.6,0.8,1.0,1.0,0.0,0.0);
            scratchValues[1]=3.1415926535898*2/scratchCounters[0];
            backgroundValues[10]=1.0;
            backgroundValues[11]=0.2;
            backgroundValues[12]=0.2;
        }
        break;
    case 3:
        approachValue(&enemies[boss].x,backgroundValues[5],30.0);
        approachValue(&enemies[boss].y,backgroundValues[6],30.0);
        if(sceneFrame==1) bossState.introMode=3;
        else if(sceneFrame==160) removeBoss(2);
        else if(sceneFrame==220) {
            subMode++;
            sceneProgress=0;
            sceneFrame=0;
        }
        if(sceneFrame>=2) {
            enemies[boss].value[2]-=0.4;
            enemies[boss].value[3]-=0.4;
            bossState.specialDisplayValue-=2;
        }
        break;
    }
}

void stageFourLaterWaves()
{
    int n;
    backgroundValues[0] += sin(backgroundValues[1])*0.003+0.004;
    backgroundValues[2] += sin(backgroundValues[3])*0.003+0.006;
    backgroundValues[4]=sin(backgroundValues[2])*60.0;
    backgroundValues[5]=cos(backgroundValues[0])*backgroundValues[4]+192.0;
    backgroundValues[6]=sin(backgroundValues[0])*backgroundValues[4]+224.0;
    if(sceneFrame==1) {
        scratchValues[0]=-3.1415926535898/2;
        scratchValues[1]=selectDifficulty(2.0,2.3,2.6,3.0,0.0,0.0);
        scratchValues[2]=-0.3;
        scratchCounters[0]=100;
        scratchCounters[1]=220;
        scratchCounters[2]=selectDifficulty(50,45,40,35,0,0);
        scratchCounters[3]=80;
    }
    else if(sceneFrame>=100 && sceneFrame<=800) {
        if(sceneFrame%22==0) {
            double angle;
            for(int i=0;i<=2;i++) {
                n=allocateBasicEnemy();
                if(n!=-1) {
                    enemies[n].kind=1;
                    enemies[n].maxHealth=100+difficulty*20;
                    enemies[n].health=enemies[n].maxHealth;
                    enemies[n].unknown28=1;
                    enemies[n].update=87;
                    angle=i*(3.1415926535898*2/3)+scratchValues[0];
                    enemies[n].x=cos(angle)*32.0+backgroundValues[5];
                    enemies[n].y=sin(angle)*32.0+backgroundValues[6];
                    enemies[n].value[0]=cos(angle)*1.9;
                    enemies[n].value[1]=sin(angle)*1.9;
                }
            }
            scratchValues[0]+=0.5;
        }
    }
    else if(sceneFrame>=1200 && sceneFrame<=1900) {
        if(sceneFrame%26==0) {
            double angle;
            for(int i=0;i<=2;i++) {
                n=allocateBasicEnemy();
                if(n!=-1) {
                    enemies[n].kind=2;
                    enemies[n].maxHealth=100+difficulty*20;
                    enemies[n].health=enemies[n].maxHealth;
                    enemies[n].unknown28=1;
                    enemies[n].update=88;
                    angle=i*(3.1415926535898*2/3)+scratchValues[0];
                    enemies[n].x=cos(angle)*32.0+backgroundValues[5];
                    enemies[n].y=sin(angle)*32.0+backgroundValues[6];
                    enemies[n].value[0]=cos(angle)*1.9;
                    enemies[n].value[1]=sin(angle)*1.9;
                }
            }
            scratchValues[0]+=0.5;
        }
    }
    else if(sceneFrame>=2300 && sceneFrame<=3200) {
        if(sceneFrame%20==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=0;
                enemies[n].maxHealth=80+difficulty*20;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=89;
                enemies[n].value[0]=scratchValues[2];
                enemies[n].value[1]=420.0;
                enemies[n].x=cos(enemies[n].value[0])*enemies[n].value[1]+backgroundValues[5];
                enemies[n].y=sin(enemies[n].value[0])*enemies[n].value[1]+backgroundValues[6];
                enemies[n].count=sceneFrame;
            }
            scratchValues[2]-=0.5;
        }
    }
    else if(sceneFrame==3650) clearAllProjectiles(100);
    else if(sceneFrame==3750) {
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
