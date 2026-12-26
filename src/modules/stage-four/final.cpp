#include "stage.h"
#include <math.h>
#include "../../shared_state.h"
#include <DxLib.h>
#include <string.h>

void stageFourFinalEncounter()
{
    int boss=bossState.specialIndex;
    switch(sceneProgress)
    {
    case 0:
        backgroundValues[0] += sin(backgroundValues[1])*0.003+0.004;
        backgroundValues[2] += sin(backgroundValues[3])*0.003+0.006;
        backgroundValues[4]=sin(backgroundValues[2])*60.0;
        backgroundValues[5]=cos(backgroundValues[0])*backgroundValues[4]+192.0;
        backgroundValues[6]=sin(backgroundValues[0])*backgroundValues[4]+224.0;
        if(sceneFrame==1) {
            boss=allocateSpecialEnemy(5);
            enemies[boss].update=85;
            enemies[boss].x=backgroundValues[5];
            enemies[boss].y=backgroundValues[6];
            enemies[boss].counter[0]=0;
            bossState.specialDisplayValue=0;
        }
        else if(sceneFrame==200) initializeDialogue(10);
        if(bossState.specialDisplayValue<=254) bossState.specialDisplayValue++;
        break;
    case 1:
        backgroundValues[5]=enemies[boss].x;
        backgroundValues[6]=enemies[boss].y;
        if(sceneFrame==1) {
            enemies[boss].update=90;
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=80.0;
            enemies[boss].value[2]=210.0;
            beginBossIntro();
        }
        else if(sceneFrame==81) {
            beginBossPhase(0,40,sceneMultiplier*13000,-10);
            createEffect(12,GetColor(255,0,0),enemies[boss].x,enemies[boss].y);
            bossState.specialDisplayValue=255;
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==120) {
            scratchValues[2]=-3.1415926535898;
            scratchValues[0]=atan2(player.y-enemies[boss].y,player.x-enemies[boss].x)+scratchValues[2];
            scratchValues[1]=1.6;
            enemies[boss].counter[0]=selectDifficulty(48,40,32,32,0,0);
            enemies[boss].counter[1]=selectDifficulty(6,7,9,11,0,0);
            int n=allocateProjectile(11,1,255,0,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=49.4;
                bullets[n].value[1]=0.8;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,255,0,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=49.4;
                bullets[n].value[1]=-0.8;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,255,0,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=54.6;
                bullets[n].value[1]=0.45;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,255,0,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=54.6;
                bullets[n].value[1]=-0.45;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,255,0,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=65.0;
                bullets[n].value[1]=0.2;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,255,0,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=65.0;
                bullets[n].value[1]=-0.2;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            for(int i=-2;i<=3;i++) {
                n=allocateProjectile(11,1,255,0,0,0,255,0,41);
                if(n!=-1) {
                    bullets[n].value[0]=i*26;
                    bullets[n].value[1]=0.0;
                    bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                    bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                    bullets[n].update=73;
                    bullets[n].clearProtection=1;
                }
            }
        }
        if(sceneFrame>=120) {
            scratchValues[0]=atan2(player.y-enemies[boss].y,player.x-enemies[boss].x)+scratchValues[2];
            approachValue(&scratchValues[2],0.0,40.0);
            if(sceneFrame%enemies[boss].counter[0]==0) {
                double angle=nextSequenceValue(6283.0)*0.001;
                int n;
                for(int i=0;i<enemies[boss].counter[1];i++) {
                    n=allocateProjectile(0,3,128,0,0,0,255,1,41);
                    if(n!=-1) {
                        bullets[n].x=enemies[boss].x+cos(3.1415926535898*2/enemies[boss].counter[1]*i+angle)*96.0;
                        bullets[n].y=enemies[boss].y+sin(3.1415926535898*2/enemies[boss].counter[1]*i+angle)*96.0;
                        bullets[n].update=74;
                    }
                }
                if(difficulty!=0) {
                    n=allocateProjectile(1,2,255,0,0,0,255,1,41);
                    if(n!=-1) {
                        bullets[n].x=enemies[boss].x;
                        bullets[n].y=enemies[boss].y;
                        bullets[n].update=74;
                    }
                }
            }
            if(sceneFrame%300==0) {
                enemies[boss].value[0]=nextSequenceValue(280.0)+52.0;
                enemies[boss].value[1]=nextSequenceValue(60.0)+60.0;
                enemies[boss].value[2]=210.0;
            }
        }
        break;
    case 2:
        backgroundValues[5]=enemies[boss].x;
        backgroundValues[6]=enemies[boss].y;
        nextSequenceValue(0.0);
        if(sceneFrame==1) {
            enemies[boss].update=90;
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=90.0;
            enemies[boss].value[2]=210.0;
            bossState.specialStatus=2;
        }
        else if(sceneFrame==60) {
            bubbles[0].active=1;
            soundRequests[18]=1;
            bubbles[0].x=192.0;
            bubbles[0].y=284.0;
            bubbles[0].radius=800.0;
            bubbles[0].targetRadius=selectDifficulty(128,128,96,96,0,0);
            bubbles[0].red=0.5;
            bubbles[0].green=1.0;
            bubbles[0].blue=1.0;
            bubbles[0].update=75;
            bubbles[0].rangeMarker=0;
            bubbles[0].counter[0]=0;
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        if(bubbles[0].targetRadius+1.0>bubbles[0].radius) {
            if(markBubblesContainingPlayer()!=0) {
                sceneProgress++;
                sceneFrame=0;
                backgroundValues[10]=1.0;
                backgroundValues[11]=0.4;
                backgroundValues[12]=0.2;
                bubbles[0].counter[0]=1;
                bubbles[0].radius=bubbles[0].targetRadius;
            }
            else if(sceneFrame==400) initializeDialogue(20);
        }
        break;
    case 3:
        if(sceneFrame==1) {
            switch(difficulty) {
            case 0:strcpy(bossState.phaseDisplayName,"流符「水の舞」");break;
            case 1:strcpy(bossState.phaseDisplayName,"雫符「涙の舞」");break;
            case 2:strcpy(bossState.phaseDisplayName,"結晶「涙の数珠繋ぎ」");break;
            case 3:strcpy(bossState.phaseDisplayName,"結晶「涙の八百万遍大念珠」");break;
            }
            beginBossPhase(1,50,selectDifficulty(11000,11000,9000,7500,0,0)*sceneMultiplier,71);
        }
        else if(sceneFrame==61) {
            createEffect(12,GetColor(0,255,255),enemies[boss].x,enemies[boss].y);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==101) {
            enemies[boss].update=90;
            enemies[boss].value[0]=30.0;
            enemies[boss].value[1]=30.0;
            enemies[boss].value[2]=10.0;
        }
        else if(sceneFrame==151) {
            enemies[boss].update=93;
            enemies[boss].count=0;
            enemies[boss].counter[0]=0;
            enemies[boss].value[2]=40.0;
            enemies[boss].value[3]=40.0;
            scratchValues[0]=selectDifficulty(2.7,2.7,2.0,1.6,0.0,0.0);
            scratchValues[1]=0.96;
            scratchValues[2]=nextSequenceValue(6283.0)*0.001;
            scratchValues[3]=nextSequenceValue(6283.0)*0.001;
        }
        break;
    case 4:
        backgroundValues[5]=enemies[boss].x;
        backgroundValues[6]=enemies[boss].y;
        if(sceneFrame==1) {
            enemies[boss].update=90;
            enemies[boss].value[0]=cos(-3.1415926535898/2+1.5)*160.0+192.0;
            enemies[boss].value[1]=sin(-3.1415926535898/2+1.5)*160.0+180.0;
            enemies[boss].value[2]=60.0;
        }
        else if(sceneFrame==101) {
            beginBossPhase(0,40,sceneMultiplier*8000,-10);
            createEffect(12,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==140) {
            enemies[boss].update=91;
            enemies[boss].value[0]=0.0;
            scratchValues[2]=3.1415926535898;
            scratchValues[0]=atan2(player.y-enemies[boss].y,player.x-enemies[boss].x)+scratchValues[2];
            scratchValues[1]=1.5;
            enemies[boss].counter[0]=selectDifficulty(32,28,24,24,0,0);
            enemies[boss].counter[1]=selectDifficulty(6,8,10,12,0,0);
            int n=allocateProjectile(11,1,0,255,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=49.4;
                bullets[n].value[1]=0.8;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,0,255,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=49.4;
                bullets[n].value[1]=-0.8;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,0,255,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=54.6;
                bullets[n].value[1]=0.45;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,0,255,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=54.6;
                bullets[n].value[1]=-0.45;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,0,255,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=65.0;
                bullets[n].value[1]=0.2;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,0,255,0,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=65.0;
                bullets[n].value[1]=-0.2;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            for(int i=-2;i<=3;i++) {
                n=allocateProjectile(11,1,0,255,0,0,255,0,41);
                if(n!=-1) {
                    bullets[n].value[0]=i*26;
                    bullets[n].value[1]=0.0;
                    bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                    bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                    bullets[n].update=73;
                    bullets[n].clearProtection=1;
                }
            }
        }
        if(sceneFrame>=140) {
            scratchValues[0]=atan2(player.y-enemies[boss].y,player.x-enemies[boss].x)+scratchValues[2];
            approachValue(&scratchValues[2],0.0,40.0);
            if(sceneFrame%enemies[boss].counter[0]==0) {
                double angle=nextSequenceValue(6283.0)*0.001;
                int n;
                for(int i=0;i<enemies[boss].counter[1];i++) {
                    n=allocateProjectile(0,3,0,128,0,0,255,1,41);
                    if(n!=-1) {
                        bullets[n].x=enemies[boss].x+cos(3.1415926535898*2/enemies[boss].counter[1]*i+angle)*96.0;
                        bullets[n].y=enemies[boss].y+sin(3.1415926535898*2/enemies[boss].counter[1]*i+angle)*96.0;
                        bullets[n].update=74;
                    }
                }
                if(difficulty!=0) {
                    n=allocateProjectile(1,2,0,255,0,0,255,1,41);
                    if(n!=-1) {
                        bullets[n].x=enemies[boss].x;
                        bullets[n].y=enemies[boss].y;
                        bullets[n].update=74;
                    }
                }
            }
        }
        break;
    case 5:
        backgroundValues[5]=enemies[boss].x;
        backgroundValues[6]=enemies[boss].y;
        nextSequenceValue(0.0);
        if(sceneFrame==1) {
            enemies[boss].update=90;
            enemies[boss].value[0]=selectDifficulty(192.0,192.0,cos(-3.1415926535898/2)*56.0+192.0-cos(-3.6651914291881007)*(-32.0),192.0,0.0,0.0);
            enemies[boss].value[1]=selectDifficulty(100.0,44.0,sin(-3.1415926535898/2)*56.0+112.0-sin(-3.6651914291881007)*(-32.0),100.0,0.0,0.0);
            enemies[boss].value[2]=210.0;
            bossState.specialStatus=2;
        }
        else if(sceneFrame==60) {
            if(difficulty==0) {
                bubbles[0].active=1;
                soundRequests[18]=1;
                bubbles[0].x=192.0;
                bubbles[0].y=284.0;
                bubbles[0].radius=800.0;
                bubbles[0].targetRadius=128.0;
                bubbles[0].red=0.6;
                bubbles[0].green=1.0;
                bubbles[0].blue=0.6;
                bubbles[0].update=75;
                bubbles[0].rangeMarker=0;
                bubbles[0].counter[0]=0;
            }
            else if(difficulty==1) {
                bubbles[0].active=1;
                soundRequests[18]=1;
                bubbles[0].x=192.0;
                bubbles[0].y=224.0;
                bubbles[0].radius=800.0;
                bubbles[0].targetRadius=176.0;
                bubbles[0].red=1.0;
                bubbles[0].green=1.0;
                bubbles[0].blue=0.3;
                bubbles[0].update=80;
                bubbles[0].rangeMarker=0;
                bubbles[0].counter[0]=0;
            }
            else if(difficulty==2) {
                bubbles[0].active=1;
                soundRequests[18]=1;
                bubbles[0].x=enemies[boss].value[0];
                bubbles[0].y=enemies[boss].value[1]+208.0;
                bubbles[0].radius=800.0;
                bubbles[0].targetRadius=64.0;
                bubbles[0].red=1.0;
                bubbles[0].green=0.6;
                bubbles[0].blue=0.6;
                bubbles[0].update=82;
                bubbles[0].rangeMarker=0;
                bubbles[0].counter[0]=0;
            }
            else {
                bubbles[0].active=1;
                soundRequests[18]=1;
                bubbles[0].x=192.0;
                bubbles[0].y=284.0;
                bubbles[0].radius=800.0;
                bubbles[0].targetRadius=48.0;
                bubbles[0].red=0.6;
                bubbles[0].green=0.6;
                bubbles[0].blue=1.0;
                bubbles[0].update=75;
                bubbles[0].rangeMarker=0;
                bubbles[0].counter[0]=0;
            }
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        if(bubbles[0].targetRadius+1.0>bubbles[0].radius) {
            if(markBubblesContainingPlayer()!=0) {
                sceneProgress++;
                sceneFrame=0;
                if(difficulty==0) {
                    backgroundValues[10]=0.2;
                    backgroundValues[11]=0.8;
                    backgroundValues[12]=0.2;
                }
                else if(difficulty==1) {
                    backgroundValues[10]=0.3;
                    backgroundValues[11]=0.3;
                    backgroundValues[12]=0.0;
                }
                else if(difficulty==2) {
                    backgroundValues[10]=1.0;
                    backgroundValues[11]=0.5;
                    backgroundValues[12]=0.5;
                }
                else {
                    backgroundValues[10]=0.4;
                    backgroundValues[11]=0.4;
                    backgroundValues[12]=0.8;
                }
                bubbles[0].counter[0]=1;
                bubbles[0].radius=bubbles[0].targetRadius;
            }
            else if(sceneFrame==400) initializeDialogue(21);
        }
        break;
    case 6:
        if(sceneFrame==1) {
            switch(difficulty) {
            case 0:strcpy(bossState.phaseDisplayName,"八百比流三大舞踊「雪の舞」");break;
            case 1:strcpy(bossState.phaseDisplayName,"八百比流三大舞踊「月の舞」");break;
            case 2:strcpy(bossState.phaseDisplayName,"八百比流三大舞踊「花の舞」");break;
            case 3:strcpy(bossState.phaseDisplayName,"八百比流特別公演「星の舞」");break;
            }
            beginBossPhase(1,selectDifficulty(50,50,50,53,0,0),selectDifficulty(10000,7000,24000,12000,0,0)*sceneMultiplier,75);
        }
        if(difficulty==0) {
            if(sceneFrame==61) {
                createEffect(12,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
                enemies[boss].unknown44=3;
                enemies[boss].unknown48=0;
                enemies[boss].unknown52=0;
            }
            else if(sceneFrame==101) {
                enemies[boss].update=94;
                enemies[boss].value[0]=0.0;
                enemies[boss].value[2]=0.0;
                enemies[boss].value[1]=0.0;
            }
        }
        else if(difficulty==1) {
            if(sceneFrame==61) {
                createEffect(12,GetColor(255,255,0),enemies[boss].x,enemies[boss].y);
                enemies[boss].unknown44=3;
                enemies[boss].unknown48=0;
                enemies[boss].unknown52=0;
            }
            else if(sceneFrame==101) {
                enemies[boss].update=95;
                enemies[boss].value[0]=-3.1415926535898/2;
                double angle=sin(enemies[boss].value[0])*3.1415926535898*2;
                enemies[boss].x=sin(angle)*180.0+192.0;
                enemies[boss].y=224.0-cos(angle)*180.0;
            }
        }
        else if(difficulty==2) {
            if(sceneFrame==61) {
                createEffect(12,GetColor(255,128,128),enemies[boss].x,enemies[boss].y);
                enemies[boss].unknown44=3;
                enemies[boss].unknown48=0;
                enemies[boss].unknown52=0;
            }
            else if(sceneFrame==101) {
                enemies[boss].update=96;
                enemies[boss].value[0]=-3.1415926535898/2;
                enemies[boss].value[1]=-3.1415926535898/2;
                enemies[boss].value[2]=0.0;
                scratchValues[0]=32.0;
                scratchValues[1]=24.0;
                scratchValues[2]=-32.0;
                scratchValues[3]=-3.1415926535898/2;
                int n=allocateProjectile(2,0,255,255,0,2,255,1,41);
                if(n!=-1) {
                    bullets[n].update=25;
                    bullets[n].x=192.0;
                    bullets[n].y=112.0;
                    bullets[n].clearProtection=1;
                }
            }
        }
        else if(sceneFrame==61) {
            createEffect(12,GetColor(0,0,255),enemies[boss].x,enemies[boss].y);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==101) {
            enemies[boss].update=97;
            enemies[boss].counter[0]=0;
            enemies[boss].value[0]=0.0;
            enemies[boss].value[1]=0.0;
        }
        break;
    case 7:
        backgroundValues[5]=enemies[boss].x;
        backgroundValues[6]=enemies[boss].y;
        if(sceneFrame==1) {
            enemies[boss].update=90;
            enemies[boss].value[0]=cos(-3.1415926535898/2)*160.0+192.0;
            enemies[boss].value[1]=sin(-3.1415926535898/2)*160.0+224.0;
            enemies[boss].value[2]=60.0;
        }
        else if(sceneFrame==101) {
            beginBossPhase(0,50,sceneMultiplier*6500,-10);
            createEffect(12,GetColor(0,0,255),enemies[boss].x,enemies[boss].y);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==140) {
            enemies[boss].update=92;
            enemies[boss].count=1;
            enemies[boss].value[0]=-3.1415926535898/2;
            enemies[boss].value[1]=-3.1415926535898/2;
            scratchValues[2]=-3.1415926535898;
            scratchValues[0]=atan2(player.y-enemies[boss].y,player.x-enemies[boss].x)+scratchValues[2];
            scratchValues[1]=1.6;
            enemies[boss].counter[0]=selectDifficulty(70,50,40,30,0,0);
            enemies[boss].counter[1]=selectDifficulty(6,8,9,10,0,0);
            int n=allocateProjectile(11,1,0,0,255,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=49.4;
                bullets[n].value[1]=0.8;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,0,0,255,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=49.4;
                bullets[n].value[1]=-0.8;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,0,0,255,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=54.6;
                bullets[n].value[1]=0.45;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,0,0,255,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=54.6;
                bullets[n].value[1]=-0.45;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,0,0,255,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=65.0;
                bullets[n].value[1]=0.2;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            n=allocateProjectile(11,1,0,0,255,0,255,0,41);
            if(n!=-1) {
                bullets[n].value[0]=65.0;
                bullets[n].value[1]=-0.2;
                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                bullets[n].update=73;
                bullets[n].clearProtection=1;
            }
            for(int i=-2;i<=3;i++) {
                n=allocateProjectile(11,1,0,0,255,0,255,0,41);
                if(n!=-1) {
                    bullets[n].value[0]=i*26;
                    bullets[n].value[1]=0.0;
                    bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                    bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[1])*bullets[n].value[0];
                    bullets[n].update=73;
                    bullets[n].clearProtection=1;
                }
            }
        }
        if(sceneFrame>=140) {
            scratchValues[0]=atan2(player.y-enemies[boss].y,player.x-enemies[boss].x)+scratchValues[2];
            approachValue(&scratchValues[2],0.0,40.0);
            if(sceneFrame%enemies[boss].counter[0]==0) {
                double angle=nextSequenceValue(6283.0)*0.001;
                int n;
                for(int i=0;i<enemies[boss].counter[1];i++) {
                    n=allocateProjectile(0,3,0,0,128,0,255,1,41);
                    if(n!=-1) {
                        bullets[n].x=enemies[boss].x+cos(3.1415926535898*2/enemies[boss].counter[1]*i+angle)*96.0;
                        bullets[n].y=enemies[boss].y+sin(3.1415926535898*2/enemies[boss].counter[1]*i+angle)*96.0;
                        bullets[n].update=74;
                    }
                }
                if(difficulty!=0) {
                    n=allocateProjectile(1,2,0,0,255,0,255,1,41);
                    if(n!=-1) {
                        bullets[n].x=enemies[boss].x;
                        bullets[n].y=enemies[boss].y;
                        bullets[n].update=74;
                    }
                }
            }
        }
        break;
    case 8:
        backgroundValues[5]=enemies[boss].x;
        backgroundValues[6]=enemies[boss].y;
        nextSequenceValue(0.0);
        if(sceneFrame==1) {
            enemies[boss].update=90;
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=408.0;
            enemies[boss].value[2]=210.0;
            bossState.specialStatus=2;
        }
        else if(sceneFrame==60) {
            int index, maxColumn;
            for(int i=0;i<=3;i++) {
                maxColumn=(i%2!=0)+2;
                for(int j=0;j<=maxColumn;j++) {
                    index=j+i*4;
                    bubbles[index].active=1;
                    bubbles[index].x=(i%2)?j*96+48:j*96+96;
                    bubbles[index].y=i*82+64;
                    bubbles[index].radius=800.0;
                    bubbles[index].targetRadius=difficulty<=1?60:52;
                    bubbles[index].update=83;
                    bubbles[index].rangeMarker=0;
                    bubbles[index].counter[0]=0;
                    bubbles[index].value[0]=i*82+64;
                    bubbles[index].red=(i%2)?selectDifficulty(0.7,1.0,1.0,0.8,0.0,0.0):1.0;
                    bubbles[index].green=(i%2)?selectDifficulty(1.0,0.7,0.7,0.6,0.0,0.0):1.0;
                    bubbles[index].blue=(i%2)?selectDifficulty(0.5,0.5,0.5,1.0,0.0,0.0):0.5;
                }
            }
            soundRequests[18]=1;
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        if(bubbles[0].targetRadius+1.0>bubbles[0].radius) {
            if(markBubblesContainingPlayer()!=0) {
                sceneProgress++;
                sceneFrame=0;
                if(difficulty==0) {
                    backgroundValues[10]=0.5;
                    backgroundValues[11]=0.7;
                    backgroundValues[12]=0.0;
                }
                else if(difficulty==1) {
                    backgroundValues[10]=0.7;
                    backgroundValues[11]=0.5;
                    backgroundValues[12]=0.0;
                }
                else if(difficulty==2) {
                    backgroundValues[10]=0.7;
                    backgroundValues[11]=0.5;
                    backgroundValues[12]=0.0;
                }
                else {
                    backgroundValues[10]=0.4;
                    backgroundValues[11]=0.4;
                    backgroundValues[12]=0.4;
                }
                for(int i=0;i<=15;i++) {
                    bubbles[i].counter[0]=1;
                    bubbles[i].radius=bubbles[0].targetRadius;
                }
            }
            else if(sceneFrame==400) initializeDialogue(22);
        }
        break;
    case 9:
        if(sceneFrame==1) {
            switch(difficulty) {
            case 0:strcpy(bossState.phaseDisplayName,"泡酒「貴族のピアサイダー」");break;
            case 1:strcpy(bossState.phaseDisplayName,"名酒「ノブレスシードル」");break;
            case 2:strcpy(bossState.phaseDisplayName,"銘酒「ノブレスカルヴァドス」");break;
            case 3:strcpy(bossState.phaseDisplayName,"命酒「オウ・ド・ヴィー」");break;
            }
            beginBossPhase(1,49,sceneMultiplier*8000,79);
        }
        else if(sceneFrame==61) {
            createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==101) {
            enemies[boss].update=98;
            enemies[boss].counter[0]=0;
            enemies[boss].counter[1]=0;
        }
        break;
    case 10:
        backgroundValues[5]=enemies[boss].x;
        backgroundValues[6]=enemies[boss].y;
        nextSequenceValue(0.0);
        if(sceneFrame==0) bossState.specialStatus=2;
        else if(sceneFrame==60) {
            enemies[boss].update=90;
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=224.0;
            enemies[boss].value[2]=280.0;
        }
        else if(sceneFrame==180) {
            for(int i=0;i<=7;i++) {
                bubbles[i].active=1;
                bubbles[i].value[0]=i*(3.1415926535898*2/8)+(-3.1415926535898/2);
                bubbles[i].x=cos(bubbles[i].value[0])*150.0+192.0;
                bubbles[i].y=sin(bubbles[i].value[0])*150.0+224.0;
                bubbles[i].radius=800.0;
                bubbles[i].targetRadius=48.0;
                bubbles[i].update=80;
                bubbles[i].rangeMarker=0;
                bubbles[i].counter[0]=0;
                bubbles[i].red=1.0;
                bubbles[i].green=1.0;
                bubbles[i].blue=1.0;
            }
            soundRequests[18]=1;
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        if(sceneFrame>=180) {
            if(bubbles[0].targetRadius+1.0>bubbles[0].radius) {
                if(markBubblesContainingPlayer()!=0) {
                    sceneProgress++;
                    sceneFrame=0;
                    backgroundValues[10]=0.0;
                    backgroundValues[11]=0.0;
                    backgroundValues[12]=1.0;
                    for(int i=0;i<=7;i++) {
                        bubbles[i].counter[0]=1;
                        bubbles[i].radius=bubbles[0].targetRadius;
                    }
                }
                else if(sceneFrame==500) initializeDialogue(23);
            }
        }
        break;
    case 11:
        if(sceneFrame==1) {
            switch(difficulty) {
            case 0:strcpy(bossState.phaseDisplayName,"俳優「八乙女神楽」");break;
            case 1:strcpy(bossState.phaseDisplayName,"「笑い転げる八百万の神々」");break;
            case 2:strcpy(bossState.phaseDisplayName,"「笑い転げる八百万の神々」");break;
            case 3:strcpy(bossState.phaseDisplayName,"「笑い転げる八百万の神々」");break;
            }
            beginBossPhase(1,selectDifficulty(60,44,57,60,0,0),selectDifficulty(20000,0,0,0,0,0),83);
            enemies[boss].update=0;
        }
        if(difficulty==0) {
            if(sceneFrame==61) {
                enemies[boss].x=192.0;
                enemies[boss].y=224.0;
                bubbles[10].active=1;
                soundRequests[18]=1;
                bubbles[10].x=enemies[boss].x;
                bubbles[10].y=enemies[boss].y;
                bubbles[10].radius=0.0;
                bubbles[10].targetRadius=64.0;
                bubbles[10].update=80;
                bubbles[10].counter[0]=0;
                bubbles[10].rangeMarker=0;
                bubbles[10].red=1.0;
                bubbles[10].green=1.0;
                bubbles[10].blue=1.0;
                scratchCounters[0]=0;
                scratchValues[0]=0.0;
                scratchValues[1]=0.0;
                scratchValues[2]=0.0;
                scratchValues[3]=0.0;
                enemies[boss].unknown44=4;
                enemies[boss].unknown48=0;
                enemies[boss].unknown52=0;
            }
            else if(sceneFrame>=181) {
                if(sceneFrame%12==0) {
                    int n=allocateProjectile(21,0,255,255,255,1,128,0,40);
                    if(n!=-1) {
                        bullets[n].x=nextSequenceValue(4440.0)/10.0+(-30.0);
                        bullets[n].y=456.0;
                        bullets[n].moveX=cos(nextSequenceValue(6283.0)*0.001)*2.0;
                        bullets[n].moveY=-0.4-nextSequenceValue(300.0)/200.0;
                        bullets[n].update=86;
                        bullets[n].unknown60=1;
                    }
                }
                if(scratchCounters[0]==0) {
                    scratchValues[0]+=scratchValues[1];
                    if(scratchValues[1]<0.019) scratchValues[1]+=0.0001;
                    scratchValues[2]+=scratchValues[3];
                    if(scratchValues[3]<0.004) scratchValues[3]+=0.00004;
                    double radius=cos(scratchValues[2])*150.0;
                    for(int i=0;i<=7;i++) {
                        bubbles[i].x=cos(bubbles[i].value[0]+scratchValues[0])*radius+192.0;
                        bubbles[i].y=sin(bubbles[i].value[0]+scratchValues[0])*radius+224.0;
                        bubbles[i].radius=(150.0-fabs(radius))*0.07+48.0;
                    }
                    double dx=192.0-player.x;
                    double dy=224.0-player.y;
                    bubbles[10].targetRadius=sqrt(dx*dx+dy*dy)/150.0*64.0;
                    if(enemies[boss].health<=14000) {
                        scratchCounters[0]=1;
                        scratchValues[3]=0.0;
                        backgroundValues[10]=0.0;
                        backgroundValues[11]=1.0;
                        backgroundValues[12]=0.0;
                        soundRequests[18]=1;
                    }
                }
                else if(scratchCounters[0]==1) {
                    scratchValues[0]+=scratchValues[1];
                    if(scratchValues[1]>-0.021) scratchValues[1]-=0.0003;
                    scratchValues[2]+=scratchValues[3];
                    if(scratchValues[3]<0.005) scratchValues[3]+=0.00005;
                    double radius=cos(scratchValues[2])*150.0;
                    for(int i=0;i<=7;i++) {
                        bubbles[i].x=cos(bubbles[i].value[0]+scratchValues[0])*radius+192.0;
                        bubbles[i].y=sin(bubbles[i].value[0]+scratchValues[0])*radius+224.0;
                        bubbles[i].radius=(150.0-fabs(radius))*0.07+48.0;
                    }
                    double dx=192.0-player.x;
                    double dy=224.0-player.y;
                    bubbles[10].targetRadius=sqrt(dx*dx+dy*dy)/150.0*64.0;
                    if(enemies[boss].health<=7000) {
                        scratchCounters[0]=2;
                        scratchValues[3]=0.0;
                        backgroundValues[10]=1.0;
                        backgroundValues[11]=0.0;
                        backgroundValues[12]=0.0;
                        soundRequests[18]=1;
                    }
                }
                else if(scratchCounters[0]==2) {
                    scratchValues[0]+=scratchValues[1];
                    if(scratchValues[1]<0.023) scratchValues[1]+=0.0004;
                    scratchValues[2]+=scratchValues[3];
                    if(scratchValues[3]<0.006) scratchValues[3]+=0.00006;
                    double radius=cos(scratchValues[2])*150.0;
                    for(int i=0;i<=7;i++) {
                        bubbles[i].x=cos(bubbles[i].value[0]+scratchValues[0])*radius+192.0;
                        bubbles[i].y=sin(bubbles[i].value[0]+scratchValues[0])*radius+224.0;
                        bubbles[i].radius=(150.0-fabs(radius))*0.07+48.0;
                    }
                    double dx=192.0-player.x;
                    double dy=224.0-player.y;
                    bubbles[10].targetRadius=sqrt(dx*dx+dy*dy)/150.0*64.0;
                }
            }
        }
        else {
            if(sceneFrame>=181 && sceneFrame%12==0) {
                int n=allocateProjectile(21,0,255,255,255,1,128,0,40);
                if(n!=-1) {
                    bullets[n].x=nextSequenceValue(4440.0)/10.0+(-30.0);
                    bullets[n].y=456.0;
                    bullets[n].moveX=cos(nextSequenceValue(6283.0)*0.001)*2.0;
                    bullets[n].moveY=-0.4-nextSequenceValue(300.0)/200.0;
                    bullets[n].update=86;
                    bullets[n].unknown60=1;
                }
            }
            if(sceneFrame==61) {
                enemies[boss].x=192.0;
                enemies[boss].y=224.0;
                enemies[boss].value[0]=0.0;
                enemies[boss].value[1]=30.0;
                bubbles[10].active=1;
                soundRequests[18]=1;
                bubbles[10].x=enemies[boss].x;
                bubbles[10].y=enemies[boss].y;
                bubbles[10].radius=0.0;
                bubbles[10].targetRadius=64.0;
                bubbles[10].update=80;
                bubbles[10].rangeMarker=0;
                bubbles[10].counter[0]=0;
                bubbles[10].red=1.0;
                bubbles[10].green=1.0;
                bubbles[10].blue=1.0;
            }
            else if(sceneFrame>=101 && sceneFrame<=360) {
                enemies[boss].x=sin(enemies[boss].value[0])*enemies[boss].value[1]+192.0;
                enemies[boss].y-=2.4;
                enemies[boss].value[0]+=0.05;
                enemies[boss].value[1]+=0.05;
                bubbles[10].x=enemies[boss].x;
                bubbles[10].y=enemies[boss].y;
                if(sceneFrame==360) {
                    enemies[boss].x=90000.0;
                    bubbles[10].active=0;
                    scratchCounters[0]=0;
                    scratchValues[0]=0.0;
                    scratchValues[1]=0.0;
                    scratchValues[2]=selectDifficulty(1.0,2.0,4.0,4.0,0.0,0.0)*3.1415926535898;
                    scratchValues[3]=selectDifficulty(0.025,0.031,0.034,0.037,0.0,0.0);
                    scratchValues[10]=0.99;
                }
            }
            else if(sceneFrame>=361) {
                if(scratchCounters[0]==0) {
                    scratchValues[0]+=scratchValues[1];
                    if(scratchValues[1]<scratchValues[3]) scratchValues[1]+=0.0003;
                    if(scratchValues[0]>=scratchValues[2]) {
                        scratchCounters[0]=1;
                        scratchValues[0]=0.0;
                        scratchValues[1]=0.0;
                        scratchValues[2]=selectDifficulty(1.0,2.0,4.0,4.0,0.0,0.0)*3.1415926535898;
                        scratchValues[3]=selectDifficulty(0.025,0.031,0.034,0.041,0.0,0.0);
                        scratchValues[10]=0.99;
                    }
                    else if(scratchValues[2]-3.1415926535898/2<=scratchValues[0]) {
                        scratchValues[1]*=scratchValues[10];
                        scratchValues[10]-=0.0008;
                    }
                    for(int i=0;i<=7;i++) bubbles[i].y=sin(bubbles[i].value[0]+scratchValues[0])*150.0+224.0;
                }
                else if(scratchCounters[0]==1) {
                    scratchValues[0]+=scratchValues[1];
                    if(scratchValues[1]<scratchValues[3]) scratchValues[1]+=0.0003;
                    if(scratchValues[0]>=scratchValues[2]) {
                        scratchCounters[0]=2;
                        scratchValues[0]=0.0;
                        scratchValues[1]=0.0;
                        scratchValues[2]=selectDifficulty(2.0,4.0,8.0,8.0,0.0,0.0)*3.1415926535898;
                        scratchValues[3]=selectDifficulty(0.025,0.029,0.032,0.036,0.0,0.0);
                        scratchValues[4]=150.0;
                        scratchValues[5]=48.0;
                        scratchValues[6]=selectDifficulty(0.021,0.021,0.015,0.024,0.0,0.0);
                        scratchValues[7]=selectDifficulty(0.14,0.14,0.08,0.11,0.0,0.0);
                        scratchValues[10]=0.99;
                        backgroundValues[10]=0.0;
                        backgroundValues[11]=1.0;
                        backgroundValues[12]=0.0;
                        soundRequests[18]=1;
                    }
                    else if(scratchValues[2]-3.1415926535898/2<=scratchValues[0]) {
                        scratchValues[1]*=scratchValues[10];
                        scratchValues[10]-=0.0008;
                    }
                    for(int i=0;i<=7;i++) bubbles[i].x=cos(bubbles[i].value[0]+scratchValues[0])*150.0+192.0;
                }
                else if(scratchCounters[0]==2) {
                    scratchValues[0]-=scratchValues[1];
                    if(scratchValues[1]<scratchValues[3]) scratchValues[1]+=0.0003;
                    scratchValues[4]-=scratchValues[7];
                    scratchValues[5]-=scratchValues[6];
                    if(-scratchValues[2]>=scratchValues[0]) {
                        scratchCounters[0]=3;
                        scratchValues[0]=0.0;
                        scratchValues[1]=0.0;
                        scratchValues[3]=selectDifficulty(0.025,0.025,0.027,0.031,0.0,0.0);
                        backgroundValues[10]=1.0;
                        backgroundValues[11]=0.0;
                        backgroundValues[12]=0.0;
                        soundRequests[18]=1;
                        enemies[boss].x=192.0;
                        enemies[boss].y=224.0;
                        enemies[boss].unknown44=4;
                        enemies[boss].unknown48=0;
                        enemies[boss].unknown52=0;
                        bossState.effectX=192.0;
                        bossState.effectY=-70.0;
                        bossState.specialDisplayValue=0;
                        bubbles[10].active=1;
                        bubbles[10].x=enemies[boss].x;
                        bubbles[10].y=enemies[boss].y;
                        bubbles[10].radius=0.0;
                        bubbles[10].targetRadius=64.0;
                        bubbles[10].update=80;
                        bubbles[10].rangeMarker=0;
                        bubbles[10].counter[0]=0;
                        bubbles[10].red=1.0;
                        bubbles[10].green=1.0;
                        bubbles[10].blue=1.0;
                    }
                    else if(-scratchValues[2]+3.1415926535898/2>=scratchValues[0]) {
                        scratchValues[1]*=scratchValues[10];
                        scratchValues[10]-=0.0008;
                    }
                    for(int i=0;i<=7;i++) {
                        bubbles[i].x=cos(bubbles[i].value[0]+scratchValues[0]/2.0)*scratchValues[4]+192.0;
                        bubbles[i].y=sin(bubbles[i].value[0]+scratchValues[0])*scratchValues[4]+224.0;
                        bubbles[i].radius=scratchValues[5];
                    }
                }
                else if(scratchCounters[0]==3) {
                    scratchValues[0]+=scratchValues[1];
                    if(scratchValues[1]<scratchValues[3]) scratchValues[1]+=0.0003;
                    else {
                        if(scratchValues[4]<150.0) scratchValues[4]+=0.11;
                        if(scratchValues[5]<48.0) scratchValues[5]+=0.025;
                    }
                    for(int i=0;i<=7;i++) {
                        bubbles[i].x=cos(bubbles[i].value[0]+scratchValues[0])*scratchValues[4]+192.0;
                        bubbles[i].y=sin(bubbles[i].value[0]+scratchValues[0])*scratchValues[4]+224.0;
                        bubbles[i].radius=scratchValues[5];
                    }
                    double dx=192.0-player.x;
                    double dy=224.0-player.y;
                    bubbles[10].targetRadius=sqrt(dx*dx+dy*dy)/150.0*64.0;
                    if(bossState.specialDisplayValue<=254) bossState.specialDisplayValue++;
                }
            }
        }
        break;
    case 12:
        if(sceneFrame==32) removeBoss(0);
        else if(sceneFrame==196) initializeDialogue(11);
        break;
    case 13:
        if(sceneFrame==1) awardStageClearBonus();
        else if(sceneFrame==200) {
            sceneMode++;
            subMode=0;
            sceneProgress=0;
            sceneFrame=0;
            loadSceneGraphics(sceneMode);
        }
        break;
    }
}
