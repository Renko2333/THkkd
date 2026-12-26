#include "stage.h"
#include <math.h>
#include "../../shared_state.h"
#include <DxLib.h>
#include <string.h>

void stageTwoOpening()
{
    int enemy;
    if(sceneFrame==1)playMusic(5,1);
    else if(sceneFrame==20)
    {
        for(int i=0;i<=9;i++)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                if(i<=1)enemies[enemy].kind=2;
                else if(i<=3)enemies[enemy].kind=1;
                else enemies[enemy].kind=0;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=43;
                enemies[enemy].x=192.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=i%2!=0?9.0-floor(i*0.5)*2.0:floor(i*0.5)*2.0+(-9.0);
                enemies[enemy].value[1]=enemies[enemy].value[0];
            }
        }
    }
    else if(sceneFrame==140)startStageTitle();
    else if(sceneFrame==400)
    {
        for(int i=0;i<=9;i++)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                if(i<=1)enemies[enemy].kind=2;
                else if(i<=3)enemies[enemy].kind=1;
                else enemies[enemy].kind=0;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=44;
                enemies[enemy].x=32.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=(9-i)*2;
                enemies[enemy].value[1]=enemies[enemy].value[0]*0.3;
                enemies[enemy].counter[0]=selectDifficulty(5,4,4,4,0,0);
            }
        }
    }
    else if(sceneFrame==520)
    {
        for(int i=0;i<=9;i++)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                if(i<=1)enemies[enemy].kind=2;
                else if(i<=3)enemies[enemy].kind=1;
                else enemies[enemy].kind=0;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=44;
                enemies[enemy].x=352.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=-(9-i)*2;
                enemies[enemy].value[1]=enemies[enemy].value[0]*0.3;
                enemies[enemy].counter[0]=selectDifficulty(5,4,4,4,0,0);
            }
        }
    }
    else if(sceneFrame==640 || sceneFrame==720 || sceneFrame==1200 || sceneFrame==1320)
    {
        int count,interval;
        if(sceneFrame<=720)
        {
            count=4;
            interval=selectDifficulty(25,14,10,8,0,0);
        }
        else
        {
            count=8;
            interval=selectDifficulty(35,25,16,12,0,0);
        }
        for(int i=0;i<count;i++)
        {
            if(sceneFrame==640 || sceneFrame==1200)
            {
                enemy=allocateBasicEnemy();
                if(enemy!=-1)enemies[enemy].kind=2;
            }
            else
            {
                enemy=allocateBasicEnemy();
                if(enemy!=-1)enemies[enemy].kind=0;
            }
            // The original writes all these fields even if allocation returned -1.
            enemies[enemy].maxHealth=50;
            enemies[enemy].health=50;
            enemies[enemy].unknown28=1;
            enemies[enemy].value[0]=-256.0;
            enemies[enemy].value[1]=128.0;
            enemies[enemy].value[2]=i*6.2831853071796/count;
            enemies[enemy].x=enemies[enemy].value[0]+cos(enemies[enemy].value[2])*100.0;
            enemies[enemy].y=enemies[enemy].value[1]+sin(enemies[enemy].value[2])*100.0;
            enemies[enemy].counter[0]=interval;
            enemies[enemy].update=45;
        }
    }
    else if(sceneFrame==900)
    {
        enemy=allocateBasicEnemy();
        if(enemy!=-1)
        {
            enemies[enemy].kind=5;
            enemies[enemy].maxHealth=2800;
            enemies[enemy].health=2800;
            enemies[enemy].unknown28=1;
            enemies[enemy].update=46;
            enemies[enemy].x=192.0;
            enemies[enemy].y=-20.0;
            enemies[enemy].unknown80=12.0;
            enemies[enemy].value[0]=0.0;
            enemies[enemy].value[1]=selectDifficulty(0.32,0.288,0.26,0.23,0.0,0.0);
            enemies[enemy].value[2]=selectDifficulty(1.3,1.6,2.4,2.8,0.0,0.0);
            enemies[enemy].counter[0]=selectDifficulty(6,5,4,3,0,0);
            enemies[enemy].counter[1]=0;
            enemies[enemy].counter[2]=selectDifficulty(6,7,8,9,0,0);
            enemies[enemy].counter[3]=selectDifficulty(60,50,40,30,0,0);
        }
    }
    else if(sceneFrame>=1480 && sceneFrame<=1620)
    {
        if(sceneFrame%20==0)
        {
            if(sceneFrame==1480)
            {
                scratchCounters[0]=120;
                scratchCounters[1]=200;
                scratchCounters[2]=0;
            }
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=0;
                enemies[enemy].maxHealth=60;
                enemies[enemy].health=60;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=47;
                enemies[enemy].x=scratchCounters[2]*300+42;
                enemies[enemy].y=468.0;
                enemies[enemy].unknown72=2-scratchCounters[2]*4;
                enemies[enemy].counter[0]=selectDifficulty(60,50,40,30,0,0);
                enemies[enemy].counter[1]=nextSequenceValue(enemies[enemy].counter[0]-1);
                scratchCounters[2]=1-scratchCounters[2];
            }
        }
    }
    else if(sceneFrame>=2000 && sceneFrame<=2300)
    {
        if(sceneFrame%15==0)
        {
            if(sceneFrame==1480)scratchCounters[2]=0;
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                enemies[enemy].kind=scratchCounters[2];
                enemies[enemy].maxHealth=scratchCounters[2]>=3?300:150;
                enemies[enemy].health=enemies[enemy].maxHealth;
                enemies[enemy].unknown28=scratchCounters[2]<3?2:1;
                enemies[enemy].update=48;
                enemies[enemy].x=384.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].unknown72=-0.8-sceneFrame%17*0.11;
                enemies[enemy].unknown80=sceneFrame%6*1.5+1.2;
                scratchCounters[2]++;
                if(scratchCounters[2]==5)scratchCounters[2]=0;
            }
        }
    }
    else if(sceneFrame==2500)
    {
        for(int i=0;i<=30;i++)
        {
            enemy=allocateBasicEnemy();
            if(enemy!=-1)
            {
                if(i==0)
                {
                    enemies[enemy].kind=5;
                    enemies[enemy].maxHealth=2000;
                    enemies[enemy].health=2000;
                    enemies[enemy].unknown28=1;
                }
                else if(i<=4)
                {
                    enemies[enemy].kind=4;
                    enemies[enemy].maxHealth=200;
                    enemies[enemy].health=200;
                    enemies[enemy].unknown28=1;
                    enemies[enemy].counter[3]=255;
                    enemies[enemy].counter[4]=255;
                    enemies[enemy].counter[5]=0;
                }
                else if(i<=8)
                {
                    enemies[enemy].kind=3;
                    enemies[enemy].maxHealth=200;
                    enemies[enemy].health=200;
                    enemies[enemy].unknown28=1;
                    enemies[enemy].counter[3]=0;
                    enemies[enemy].counter[4]=255;
                    enemies[enemy].counter[5]=255;
                }
                else if(i<=12)
                {
                    enemies[enemy].kind=2;
                    enemies[enemy].maxHealth=100;
                    enemies[enemy].health=100;
                    enemies[enemy].unknown28=3;
                    enemies[enemy].counter[3]=0;
                    enemies[enemy].counter[4]=255;
                    enemies[enemy].counter[5]=0;
                }
                else if(i<=22)
                {
                    enemies[enemy].kind=1;
                    enemies[enemy].maxHealth=100;
                    enemies[enemy].health=100;
                    enemies[enemy].unknown28=3;
                    enemies[enemy].counter[3]=0;
                    enemies[enemy].counter[4]=0;
                    enemies[enemy].counter[5]=255;
                }
                else
                {
                    enemies[enemy].kind=0;
                    enemies[enemy].maxHealth=100;
                    enemies[enemy].health=100;
                    enemies[enemy].unknown28=3;
                    enemies[enemy].counter[3]=255;
                    enemies[enemy].counter[4]=0;
                    enemies[enemy].counter[5]=0;
                }
                enemies[enemy].update=49;
                enemies[enemy].x=192.0;
                enemies[enemy].y=i==0?-20.0:-35.0-ceil(i/2.0);
                enemies[enemy].unknown80=7.0;
                scratchCounters[0]=selectDifficulty(80,45,28,20,0,0);
                if(i==0)enemies[enemy].value[0]=0.0;
                else if(i%2==1)
                {
                    enemies[enemy].value[0]=(-1.0-floor(i/2.0))*0.5;
                    enemies[enemy].counter[0]=0;
                    enemies[enemy].value[2]=-1.5707963267949+enemies[enemy].value[0];
                }
                else
                {
                    enemies[enemy].value[0]=floor(i/2.0)*0.5;
                    enemies[enemy].counter[0]=scratchCounters[0]/2;
                    enemies[enemy].value[2]=-1.5707963267949+enemies[enemy].value[0];
                }
                enemies[enemy].value[1]=enemies[enemy].value[0];
            }
        }
    }
    else if(sceneFrame==3000)
    {
        enemy=allocateBasicEnemy();
        if(enemy!=-1)
        {
            enemies[enemy].kind=5;
            enemies[enemy].maxHealth=11000;
            enemies[enemy].health=11000;
            enemies[enemy].unknown28=1;
            enemies[enemy].update=50;
            enemies[enemy].x=232.0;
            enemies[enemy].y=-30.0;
            enemies[enemy].counter[0]=selectDifficulty(11,9,7,5,0,0);
            enemies[enemy].counter[1]=255;
            enemies[enemy].counter[2]=selectDifficulty(4,7,11,15,0,0);
            enemies[enemy].value[0]=6.2831853071796/enemies[enemy].counter[2];
            enemies[enemy].value[1]=selectDifficulty(1.5,2.0,2.5,2.8,0.0,0.0);
            enemies[enemy].value[2]=0.0;
            enemies[enemy].value[3]=0.1;
        }
    }
    else if(sceneFrame==3800)
    {
        clearAllProjectiles(100);
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
