#include "stage.h"

void stageFiveOpening()
{
    int enemy;
    if(sceneFrame==1) playMusic(11,1);
    else if(sceneFrame==30) {
        enemy=allocateBasicEnemy();
        if(enemy!=-1) {
            enemies[enemy].kind=1;
            enemies[enemy].maxHealth=sceneMultiplier*9000;
            enemies[enemy].health=enemies[enemy].maxHealth;
            enemies[enemy].unknown28=16;
            enemies[enemy].update=99;
            enemies[enemy].x=112.0;
            enemies[enemy].y=-20.0;
            enemies[enemy].value[1]=0.02;
            enemies[enemy].counter[0]=selectDifficulty(10,12,14,16,0,0);
            scratchCounters[0]=enemy;
        }
    }
    else if(sceneFrame>=31 && sceneFrame<=1999) {
        if(enemies[scratchCounters[0]].active==0) sceneFrame=2000;
    }
    else if(sceneFrame==2100) {
        startStageTitle();
        scratchValues[0]=20.0;
        scratchValues[1]=selectDifficulty(1.2,1.3,1.45,1.6,0.0,0.0);
        scratchValues[2]=selectDifficulty(0.55,0.45,0.35,0.25,0.0,0.0);
        scratchCounters[0]=0;
        scratchCounters[1]=50;
        scratchCounters[2]=selectDifficulty(2,3,6,8,0,0);
        scratchCounters[3]=selectDifficulty(3,4,5,7,0,0);
        scratchCounters[4]=1;
    }
    else if(sceneFrame>=2300 && sceneFrame<=3500) {
        if(sceneFrame%30==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=70;
                enemies[enemy].health=70;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=100;
                enemies[enemy].x=scratchCounters[4]*215+192;
                enemies[enemy].y=scratchValues[0];
                enemies[enemy].value[0]=scratchCounters[4]*(-5.5);
            }
            scratchValues[0]+=20.0;
            if(scratchValues[0]>428.0) {
                scratchValues[0]-=408.0;
                scratchValues[1]+=1.0;
            }
            scratchCounters[4]*=-1;
        }
    }
    else if(sceneFrame>=3700 && sceneFrame<=4000) {
        if(sceneFrame%4==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=1;
                enemies[enemy].health=1;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=101;
                enemies[enemy].x=nextSequenceValue(38400.0)/100.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].counter[0]=0;
                enemies[enemy].counter[1]=0;
                enemies[enemy].value[0]=3.0;
                enemies[enemy].value[1]=0.1-(sceneFrame-3700)*0.00028;
            }
        }
    }
    else if(sceneFrame>=4300 && sceneFrame<=4600) {
        if(sceneFrame%4==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=1;
                enemies[enemy].health=1;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=101;
                enemies[enemy].x=nextSequenceValue(38400.0)/100.0;
                enemies[enemy].y=-20.0;
                enemies[enemy].counter[0]=0;
                enemies[enemy].counter[1]=1;
                enemies[enemy].value[0]=3.0;
                enemies[enemy].value[1]=0.1-(sceneFrame-4300)*0.00028;
            }
        }
    }
    else if(sceneFrame>=4900 && sceneFrame<=5300) {
        if(sceneFrame==4900) scratchValues[0]=selectDifficulty(2.5,2.8,3.1,3.4,0.0,0.0);
        if(sceneFrame%2==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=30;
                enemies[enemy].health=30;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=102;
                enemies[enemy].x=nextSequenceValue(2000.0)/100.0+404.0;
                enemies[enemy].y=nextSequenceValue(18000.0)/100.0+15.0;
                enemies[enemy].counter[0]=selectDifficulty(22,20,18,16,0,0);
                enemies[enemy].value[0]=nextSequenceValue(500.0)/100.0+5.0;
                enemies[enemy].count=nextSequenceValue(enemies[enemy].counter[0]-1);
            }
        }
    }
    else if(sceneFrame>=5500 && sceneFrame<=5900) {
        if(sceneFrame%2==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=0;
                enemies[enemy].maxHealth=30;
                enemies[enemy].health=30;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=103;
                enemies[enemy].x=-20.0-nextSequenceValue(2000.0)/100.0;
                enemies[enemy].y=nextSequenceValue(18000.0)/100.0+15.0;
                enemies[enemy].counter[0]=selectDifficulty(22,20,18,16,0,0);
                enemies[enemy].value[0]=nextSequenceValue(500.0)/100.0+5.0;
                enemies[enemy].count=nextSequenceValue(enemies[enemy].counter[0]-1);
            }
        }
    }
    else if(sceneFrame==6200) clearAllProjectiles(100);
    else if(sceneFrame==6250) {
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
