#include "stage.h"
#include <math.h>
void stageSixOpening()
{
    int n;
    if(sceneFrame==1) playMusic(13,1);
    else if(sceneFrame==30) {
        n=allocateBasicEnemy();
        if(n!=-1) {
            enemies[n].kind=4;
            enemies[n].maxHealth=8500;
            enemies[n].health=8500;
            enemies[n].unknown28=1;
            enemies[n].update=118;
            enemies[n].x=192.0;
            enemies[n].y=-20.0;
            enemies[n].unknown72=192.0;
            enemies[n].unknown80=100.0;
            scratchCounters[2]=n;
        }
        int rightIndex=allocateBasicEnemy();
        if(rightIndex!=-1) {
            enemies[rightIndex].kind=3;
            enemies[rightIndex].maxHealth=8500;
            enemies[rightIndex].health=8500;
            enemies[rightIndex].unknown28=1;
            enemies[rightIndex].update=118;
            enemies[rightIndex].x=404.0;
            enemies[rightIndex].y=60.0;
            enemies[rightIndex].unknown72=252.0;
            enemies[rightIndex].unknown80=140.0;
            scratchCounters[3]=rightIndex;
        }
        int leftIndex=allocateBasicEnemy();
        if(leftIndex!=-1) {
            enemies[leftIndex].kind=3;
            enemies[leftIndex].maxHealth=8500;
            enemies[leftIndex].health=8500;
            enemies[leftIndex].unknown28=1;
            enemies[leftIndex].update=118;
            enemies[leftIndex].x=-20.0;
            enemies[leftIndex].y=60.0;
            enemies[leftIndex].unknown72=132.0;
            enemies[leftIndex].unknown80=140.0;
            scratchCounters[4]=leftIndex;
        }
    }
    else if(sceneFrame>=31 && sceneFrame<=1999) {
        if(enemies[scratchCounters[2]].active==0 || enemies[scratchCounters[3]].active==0 || enemies[scratchCounters[4]].active==0) {
            sceneFrame=2000;
            enemies[scratchCounters[2]].health=0;
            enemies[scratchCounters[3]].health=0;
            enemies[scratchCounters[4]].health=0;
            checkEnemyDeath(scratchCounters[2]);
            checkEnemyDeath(scratchCounters[3]);
            checkEnemyDeath(scratchCounters[4]);
        }
        nextSequenceValue(1.0);
        if(CheckStatePadOrKey(configpad.left)>0) nextSequenceValue(1.0);
        if(CheckStatePadOrKey(configpad.right)>0) {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if(CheckStatePadOrKey(configpad.up)>0) {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if(CheckStatePadOrKey(configpad.down)>0) {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if(CheckStatePadOrKey(configpad.slow)>0) {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
    }
    else if(sceneFrame==2070) {
        startStageTitle();
        scratchValues[0]=3.1415926535898/2;
    }
    else if(sceneFrame>=2300 && sceneFrame<=2700) {
        if(sceneFrame%40==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=3;
                enemies[n].maxHealth=sceneMultiplier*300;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=119;
                enemies[n].x=cos(scratchValues[0])*80.0+272.0;
                enemies[n].y=-20.0;
                enemies[n].value[0]=40.0;
                enemies[n].value[1]=nextSequenceValue(6283.0)*0.001;
                enemies[n].value[2]=0.4;
                if(nextSequenceValue(1)!=0) enemies[n].value[2]*=-1.0;
            }
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=4;
                enemies[n].maxHealth=sceneMultiplier*300;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=119;
                enemies[n].x=cos(scratchValues[0])*80.0+112.0;
                enemies[n].y=-20.0;
                enemies[n].value[0]=40.0;
                enemies[n].value[1]=nextSequenceValue(6283.0)*0.001;
                enemies[n].value[2]=0.4;
                if(nextSequenceValue(1)!=0) enemies[n].value[2]*=-1.0;
            }
            scratchValues[0]+=0.98;
        }
        if(CheckStatePadOrKey(configpad.left)>0) {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if(CheckStatePadOrKey(configpad.right)>0) {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if(CheckStatePadOrKey(configpad.up)>0) {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if(CheckStatePadOrKey(configpad.down)>0) {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if(CheckStatePadOrKey(configpad.slow)>0) nextSequenceValue(1.0);
        if(sceneFrame==2700) sceneFrame=3000;
    }
    else if(sceneFrame==3300) {
        scratchValues[0]=3.0;
        scratchValues[1]=0.92;
        n=allocateBasicEnemy();
        if(n!=-1) {
            enemies[n].kind=0;
            enemies[n].maxHealth=sceneMultiplier*2400;
            enemies[n].health=enemies[n].maxHealth;
            enemies[n].unknown28=8;
            enemies[n].update=120;
            enemies[n].x=414.0;
            enemies[n].y=10.0;
            enemies[n].value[0]=1.9;
            enemies[n].value[1]=-2.2;
            enemies[n].value[2]=-0.07;
            enemies[n].counter[0]=24;
        }
    }
    else if(sceneFrame==3660) {
        scratchValues[0]=3.0;
        scratchValues[1]=0.92;
        n=allocateBasicEnemy();
        if(n!=-1) {
            enemies[n].kind=1;
            enemies[n].maxHealth=sceneMultiplier*2400;
            enemies[n].health=enemies[n].maxHealth;
            enemies[n].unknown28=8;
            enemies[n].update=121;
            enemies[n].x=-30.0;
            enemies[n].y=10.0;
            enemies[n].value[0]=1.9;
            enemies[n].value[1]=-2.2;
            enemies[n].value[2]=-0.07;
            enemies[n].value[3]=0.0;
            enemies[n].value[4]=0.05;
            enemies[n].value[5]=4.084070449666741;
            enemies[n].counter[0]=4;
        }
    }
    else if(sceneFrame>=4100 && sceneFrame<=4400) {
        if(sceneFrame%120==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=0;
                enemies[n].maxHealth=sceneMultiplier*400;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=4;
                enemies[n].update=120;
                enemies[n].x=414.0;
                enemies[n].y=10.0;
                enemies[n].value[0]=1.9;
                enemies[n].value[1]=-2.2;
                enemies[n].value[2]=-0.07;
                enemies[n].counter[0]=90;
            }
        }
        else if(sceneFrame%120==60) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=1;
                enemies[n].maxHealth=sceneMultiplier*400;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=4;
                enemies[n].update=121;
                enemies[n].x=-30.0;
                enemies[n].y=10.0;
                enemies[n].value[0]=1.9;
                enemies[n].value[1]=-2.2;
                enemies[n].value[2]=-0.07;
                enemies[n].value[3]=0.0;
                enemies[n].value[4]=0.05;
                enemies[n].value[5]=4.084070449666741;
                enemies[n].counter[0]=10;
            }
        }
        if(sceneFrame==4400) sceneFrame=4600;
    }
    else if(sceneFrame>=5000 && sceneFrame<=5200) {
        if(sceneFrame%50==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=0;
                enemies[n].maxHealth=sceneMultiplier*150;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=122;
                enemies[n].value[0]=3.1415926535898;
                enemies[n].value[1]=-0.015;
                enemies[n].value[2]=290.0;
                enemies[n].value[3]=192.0;
                enemies[n].value[4]=-30.0;
                enemies[n].counter[0]=(int)abs(3.1415926535898/enemies[n].value[1]);
                enemies[n].x=enemies[n].value[3]+cos(enemies[n].value[0])*enemies[n].value[2];
                enemies[n].y=enemies[n].value[4]+sin(enemies[n].value[0])*enemies[n].value[2];
            }
        }
        else if(sceneFrame%50==25) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=2;
                enemies[n].maxHealth=sceneMultiplier*150;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=122;
                enemies[n].value[0]=3.1415926535898;
                enemies[n].value[1]=-0.015;
                enemies[n].value[2]=250.0;
                enemies[n].value[3]=192.0;
                enemies[n].value[4]=-30.0;
                enemies[n].counter[0]=(int)abs(3.1415926535898/enemies[n].value[1]);
                enemies[n].x=enemies[n].value[3]+cos(enemies[n].value[0])*enemies[n].value[2];
                enemies[n].y=enemies[n].value[4]+sin(enemies[n].value[0])*enemies[n].value[2];
            }
        }
        if(sceneFrame==5200) sceneFrame=5300;
    }
    else if(sceneFrame>=5500 && sceneFrame<=5700) {
        if(sceneFrame%50==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=0;
                enemies[n].maxHealth=sceneMultiplier*150;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=122;
                enemies[n].value[0]=3.1415926535898*3/2;
                enemies[n].value[1]=-0.015;
                enemies[n].value[2]=260.0;
                enemies[n].value[3]=414.0;
                enemies[n].value[4]=224.0;
                enemies[n].counter[0]=(int)abs(3.1415926535898/enemies[n].value[1]);
                enemies[n].x=enemies[n].value[3]+cos(enemies[n].value[0])*enemies[n].value[2];
                enemies[n].y=enemies[n].value[4]+sin(enemies[n].value[0])*enemies[n].value[2];
            }
        }
        else if(sceneFrame%50==25) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=2;
                enemies[n].maxHealth=sceneMultiplier*150;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=122;
                enemies[n].value[0]=3.1415926535898*3/2;
                enemies[n].value[1]=-0.015;
                enemies[n].value[2]=220.0;
                enemies[n].value[3]=414.0;
                enemies[n].value[4]=224.0;
                enemies[n].counter[0]=(int)abs(3.1415926535898/enemies[n].value[1]);
                enemies[n].x=enemies[n].value[3]+cos(enemies[n].value[0])*enemies[n].value[2];
                enemies[n].y=enemies[n].value[4]+sin(enemies[n].value[0])*enemies[n].value[2];
            }
        }
        if(sceneFrame==5700) sceneFrame=5800;
    }
    else if(sceneFrame>=6000 && sceneFrame<=6200) {
        if(sceneFrame%50==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=0;
                enemies[n].maxHealth=sceneMultiplier*150;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=122;
                enemies[n].value[0]=0.0;
                enemies[n].value[1]=-0.015;
                enemies[n].value[2]=290.0;
                enemies[n].value[3]=192.0;
                enemies[n].value[4]=478.0;
                enemies[n].counter[0]=(int)abs(3.1415926535898/enemies[n].value[1]);
                enemies[n].x=enemies[n].value[3]+cos(enemies[n].value[0])*enemies[n].value[2];
                enemies[n].y=enemies[n].value[4]+sin(enemies[n].value[0])*enemies[n].value[2];
            }
        }
        else if(sceneFrame%50==25) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=2;
                enemies[n].maxHealth=sceneMultiplier*150;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=122;
                enemies[n].value[0]=0.0;
                enemies[n].value[1]=-0.015;
                enemies[n].value[2]=250.0;
                enemies[n].value[3]=192.0;
                enemies[n].value[4]=478.0;
                enemies[n].counter[0]=(int)abs(3.1415926535898/enemies[n].value[1]);
                enemies[n].x=enemies[n].value[3]+cos(enemies[n].value[0])*enemies[n].value[2];
                enemies[n].y=enemies[n].value[4]+sin(enemies[n].value[0])*enemies[n].value[2];
            }
        }
        if(sceneFrame==6200) sceneFrame=6300;
    }
    else if(sceneFrame>=6500 && sceneFrame<=6700) {
        if(sceneFrame%50==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=0;
                enemies[n].maxHealth=sceneMultiplier*150;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=122;
                enemies[n].value[0]=3.1415926535898/2;
                enemies[n].value[1]=-0.015;
                enemies[n].value[2]=260.0;
                enemies[n].value[3]=-30.0;
                enemies[n].value[4]=224.0;
                enemies[n].counter[0]=(int)abs(3.1415926535898/enemies[n].value[1]);
                enemies[n].x=enemies[n].value[3]+cos(enemies[n].value[0])*enemies[n].value[2];
                enemies[n].y=enemies[n].value[4]+sin(enemies[n].value[0])*enemies[n].value[2];
            }
        }
        else if(sceneFrame%50==25) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=2;
                enemies[n].maxHealth=sceneMultiplier*150;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=2;
                enemies[n].update=122;
                enemies[n].value[0]=3.1415926535898/2;
                enemies[n].value[1]=-0.015;
                enemies[n].value[2]=220.0;
                enemies[n].value[3]=-30.0;
                enemies[n].value[4]=224.0;
                enemies[n].counter[0]=(int)abs(3.1415926535898/enemies[n].value[1]);
                enemies[n].x=enemies[n].value[3]+cos(enemies[n].value[0])*enemies[n].value[2];
                enemies[n].y=enemies[n].value[4]+sin(enemies[n].value[0])*enemies[n].value[2];
            }
        }
        if(sceneFrame==6700) sceneFrame=6800;
    }
    else if(sceneFrame==7050) {
        n=allocateBasicEnemy();
        if(n!=-1) {
            enemies[n].kind=5;
            enemies[n].maxHealth=sceneMultiplier*5000;
            enemies[n].health=enemies[n].maxHealth;
            enemies[n].unknown28=1;
            enemies[n].update=123;
            enemies[n].x=224.0;
            enemies[n].y=-40.0;
            enemies[n].value[0]=0.0;
            enemies[n].value[1]=0.0;
        }
    }
    else if(sceneFrame>=7200 && sceneFrame<=7800) {
        if(sceneFrame%40==0) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=0;
                enemies[n].maxHealth=sceneMultiplier*100;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=1;
                enemies[n].update=124;
                enemies[n].x=404.0;
                enemies[n].y=0.0;
                enemies[n].value[0]=-1.0;
                enemies[n].value[1]=-0.06;
            }
        }
        else if(sceneFrame%40==20) {
            n=allocateBasicEnemy();
            if(n!=-1) {
                enemies[n].kind=1;
                enemies[n].maxHealth=sceneMultiplier*100;
                enemies[n].health=enemies[n].maxHealth;
                enemies[n].unknown28=1;
                enemies[n].update=124;
                enemies[n].x=-20.0;
                enemies[n].y=0.0;
                enemies[n].value[0]=1.0;
                enemies[n].value[1]=0.06;
            }
        }
    }
    else if(sceneFrame==8000) clearAllProjectiles(100);
    else if(sceneFrame==8100) {
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
