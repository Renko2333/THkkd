#include "stage.h"
#include <math.h>
#include "../../shared_state.h"
#include <DxLib.h>
#include <string.h>

void stageFourOpening()
{
    int n;
    backgroundValues[0] += sin(backgroundValues[1])*0.003+0.004;
    backgroundValues[2] += sin(backgroundValues[3])*0.003+0.006;
    backgroundValues[4] = sin(backgroundValues[2])*60.0;
    backgroundValues[5] = cos(backgroundValues[0])*backgroundValues[4]+192.0;
    backgroundValues[6] = sin(backgroundValues[0])*backgroundValues[4]+224.0;
    if (sceneFrame==1) playMusic(9,1);
    else if (sceneFrame==30) {
        n=allocateBasicEnemy();
        if (n!=-1) {
            enemies[n].kind=5;
            enemies[n].maxHealth=5100;
            enemies[n].health=5100;
            enemies[n].unknown28=1;
            enemies[n].update=79;
            enemies[n].x=backgroundValues[5];
            enemies[n].y=backgroundValues[6];
            enemies[n].value[0]=40.0;
            enemies[n].value[1]=150.0;
            enemies[n].counter[0]=255;
            enemies[n].counter[1]=0;
            enemies[n].counter[2]=0;
            scratchCounters[0]=n;
        }
        n=allocateBasicEnemy();
        if (n!=-1) {
            enemies[n].kind=5;
            enemies[n].maxHealth=5100;
            enemies[n].health=5100;
            enemies[n].unknown28=1;
            enemies[n].update=79;
            enemies[n].x=backgroundValues[5];
            enemies[n].y=backgroundValues[6];
            enemies[n].value[0]=344.0;
            enemies[n].value[1]=150.0;
            enemies[n].counter[0]=0;
            enemies[n].counter[1]=0;
            enemies[n].counter[2]=255;
            scratchCounters[1]=n;
        }
        n=allocateBasicEnemy();
        if (n!=-1) {
            enemies[n].kind=5;
            enemies[n].maxHealth=5100;
            enemies[n].health=5100;
            enemies[n].unknown28=1;
            enemies[n].update=79;
            enemies[n].x=backgroundValues[5];
            enemies[n].y=backgroundValues[6];
            enemies[n].value[0]=192.0;
            enemies[n].value[1]=70.0;
            enemies[n].counter[0]=0;
            enemies[n].counter[1]=255;
            enemies[n].counter[2]=0;
            scratchCounters[2]=n;
        }
        scratchCounters[3]=selectDifficulty(90,80,70,60,0,0);
        scratchCounters[4]=selectDifficulty(180,160,140,120,0,0);
        scratchValues[0]=2.0;
        scratchValues[1]=0.94;
    }
    else if (sceneFrame>=31 && sceneFrame<=1999) {
        if (enemies[scratchCounters[0]].active==0 && enemies[scratchCounters[1]].active==0 && enemies[scratchCounters[2]].active==0)
            sceneFrame=2000;
    }
    else if (sceneFrame==2100) startStageTitle();
    else if (sceneFrame==2400) {
        n=allocateBasicEnemy();
        if(n!=-1) {
            enemies[n].kind=3;
            enemies[n].maxHealth=1600;
            enemies[n].health=1600;
            enemies[n].unknown28=1;
            enemies[n].update=80;
            enemies[n].x=backgroundValues[5];
            enemies[n].y=backgroundValues[6];
            enemies[n].value[0]=0.0;
            enemies[n].counter[0]=selectDifficulty(34,32,30,28,0,0);
            enemies[n].counter[1]=1;
        }
        n=allocateBasicEnemy();
        if(n!=-1) {
            enemies[n].kind=3;
            enemies[n].maxHealth=1600;
            enemies[n].health=1600;
            enemies[n].unknown28=1;
            enemies[n].update=80;
            enemies[n].x=backgroundValues[5];
            enemies[n].y=backgroundValues[6];
            enemies[n].value[0]=0.0;
            enemies[n].counter[0]=selectDifficulty(34,32,30,28,0,0);
            enemies[n].counter[1]=-1;
        }
    }
    else if(sceneFrame>=2700 && sceneFrame<=3100) {
        if(sceneFrame%41==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=1;
                enemies[n].maxHealth=100;
                enemies[n].health=100;
                enemies[n].unknown28=1;
                enemies[n].update=81;
                enemies[n].x=backgroundValues[5]+30.0;
                enemies[n].y=backgroundValues[6];
                enemies[n].value[0]=1.2;
            }
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=1;
                enemies[n].maxHealth=100;
                enemies[n].health=100;
                enemies[n].unknown28=1;
                enemies[n].update=81;
                enemies[n].x=backgroundValues[5]-30.0;
                enemies[n].y=backgroundValues[6];
                enemies[n].value[0]=-1.2;
            }
        }
    }
    else if(sceneFrame==3500) {
        for(int i=0;i<=9;i++) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=4;
                enemies[n].maxHealth=360+difficulty*50;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=1;
                enemies[n].update=82;
                enemies[n].x=backgroundValues[5];
                enemies[n].y=backgroundValues[6];
                enemies[n].value[0]=cos(i*(3.1415926535898*2/10)+(-3.1415926535898/2))*0.4;
                enemies[n].value[1]=sin(i*(3.1415926535898*2/10)+(-3.1415926535898/2))*0.4;
                enemies[n].counter[0]=selectDifficulty(35,33,31,29,0,0);
            }
        }
    }
    else if(sceneFrame>=3800 && sceneFrame<=4100) {
        if(sceneFrame%41==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=0;
                enemies[n].maxHealth=100;
                enemies[n].health=100;
                enemies[n].unknown28=1;
                enemies[n].update=81;
                enemies[n].x=backgroundValues[5]+30.0;
                enemies[n].y=backgroundValues[6];
                enemies[n].value[0]=1.2;
            }
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=0;
                enemies[n].maxHealth=100;
                enemies[n].health=100;
                enemies[n].unknown28=1;
                enemies[n].update=81;
                enemies[n].x=backgroundValues[5]-30.0;
                enemies[n].y=backgroundValues[6];
                enemies[n].value[0]=-1.2;
            }
        }
    }
    else if(sceneFrame>=4500 && sceneFrame<=4800) {
        if(sceneFrame%50==0) {
            if(sceneFrame==4500) scratchCounters[0]=0;
            double angle=atan2(player.y-backgroundValues[6],player.x-backgroundValues[5]);
            for(int i=0;i<=4;i++) {
                n=allocateBasicEnemy();
                if(n!=-1) {
                    enemies[n].kind=1;
                    enemies[n].maxHealth=360+difficulty*50;
                    enemies[n].health=enemies[n].maxHealth;
                    enemies[n].unknown28=1;
                    enemies[n].update=83;
                    enemies[n].x=backgroundValues[5];
                    enemies[n].y=backgroundValues[6];
                    enemies[n].value[0]=cos(i*(3.1415926535898*2/5)+angle)*1.1;
                    enemies[n].value[1]=sin(i*(3.1415926535898*2/5)+angle)*1.1;
                    enemies[n].counter[0]=selectDifficulty(66,62,58,54,0,0);
                    enemies[n].counter[1]=scratchCounters[0]%enemies[n].counter[0];
                    scratchCounters[0]+=11;
                }
            }
        }
    }
    else if(sceneFrame==5000) {
        n=allocateBasicEnemy();
        if(n!=-1) {
            enemies[n].kind=5;
            enemies[n].maxHealth=4000;
            enemies[n].health=4000;
            enemies[n].unknown28=1;
            enemies[n].update=84;
            enemies[n].x=backgroundValues[5];
            enemies[n].y=backgroundValues[6];
            enemies[n].value[0]=atan2(player.y-enemies[n].y,player.x-enemies[n].x)+3.1415926535898;
            scratchCounters[0]=n;
        }
    }
    else if(sceneFrame>=5001 && sceneFrame<=8999) {
        if(enemies[scratchCounters[0]].active==0) sceneFrame=9000;
    }
    else if(sceneFrame==9400) clearAllProjectiles(100);
    else if(sceneFrame==9500) {
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
