#include "../../shared_state.h"
#include "stage.h"
#include <DxLib.h>
#include <string.h>
#include <math.h>
void stageSixMiddleEncounter()
{
    int boss=bossState.specialIndex;
    switch(sceneProgress) {
    case 0:
        if(sceneFrame==1) {
            boss=allocateSpecialEnemy(6);
            enemies[boss].update=14;
            enemies[boss].x=192.0;
            enemies[boss].y=-30.0;
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=140.0;
        }
        else if(sceneFrame==10) beginBossIntro();
        else if(sceneFrame==60) {
            sceneProgress=1;
            sceneFrame=0;
        }
        break;
    case 1:
        if(sceneFrame==1) {
            enemies[boss].update=17;
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=90.0;
            enemies[boss].value[2]=40.0;
            enemies[boss].value[3]=40.0;
        }
        else if(sceneFrame==100) {
            strcpy(bossState.phaseDisplayName,"満潮「塩盈珠」");
            beginBossPhase(1,60,27000,122);
        }
        else if(sceneFrame==160) {
            createEffect(10,GetColor(0,0,255),192.0,90.0);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==200) {
            enemies[boss].y=90.0;
            scratchValues[0]=328.0;
            int n=allocateProjectile(18,0,0,0,255,2,255,1,41);
            if(n!=-1) {
                bullets[n].x=enemies[boss].x;
                bullets[n].y=enemies[boss].y;
                bullets[n].update=109;
                bullets[n].clearProtection=1;
                bullets[n].speed=0.0;
                bullets[n].counter[0]=nextSequenceValue(1);
                bullets[n].value[0]=bullets[n].counter[0]?3.1415926535898:0.0;
                bullets[n].value[1]=0.1;
            }
            enemies[boss].unknown44=0;
        }
        if(sceneFrame>=200) {
            scratchValues[0]-=0.06;
            if(sceneFrame%300==199) {
                enemies[boss].value[0]=player.x;
                enemies[boss].value[1]=nextSequenceValue(500.0)*0.1+70.0;
                if(enemies[boss].value[0]<130.0) enemies[boss].value[0]=130.0;
                else if(enemies[boss].value[0]>254.0) enemies[boss].value[0]=254.0;
                enemies[boss].value[0]+=nextSequenceValue(60.0)+(-30.0);
            }
        }
        break;
    case 2:
        if(sceneFrame==200) {
            enemies[boss].update=17;
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=110.0;
            enemies[boss].value[2]=40.0;
            enemies[boss].value[3]=40.0;
            strcpy(bossState.phaseDisplayName,"引潮「塩乾珠」");
            beginBossPhase(1,60,8000,123);
        }
        else if(sceneFrame==260) {
            createEffect(12,GetColor(255,0,0),enemies[boss].x,enemies[boss].y);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==300) {
            for(int i=0;i<3000;i++) {
                if(bullets[i].kind==18 && bullets[i].update==25) {
                    bullets[i].update=111;
                    bullets[i].value[1]=0.1;
                    break;
                }
            }
            scratchValues[0]=140.0;
            int n=allocateProjectile(18,0,255,0,0,2,255,1,41);
            if(n!=-1) {
                bullets[n].x=enemies[boss].x;
                bullets[n].y=enemies[boss].y;
                bullets[n].update=112;
                bullets[n].clearProtection=1;
                bullets[n].value[0]=0.0;
            }
            enemies[boss].unknown44=0;
        }
        if(sceneFrame>=300 && sceneFrame%300==299) {
            enemies[boss].value[0]=player.x;
            enemies[boss].value[1]=nextSequenceValue(500.0)*0.1+70.0;
            if(enemies[boss].value[0]<130.0) enemies[boss].value[0]=130.0;
            else if(enemies[boss].value[0]>254.0) enemies[boss].value[0]=254.0;
            enemies[boss].value[0]+=nextSequenceValue(60.0)+(-30.0);
        }
        break;
    case 3:
        if(sceneFrame==200) {
            enemies[boss].update=17;
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=120.0;
            enemies[boss].value[2]=40.0;
            enemies[boss].value[3]=40.0;
            strcpy(bossState.phaseDisplayName,"神秘「塩吐く不思議な石臼」");
            beginBossPhase(1,60,21000,124);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==260) {
            scratchValues[0]=3.1415926535898/2;
            scratchValues[1]=0.0;
            scratchCounters[0]=5;
            scratchCounters[1]=255;
            scratchCounters[2]=0;
            scratchCounters[3]=5;
            enemies[boss].unknown44=0;
        }
        if(sceneFrame>=260) {
            if(scratchCounters[0]==0) {
                scratchCounters[2]+=5;
                if(scratchCounters[2]==255) scratchCounters[0]=1;
            }
            else if(scratchCounters[0]==1) {
                scratchCounters[1]-=5;
                if(scratchCounters[1]==0) scratchCounters[0]=2;
            }
            else if(scratchCounters[0]==2) {
                scratchCounters[3]+=5;
                if(scratchCounters[3]==255) scratchCounters[0]=3;
            }
            else if(scratchCounters[0]==3) {
                scratchCounters[2]-=5;
                if(scratchCounters[2]==0) scratchCounters[0]=4;
            }
            else if(scratchCounters[0]==4) {
                scratchCounters[1]+=5;
                if(scratchCounters[1]==255) scratchCounters[0]=5;
            }
            else if(scratchCounters[0]==5) {
                scratchCounters[3]-=5;
                if(scratchCounters[3]==0) scratchCounters[0]=0;
            }
            createProjectileSpread(4,2,scratchCounters[1],scratchCounters[2],scratchCounters[3],0,255,cos(scratchValues[0])*192.0+192.0,-8.0,1,0.0,sin(scratchValues[1])*0.5+2.5,3.1415926535898/2,1,0,0,41);
            if(sceneFrame%68==0)
                createProjectileSpread(2,1,scratchCounters[1],scratchCounters[2],scratchCounters[3],2,255,cos(scratchValues[0])*192.0+192.0,-35.0,1,0.0,(sin(scratchValues[1])*0.5+2.5)*2,3.1415926535898/2,1,0,0,41);
            scratchValues[0]+=0.12;
            scratchValues[1]+=0.033;
            scratchValues[2]+=0.188;
        }
        break;
    case 4:
        if(sceneFrame==32) removeBoss(1);
        else if(sceneFrame==64) {
            subMode++;
            sceneProgress=0;
            sceneFrame=0;
        }
        break;
    }
}
