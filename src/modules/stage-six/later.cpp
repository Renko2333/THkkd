#include "stage.h"
#include <math.h>
void stageSixLaterWaves()
{
    int n;
    if(sceneFrame==100) {
        n=allocateBasicEnemy();
        if(n!=-1) {
            enemies[n].kind=5;
            enemies[n].maxHealth=sceneMultiplier*3000;
            enemies[n].health=enemies[n].maxHealth;
            enemies[n].unknown28=8;
            enemies[n].update=125;
            enemies[n].x=-30.0;
            enemies[n].y=100.0;
            enemies[n].counter[0]=0;
            enemies[n].value[0]=1.0;
        }
        scratchValues[0]=0.0;
    }
    else if(sceneFrame>=660 && sceneFrame<=1200) {
        if(sceneFrame%20==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=0;
                enemies[n].maxHealth=sceneMultiplier*10;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=1;
                enemies[n].update=126;
                enemies[n].x=cos(scratchValues[0])*30.0+434.0;
                enemies[n].y=432.0;
                enemies[n].counter[0]=(int)(sin(scratchValues[0])*127.0+127.0);
            }
            scratchValues[0]+=0.5;
        }
        if(sceneFrame==790) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=4;
                enemies[n].maxHealth=sceneMultiplier*2300;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=127;
                enemies[n].x=-30.0;
                enemies[n].y=20.0;
            }
        }
    }
    else if(sceneFrame==1400 || sceneFrame==1520 || sceneFrame==1640 || sceneFrame==1760) {
        n=allocateBasicEnemy();
        if(n!=-1) {
            enemies[n].kind=5;
            enemies[n].maxHealth=sceneMultiplier*4000;
            enemies[n].health=enemies[n].maxHealth;
            enemies[n].unknown28=1;
            enemies[n].update=128;
            enemies[n].x=414.0;
            enemies[n].y=10.0;
            enemies[n].counter[3]=0;
            if(sceneFrame==1400) {
                enemies[n].counter[0]=0;
                enemies[n].counter[1]=0;
                enemies[n].counter[2]=255;
            }
            else if(sceneFrame==1520) {
                enemies[n].counter[0]=0;
                enemies[n].counter[1]=255;
                enemies[n].counter[2]=0;
            }
            else if(sceneFrame==1640) {
                enemies[n].counter[0]=255;
                enemies[n].counter[1]=255;
                enemies[n].counter[2]=0;
            }
            else {
                enemies[n].counter[0]=255;
                enemies[n].counter[1]=0;
                enemies[n].counter[2]=0;
            }
        }
    }
    else if(sceneFrame>=1900 && sceneFrame<=2300) {
        if(sceneFrame%8==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=0;
                enemies[n].maxHealth=sceneMultiplier*80;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=1;
                enemies[n].update=129;
                enemies[n].x=nextSequenceValue(100.0)*0.1+(-30.0);
                enemies[n].y=nextSequenceValue(300.0)*0.1+(-20.0);
                enemies[n].value[0]=1.3;
            }
        }
    }
    else if(sceneFrame>=2400 && sceneFrame<=2800) {
        if(sceneFrame%8==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=1;
                enemies[n].maxHealth=sceneMultiplier*80;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=1;
                enemies[n].update=130;
                enemies[n].x=414.0-nextSequenceValue(100.0)*0.1;
                enemies[n].y=nextSequenceValue(300.0)*0.1+70.0;
                enemies[n].value[0]=-1.6;
            }
        }
    }
    else if(sceneFrame>=2900 && sceneFrame<=3300) {
        if(sceneFrame%8==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=sceneFrame%16!=0;
                enemies[n].maxHealth=sceneMultiplier*100;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=1;
                enemies[n].update=131;
                enemies[n].x=nextSequenceValue(500.0)*0.1+192.0-25.0;
                enemies[n].y=-20.0;
                enemies[n].value[0]=nextSequenceValue(30.0)*0.01+0.3;
                if(nextSequenceValue(1)!=0) enemies[n].value[0]*=-1.0;
            }
        }
    }
    else if(sceneFrame>=3500 && sceneFrame<=3900) {
        if(sceneFrame%36==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=1;
                enemies[n].maxHealth=sceneMultiplier*100;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=132;
                enemies[n].x=192.0;
                enemies[n].y=-20.0;
                enemies[n].value[0]=3.4;
                enemies[n].value[1]=-0.03;
            }
        }
        else if(sceneFrame%36==18) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=1;
                enemies[n].maxHealth=sceneMultiplier*100;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=132;
                enemies[n].x=192.0;
                enemies[n].y=-20.0;
                enemies[n].value[0]=-3.4;
                enemies[n].value[1]=0.03;
            }
        }
    }
    else if(sceneFrame==4000) {
        n=allocateBasicEnemy();
        if(n!=-1) {
            enemies[n].kind=5;
            enemies[n].maxHealth=sceneMultiplier*5000;
            enemies[n].health=enemies[n].maxHealth;
            enemies[n].unknown28=1;
            enemies[n].update=133;
            enemies[n].x=192.0;
            enemies[n].y=-30.0;
            enemies[n].value[0]=5.0;
            scratchCounters[0]=n;
        }
    }
    else if(sceneFrame>=4001 && sceneFrame<=4998) {
        if(enemies[scratchCounters[0]].active==0) sceneFrame=4999;
    }
    else if(sceneFrame==5000) {
        n=allocateBasicEnemy();
        if(n!=-1) {
            enemies[n].kind=5;
            enemies[n].maxHealth=sceneMultiplier*10000;
            enemies[n].health=enemies[n].maxHealth;
            enemies[n].unknown28=1;
            enemies[n].update=134;
            enemies[n].x=192.0;
            enemies[n].y=-30.0;
            enemies[n].value[0]=5.0;
            scratchCounters[0]=n;
        }
    }
    else if(sceneFrame>=5001 && sceneFrame<=6999) {
        if(enemies[scratchCounters[0]].active==0) sceneFrame=7000;
    }
    else if(sceneFrame==7050) clearAllProjectiles(100);
    else if(sceneFrame==7300) {
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
