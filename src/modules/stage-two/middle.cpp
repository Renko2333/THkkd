#include "stage.h"
#include <math.h>
#include "../../shared_state.h"
#include <DxLib.h>
#include <string.h>

void stageTwoMiddleEncounter()
{
    int boss=bossState.specialIndex;
    switch(sceneProgress)
    {
    case 0:
        if(sceneFrame==1)
        {
            boss=allocateSpecialEnemy(2);
            enemies[boss].update=14;
            enemies[boss].x=414.0;
            enemies[boss].y=83.0;
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=140.0;
        }
        else if(sceneFrame==60)initializeDialogue(4);
        break;
    case 1:
        if(sceneFrame==1)beginBossIntro();
        else if(sceneFrame==40)
        {
            sceneProgress=2;
            sceneFrame=0;
            createEffect(12,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
        }
        break;
    case 2:
        if(sceneFrame==1)
        {
            beginBossPhase(0,30,sceneMultiplier*13000,-10);
            enemies[boss].update=51;
            enemies[boss].counter[0]=0;
            scratchCounters[0]=selectDifficulty(3,4,5,6,0,0);
            scratchCounters[1]=selectDifficulty(3,3,4,5,0,0);
            scratchCounters[2]=selectDifficulty(160,140,120,120,0,0);
        }
        break;
    case 3:
        if(sceneFrame==1)
        {
            enemies[boss].update=14;
            enemies[boss].counter[0]=1;
            enemies[boss].value[0]=enemies[boss].counter[0]*120+192;
            enemies[boss].value[1]=120.0;
        }
        else if(sceneFrame==140)
        {
            createEffect(12,GetColor(0,255,255),enemies[boss].x,enemies[boss].y);
            switch(difficulty)
            {
            case 0:strcpy(bossState.phaseDisplayName,"•Õ˜Hu’ê–³‚µ•¿ŽÛ„‚èv");break;
            case 1:strcpy(bossState.phaseDisplayName,"•Õ˜Hu’ê–³‚µ•¿ŽÛ„‚èv");break;
            case 2:strcpy(bossState.phaseDisplayName,"•¿ŽÛu’ê–³‚µˆÀŽYŠÏ‰¹v");break;
            case 3:strcpy(bossState.phaseDisplayName,"•¿ŽÛu’ê–³‚µˆÀŽYƒJƒmƒ“–Cv");break;
            }
            beginBossPhase(1,40,11000,27);
            enemies[boss].x=enemies[boss].counter[0]*120+192;
            enemies[boss].y=120.0;
            enemies[boss].update=52;
            enemies[boss].counter[1]=selectDifficulty(230,220,210,210,0,0);
        }
        break;
    case 4:
        if(sceneFrame==32)removeBoss(1);
        else if(sceneFrame==64)
        {
            subMode++;
            sceneProgress=0;
            sceneFrame=0;
        }
        break;
    }
}

void stageTwoLaterWaves()
{
    int enemy;
    if(sceneFrame>=60 && sceneFrame<=250)
    {
        if(sceneFrame%30==0)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=53;
                enemies[enemy].x=cos(sceneFrame*1.2)*170.0+192.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=enemies[enemy].x<=192.0?-1.3:1.3;
                enemies[enemy].value[1]=enemies[enemy].x<=192.0?0.08:-0.08;
            }
        }
    }
    else if(sceneFrame>=400 && sceneFrame<=700)
    {
        if(sceneFrame==400)scratchCounters[2]=1;
        if(sceneFrame%12==0)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=scratchCounters[2];
                enemies[enemy].maxHealth=120;
                enemies[enemy].health=120;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=54;
                enemies[enemy].x=(sin(nextSequenceValue(6283.0)*0.001)*100.0+192.0)+cos(nextSequenceValue(6283.0)*0.001)*60.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=(sin(nextSequenceValue(6283.0)*0.001)*1.1+3.0)+sin(nextSequenceValue(6283.0)*0.001)*1.0;
                enemies[enemy].value[1]=scratchCounters[2]!=0?2.8:-2.8;
            }
            scratchCounters[2]=1-scratchCounters[2];
        }
    }
    else if(sceneFrame==900)
    {
        int count=16;
        int interval=selectDifficulty(52,39,30,25,0,0);
        for(int i=0;i<count;i++)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=i%4==0?4:3;
                enemies[enemy].maxHealth=500;
                enemies[enemy].health=500;
                enemies[enemy].unknown28=1;
                enemies[enemy].value[0]=-256.0;
                enemies[enemy].value[1]=128.0;
                enemies[enemy].value[2]=i*6.2831853071796/count;
                enemies[enemy].value[3]=1.8;
                enemies[enemy].x=enemies[enemy].value[0]+cos(enemies[enemy].value[2])*100.0;
                enemies[enemy].y=enemies[enemy].value[1]+sin(enemies[enemy].value[2])*100.0;
                enemies[enemy].counter[0]=interval;
                enemies[enemy].update=45;
            }
        }
    }
    else if(sceneFrame==1650 || sceneFrame==1840)
    {
        int count=18;
        int interval=selectDifficulty(64,47,36,25,0,0);
        for(int i=0;i<count;i++)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=i%3==0?0:1;
                enemies[enemy].maxHealth=130;
                enemies[enemy].health=130;
                enemies[enemy].unknown28=2;
                enemies[enemy].value[0]=-256.0;
                enemies[enemy].value[1]=128.0;
                enemies[enemy].value[2]=i*6.2831853071796/count;
                enemies[enemy].value[3]=1.8;
                enemies[enemy].x=enemies[enemy].value[0]+cos(enemies[enemy].value[2])*100.0;
                enemies[enemy].y=enemies[enemy].value[1]+sin(enemies[enemy].value[2])*100.0;
                enemies[enemy].counter[0]=interval;
                enemies[enemy].update=45;
            }
        }
    }
    else if(sceneFrame==2400)clearAllProjectiles(100);
    else if(sceneFrame==2440)
    {
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
