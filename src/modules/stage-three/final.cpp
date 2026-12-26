#include "../../shared_state.h"
#include "stage.h"
#include <math.h>
#include <string.h>
extern void approachValue(double*,double,double);

void stageThreeFinalEncounter()
{
    int enemy=bossState.specialIndex;
    switch(sceneProgress) {
    case 0:
        if(sceneFrame==1) {
            scratchCounters[0]=selectCharacter(255,64,64);
            scratchCounters[1]=selectCharacter(64,64,255);
            scratchCounters[2]=selectCharacter(64,255,64);
            scratchCounters[10]=selectCharacter(64,64,255);
            scratchCounters[11]=selectCharacter(64,255,64);
            scratchCounters[12]=selectCharacter(255,64,64);
            scratchCounters[20]=selectCharacter(64,255,64);
            scratchCounters[21]=selectCharacter(255,64,64);
            scratchCounters[22]=selectCharacter(64,64,255);
            initializeDialogue(7);
        }
        break;
    case 1:
        if(sceneFrame==1) beginBossIntro();
        else if(sceneFrame==41)
            createEffect(12,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),enemies[enemy].x,enemies[enemy].y);
        else if(sceneFrame==61) {
            createEffect(12,GetColor(scratchCounters[20],scratchCounters[21],scratchCounters[22]),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].unknown44=3;
            enemies[enemy].unknown48=0;
            enemies[enemy].unknown52=0;
        }
        else if(sceneFrame==101) {
            bossState.specialDisplayValue=255;
            beginBossPhase(0,40,sceneMultiplier*12000,-10);
            enemies[enemy].update=74;
            enemies[enemy].value[0]=0.0;
            enemies[enemy].value[1]=0.0;
            enemies[enemy].counter[0]=selectDifficulty(90,80,70,60,0,0);
            enemies[enemy].value[2]=selectDifficulty(16,12,15,13,0,0);
            scratchCounters[3]=0;
        }
        break;
    case 2:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=70.0;
        }
        else if(sceneFrame==21) {
            enemies[enemy].update=77;
            enemies[enemy].unknown44=3;
            enemies[enemy].unknown48=0;
            enemies[enemy].unknown52=0;
            int index;
            if(difficulty<=1) {
                index=allocateProjectile(22,1,scratchCounters[10],scratchCounters[11],scratchCounters[12],0,255,1,41);
                if(index!=-1) {
                    bullets[index].counter[0]=selectCharacter(1,2,0);
                    bullets[index].counter[1]=0;
                    bullets[index].counter[2]=-1;
                    bullets[index].value[0]=0.0;
                    bullets[index].value[1]=0.0;
                    bullets[index].value[2]=44.0;
                    bullets[index].value[3]=-0.07;
                    bullets[index].x=102.0;
                    bullets[index].y=bullets[index].value[2];
                    bullets[index].update=55;
                    bullets[index].clearProtection=1;
                }
                index=allocateProjectile(22,1,scratchCounters[20],scratchCounters[21],scratchCounters[22],0,255,1,41);
                if(index!=-1) {
                    bullets[index].counter[0]=selectCharacter(2,0,1);
                    bullets[index].counter[1]=1;
                    bullets[index].counter[2]=-2;
                    bullets[index].value[0]=3.1415926535898;
                    bullets[index].value[1]=0.0;
                    bullets[index].value[2]=404.0;
                    bullets[index].value[3]=0.07;
                    bullets[index].x=282.0;
                    bullets[index].y=bullets[index].value[2];
                    bullets[index].update=55;
                    bullets[index].clearProtection=1;
                }
            }
            else {
                index=allocateProjectile(22,1,scratchCounters[10],scratchCounters[11],scratchCounters[12],0,255,1,41);
                if(index!=-1) {
                    bullets[index].counter[0]=selectCharacter(1,2,0);
                    bullets[index].counter[1]=0;
                    bullets[index].counter[2]=-1;
                    bullets[index].value[0]=3.1415926535898;
                    bullets[index].value[1]=0.0;
                    bullets[index].value[2]=44.0;
                    bullets[index].value[3]=-0.07;
                    bullets[index].x=172.0;
                    bullets[index].y=bullets[index].value[2];
                    bullets[index].update=55;
                    bullets[index].clearProtection=1;
                    bullets[index].counter[8]=0;
                    bullets[index].counter[9]=0;
                }
                index=allocateProjectile(22,1,scratchCounters[20],scratchCounters[21],scratchCounters[22],0,255,1,41);
                if(index!=-1) {
                    bullets[index].counter[0]=selectCharacter(2,0,1);
                    bullets[index].counter[1]=1;
                    bullets[index].counter[2]=-1;
                    bullets[index].value[0]=0.0;
                    bullets[index].value[1]=0.0;
                    bullets[index].value[2]=44.0;
                    bullets[index].value[3]=-0.07;
                    bullets[index].x=212.0;
                    bullets[index].y=bullets[index].value[2];
                    bullets[index].update=55;
                    bullets[index].clearProtection=1;
                    bullets[index].counter[8]=0;
                    bullets[index].counter[9]=0;
                }
            }
            scratchCounters[3]=selectDifficulty(9,6,4,3,0,0);
            scratchValues[0]=-1.5707963267949;
            scratchValues[1]=0.0;
            scratchValues[2]=selectDifficulty(1.6,2.0,2.5,2.8,0.0,0.0);
            scratchValues[3]=selectDifficulty(0.35,0.35,0.56,0.56,0.0,0.0);
        }
        else if(sceneFrame==61) {
            switch(difficulty) {
            case 0:strcpy(bossState.phaseDisplayName,"陽炎「かぎろひの燃ゆる春」");break;
            case 1:strcpy(bossState.phaseDisplayName,"陽炎「かぎろひの燃ゆる春」");break;
            case 2:strcpy(bossState.phaseDisplayName,"気楼「幻の楼閣」");break;
            case 3:strcpy(bossState.phaseDisplayName,"気楼「幻の楼閣」");break;
            }
            beginBossPhase(1,50,sceneMultiplier*12000,43);
        }
        else if(sceneFrame==130) {
            if(difficulty<=1) {
                createEffect(10,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),102.0,44.0);
                createEffect(10,GetColor(scratchCounters[20],scratchCounters[21],scratchCounters[22]),282.0,404.0);
            } else {
                createEffect(10,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),172.0,44.0);
                createEffect(10,GetColor(scratchCounters[20],scratchCounters[21],scratchCounters[22]),212.0,44.0);
            }
        }
        break;
    case 3:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=100.0;
        }
        else if(sceneFrame==61) {
            createEffect(12,GetColor(scratchCounters[20],scratchCounters[21],scratchCounters[22]),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].unknown44=3;
            enemies[enemy].unknown48=0;
            enemies[enemy].unknown52=0;
        }
        else if(sceneFrame==101) {
            beginBossPhase(0,40,sceneMultiplier*9000,-10);
            enemies[enemy].x=192.0;
            enemies[enemy].y=100.0;
            enemies[enemy].update=75;
            enemies[enemy].value[0]=0.0;
            enemies[enemy].value[1]=0.0;
            enemies[enemy].value[2]=selectDifficulty(1.7,2.6,2.9,3.2,0.0,0.0);
            enemies[enemy].value[3]=selectDifficulty(1.2,1.6,1.7,1.8,0.0,0.0);
            enemies[enemy].counter[0]=selectDifficulty(5,4,3,3,0,0);
            enemies[enemy].counter[1]=selectDifficulty(9,7,5,4,0,0);
            enemies[enemy].counter[2]=selectDifficulty(7,4,3,3,0,0);
            scratchCounters[3]=0;
        }
        else if(sceneFrame==161) {
            createEffect(12,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].unknown44=3;
            enemies[enemy].unknown48=0;
            enemies[enemy].unknown52=0;
        }
        break;
    case 4:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=224.0;
        }
        else if(sceneFrame==61)
            createEffect(12,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),enemies[enemy].x,enemies[enemy].y);
        else if(sceneFrame==81) {
            createEffect(12,GetColor(scratchCounters[20],scratchCounters[21],scratchCounters[22]),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].unknown44=3;
            enemies[enemy].unknown48=0;
            enemies[enemy].unknown52=0;
            enemies[enemy].update=0;
            enemies[enemy].x=192.0;
            enemies[enemy].y=224.0;
            int index=allocateProjectile(22,1,scratchCounters[10],scratchCounters[11],scratchCounters[12],0,255,1,41);
            if(index!=-1) {
                bullets[index].counter[0]=selectCharacter(1,2,0);
                bullets[index].counter[1]=0;
                bullets[index].x=282.0;
                bullets[index].y=224.0;
                bullets[index].update=57;
                bullets[index].clearProtection=1;
                bullets[index].counter[8]=0;
                bullets[index].counter[9]=0;
                if(bullets[index].counter[0]==0) {
                    bullets[index].moveX=-4.05;
                    bullets[index].moveY=-1.7;
                }
                else if(bullets[index].counter[0]==1) {
                    bullets[index].moveX=3.5;
                    bullets[index].moveY=2.7;
                }
                else {
                    bullets[index].moveX=5.51;
                    bullets[index].moveY=0.0;
                }
            }
            index=allocateProjectile(22,1,scratchCounters[20],scratchCounters[21],scratchCounters[22],0,255,1,41);
            if(index!=-1) {
                bullets[index].counter[0]=selectCharacter(2,0,1);
                bullets[index].counter[1]=1;
                bullets[index].x=102.0;
                bullets[index].y=224.0;
                bullets[index].update=57;
                bullets[index].clearProtection=1;
                bullets[index].counter[8]=0;
                bullets[index].counter[9]=0;
                if(bullets[index].counter[0]==0) {
                    bullets[index].moveX=-4.05;
                    bullets[index].moveY=-1.7;
                }
                else if(bullets[index].counter[0]==1) {
                    bullets[index].moveX=3.5;
                    bullets[index].moveY=2.7;
                }
                else {
                    bullets[index].moveX=5.51;
                    bullets[index].moveY=0.0;
                }
            }
            scratchCounters[3]=selectDifficulty(18,15,10,9,0,0);
            scratchValues[2]=0.0;
            scratchValues[3]=3.1415926535898;
            scratchValues[4]=selectDifficulty(-0.0038,-0.0055,0.004,0.0045,0.0,0.0);
            scratchValues[5]=selectDifficulty(-0.0038,-0.0055,-0.004,-0.0045,0.0,0.0);
            scratchValues[6]=selectDifficulty(1.2,1.4,2.3,2.5,0.0,0.0);
            scratchValues[0]=sin(scratchValues[2])*scratchValues[4]+scratchValues[4];
            scratchValues[1]=sin(scratchValues[3])*scratchValues[5]+scratchValues[5];
        }
        else if(sceneFrame==121) {
            switch(difficulty) {
            case 0:strcpy(bossState.phaseDisplayName,"幻覚「アイソレーションタンク」");break;
            case 1:strcpy(bossState.phaseDisplayName,"幻覚「アイソレーションタンク」");break;
            case 2:strcpy(bossState.phaseDisplayName,"混乱「海と空の混沌」");break;
            case 3:strcpy(bossState.phaseDisplayName,"混乱「海と空の混沌」");break;
            }
            beginBossPhase(1,50,sceneMultiplier*24000,47);
            int index;
            double dx,dy;
            for(int i=0;i<=7;i++) {
                index=allocateProjectile(2,2,scratchCounters[10+(i%2)*10],scratchCounters[11+(i%2)*10],scratchCounters[12+(i%2)*10],2,255,1,41);
                if(index!=-1) {
                    bullets[index].x=cos(i*0.78539816339745)*48.0+192.0;
                    bullets[index].y=sin(i*0.78539816339745)*48.0+224.0;
                    bullets[index].update=58;
                    dx=bullets[index].x-192.0;
                    dy=bullets[index].y-224.0;
                    bullets[index].value[0]=atan2(dy,dx);
                    bullets[index].value[1]=sqrt(dx*dx+dy*dy);
                    bullets[index].value[2]=3.1415926535898;
                    bullets[index].counter[1]=-(i%2)-1;
                    bullets[index].clearProtection=1;
                    bullets[index].count=-99999;
                }
            }
        }
        else if(sceneFrame==130) {
            createEffect(10,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),282.0,224.0);
            createEffect(10,GetColor(scratchCounters[20],scratchCounters[21],scratchCounters[22]),102.0,224.0);
        }
        if(sceneFrame>=81) {
            if(difficulty<=1) {
                scratchValues[0]=scratchValues[4]*scratchValues[6]+sin(scratchValues[2])*scratchValues[4];
                scratchValues[1]=scratchValues[5]*scratchValues[6]+sin(scratchValues[3])*scratchValues[5];
                scratchValues[2]+=0.011;
                scratchValues[3]+=0.011;
            } else {
                scratchValues[0]=scratchValues[4]*scratchValues[6]+sin(scratchValues[2])*scratchValues[4];
                scratchValues[1]=scratchValues[5]*scratchValues[6]+sin(scratchValues[3])*scratchValues[5];
                scratchValues[2]+=0.011;
                scratchValues[3]+=0.011;
            }
        }
        break;
    case 5:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=224.0;
        }
        else if(sceneFrame==41)
            createEffect(12,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),enemies[enemy].x,enemies[enemy].y);
        else if(sceneFrame==61) {
            createEffect(12,GetColor(scratchCounters[20],scratchCounters[21],scratchCounters[22]),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].unknown44=3;
            enemies[enemy].unknown48=0;
            enemies[enemy].unknown52=0;
        }
        else if(sceneFrame==101) {
            beginBossPhase(0,40,sceneMultiplier*8000,-10);
            enemies[enemy].x=192.0;
            enemies[enemy].y=224.0;
            enemies[enemy].update=76;
            enemies[enemy].value[0]=0.0;
            enemies[enemy].value[1]=3.1415926535898;
            enemies[enemy].counter[0]=selectDifficulty(15,14,13,12,0,0);
            enemies[enemy].counter[1]=selectDifficulty(2,4,5,6,0,0);
            enemies[enemy].value[2]=6.2831853071796/(enemies[enemy].counter[1]+1);
            enemies[enemy].value[3]=0.23;
            enemies[enemy].value[4]=-0.21;
            scratchCounters[3]=0;
            scratchValues[0]=selectDifficulty(0.6,0.7,0.8,0.85,0.0,0.0)*0.012;
            scratchValues[1]=selectDifficulty(0.6,0.7,0.8,0.85,0.0,0.0)*(-0.0138);
            scratchValues[2]=selectDifficulty(0.7,0.8,0.9,1.0,0.0,0.0)*0.8;
        }
        break;
    case 6:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=60.0;
            scratchCounters[3]=selectDifficulty(7,6,5,4,0,0);
            scratchCounters[4]=0;
            scratchValues[0]=1.0;
            scratchValues[1]=selectDifficulty(1.0,1.1,1.2,1.3,0.0,0.0);
            scratchValues[2]=0.0;
        }
        else if(sceneFrame==61)
            createEffect(12,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),enemies[enemy].x,enemies[enemy].y);
        else if(sceneFrame==81) {
            createEffect(12,GetColor(scratchCounters[20],scratchCounters[21],scratchCounters[22]),enemies[enemy].x,enemies[enemy].y);
            enemies[enemy].unknown44=3;
            enemies[enemy].unknown48=0;
            enemies[enemy].unknown52=0;
            enemies[enemy].update=78;
            enemies[enemy].x=192.0;
            enemies[enemy].y=60.0;
            int index=allocateProjectile(22,3,scratchCounters[10],scratchCounters[11],scratchCounters[12],0,255,1,41);
            if(index!=-1) {
                bullets[index].counter[0]=selectCharacter(1,2,0);
                bullets[index].counter[1]=0;
                bullets[index].value[0]=92.0;
                bullets[index].value[1]=100.0;
                bullets[index].value[2]=bullets[index].value[0];
                bullets[index].x=bullets[index].value[0];
                bullets[index].y=bullets[index].value[1];
                bullets[index].update=difficulty>1?61:59;
                bullets[index].clearProtection=1;
                bullets[index].count=94;
                bullets[index].counter[8]=0;
                bullets[index].counter[9]=0;
            }
            index=allocateProjectile(22,3,scratchCounters[20],scratchCounters[21],scratchCounters[22],0,255,1,41);
            if(index!=-1) {
                bullets[index].counter[0]=selectCharacter(2,0,1);
                bullets[index].counter[1]=1;
                bullets[index].value[0]=292.0;
                bullets[index].value[1]=100.0;
                bullets[index].value[2]=bullets[index].value[0];
                bullets[index].x=bullets[index].value[0];
                bullets[index].y=bullets[index].value[1];
                bullets[index].update=difficulty>1?61:59;
                bullets[index].clearProtection=1;
                bullets[index].count=scratchCounters[3]/2+186;
                bullets[index].counter[8]=0;
                bullets[index].counter[9]=0;
            }
        }
        else if(sceneFrame==121) {
            switch(difficulty) {
            case 0:strcpy(bossState.phaseDisplayName,"巨人「ジャイアンテスヴューポイント」");break;
            case 1:strcpy(bossState.phaseDisplayName,"巨人「ジャイアンテスヴューポイント」");break;
            case 2:strcpy(bossState.phaseDisplayName,"侏儒「シュリンカーズヴューポイント」");break;
            case 3:strcpy(bossState.phaseDisplayName,"侏儒「シュリンカーズヴューポイント」");break;
            }
            beginBossPhase(1,50,sceneMultiplier*16000,51);
        }
        else if(sceneFrame==130) {
            createEffect(10,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),92.0,100.0);
            createEffect(10,GetColor(scratchCounters[20],scratchCounters[21],scratchCounters[22]),292.0,100.0);
        }
        if(sceneFrame>=170) {
            if(difficulty<=1) approachValue(&scratchValues[0],0.3,60.0);
            else approachValue(&scratchValues[0],3.0,60.0);
        }
        break;
    case 7:
        if(sceneFrame==180) {
            sceneProgress=8;
            sceneFrame=0;
        }
        break;
    case 8:
        if(playerCharacter==0) {
            if(sceneFrame==1) {
                enemies[enemy].update=14;
                enemies[enemy].value[0]=192.0;
                enemies[enemy].value[1]=50.0;
            }
            else if(sceneFrame==81) {
                switch(difficulty) {
                case 0:strcpy(bossState.phaseDisplayName,"霊体「夢中封印」");break;
                case 1:strcpy(bossState.phaseDisplayName,"霊体「夢中封印」");break;
                case 2:strcpy(bossState.phaseDisplayName,"生霊「夢裏封印」");break;
                case 3:strcpy(bossState.phaseDisplayName,"生霊「夢裡封印」");break;
                }
                beginBossPhase(1,60,20000,55);
                enemies[enemy].update=0;
                enemies[enemy].x=192.0;
                enemies[enemy].y=50.0;
                createEffect(12,GetColor(scratchCounters[0],scratchCounters[1],scratchCounters[2]),enemies[enemy].x,enemies[enemy].y);
                enemies[enemy].unknown44=3;
                enemies[enemy].unknown48=0;
                enemies[enemy].unknown52=0;
            }
            else if(sceneFrame==121) {
                int index;
                scratchCounters[3]=60;
                scratchCounters[4]=120;
                scratchCounters[5]=selectDifficulty(1,2,2,7,0,0);
                scratchCounters[8]=selectDifficulty(1,1,2,7,0,0);
                scratchCounters[6]=selectDifficulty(16,12,12,33,0,0);
                scratchCounters[7]=selectDifficulty(17,17,21,41,0,0);
                for(int i=0;i<=scratchCounters[5];i++) {
                    index=allocateProjectile(22,1,scratchCounters[0],scratchCounters[1],scratchCounters[2],0,255,1,41);
                    if(index!=-1) {
                        scratchCounters[20+i]=index;
                        bullets[index].counter[0]=0;
                        bullets[index].counter[1]=0;
                        bullets[index].value[0]=6.2831853071796/(scratchCounters[5]+1)*i+(-1.5707963267949);
                        bullets[index].value[1]=128.0;
                        bullets[index].value[2]=-1.5707963267949;
                        bullets[index].x=player.x+cos(bullets[index].value[0])*bullets[index].value[1];
                        bullets[index].y=player.y+sin(bullets[index].value[0])*bullets[index].value[1];
                        bullets[index].update=25;
                        bullets[index].clearProtection=1;
                        bullets[index].count=scratchCounters[6]/(scratchCounters[5]+1)*i;
                        bullets[index].counter[8]=0;
                        bullets[index].counter[9]=0;
                    }
                }
                if(difficulty>=2) {
                    for(int i=0;i<=scratchCounters[8];i++) {
                        index=allocateProjectile(22,1,scratchCounters[0],scratchCounters[1],scratchCounters[2],0,255,1,41);
                        if(index!=-1) {
                            scratchCounters[30+i]=index;
                            bullets[index].counter[0]=0;
                            bullets[index].counter[1]=0;
                            bullets[index].value[0]=6.2831853071796/(scratchCounters[8]+1)*i+(-1.5707963267949);
                            bullets[index].value[1]=192.0;
                            bullets[index].value[2]=1.5707963267949;
                            bullets[index].x=player.x+cos(bullets[index].value[0])*bullets[index].value[1];
                            bullets[index].y=player.y+sin(bullets[index].value[0])*bullets[index].value[1];
                            bullets[index].update=25;
                            bullets[index].clearProtection=1;
                            bullets[index].count=scratchCounters[7]/(scratchCounters[8]+1)*i;
                            bullets[index].counter[8]=0;
                            bullets[index].counter[9]=0;
                        }
                    }
                }
            }
            if(sceneFrame>=121) {
                int index;
                for(int i=0;i<=scratchCounters[5];i++) {
                    index=scratchCounters[20+i];
                    bullets[index].x=player.x+cos(bullets[index].value[0])*bullets[index].value[1];
                    bullets[index].y=player.y+sin(bullets[index].value[0])*bullets[index].value[1];
                    bullets[index].value[0]+=sin(bullets[index].value[2])*0.035+0.04;
                    bullets[index].value[2]+=0.008;
                    if(sceneFrame>=300 && bullets[index].count%scratchCounters[6]==0) {
                        if(bullets[index].counter[1]==0)
                            createProjectileSpread(16,2,255,0,0,0,255,bullets[index].x,bullets[index].y,1,0.0,1.4,0.0,0,53,1,41);
                        else
                            createProjectileSpread(16,2,220,0,220,0,255,bullets[index].x,bullets[index].y,1,0.0,2.1,1.5707963267949,0,53,1,41);
                        bullets[index].counter[1]=1-bullets[index].counter[1];
                    }
                }
                if(difficulty>=2) {
                    for(int i=0;i<=scratchCounters[5];i++) {
                        // The original uses the first ring's count for this second-ring iteration.
                        index=scratchCounters[30+i];
                        bullets[index].x=player.x+cos(bullets[index].value[0])*bullets[index].value[1];
                        bullets[index].y=player.y+sin(bullets[index].value[0])*bullets[index].value[1];
                        bullets[index].value[0]-=sin(bullets[index].value[2])*0.035+0.04;
                        bullets[index].value[2]+=0.0131;
                        if(sceneFrame>=300 && bullets[index].count%scratchCounters[7]==0) {
                            if(bullets[index].counter[1]==0)
                                createProjectileSpread(16,2,255,128,0,0,255,bullets[index].x,bullets[index].y,1,0.0,1.4,0.0,0,53,1,41);
                            else
                                createProjectileSpread(16,2,0,128,255,0,255,bullets[index].x,bullets[index].y,1,0.0,2.1,-1.5707963267949,0,53,1,41);
                            bullets[index].counter[1]=1-bullets[index].counter[1];
                        }
                    }
                }
            }
        }
        else if(playerCharacter==1) {
            if(sceneFrame==1) {
                enemies[enemy].update=14;
                enemies[enemy].value[0]=192.0;
                enemies[enemy].value[1]=170.0;
            }
            else if(sceneFrame==81) {
                switch(difficulty) {
                case 0:strcpy(bossState.phaseDisplayName,"魔術「アストラルプロジェクション」");break;
                case 1:strcpy(bossState.phaseDisplayName,"魔術「アストラルプロジェクション」");break;
                case 2:strcpy(bossState.phaseDisplayName,"星辰「アストラルトリップ」");break;
                case 3:strcpy(bossState.phaseDisplayName,"星辰「アストラルトラベル」");break;
                }
                beginBossPhase(1,60,17000,59);
                enemies[enemy].update=0;
                enemies[enemy].x=192.0;
                enemies[enemy].y=170.0;
                createEffect(12,GetColor(scratchCounters[0],scratchCounters[1],scratchCounters[2]),enemies[enemy].x,enemies[enemy].y);
                enemies[enemy].unknown44=3;
                enemies[enemy].unknown48=0;
                enemies[enemy].unknown52=0;
            }
            else if(sceneFrame==121) {
                int index;
                int r,g,b;
                index=allocateProjectile(22,1,scratchCounters[0],scratchCounters[1],scratchCounters[2],0,255,1,41);
                if(index!=-1) {
                    scratchCounters[3]=index;
                    bullets[index].counter[0]=1;
                    bullets[index].counter[1]=0;
                    bullets[index].value[0]=192.0;
                    bullets[index].value[1]=120.0;
                    bullets[index].value[2]=0.0;
                    bullets[index].value[3]=0.0;
                    bullets[index].value[4]=0.1;
                    bullets[index].x=bullets[index].value[0];
                    bullets[index].y=bullets[index].value[1];
                    bullets[index].update=25;
                    bullets[index].clearProtection=1;
                    bullets[index].unknown60=1;
                    bullets[index].counter[8]=0;
                    bullets[index].counter[9]=0;
                }
                for(int i=0;i<=5;i++) {
                    switch(i) {
                    case 0:r=255;g=0;b=255;break;
                    case 1:r=255;g=0;b=0;break;
                    case 2:r=255;g=255;b=0;break;
                    case 3:r=0;g=255;b=0;break;
                    case 4:r=0;g=255;b=255;break;
                    case 5:r=0;g=0;b=255;break;
                    }
                    index=allocateProjectile(25,2,r,g,b,0,255,1,41);
                    if(index!=-1) {
                        scratchCounters[5+i]=index;
                        bullets[index].value[0]=192.0;
                        bullets[index].value[1]=120.0;
                        bullets[index].update=25;
                        bullets[index].clearProtection=1;
                        bullets[index].unknown60=1;
                    }
                }
                scratchCounters[4]=selectDifficulty(52,40,30,22,0,0);
            }
            if(sceneFrame>=121) {
                int controller=scratchCounters[3];
                if(difficulty<=1) {
                    if(bullets[controller].counter[1]==0) {
                        approachValue(&bullets[controller].value[0],132.0,40.0);
                        approachValue(&bullets[controller].value[1],60.0,60.0);
                    }
                    else if(bullets[controller].counter[1]==1) {
                        approachValue(&bullets[controller].value[0],32.0,40.0);
                        approachValue(&bullets[controller].value[1],120.0,60.0);
                    }
                    else if(bullets[controller].counter[1]==2) {
                        approachValue(&bullets[controller].value[0],252.0,40.0);
                        approachValue(&bullets[controller].value[1],60.0,60.0);
                    }
                    else {
                        approachValue(&bullets[controller].value[0],352.0,40.0);
                        approachValue(&bullets[controller].value[1],120.0,60.0);
                    }
                    bullets[controller].value[2]-=sin(bullets[controller].value[4])*0.028+0.07;
                    bullets[controller].value[4]+=0.016;
                    bullets[controller].value[3]+=0.0125;
                    approachValue(&bullets[controller].x,bullets[controller].value[0],60.0);
                    approachValue(&bullets[controller].y,bullets[controller].value[1],40.0);
                    int other;
                    double angle,radius;
                    radius=sin(bullets[controller].value[3])*128.0;
                    for(int i=0;i<=5;i++) {
                        other=scratchCounters[5+i];
                        angle=bullets[controller].value[2]+i*1.0471975511966;
                        bullets[other].x=bullets[controller].x+cos(angle)*radius;
                        bullets[other].y=bullets[controller].y+sin(angle)*radius;
                    }
                    if(sceneFrame>=180 && sceneFrame%scratchCounters[4]==0) {
                        double angle;
                        int r,g,b;
                        int other;
                        angle=atan2(player.y-bullets[controller].y,player.x-bullets[controller].x);
                        for(int i=0;i<=5;i++) {
                            switch(i) {
                            case 0:r=255;g=0;b=255;break;
                            case 1:r=255;g=0;b=0;break;
                            case 2:r=255;g=255;b=0;break;
                            case 3:r=0;g=255;b=0;break;
                            case 4:r=0;g=255;b=255;break;
                            case 5:r=0;g=0;b=255;break;
                            }
                            other=allocateProjectile(25,2,r,g,b,1,128,1,41);
                            if(other!=-1) {
                                bullets[other].x=bullets[scratchCounters[5+i]].x;
                                bullets[other].y=bullets[scratchCounters[5+i]].y;
                                bullets[other].moveX=cos(angle)*1.4;
                                bullets[other].moveY=sin(angle)*1.4;
                                bullets[other].update=63;
                            }
                        }
                    }
                    if(sceneFrame%200==0) {
                        bullets[controller].counter[1]++;
                        if(bullets[controller].counter[1]==4) bullets[controller].counter[1]=0;
                    }
                }
                else {
                    if(bullets[controller].counter[1]==0) {
                        approachValue(&bullets[controller].value[0],344.0,60.0);
                        approachValue(&bullets[controller].value[1],40.0,50.0);
                    }
                    else if(bullets[controller].counter[1]==1) {
                        approachValue(&bullets[controller].value[0],40.0,60.0);
                        approachValue(&bullets[controller].value[1],40.0,60.0);
                    }
                    else if(bullets[controller].counter[1]==2) {
                        approachValue(&bullets[controller].value[0],344.0,60.0);
                        approachValue(&bullets[controller].value[1],408.0,50.0);
                    }
                    else {
                        approachValue(&bullets[controller].value[0],40.0,60.0);
                        approachValue(&bullets[controller].value[1],408.0,60.0);
                    }
                    bullets[controller].value[2]-=sin(bullets[controller].value[4])*0.028+0.07;
                    bullets[controller].value[4]+=0.016;
                    bullets[controller].value[3]+=0.0125;
                    approachValue(&bullets[controller].x,bullets[controller].value[0],60.0);
                    approachValue(&bullets[controller].y,bullets[controller].value[1],60.0);
                    int other;
                    double angle,radius;
                    radius=sin(bullets[controller].value[3])*128.0;
                    for(int i=0;i<=5;i++) {
                        other=scratchCounters[5+i];
                        angle=bullets[controller].value[2]+i*1.0471975511966;
                        bullets[other].x=bullets[controller].x+cos(angle)*radius;
                        bullets[other].y=bullets[controller].y+sin(angle)*radius;
                    }
                    if(sceneFrame>=260 && sceneFrame%scratchCounters[4]==0) {
                        double angle;
                        int r,g,b;
                        int other;
                        angle=atan2(player.y-bullets[controller].y,player.x-bullets[controller].x);
                        for(int i=0;i<=5;i++) {
                            switch(i) {
                            case 0:r=255;g=0;b=255;break;
                            case 1:r=255;g=0;b=0;break;
                            case 2:r=255;g=255;b=0;break;
                            case 3:r=0;g=255;b=0;break;
                            case 4:r=0;g=255;b=255;break;
                            case 5:r=0;g=0;b=255;break;
                            }
                            other=allocateProjectile(25,2,r,g,b,1,128,1,41);
                            if(other!=-1) {
                                bullets[other].x=bullets[scratchCounters[5+i]].x;
                                bullets[other].y=bullets[scratchCounters[5+i]].y;
                                bullets[other].moveX=cos(angle)*1.4;
                                bullets[other].moveY=sin(angle)*1.4;
                                bullets[other].update=63;
                            }
                        }
                    }
                    if(sceneFrame%200==0) {
                        bullets[controller].counter[1]++;
                        if(bullets[controller].counter[1]==4) bullets[controller].counter[1]=0;
                    }
                }
            }
        }
        else {
            if(sceneFrame==1) {
                enemies[enemy].update=14;
                enemies[enemy].value[0]=192.0;
                enemies[enemy].value[1]=100.0;
            }
            else if(sceneFrame==60) {
                enemies[enemy].unknown44=3;
                enemies[enemy].unknown48=0;
                enemies[enemy].unknown52=0;
            }
            else if(sceneFrame==81) {
                switch(difficulty) {
                case 0:strcpy(bossState.phaseDisplayName,"蛇符「ミラクルミラージュミラー」");break;
                case 1:strcpy(bossState.phaseDisplayName,"蛇符「ミラクルミラージュミラー」");break;
                case 2:strcpy(bossState.phaseDisplayName,"蛇符「幻想を映す鏡」");break;
                case 3:strcpy(bossState.phaseDisplayName,"凪符「幻想に移る水鏡」");break;
                }
                beginBossPhase(1,60,22000,63);
                enemies[enemy].update=0;
                enemies[enemy].x=192.0;
                enemies[enemy].y=100.0;
                scratchCounters[3]=40;
                scratchCounters[4]=scratchCounters[3]+150;
                scratchCounters[5]=selectDifficulty(16,24,15,17,0,0);
                scratchCounters[6]=-selectDifficulty(120,120,200,200,0,0);
                scratchValues[0]=selectDifficulty(1.5,1.8,1.8,1.8,0.0,0.0);
            }
            if(difficulty<=1) {
                if(sceneFrame==100) {
                    int index=allocateProjectile(22,1,scratchCounters[0],scratchCounters[1],scratchCounters[2],0,255,0,41);
                    if(index!=-1) {
                        bullets[index].counter[0]=2;
                        bullets[index].value[0]=224.0;
                        bullets[index].value[2]=2.7;
                        bullets[index].x=192.0;
                        bullets[index].y=9000.0;
                        bullets[index].update=64;
                        bullets[index].clearProtection=1;
                        bullets[index].counter[8]=0;
                        bullets[index].counter[9]=0;
                    }
                    // Original effect arguments are read even if allocation failed.
                    createEffect(10,GetColor(scratchCounters[0],scratchCounters[1],scratchCounters[2]),bullets[index].x,bullets[index].value[0]);
                }
            }
            else if(sceneFrame==100) {
                int index;
                if(difficulty==3) {
                    index=allocateProjectile(22,1,scratchCounters[0],scratchCounters[1],scratchCounters[2],0,255,0,41);
                    if(index!=-1) {
                        bullets[index].counter[0]=2;
                        bullets[index].value[0]=224.0;
                        bullets[index].value[2]=-2.7;
                        bullets[index].x=192.0;
                        bullets[index].y=9000.0;
                        bullets[index].update=64;
                        bullets[index].clearProtection=1;
                        bullets[index].counter[8]=0;
                        bullets[index].counter[9]=0;
                    }
                    createEffect(10,GetColor(scratchCounters[0],scratchCounters[1],scratchCounters[2]),bullets[index].x,bullets[index].value[0]);
                }
                index=allocateProjectile(22,1,scratchCounters[0],scratchCounters[1],scratchCounters[2],0,255,0,41);
                if(index!=-1) {
                    bullets[index].counter[0]=2;
                    bullets[index].value[0]=difficulty==2?200:90;
                    bullets[index].value[2]=2.7;
                    bullets[index].x=difficulty==2?82:52;
                    bullets[index].y=9000.0;
                    bullets[index].update=64;
                    bullets[index].clearProtection=1;
                    bullets[index].counter[8]=0;
                    bullets[index].counter[9]=0;
                }
                createEffect(10,GetColor(scratchCounters[0],scratchCounters[1],scratchCounters[2]),bullets[index].x,bullets[index].value[0]);
                index=allocateProjectile(22,1,scratchCounters[0],scratchCounters[1],scratchCounters[2],0,255,0,41);
                if(index!=-1) {
                    bullets[index].counter[0]=2;
                    bullets[index].value[0]=difficulty==2?200:90;
                    bullets[index].value[2]=2.7;
                    bullets[index].x=difficulty==2?302:332;
                    bullets[index].y=9000.0;
                    bullets[index].update=64;
                    bullets[index].clearProtection=1;
                    bullets[index].counter[8]=0;
                    bullets[index].counter[9]=0;
                }
                createEffect(10,GetColor(scratchCounters[0],scratchCounters[1],scratchCounters[2]),bullets[index].x,bullets[index].value[0]);
            }
        }
        break;
    case 9:
        if(sceneFrame==32) removeBoss(0);
        else if(sceneFrame==196) initializeDialogue(8);
        break;
    case 10:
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
