#include "stage.h"
#include <math.h>
#include "../../shared_state.h"
#include <DxLib.h>
#include <string.h>

void stageZeroMiddleEncounter()
{
    int bulletIndex;
    int boss=bossState.specialIndex;
    switch(sceneProgress)
    {
    case 0:
        if(sceneFrame==1)
        {
            boss=allocateSpecialEnemy(0);
            enemies[boss].update=14;
            enemies[boss].x=192.0;
            enemies[boss].y=-30.0;
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=80.0;
        }
        else if(sceneFrame==10)beginBossIntro();
        else if(sceneFrame==60)
        {
            sceneProgress=1;
            sceneFrame=0;
            createEffect(12,GetColor(0,255,0),192.0,80.0);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        break;
    case 1:
        if(sceneFrame==1)
        {
            beginBossPhase(0,30,11000,-10);
            enemies[boss].update=15;
            enemies[boss].count=0;
            scratchValues[0]=192.0;
            scratchValues[1]=80.0;
            scratchCounters[0]=selectDifficulty(40,40,40,40,0,0);
            scratchCounters[1]=selectDifficulty(130,100,70,60,0,0);
            scratchCounters[2]=selectDifficulty(220,160,100,80,0,0);
            scratchCounters[3]=selectDifficulty(310,220,130,100,0,0);
            scratchCounters[4]=selectDifficulty(4,6,12,16,0,0);
            scratchValues[2]=360.0/(scratchCounters[4]+1.0);
            scratchValues[3]=selectDifficulty(1.1,1.4,1.9,2.0,0.0,0.0);
        }
        else if(sceneFrame==40)enemies[boss].unknown44=0;
        break;
    case 2:
        if(difficulty<=1)
        {
            if(sceneFrame==1)
            {
                enemies[boss].update=14;
                scratchValues[0]=192.0;
                scratchValues[1]=80.0;
            }
            else if(sceneFrame==40)
            {
                createEffect(12,GetColor(0,255,0),192.0,80.0);
                enemies[boss].unknown44=3;
                enemies[boss].unknown48=0;
                enemies[boss].unknown52=0;
            }
            else if(sceneFrame==80)
            {
                beginBossPhase(0,32,9500,-10);
                enemies[boss].update=16;
                enemies[boss].count=150;
                scratchCounters[0]=selectDifficulty(4,6,8,8,0,0);
                scratchValues[0]=192.0;
                scratchValues[1]=80.0;
                scratchValues[3]=selectDifficulty(1.1,1.4,1.9,2.0,0.0,0.0);
                enemies[boss].unknown44=0;
            }
        }
        else if(sceneFrame<=32)
        {
            if(sceneFrame==1)
            {
                enemies[boss].update=14;
                enemies[boss].count=0;
                scratchValues[0]=192.0;
                scratchValues[1]=70.0;
            }
            else if(sceneFrame==8)
            {
                switch(difficulty)
                {
                case 0:strcpy(bossState.phaseDisplayName,"");break;
                case 1:strcpy(bossState.phaseDisplayName,"");break;
                case 2:strcpy(bossState.phaseDisplayName,"賭符「半丁大博打」");break;
                case 3:strcpy(bossState.phaseDisplayName,"危険「ハイリスクハイリターン」");break;
                }
                beginBossPhase(1,40,selectDifficulty(0,0,14000,9000,0,0),-1);
                enemies[boss].count=0;
                scratchCounters[0]=0;
            }
            else if(sceneFrame==20)
            {
                createEffect(12,GetColor(0,255,0),192.0,70.0);
                enemies[boss].unknown44=3;
                enemies[boss].unknown48=0;
                enemies[boss].unknown52=0;
            }
        }
        else
        {
            if(sceneFrame==60)enemies[boss].unknown44=0;
            int frame=sceneFrame%180;
            if(frame>=60 && frame<=86)
            {
                if(frame==86)
                {
                    bulletIndex=allocateProjectile(2,2,255,0,0,2,255,0,41);
                    if(bulletIndex!=-1)
                    {
                        bullets[bulletIndex].update=13;
                        bullets[bulletIndex].x=enemies[boss].x;
                        bullets[bulletIndex].y=enemies[boss].y;
                        double angle=nextSequenceValue(90.0)-45.0;
                        if(nextSequenceValue(1)!=0)angle+=180.0;
                        double radians=degreesToRadians(angle);
                        bullets[bulletIndex].moveX=cos(radians)*15.0;
                        bullets[bulletIndex].moveY=sin(radians)*0.25;
                        bullets[bulletIndex].count=86;
                        bullets[bulletIndex].clearProtection=1;
                    }
                }
                else
                {
                    bulletIndex=allocateProjectile(1,1,0,0,255,0,255,0,41);
                    if(bulletIndex!=-1)
                    {
                        bullets[bulletIndex].x=enemies[boss].x;
                        bullets[bulletIndex].y=enemies[boss].y;
                        double radians=degreesToRadians(nextSequenceValue(359.0));
                        bullets[bulletIndex].moveX=cos(radians)*30.0;
                        bullets[bulletIndex].moveY=sin(radians);
                        bullets[bulletIndex].count=frame;
                        bullets[bulletIndex].update=14;
                    }
                }
            }
            if(difficulty==2)
            {
                if(frame==150)
                {
                    for(int i=0;i<=20;i++)
                    {
                        bulletIndex=allocateProjectile(0,3,255,0,255,0,255,1,41);
                        if(bulletIndex!=-1)
                        {
                            bullets[bulletIndex].x=enemies[boss].x;
                            bullets[bulletIndex].y=enemies[boss].y;
                            bullets[bulletIndex].moveX=0.0;
                            bullets[bulletIndex].moveY=1.0+i*0.14;
                            bullets[bulletIndex].update=3;
                        }
                    }
                }
            }
            else
            {
                if(sceneFrame%17==0)
                {
                    bulletIndex=allocateProjectile(0,3,255,0,255,0,255,0,41);
                    if(bulletIndex!=-1)
                    {
                        bullets[bulletIndex].x=192.0;
                        bullets[bulletIndex].y=-20.0;
                        bullets[bulletIndex].moveX=0.0;
                        bullets[bulletIndex].moveY=2.0;
                        bullets[bulletIndex].update=3;
                    }
                }
            }
        }
        break;
    case 3:
        if(sceneFrame==32)
        {
            enemies[boss].value[0]=enemies[boss].x<192.0?-100:484;
            enemies[boss].value[1]=-160.0;
            enemies[boss].value[2]=45.0;
            enemies[boss].value[3]=35.0;
            enemies[boss].count=0;
            enemies[boss].update=17;
        }
        else if(sceneFrame==114)removeBoss(2);
        else if(sceneFrame==128)
        {
            subMode++;
            sceneProgress=0;
            sceneFrame=0;
        }
        break;
    }
}

void stageZeroLaterWaves()
{
    int enemy;
    if(sceneFrame>=0 && sceneFrame<=499)
    {
        int frame=sceneFrame%100;
        if(frame<=59 && sceneFrame%10==0)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=2;
                enemies[enemy].maxHealth=40;
                enemies[enemy].health=40;
                enemies[enemy].update=18;
                enemies[enemy].unknown28=2;
                enemies[enemy].x=-20.0;
                enemies[enemy].y=70.0;
                enemies[enemy].unknown72=4.0;
                enemies[enemy].count=-frame/2;
                if(difficulty==0)enemies[enemy].counter[0]=frame<=20?1:0;
                else if(difficulty==1)enemies[enemy].counter[0]=frame<=30?1:0;
                else enemies[enemy].counter[0]=1;
            }
        }
        if(frame>=40 && sceneFrame%10==0)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=40;
                enemies[enemy].health=40;
                enemies[enemy].update=18;
                enemies[enemy].unknown28=1;
                enemies[enemy].x=404.0;
                enemies[enemy].y=110.0;
                enemies[enemy].unknown72=-4.0;
                enemies[enemy].count=-(frame-40)/2;
                if(difficulty==0)enemies[enemy].counter[0]=frame<=60?1:0;
                else if(difficulty==1)enemies[enemy].counter[0]=frame<=70?1:0;
                else enemies[enemy].counter[0]=1;
            }
        }
        if(frame==50)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=0;
                enemies[enemy].maxHealth=40;
                enemies[enemy].health=40;
                enemies[enemy].update=19;
                enemies[enemy].unknown28=5;
                enemies[enemy].x=-20.0;
                enemies[enemy].y=30.0;
                enemies[enemy].unknown72=4.0;
                enemies[enemy].count=0;
                enemies[enemy].counter[1]=0;
            }
        }
    }
    else if(sceneFrame>=600 && sceneFrame<=1099)
    {
        if(sceneFrame==700)
        {
            scratchCounters[9]=0;
            scratchCounters[8]=0;
        }
        if(sceneFrame%200<=80 && sceneFrame%8==0)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=scratchCounters[9];
                enemies[enemy].maxHealth=enemies[enemy].kind<=2?40:80;
                enemies[enemy].health=enemies[enemy].maxHealth;
                enemies[enemy].update=20;
                enemies[enemy].unknown28=1;
                enemies[enemy].x=scratchCounters[8]==0?404:-20;
                enemies[enemy].y=sceneFrame%28*9+30;
                enemies[enemy].unknown72=scratchCounters[8]==0?-3:3;
                enemies[enemy].count=0;
                scratchCounters[9]++;
                if(scratchCounters[9]==5)scratchCounters[9]=0;
                scratchCounters[8]=1-scratchCounters[8];
            }
        }
    }
    else if(sceneFrame>=1200 && sceneFrame<=2300)
    {
        if(sceneFrame==1200)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=5;
                enemies[enemy].maxHealth=4000;
                enemies[enemy].health=4000;
                enemies[enemy].update=21;
                enemies[enemy].unknown28=1;
                enemies[enemy].x=192.0;
                enemies[enemy].y=-30.0;
                enemies[enemy].count=0;
                scratchCounters[0]=selectDifficulty(65,50,22,18,0,0);
                scratchValues[0]=3.0;
                scratchValues[1]=0.92;
                scratchCounters[1]=enemy;
            }
        }
        if(enemies[scratchCounters[1]].active==0)sceneFrame=2400;
    }
    else if(sceneFrame==2560)clearAllProjectiles(100);
    else if(sceneFrame==2600)
    {
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
