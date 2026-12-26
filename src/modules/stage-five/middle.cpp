#include "../../shared_state.h"
#include "stage.h"
#include <math.h>
#include <string.h>

extern void approachValue(double*,double,double);
extern int markBubblesContainingPlayer();

void stageFiveMiddleEncounter()
{
    int enemy=bossState.specialIndex;
    switch(sceneProgress) {
    case 0:
        if(sceneFrame==1) {
            if(difficulty<=2) {
                sceneProgress=3;
                sceneFrame=0;
                break;
            } else {
                enemy=allocateSpecialEnemy(4);
                enemies[enemy].update=14;
                enemies[enemy].x=192.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=192.0;
                enemies[enemy].value[1]=150.0;
                bossState.specialDisplayValue=0;
                beginBossIntro();
            }
        }
        else if(sceneFrame==80) {
            sceneProgress++;
            sceneFrame=0;
        }
        break;
    case 1:
        if(playerCharacter==0) {
            if(sceneFrame==1) {
                enemies[enemy].value[0]=192.0;
                enemies[enemy].value[1]=70.0;
            }
            else if(sceneFrame==61) {
                strcpy(bossState.phaseDisplayName,"「赤と紫の境界」");
                beginBossPhase(1,60,4000,87-difficulty);
            }
            else if(sceneFrame==100) {
                createEffect(12,GetColor(255,0,128),enemies[enemy].x,enemies[enemy].y);
                enemies[enemy].unknown44=3;
                enemies[enemy].unknown48=0;
                enemies[enemy].unknown52=0;
            }
            else if(sceneFrame==140) {
                enemies[enemy].update=106;
                enemies[enemy].value[0]=0.0;
                enemies[enemy].value[1]=0.0;
                enemies[enemy].value[2]=0.0;
                enemies[enemy].value[3]=0.0;
                scratchCounters[3]=0;
            }
        }
        else if(playerCharacter==1) {
            if(sceneFrame==1) {
                enemies[enemy].value[0]=192.0;
                enemies[enemy].value[1]=70.0;
            }
            else if(sceneFrame==61) {
                strcpy(bossState.phaseDisplayName,"「青と赤の平衡」");
                beginBossPhase(1,60,5500,88-difficulty);
            }
            else if(sceneFrame==100) {
                createEffect(12,GetColor(255,0,0),enemies[enemy].x,enemies[enemy].y);
            }
            else if(sceneFrame==120) {
                createEffect(12,GetColor(0,0,255),enemies[enemy].x,enemies[enemy].y);
                enemies[enemy].unknown44=3;
                enemies[enemy].unknown48=0;
                enemies[enemy].unknown52=0;
            }
            else if(sceneFrame==140) {
                enemies[enemy].count=0;
                enemies[enemy].update=107;
                enemies[enemy].value[0]=0.0;
                enemies[enemy].value[1]=0.0;
                enemies[enemy].value[2]=0.0;
                enemies[enemy].value[3]=0.0;
                scratchValues[0]=(enemies[enemy].x-player.x)/384.0*50.0;
                scratchValues[1]=-6.0;
                scratchCounters[0]=0;
                scratchCounters[3]=0;
            }
        }
        else {
            if(sceneFrame==1) {
                enemies[enemy].value[0]=192.0;
                enemies[enemy].value[1]=224.0;
            }
            else if(sceneFrame==61) {
                strcpy(bossState.phaseDisplayName,"「緑と紫の対偶」");
                beginBossPhase(1,60,5700,89-difficulty);
            }
            else if(sceneFrame==100) {
                createEffect(12,GetColor(255,0,255),enemies[enemy].x,enemies[enemy].y);
                enemies[enemy].unknown44=3;
                enemies[enemy].unknown48=0;
                enemies[enemy].unknown52=0;
            }
            else if(sceneFrame==140) {
                int bullet=allocateProjectile(18,2,255,255,255,0,255,1,41);
                if(bullet!=-1) {
                    bullets[bullet].x=192.0;
                    bullets[bullet].y=224.0;
                    bullets[bullet].update=25;
                    bullets[bullet].clearProtection=1;
                }
            }
            else if(sceneFrame==180) {
                enemies[enemy].update=108;
                scratchValues[0]=3.6415926535898;
                scratchValues[1]=0.0;
                scratchValues[2]=3.0;
                scratchValues[3]=0.01;
            }
        }
        break;
    case 2:
        if(sceneFrame==32) removeBoss(1);
        else if(sceneFrame==128) {
            sceneProgress=3;
            sceneFrame=0;
        }
        break;
    case 3:
        if(sceneFrame==1) {
            enemy=allocateSpecialEnemy(5);
            enemies[enemy].update=17;
            enemies[enemy].x=40.0;
            enemies[enemy].y=-20.0;
            enemies[enemy].value[0]=344.0;
            enemies[enemy].value[1]=60.0;
            enemies[enemy].value[2]=40.0;
            enemies[enemy].value[3]=40.0;
        }
        else if(sceneFrame==40) {
            enemies[enemy].value[0]=90.0;
            enemies[enemy].value[1]=130.0;
            enemies[enemy].value[2]=20.0;
            enemies[enemy].value[3]=40.0;
            beginBossIntro();
        }
        else if(sceneFrame==80) {
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=180.0;
            enemies[enemy].value[2]=20.0;
            enemies[enemy].value[3]=40.0;
        }
        else if(sceneFrame==180) {
            sceneProgress++;
            sceneFrame=0;
        }
        approachValue(&enemies[enemy].value[2],20.0,16.0);
        approachValue(&enemies[enemy].value[3],15.0,14.0);
        break;
    case 4:
        if(sceneFrame==1) {
            bubbles[0].active=1;
            bubbles[0].x=192.0;
            bubbles[0].y=180.0;
            bubbles[0].radius=800.0;
            bubbles[0].targetRadius=96.0;
            bubbles[0].red=1.0;
            bubbles[0].green=1.0;
            bubbles[0].blue=1.0;
            bubbles[0].update=87;
            bubbles[0].rangeMarker=0;
            bubbles[0].counter[0]=0;
            bubbles[0].value[0]=30.0;
            enemies[enemy].unknown44=3;
            enemies[enemy].unknown48=0;
            enemies[enemy].unknown52=0;
            bossState.specialStatus=2;
        }
        if(bubbles[0].targetRadius+1.0>bubbles[0].radius && markBubblesContainingPlayer()!=0) {
            sceneProgress++;
            sceneFrame=0;
            bubbles[0].counter[0]=1;
            bubbles[0].radius=bubbles[0].targetRadius;
        }
        break;
    case 5:
        if(sceneFrame==1) {
            switch(difficulty) {
            case 0: strcpy(bossState.phaseDisplayName,"「サイレントサイレン」"); break;
            case 1: strcpy(bossState.phaseDisplayName,"「サイレントサイレン」"); break;
            case 2: strcpy(bossState.phaseDisplayName,"「無言の歌姫」"); break;
            case 3: strcpy(bossState.phaseDisplayName,"「夢幻の泡沫」"); break;
            }
            beginBossPhase(1,44,9000,90);
            enemies[enemy].update=0;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=180.0;
            enemies[enemy].value[2]=1.9;
            enemies[enemy].value[3]=selectDifficulty(1.4,1.4,-1.4,-1.4,0.0,0.0);
            enemies[enemy].value[4]=selectDifficulty(64,64,64,64,0,0);
            enemies[enemy].unknown40=1;
            scratchCounters[0]=selectDifficulty(0,0,0,5,0,0);
            scratchCounters[1]=selectDifficulty(22,16,16,15,0,0);
            scratchValues[0]=selectCharacter(1.0,0.5,0.5);
            scratchValues[1]=selectCharacter(0.5,0.5,1.0);
            scratchValues[2]=selectCharacter(0.5,1.0,0.5);
            enemies[enemy].unknown44=4;
            enemies[enemy].unknown48=0;
            enemies[enemy].unknown52=0;
        }
        enemies[enemy].value[0]+=enemies[enemy].value[2];
        enemies[enemy].value[1]+=enemies[enemy].value[3];
        approachValue(&enemies[enemy].x,enemies[enemy].value[0],140.0);
        if(enemies[enemy].value[0]<20.0) enemies[enemy].value[2]=1.9;
        else if(enemies[enemy].value[0]>364.0) enemies[enemy].value[2]=-1.9;
        if(enemies[enemy].value[1]<20.0) enemies[enemy].value[3]=1.4;
        else if(enemies[enemy].value[1]>428.0) enemies[enemy].value[3]=-1.4;
        if(sceneFrame%30==1) {
            for(int i=0;i<32;i++) {
                if(bubbles[i].active==0) {
                    bubbles[i].active=1;
                    bubbles[i].x=enemies[enemy].value[0];
                    bubbles[i].y=enemies[enemy].value[1];
                    bubbles[i].radius=0.0;
                    bubbles[i].targetRadius=enemies[enemy].value[4];
                    bubbles[i].red=scratchValues[0];
                    bubbles[i].green=scratchValues[1];
                    bubbles[i].blue=scratchValues[2];
                    bubbles[i].update=88;
                    bubbles[i].rangeMarker=0;
                    bubbles[i].counter[0]=0;
                    break;
                }
            }
        }
        if(sceneFrame%scratchCounters[1]==0) {
            int bullet=allocateProjectile(0,0,255,255,255,0,255,0,40);
            if(bullet!=-1) {
                bullets[bullet].x=nextSequenceValue(4440.0)/10.0+(-30.0);
                bullets[bullet].y=456.0;
                bullets[bullet].moveX=cos(nextSequenceValue(6283.0)*0.001)*2.0;
                bullets[bullet].moveY=-0.4-nextSequenceValue(300.0)/200.0;
                bullets[bullet].update=86;
            }
            if(difficulty>=2) {
                bullet=allocateProjectile(4,0,255,255,255,0,255,0,40);
                if(bullet!=-1) {
                    bullets[bullet].x=nextSequenceValue(4440.0)/10.0+(-30.0);
                    bullets[bullet].y=-8.0;
                    bullets[bullet].moveX=cos(nextSequenceValue(6283.0)*0.001)*2.0;
                    bullets[bullet].moveY=nextSequenceValue(200.0)/200.0+0.4;
                    bullets[bullet].update=86;
                }
            }
        }
        break;
    case 6:
        if(sceneFrame==32) removeBoss(1);
        else if(sceneFrame==64) {
            subMode+=2;
            sceneProgress=0;
            sceneFrame=0;
        }
        break;
    }
}
