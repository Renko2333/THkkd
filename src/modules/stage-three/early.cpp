#include "stage.h"
#include <math.h>
#include "../../shared_state.h"

void stageThreeOpening()
{
    int enemy;
    if(sceneFrame==1) {
        playMusic(7,1);
    }
    else if(sceneFrame==30) {
        for(int i=0;i<=11;i++) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=i%3;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=60;
                enemies[enemy].x=-30.0;
                enemies[enemy].y=80.0;
                enemies[enemy].value[0]=i*0.13+1.3;
                enemies[enemy].value[1]=i*0.04+(-0.07);
                enemies[enemy].value[2]=i*0.2;
            }
        }
        scratchCounters[0]=selectDifficulty(38,30,25,20,0,0);
        scratchValues[0]=5.0;
        scratchValues[1]=0.9;
        scratchValues[2]=selectDifficulty(1.4,2.0,2.2,2.4,0.0,0.0);
    }
    else if(sceneFrame==200) {
        for(int i=0;i<=11;i++) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=i%3;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=60;
                enemies[enemy].x=414.0;
                enemies[enemy].y=150.0;
                enemies[enemy].value[0]=-1.3-i*0.13;
                enemies[enemy].value[1]=i*0.04+(-0.07);
                enemies[enemy].value[2]=-((double)i)*0.2;
            }
        }
    }
    else if(sceneFrame==420) {
        startStageTitle();
    }
    else if(sceneFrame==550) {
        for(int i=0;i<=2;i++) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=5;
                enemies[enemy].maxHealth=10000;
                enemies[enemy].health=10000;
                enemies[enemy].unknown28=1;
                enemies[enemy].update=61;
                enemies[enemy].value[0]=192.0;
                enemies[enemy].value[1]=-160.0;
                enemies[enemy].value[2]=i*2.0943951023932;
                enemies[enemy].value[3]=0.0;
                enemies[enemy].x=enemies[enemy].value[0]+cos(enemies[enemy].value[2])*sin(enemies[enemy].value[3])*128.0;
                enemies[enemy].y=enemies[enemy].value[1]+sin(enemies[enemy].value[2])*sin(enemies[enemy].value[3])*128.0;
                enemies[enemy].counter[0]=selectDifficulty(120,100,80,60,0,0);
                enemies[enemy].count=0;
            }
        }
    }
    else if(sceneFrame>=800 && sceneFrame<=1100) {
        if(sceneFrame%15==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=0;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=62;
                enemies[enemy].value[0]=-30.0;
                enemies[enemy].value[1]=sceneFrame*0.3;
                enemies[enemy].value[2]=sceneFrame*0.1;
                enemies[enemy].x=enemies[enemy].value[0]+sin(enemies[enemy].value[1])*9.0;
                enemies[enemy].y=scratchCounters[1];
            }
            scratchCounters[1]+=9;
        }
        if(sceneFrame==800) {
            scratchCounters[0]=selectDifficulty(35,25,20,16,0,0);
            scratchCounters[1]=30;
            scratchValues[2]=selectDifficulty(1.4,2.0,2.2,2.4,0.0,0.0);
        }
    }
    else if(sceneFrame>=1400 && sceneFrame<=1600) {
        if(sceneFrame%35==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=130;
                enemies[enemy].health=130;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=63;
                enemies[enemy].x=40.0;
                enemies[enemy].y=-30.0;
            }
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=130;
                enemies[enemy].health=130;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=63;
                enemies[enemy].x=222.0;
                enemies[enemy].y=-30.0;
            }
        }
        if(sceneFrame==1400) {
            scratchCounters[0]=selectDifficulty(120,90,40,25,0,0);
            scratchValues[0]=selectDifficulty(1.3,1.8,2.2,2.4,0.0,0.0);
        }
    }
    else if(sceneFrame>=1900 && sceneFrame<=2100) {
        if(sceneFrame%35==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=130;
                enemies[enemy].health=130;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=63;
                enemies[enemy].x=344.0;
                enemies[enemy].y=-30.0;
            }
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=130;
                enemies[enemy].health=130;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=63;
                enemies[enemy].x=162.0;
                enemies[enemy].y=-30.0;
            }
        }
    }
    else if(sceneFrame>=2300 && sceneFrame<=2500) {
        if(sceneFrame%30==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=2;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=64;
                enemies[enemy].x=-30.0;
                enemies[enemy].y=30.0;
                enemies[enemy].value[0]=1.5;
                enemies[enemy].value[1]=0.0;
                enemies[enemy].value[2]=0.01;
                enemies[enemy].count=sceneFrame%19;
            }
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=2;
                enemies[enemy].maxHealth=80;
                enemies[enemy].health=80;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=64;
                enemies[enemy].x=414.0;
                enemies[enemy].y=30.0;
                enemies[enemy].value[0]=-1.5;
                enemies[enemy].value[1]=0.0;
                enemies[enemy].value[2]=0.01;
                enemies[enemy].count=sceneFrame%19;
            }
        }
        if(sceneFrame==2300) {
            scratchCounters[0]=4;
            scratchCounters[1]=26;
            scratchCounters[2]=selectDifficulty(60,50,40,30,0,0);
            scratchValues[0]=selectDifficulty(1.8,2.1,2.4,2.7,0.0,0.0);
        }
    }
    else if(sceneFrame>=2800 && sceneFrame<=3400) {
        if(sceneFrame%78==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=0;
                enemies[enemy].maxHealth=99999999;
                enemies[enemy].health=99999999;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=65;
                enemies[enemy].x=nextSequenceValue(100.0)+30.0;
                enemies[enemy].y=-30.0;
                enemies[enemy].value[0]=-0.5;
                enemies[enemy].value[1]=0.0;
                enemies[enemy].value[2]=255.0;
                enemies[enemy].value[3]=32.0;
                enemies[enemy].value[4]=32.0;
            }
        }
        else if(sceneFrame%78==26) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=99999999;
                enemies[enemy].health=99999999;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=65;
                enemies[enemy].x=354.0-nextSequenceValue(100.0);
                enemies[enemy].y=-30.0;
                enemies[enemy].value[0]=0.5;
                enemies[enemy].value[1]=0.0;
                enemies[enemy].value[2]=32.0;
                enemies[enemy].value[3]=32.0;
                enemies[enemy].value[4]=255.0;
            }
        }
        else if(sceneFrame%78==52) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=2;
                enemies[enemy].maxHealth=99999999;
                enemies[enemy].health=99999999;
                enemies[enemy].unknown28=2;
                enemies[enemy].update=65;
                enemies[enemy].x=nextSequenceValue(100.0)+142.0;
                enemies[enemy].y=-30.0;
                enemies[enemy].value[0]=0.0;
                enemies[enemy].value[1]=-0.5;
                enemies[enemy].value[2]=32.0;
                enemies[enemy].value[3]=255.0;
                enemies[enemy].value[4]=32.0;
            }
        }
    }
    else if(sceneFrame==3700) {
        enemy=allocateBasicEnemy();
        if(enemy!=-1) {
            enemies[enemy].kind=5;
            enemies[enemy].maxHealth=9000;
            enemies[enemy].health=9000;
            enemies[enemy].unknown28=1;
            enemies[enemy].update=66;
            enemies[enemy].x=192.0;
            enemies[enemy].y=-30.0;
            enemies[enemy].value[0]=0.0;
            enemies[enemy].counter[0]=selectDifficulty(24,18,12,8,0,0);
            enemies[enemy].counter[1]=selectDifficulty(60,40,15,10,0,0);
            scratchCounters[0]=enemy;
        }
    }
    else if(sceneFrame>=3701 && sceneFrame<=5500) {
        if(enemies[scratchCounters[0]].active==0) sceneFrame=5900;
    }
    else if(sceneFrame==6000) {
        enemy=allocateBasicEnemy();
        if(enemy!=-1) {
            enemies[enemy].kind=5;
            enemies[enemy].maxHealth=9000;
            enemies[enemy].health=9000;
            enemies[enemy].unknown28=1;
            enemies[enemy].update=67;
            enemies[enemy].x=-30.0;
            enemies[enemy].y=50.0;
            enemies[enemy].counter[0]=selectDifficulty(35,25,15,10,0,0);
            enemies[enemy].value[0]=0.0;
            scratchValues[0]=selectDifficulty(0.19,0.21,0.22,0.23,0.0,0.0);
            scratchCounters[0]=enemy;
        }
    }
    else if(sceneFrame>=6001 && sceneFrame<=8500) {
        if(enemies[scratchCounters[0]].active==0) sceneFrame=8800;
    }
    else if(sceneFrame==9000) clearAllProjectiles(100);
    else if(sceneFrame==9040) {
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
