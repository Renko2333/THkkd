#include "../../shared_state.h"
#include "stage.h"
#include <math.h>
#include <string.h>

void stageOneMiddleEncounter()
{
    int enemy=bossState.specialIndex;
    switch(sceneProgress) {
    case 0:
        if(sceneFrame==1) {
            enemy=allocateSpecialEnemy(1);
            enemies[enemy].x=192.0;
            enemies[enemy].y=-30.0;
            enemies[enemy].update=29;
            enemies[enemy].counter[0]=0;
        }
        else if(sceneFrame==10) beginBossIntro();
        else if(sceneFrame==20) createEffect(12,GetColor(0,255,255),enemies[enemy].x,enemies[enemy].y);
        else if(sceneFrame==60) {
            sceneProgress=1;
            sceneFrame=0;
        }
        break;
    case 1:
        if(sceneFrame==1) {
            enemies[enemy].counter[0]=1;
            beginBossPhase(0,30,9000,-10);
            enemies[enemy].value[1]=-1.5707963267949;
            enemies[enemy].counter[1]=0;
            enemies[enemy].counter[2]=0;
            scratchCounters[1]=selectDifficulty(50,30,25,20,0,0);
            scratchValues[0]=3.0;
            scratchValues[1]=0.7;
            scratchValues[2]=selectDifficulty(16.0,14.0,4.0,2.7,0.0,0.0)/scratchCounters[1]+1.0471975511966;
            scratchValues[3]=selectDifficulty(2.1,2.4,2.7,3.0,0.0,0.0);
        }
        break;
    case 2:
        if(sceneFrame==32) {
            switch(difficulty) {
            case 0: strcpy(bossState.phaseDisplayName,"磁符「見えない渦」");break;
            case 1: strcpy(bossState.phaseDisplayName,"磁符「見えない渦」");break;
            case 2: strcpy(bossState.phaseDisplayName,"磁怪「オレゴンヴォーテックス」");break;
            case 3: strcpy(bossState.phaseDisplayName,"磁怪「オレゴンヴォーテックス」");break;
            }
            beginBossPhase(1,40,selectDifficulty(12000,12000,11500,11500,0,0),11);
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=92.0;
            scratchCounters[0]=0;
            scratchCounters[1]=selectDifficulty(100,80,60,50,0,0);
            scratchCounters[2]=selectDifficulty(9,10,11,12,0,0);
            scratchValues[0]=selectDifficulty(75.0,65.0,60.0,55.0,0.0,0.0);
            scratchValues[1]=selectDifficulty(1.3,1.5,1.8,2.0,0.0,0.0);
            scratchValues[2]=selectDifficulty(0.0013,0.0018,0.00185,0.0022,0.0,0.0);
            scratchCounters[3]=difficulty==3?10:8;
            scratchValues[3]=difficulty==3?60:80;
        }
        else if(sceneFrame>=60) {
            if(sceneFrame%scratchCounters[1]==0) {
                double offset=nextSequenceValue(600.0)/10.0-50.0;
                int index;
                int i;
                if(scratchCounters[0]!=0) {
                    scratchCounters[0]=1-scratchCounters[0];
                    for(i=-1;i<=scratchCounters[2];i++) {
                        index=allocateProjectile(0,0,235,0,0,0,255,1,41);
                        if(index!=-1) {
                            bullets[index].x=-6.0;
                            bullets[index].y=i*scratchValues[0]+offset;
                            bullets[index].value[0]=scratchValues[2];
                            bullets[index].update=22;
                        }
                    }
                } else {
                    scratchCounters[0]=1-scratchCounters[0];
                    for(i=-1;i<=scratchCounters[2];i++) {
                        index=allocateProjectile(0,0,0,16,255,0,255,1,41);
                        if(index!=-1) {
                            bullets[index].x=-6.0;
                            bullets[index].y=i*scratchValues[0]+offset;
                            bullets[index].value[0]=-scratchValues[2];
                            bullets[index].update=22;
                        }
                    }
                }
                if(difficulty>=2) {
                    double offset=nextSequenceValue(420.0)/10.0-21.0;
                    if(scratchCounters[0]!=0) {
                        for(i=-1;i<=scratchCounters[3];i++) {
                            index=allocateProjectile(0,0,235,0,0,0,255,1,41);
                            if(index!=-1) {
                                bullets[index].x=i*scratchValues[3]+offset;
                                bullets[index].y=-6.0;
                                bullets[index].value[0]=scratchValues[2];
                                bullets[index].update=23;
                            }
                        }
                    } else {
                        for(i=-1;i<=scratchCounters[3];i++) {
                            index=allocateProjectile(0,0,0,16,255,0,255,1,41);
                            if(index!=-1) {
                                bullets[index].x=i*scratchValues[3]+offset;
                                bullets[index].y=-6.0;
                                bullets[index].value[0]=-scratchValues[2];
                                bullets[index].update=23;
                            }
                        }
                    }
                }
            }
            if(sceneFrame%220==210) {
                enemies[enemy].value[0]=nextSequenceValue(160.0)+192.0-80.0;
                enemies[enemy].value[1]=nextSequenceValue(60.0)+140.0-30.0;
            }
        }
        break;
    case 3:
        if(sceneFrame==32) {
            enemies[enemy].value[0]=enemies[enemy].x<192.0?-100:484;
            enemies[enemy].value[1]=-160.0;
            enemies[enemy].value[2]=45.0;
            enemies[enemy].value[3]=35.0;
            enemies[enemy].count=0;
            enemies[enemy].update=17;
        }
        else if(sceneFrame==114) removeBoss(2);
        else if(sceneFrame==128) {
            subMode++;
            sceneProgress=0;
            sceneFrame=0;
        }
        break;
    }
}

void stageOneLaterWaves()
{
    int enemy;
    if(sceneFrame>=60 && sceneFrame<=130) {
        if(sceneFrame%11==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=0;
                enemies[enemy].maxHealth=60;
                enemies[enemy].health=60;
                enemies[enemy].update=30;
                enemies[enemy].unknown28=1;
                enemies[enemy].x=404.0;
                enemies[enemy].y=(sceneFrame%7)*28+10;
                enemies[enemy].value[0]=-4.0;
                enemies[enemy].value[1]=nextSequenceValue(6283.0)*0.001;
            }
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=1;
                enemies[enemy].maxHealth=60;
                enemies[enemy].health=60;
                enemies[enemy].update=31;
                enemies[enemy].unknown28=1;
                enemies[enemy].x=-20.0;
                enemies[enemy].y=(sceneFrame%7)*28+10;
                enemies[enemy].value[0]=4.0;
                enemies[enemy].value[1]=nextSequenceValue(6283.0)*0.001;
            }
        }
    }
    else if(sceneFrame>=380 && sceneFrame<=550) {
        if(sceneFrame%20==0) {
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=2;
                enemies[enemy].maxHealth=90;
                enemies[enemy].health=90;
                enemies[enemy].update=32;
                enemies[enemy].unknown28=1;
                enemies[enemy].x=sceneFrame%40==0?90:40;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=8.0;
                enemies[enemy].value[1]=nextSequenceValue(6283.0)*0.001;
            }
            enemy=allocateBasicEnemy();
            if(enemy!=-1) {
                enemies[enemy].kind=2;
                enemies[enemy].maxHealth=90;
                enemies[enemy].health=90;
                enemies[enemy].update=32;
                enemies[enemy].unknown28=1;
                enemies[enemy].x=sceneFrame%40==0?294:344;
                enemies[enemy].y=-20.0;
                enemies[enemy].value[0]=8.0;
                enemies[enemy].value[1]=nextSequenceValue(6283.0)*0.001;
            }
        }
    }
    else if(sceneFrame==800) {
        enemy=allocateBasicEnemy();
        if(enemy!=-1) {
            enemies[enemy].kind=3;
            enemies[enemy].maxHealth=170000;
            enemies[enemy].health=170000;
            enemies[enemy].update=33;
            enemies[enemy].unknown28=3;
            enemies[enemy].x=192.0;
            enemies[enemy].y=-20.0;
            enemies[enemy].value[0]=10.0;
        }
    }
    else if(sceneFrame==1200) {
        enemy=allocateBasicEnemy();
        if(enemy!=-1) {
            enemies[enemy].kind=4;
            enemies[enemy].maxHealth=250000;
            enemies[enemy].health=250000;
            enemies[enemy].update=34;
            enemies[enemy].unknown28=2;
            enemies[enemy].x=192.0;
            enemies[enemy].y=-20.0;
            enemies[enemy].counter[0]=0;
            enemies[enemy].value[0]=25.0;
            enemies[enemy].value[2]=selectDifficulty(1.7,1.9,2.1,2.3,0.0,0.0);
        }
    }
    else if(sceneFrame==1700) {
        enemy=allocateBasicEnemy();
        if(enemy!=-1) {
            enemies[enemy].kind=5;
            enemies[enemy].maxHealth=250000;
            enemies[enemy].health=250000;
            enemies[enemy].update=35;
            enemies[enemy].unknown28=1;
            enemies[enemy].x=192.0;
            enemies[enemy].y=-20.0;
            enemies[enemy].counter[0]=selectDifficulty(50,30,25,20,0,0);
            enemies[enemy].counter[1]=0;
            enemies[enemy].value[0]=12.0;
            enemies[enemy].value[1]=selectDifficulty(1.5,1.7,1.9,2.1,0.0,0.0);
        }
    }
    else if(sceneFrame==2200) clearAllProjectiles(100);
    else if(sceneFrame==2240) {
        subMode++;
        sceneProgress=0;
        sceneFrame=0;
    }
}
