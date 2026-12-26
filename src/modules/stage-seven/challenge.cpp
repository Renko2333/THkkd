#include "../../shared_state.h"
#include "stage.h"
#include <math.h>
#include <string.h>
#include <DxLib.h>

void updateSpecialChallenge()
{
    if(CheckStatePadOrKey(configpad.left)>0) {
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
    }
    if(CheckStatePadOrKey(configpad.right)>0) nextSequenceValue(1.0);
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
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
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
    if(CheckStatePadOrKey(configpad.shot)>0) {
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
        nextSequenceValue(1.0);
    }
    int boss=bossState.specialIndex;
    switch(subMode) {
    case 0:
        switch(sceneProgress) {
        case 0:
            if(sceneFrame==1) {
                if(player.continueCount==0) playMusic(2,1);
                boss=allocateSpecialEnemy(0);
                enemies[boss].update=14;
                enemies[boss].x=192.0;
                enemies[boss].y=-30.0;
                enemies[boss].value[0]=192.0;
                enemies[boss].value[1]=150.0;
            }
            else if(sceneFrame==10) beginBossIntro();
            else if(sceneFrame==60) {
                sceneProgress=1;
                sceneFrame=-1;
            }
            break;
        case 1:
            if(sceneFrame==0) {
            strcpy(bossState.phaseDisplayName,"「隠神家の狸寝入り」");
            beginBossPhase(1,60,6000,153);
            enemies[boss].unknown44=0;
            enemies[boss].update=139;
            enemies[boss].count=260;
            scratchCounters[0]=0;
            }
            break;
            break;
        }
        break;
    case 1:
        switch(sceneProgress) {
        case 0:
            if(sceneFrame==1) {
                if(player.continueCount==0) playMusic(4,1);
                boss=allocateSpecialEnemy(1);
                enemies[boss].update=14;
                enemies[boss].x=192.0;
                enemies[boss].y=-30.0;
                enemies[boss].value[0]=192.0;
                enemies[boss].value[1]=50.0;
            }
            else if(sceneFrame==10) beginBossIntro();
            else if(sceneFrame==60) {
                sceneProgress=1;
                sceneFrame=-1;
            }
            break;
        case 1:
            if(sceneFrame==0) {
                strcpy(bossState.phaseDisplayName,"「ＤＮＡの母娘」");
                beginBossPhase(1,60,36000,154);
                bossState.damageDelay=5;
            }
            else if(sceneFrame==60) {
                createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                scratchValues[0]=0.5;
                scratchValues[1]=0.016;
                scratchValues[2]=0.03;
                scratchValues[3]=1.0;
                scratchValues[4]=150.0;
                scratchCounters[0]=5;
                scratchCounters[1]=255;
                scratchCounters[2]=0;
                scratchCounters[3]=5;
                scratchCounters[4]=55;
            }
            else if(sceneFrame>=100) {
                if(sceneFrame==100) {
                    enemies[boss].update=140;
                    enemies[boss].value[0]=0.0;
                }
                if(scratchCounters[0]==0) {
                    scratchCounters[2]+=5;
                    if(scratchCounters[2]==255) scratchCounters[0]=1;
                }
                else if(scratchCounters[0]==1) {
                    scratchCounters[1]-=5;
                    if(scratchCounters[1]==0) scratchCounters[0]=2;
                }
                else if(scratchCounters[0]==2) {
                    scratchCounters[3]+=5;
                    if(scratchCounters[3]==255) scratchCounters[0]=3;
                }
                else if(scratchCounters[0]==3) {
                    scratchCounters[2]-=5;
                    if(scratchCounters[2]==0) scratchCounters[0]=4;
                }
                else if(scratchCounters[0]==4) {
                    scratchCounters[1]+=5;
                    if(scratchCounters[1]==255) scratchCounters[0]=5;
                }
                else if(scratchCounters[0]==5) {
                    scratchCounters[3]-=5;
                    if(scratchCounters[3]==0) scratchCounters[0]=0;
                }
                if(sceneFrame%5==0) {
                    int n=allocateProjectile(0,0,scratchCounters[1],scratchCounters[2],scratchCounters[3],0,255,0,41);
                    if(n!=-1) {
                        bullets[n].x=sin(scratchValues[0])*192.0+192.0;
                        bullets[n].y=-20.0;
                        bullets[n].update=196;
                        bullets[n].value[0]=scratchValues[0];
                        bullets[n].value[1]=(sceneFrame%80<=scratchCounters[4])?0.0:scratchValues[4];
                        bullets[n].counter[0]=1;
                    }
                    n=allocateProjectile(0,0,scratchCounters[1],scratchCounters[2],scratchCounters[3],0,255,0,41);
                    if(n!=-1) {
                        bullets[n].x=sin(-scratchValues[0])*192.0+192.0;
                        bullets[n].y=468.0;
                        bullets[n].update=196;
                        bullets[n].value[0]=-scratchValues[0];
                        bullets[n].value[1]=(sceneFrame%80<80-scratchCounters[4] || sceneFrame%80>80)?scratchValues[4]:0.0;
                        bullets[n].counter[0]=-1;
                    }
                }
                scratchValues[0]+=scratchValues[1];
                scratchValues[4]+=0.02;
                if(sceneFrame==1700) scratchCounters[4]=60;
            }
        }
        break;
    case 2:
        switch(sceneProgress) {
        case 0:
            if(sceneFrame==1) {
                if(player.continueCount==0) playMusic(5,1);
                boss=allocateSpecialEnemy(2);
                enemies[boss].update=14;
                enemies[boss].x=192.0;
                enemies[boss].y=-30.0;
                enemies[boss].value[0]=192.0;
                enemies[boss].value[1]=100.0;
            }
            else if(sceneFrame==10) beginBossIntro();
            else if(sceneFrame==60) {
                sceneProgress=1;
                sceneFrame=-1;
            }
            break;
        case 1:
            if(sceneFrame==0) {
            strcpy(bossState.phaseDisplayName,"「人類滅亡大洪水」");
            beginBossPhase(1,60,37000,155);
            enemies[boss].update=141;
            enemies[boss].value[0]=192.0;
            enemies[boss].value[1]=1.2;
            enemies[boss].counter[0]=0;
            }
            break;
        }
        break;
    case 3:
        switch(sceneProgress) {
        case 0:
            if(sceneFrame==1) {
                if(player.continueCount==0) playMusic(6,1);
                boss=allocateSpecialEnemy(3);
                enemies[boss].update=14;
                enemies[boss].x=192.0;
                enemies[boss].y=-30.0;
                enemies[boss].value[0]=192.0;
                enemies[boss].value[1]=50.0;
            }
            else if(sceneFrame==10) beginBossIntro();
            else if(sceneFrame==60) {
                sceneProgress=1;
                sceneFrame=-1;
            }
            break;
        case 1:
            if(sceneFrame==0) {
                strcpy(bossState.phaseDisplayName,"「地球を創る陸海空」");
                beginBossPhase(1,60,14000,156);
                bossState.damageDelay=6;
            }
            else if(sceneFrame==60) createEffect(12,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
            else if(sceneFrame==80) createEffect(12,GetColor(0,0,255),enemies[boss].x,enemies[boss].y);
            else if(sceneFrame==100) createEffect(12,GetColor(255,0,0),enemies[boss].x,enemies[boss].y);
            else if(sceneFrame==140) {
                int n=allocateProjectile(18,1,0,255,0,2,255,1,41);
                if(n!=-1) {
                    bullets[n].value[0]=3.1415926535898/2;
                    bullets[n].value[1]=0.0;
                    bullets[n].value[2]=0.0;
                    bullets[n].value[3]=40.0;
                    bullets[n].value[4]=0.0465;
                    bullets[n].counter[0]=1;
                    bullets[n].x=cos(bullets[n].value[0])*bullets[n].value[1]+192.0;
                    bullets[n].y=sin(bullets[n].value[0])*bullets[n].value[1]+50.0;
                    bullets[n].angle=3.1415926535898/2;
                    bullets[n].update=199;
                    bullets[n].clearProtection=1;
                }
                n=allocateProjectile(18,1,0,255,0,2,255,1,41);
                if(n!=-1) {
                    bullets[n].value[0]=3.1415926535898/2;
                    bullets[n].value[1]=0.0;
                    bullets[n].value[2]=0.0;
                    bullets[n].value[3]=115.0;
                    bullets[n].value[4]=0.031;
                    bullets[n].counter[0]=-1;
                    bullets[n].x=cos(bullets[n].value[0])*bullets[n].value[1]+192.0;
                    bullets[n].y=sin(bullets[n].value[0])*bullets[n].value[1]+50.0;
                    bullets[n].angle=3.1415926535898/2;
                    bullets[n].update=199;
                    bullets[n].clearProtection=1;
                }
                n=allocateProjectile(18,1,0,0,255,2,255,1,41);
                if(n!=-1) {
                    bullets[n].value[0]=3.1415926535898/2;
                    bullets[n].value[1]=0.0;
                    bullets[n].value[2]=0.0;
                    bullets[n].value[3]=190.0;
                    bullets[n].value[4]=1.85;
                    bullets[n].counter[0]=1;
                    bullets[n].x=cos(cos(bullets[n].value[0])*1.5+3.1415926535898/2)*bullets[n].value[1]+192.0;
                    bullets[n].y=sin(cos(bullets[n].value[0])*1.5+3.1415926535898/2)*bullets[n].value[1]+50.0;
                    bullets[n].angle=3.1415926535898/2;
                    bullets[n].update=200;
                    bullets[n].clearProtection=1;
                }
                n=allocateProjectile(18,1,0,0,255,2,255,1,41);
                if(n!=-1) {
                    bullets[n].value[0]=3.1415926535898/2;
                    bullets[n].value[1]=0.0;
                    bullets[n].value[2]=0.0;
                    bullets[n].value[3]=265.0;
                    bullets[n].value[4]=0.9;
                    bullets[n].counter[0]=-1;
                    bullets[n].x=cos(cos(bullets[n].value[0])*1.5+3.1415926535898/2)*bullets[n].value[1]+192.0;
                    bullets[n].y=sin(cos(bullets[n].value[0])*1.5+3.1415926535898/2)*bullets[n].value[1]+50.0;
                    bullets[n].angle=3.1415926535898/2;
                    bullets[n].update=200;
                    bullets[n].clearProtection=1;
                }
                n=allocateProjectile(18,1,255,0,0,2,255,1,41);
                if(n!=-1) {
                    bullets[n].value[0]=3.1415926535898/2;
                    bullets[n].value[1]=0.0;
                    bullets[n].value[2]=0.0;
                    bullets[n].value[3]=280.0;
                    bullets[n].counter[0]=-1;
                    bullets[n].x=cos(bullets[n].value[0])*200.0+192.0;
                    bullets[n].y=50.0+bullets[n].value[1];
                    bullets[n].angle=3.1415926535898/2;
                    bullets[n].update=201;
                    bullets[n].clearProtection=1;
                }
                n=allocateProjectile(18,1,255,0,0,2,255,1,41);
                if(n!=-1) {
                    bullets[n].value[0]=3.1415926535898/2;
                    bullets[n].value[1]=0.0;
                    bullets[n].value[2]=0.0;
                    bullets[n].value[3]=355.0;
                    bullets[n].counter[0]=1;
                    bullets[n].x=cos(bullets[n].value[0])*200.0+192.0;
                    bullets[n].y=50.0+bullets[n].value[1];
                    bullets[n].angle=3.1415926535898/2;
                    bullets[n].update=201;
                    bullets[n].clearProtection=1;
                }
            }
            else if(sceneFrame>=500) {
                if(sceneFrame%200==100) createEffect(12,GetColor(255,255,0),enemies[boss].x,enemies[boss].y);
                else if(sceneFrame%200>=140 && sceneFrame%200<=169) {
                    if(sceneFrame%200==140) {
                        scratchValues[0]=nextSequenceValue(1)?0.0:3.1415926535898;
                        scratchValues[1]=atan2(player.y-enemies[boss].y,player.x-enemies[boss].x);
                    }
                    scratchValues[0]+=0.1;
                    int n=allocateProjectile(15,3,64,64,0,2,255,0,41);
                    if(n!=-1) {
                        bullets[n].value[0]=scratchValues[0];
                        bullets[n].value[1]=scratchValues[1];
                        bullets[n].value[2]=0.3;
                        bullets[n].value[3]=2.0;
                        bullets[n].x=enemies[boss].x;
                        bullets[n].y=enemies[boss].y;
                        bullets[n].speed=6.0;
                        bullets[n].angle=scratchValues[1];
                        bullets[n].update=212;
                    }
                }
            }
            break;
        }
        break;
    case 4:
        switch(sceneProgress) {
        case 0:
            if(sceneFrame==1) {
                if(player.continueCount==0) playMusic(8,1);
                boss=allocateSpecialEnemy(4);
                enemies[boss].update=14;
                enemies[boss].x=192.0;
                enemies[boss].y=-30.0;
                enemies[boss].value[0]=192.0;
                enemies[boss].value[1]=80.0;
            }
            else if(sceneFrame==10) beginBossIntro();
            else if(sceneFrame==60) {
                sceneProgress=1;
                sceneFrame=-1;
            }
            break;
        case 1:
            if(sceneFrame==0) {
                strcpy(bossState.phaseDisplayName,"「色即是空走馬燈」");
                beginBossPhase(1,60,10000,157);
                scratchCounters[0]=0;
                scratchCounters[1]=65;
                scratchCounters[2]=1;
                scratchCounters[3]=120;
                scratchCounters[4]=1;
                bossState.specialDisplayValue=0;
                bossState.specialStatus=1;
            }
            else if(sceneFrame==60) {
                createEffect(10,GetColor(0,0,255),364.0,112.0);
                createEffect(10,GetColor(0,0,255),364.0,336.0);
            }
            else if(sceneFrame==80) {
                createEffect(10,GetColor(0,255,0),96.0,20.0);
                createEffect(10,GetColor(0,255,0),288.0,20.0);
            }
            else if(sceneFrame==100) {
                createEffect(10,GetColor(255,0,0),20.0,112.0);
                createEffect(10,GetColor(255,0,0),20.0,336.0);
            }
            else if(sceneFrame==120) {
                createEffect(10,GetColor(255,0,255),96.0,428.0);
                createEffect(10,GetColor(255,0,255),288.0,428.0);
            }
            else if(sceneFrame>=160) {
                if(sceneFrame%120==0) {
                    soundRequests[44]=1;
                    scratchCounters[0]++;
                    if(scratchCounters[0]==4) {
                        scratchCounters[0]=0;
                        scratchCounters[1]-=2;
                        scratchCounters[3]-=2;
                        bossState.specialDisplayValue=0;
                        bossState.specialStatus=1;
                    }
                    else if(scratchCounters[0]==3) {
                        bossState.specialDisplayValue=255;
                        bossState.specialStatus=0;
                    }
                }
                scratchCounters[2]--;
                if(scratchCounters[2]==0) {
                    scratchCounters[2]=scratchCounters[1];
                    int n;
                    double cy,cx;
                    cy=nextSequenceValue(1200.0)*0.01+(-8.0);
                    while(cy<=456.0) {
                        n=allocateProjectile(21,0,0,0,255,0,255,0,41);
                        if(n!=-1) {
                            bullets[n].x=394.0;
                            bullets[n].y=cy;
                            bullets[n].moveX=-1.0;
                            bullets[n].update=203;
                        }
                        cy+=12.0;
                    }
                    cx=nextSequenceValue(1200.0)*0.01+(-8.0);
                    while(cx<=392.0) {
                        n=allocateProjectile(21,0,0,255,0,0,255,0,41);
                        if(n!=-1) {
                            bullets[n].x=cx;
                            bullets[n].y=-10.0;
                            bullets[n].moveY=1.0;
                            bullets[n].update=204;
                        }
                        cx+=12.0;
                    }
                    cy=nextSequenceValue(1200.0)*0.01+(-8.0);
                    while(cy<=456.0) {
                        n=allocateProjectile(21,0,255,0,0,0,255,0,41);
                        if(n!=-1) {
                            bullets[n].x=-10.0;
                            bullets[n].y=cy;
                            bullets[n].moveX=1.0;
                            bullets[n].update=205;
                        }
                        cy+=12.0;
                    }
                }
                scratchCounters[4]--;
                if(scratchCounters[4]==0) {
                    scratchCounters[4]=scratchCounters[3];
                    int n;
                    double cx=nextSequenceValue(1000.0)*0.01+(-8.0);
                    double cy=458.0;
                    while(cx<=392.0) {
                        n=allocateProjectile(21,0,255,0,255,0,255,0,41);
                        if(n!=-1) {
                            bullets[n].x=cx;
                            bullets[n].y=cy;
                            bullets[n].moveY=-0.8;
                            bullets[n].update=206;
                        }
                        cx+=10.0;
                        cy+=7.0;
                    }
                    cx=392.0-nextSequenceValue(1000.0)*0.01;
                    cy=458.0;
                    while(cx>=-8.0) {
                        n=allocateProjectile(21,0,255,0,255,0,255,0,41);
                        if(n!=-1) {
                            bullets[n].x=cx;
                            bullets[n].y=cy;
                            bullets[n].moveY=-0.8;
                            bullets[n].update=206;
                        }
                        cx-=10.0;
                        cy+=7.0;
                    }
                }
            }
            break;
        }
        break;
    case 5:
        switch(sceneProgress) {
        case 0:
            if(playerCharacter==0) {
                if(sceneFrame==1) {
                    if(player.continueCount==0) playMusic(10,1);
                    boss=allocateSpecialEnemy(5);
                    enemies[boss].update=14;
                    enemies[boss].x=192.0;
                    enemies[boss].y=-30.0;
                    enemies[boss].value[0]=192.0;
                    enemies[boss].value[1]=224.0;
                }
                else if(sceneFrame==60) {
                    bubbles[0].active=1;
                    soundRequests[18]=1;
                    bubbles[0].x=192.0;
                    bubbles[0].y=224.0;
                    bubbles[0].radius=800.0;
                    bubbles[0].targetRadius=176.0;
                    bubbles[0].red=1.0;
                    bubbles[0].green=0.3;
                    bubbles[0].blue=0.3;
                    bubbles[0].update=80;
                    bubbles[0].rangeMarker=0;
                    bubbles[0].counter[0]=0;
                    enemies[boss].unknown44=3;
                    enemies[boss].unknown48=0;
                    enemies[boss].unknown52=0;
                }
                else if(sceneFrame==140) beginBossIntro();
                else if(sceneFrame==190) {
                    bubbles[0].counter[0]=1;
                    bubbles[0].radius=bubbles[0].targetRadius;
                    sceneProgress=1;
                    sceneFrame=-1;
                }
            }
            else if(playerCharacter==1) {
                if(sceneFrame==1) {
                    if(player.continueCount==0) playMusic(10,1);
                    boss=allocateSpecialEnemy(5);
                    enemies[boss].update=14;
                    enemies[boss].x=192.0;
                    enemies[boss].y=-30.0;
                    enemies[boss].value[0]=192.0;
                    enemies[boss].value[1]=120.0;
                }
                else if(sceneFrame==60) {
                    bubbles[0].active=1;
                    soundRequests[18]=1;
                    bubbles[0].x=192.0;
                    bubbles[0].y=384.0;
                    bubbles[0].radius=800.0;
                    bubbles[0].targetRadius=32.0;
                    bubbles[0].red=0.3;
                    bubbles[0].green=0.5;
                    bubbles[0].blue=1.0;
                    bubbles[0].update=208;
                    bubbles[0].rangeMarker=0;
                    bubbles[0].counter[0]=0;
                    enemies[boss].unknown44=3;
                    enemies[boss].unknown48=0;
                    enemies[boss].unknown52=0;
                }
                else if(sceneFrame==140) beginBossIntro();
                else if(sceneFrame==190) {
                    bubbles[0].radius=bubbles[0].targetRadius;
                    sceneProgress=1;
                    sceneFrame=-1;
                }
            }
            else if(sceneFrame==1) {
                if(player.continueCount==0) playMusic(10,1);
                boss=allocateSpecialEnemy(5);
                enemies[boss].update=14;
                enemies[boss].x=192.0;
                enemies[boss].y=-30.0;
                enemies[boss].value[0]=192.0;
                enemies[boss].value[1]=54.0;
            }
            else if(sceneFrame==10) beginBossIntro();
            else if(sceneFrame==60) {
                sceneProgress=1;
                sceneFrame=-1;
            }
            break;
        case 1:
            if(playerCharacter==0) {
                if(sceneFrame==0) {
                    strcpy(bossState.phaseDisplayName,"「バースデイ・イブ」");
                    beginBossPhase(1,60,28000,158);
                    scratchValues[0]=-3.1415926535898/2;
                    scratchValues[1]=0.0;
                    scratchValues[2]=-3.1415926535898/2;
                    scratchCounters[0]=0;
                }
                else if(sceneFrame==60) {
                    createEffect(12,GetColor(255,0,0),enemies[boss].x,enemies[boss].y);
                    createEffect(13,GetColor(255,0,255),player.x,player.y);
                }
                else if(sceneFrame>=100) {
                    if(sceneFrame%5==0) {
                        int n=allocateProjectile(9,0,255,0,0,2,255,1,41);
                        if(n!=-1) {
                            bullets[n].value[0]=scratchValues[2];
                            bullets[n].value[1]=176.0;
                            bullets[n].value[2]=scratchValues[1];
                            bullets[n].value[3]=0.0;
                            bullets[n].value[4]=0.0;
                            bullets[n].counter[0]=0;
                            if(sceneFrame%10==0) bullets[n].counter[1]=0;
                            else if(sceneFrame%10==5) bullets[n].counter[1]=1;
                            bullets[n].x=cos(bullets[n].value[0])*bullets[n].value[1]+192.0;
                            bullets[n].y=sin(bullets[n].value[0])*bullets[n].value[1]+224.0;
                            bullets[n].update=207;
                            bullets[n].clearProtection=1;
                        }
                        scratchValues[2]-=0.4587989505128286;
                    }
                    if(sceneFrame%25==0) {
                        int n=allocateProjectile(9,0,255,0,255,2,255,1,41);
                        if(n!=-1) {
                            bullets[n].value[0]=atan2(player.y-224.0,player.x-192.0);
                            bullets[n].value[1]=170.0;
                            bullets[n].value[2]=scratchValues[1];
                            bullets[n].value[3]=0.0;
                            bullets[n].value[4]=0.0;
                            bullets[n].counter[0]=0;
                            bullets[n].counter[1]=2;
                            bullets[n].x=cos(bullets[n].value[0])*bullets[n].value[1]+192.0;
                            bullets[n].y=sin(bullets[n].value[0])*bullets[n].value[1]+224.0;
                            bullets[n].update=207;
                            bullets[n].clearProtection=1;
                        }
                    }
                    scratchValues[0]-=0.04;
                    scratchValues[1]+=0.025;
                }
            }
            else if(playerCharacter==1) {
                if(sceneFrame==0) {
                    strcpy(bossState.phaseDisplayName,"「知恵の樹の黙示」");
                    beginBossPhase(1,60,600,159);
                    bossState.damageDelay=4;
                }
                else if(sceneFrame==60) {
                    createEffect(10,GetColor(0,0,255),192.0,384.0);
                    enemies[boss].value[1]=-200.0;
                }
                else if(sceneFrame==100) {
                    bubbles[0].counter[0]=1;
                    int itemSlot;
                    for(int i=0;i<=4;i++) {
                        for(int j=0;j<=4;j++) {
                            itemSlot=findItemSlot();
                            if(itemSlot!=-1) {
                                items[itemSlot].active=1;
                                items[itemSlot].collectState=3;
                                items[itemSlot].count=50;
                                items[itemSlot].moveState=0;
                                if(i==0 || i==4) items[itemSlot].kind=3;
                                else if(i==1 || i==3) items[itemSlot].kind=0;
                                else items[itemSlot].kind=4;
                                items[itemSlot].x=i*10+172;
                                items[itemSlot].y=-20-j*10;
                                items[itemSlot].moveX=0.0;
                                items[itemSlot].moveY=0.0;
                                items[itemSlot].fallSpeed=1.5;
                            }
                        }
                    }
                    scratchCounters[0]=0;
                    scratchCounters[1]=0;
                    scratchCounters[2]=0;
                    scratchCounters[3]=0;
                }
                else if(sceneFrame>=160) {
                    if(sceneFrame==160) {
                        enemies[boss].x=-200.0;
                        enemies[boss].value[0]=enemies[boss].x;
                    }
                    else if(sceneFrame==260) {
                        double bias;
                        if(playerShot==0) {
                            double maxX=0.0,minX=384.0;
                            for(int i=0;i<=3;i++) {
                                if(options[i].x>maxX) maxX=options[i].x;
                                if(options[i].x<minX) minX=options[i].x;
                            }
                            bias=(maxX-192.0)-(192.0-minX);
                            if(bias==0.0) bias=nextSequenceValue(1.0)*2-1.0;
                        }
                        else bias=nextSequenceValue(1.0)*2-1.0;
                        if(bias>0.0) {
                            enemies[boss].x=-200.0;
                            enemies[boss].value[0]=30.0;
                        }
                        else {
                            enemies[boss].x=584.0;
                            enemies[boss].value[0]=354.0;
                        }
                        enemies[boss].y=416.0;
                        enemies[boss].value[1]=416.0;
                        bossState.effectX=enemies[boss].x;
                        bossState.effectY=enemies[boss].y;
                    }
                    if(sceneFrame%20==0) {
                        int n=findItemSlot();
                        if(n!=-1) {
                            items[n].active=1;
                            items[n].collectState=3;
                            items[n].count=50;
                            items[n].moveState=0;
                            if(scratchCounters[0]==0) items[n].kind=0;
                            else if(scratchCounters[0]==1) items[n].kind=3;
                            else items[n].kind=4;
                            items[n].x=player.x;
                            items[n].y=-20.0;
                            items[n].moveX=0.0;
                            items[n].moveY=0.0;
                            items[n].fallSpeed=1.5;
                        }
                        if(scratchCounters[0]==0) createProjectileSpread(9,2,255,0,0,2,255,player.x,-20.0,1,0.0,1.5,3.1415926535898/2,1,0,0,41);
                        else if(scratchCounters[0]==1) createProjectileSpread(9,2,0,0,255,2,255,player.x,-20.0,1,0.0,1.5,3.1415926535898/2,1,0,0,41);
                        else createProjectileSpread(9,2,0,255,0,2,255,player.x,-20.0,1,0.0,1.5,3.1415926535898/2,1,0,0,41);
                        if(scratchCounters[0]++==2) scratchCounters[0]=0;
                    }
                    if(sceneFrame%80==40) {
                        int n=findItemSlot();
                        if(n!=-1) {
                            items[n].active=1;
                            items[n].collectState=3;
                            items[n].count=50;
                            items[n].moveState=0;
                            if(scratchCounters[2]==0) {
                                items[n].kind=5;
                                items[n].x=100.0;
                            }
                            else {
                                items[n].kind=7;
                                items[n].x=284.0;
                            }
                            items[n].y=-100.0;
                            items[n].moveX=0.0;
                            items[n].moveY=0.0;
                            items[n].fallSpeed=1.5;
                            double angle=nextSequenceValue(6283.0)*0.001;
                            if(scratchCounters[2]==0) {
                                for(int i=0;i<=8;i++) {
                                    createProjectileSpread(1,2,0,255,255,2,255,items[n].x+cos(angle)*60.0,items[n].y+sin(angle)*60.0,1,0.0,1.5,3.1415926535898/2,1,0,0,41);
                                    angle+=3.1415926535898*2/9;
                                }
                                createProjectileSpread(2,2,0,255,255,2,255,items[n].x,items[n].y,1,0.0,1.5,3.1415926535898/2,1,0,0,41);
                            }
                            else {
                                for(int i=0;i<=8;i++) {
                                    createProjectileSpread(1,2,255,255,0,2,255,items[n].x+cos(angle)*60.0,items[n].y+sin(angle)*60.0,1,0.0,1.5,3.1415926535898/2,1,0,0,41);
                                    angle+=3.1415926535898*2/9;
                                }
                                createProjectileSpread(2,2,255,255,0,2,255,items[n].x,items[n].y,1,0.0,1.5,3.1415926535898/2,1,0,0,41);
                            }
                        }
                        scratchCounters[2]=1-scratchCounters[2];
                    }
                    double speed=2.0;
                    while(scratchCounters[1]>=1) {
                        createProjectileSpread(10,1,255,0,127,0,255,enemies[boss].x,enemies[boss].y,4,0.65,speed,0.0,0,0,0,41);
                        scratchCounters[1]--;
                        speed+=0.3;
                    }
                    speed=1.7;
                    while(scratchCounters[3]>=1) {
                        createProjectileSpread(11,1,127,0,255,0,255,enemies[boss].x,enemies[boss].y,3,0.5,speed,0.0,0,0,0,41);
                        scratchCounters[3]--;
                        speed+=0.7;
                        enemies[boss].value[1]-=0.7;
                    }
                }
            }
            else {
                if(sceneFrame>=100) {
                    if(sceneFrame>=380) {
                        approachValue(&enemies[boss].value[0],player.x,120.0);
                        enemies[boss].value[1]=sin(enemies[boss].value[2])*170.0+224.0;
                        enemies[boss].value[2]+=enemies[boss].value[3];
                        if(enemies[boss].value[3]<=0.015) enemies[boss].value[3]+=0.0001;
                    }
                    scratchValues[0]=atan2(player.y-enemies[boss].y,player.x-enemies[boss].x);
                }
                if(sceneFrame==0) {
                    strcpy(bossState.phaseDisplayName,"「人蛇リリス」");
                    beginBossPhase(1,60,20000,160);
                    bossState.damageDelay=4;
                    enemies[boss].value[2]=-3.1415926535898/2;
                    enemies[boss].value[3]=0.0;
                    enemies[boss].value[0]=192.0;
                    enemies[boss].value[1]=sin(enemies[boss].value[2])*170.0+224.0;
                }
                else if(sceneFrame==60) createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                else if(sceneFrame==100) {
                    double angle;
                    int n,r,g,b;
                    for(int i=0;i<=2;i++) {
                        if(i==0) {r=0;g=127;b=255;angle=-3.1415926535898*2/3;}
                        else if(i==1) {r=127;g=255;b=0;angle=0.0;}
                        else {r=255;g=0;b=127;angle=3.1415926535898*2/3;}
                        n=allocateProjectile(11,1,r,g,b,0,255,0,41);
                        if(n!=-1) {
                            bullets[n].value[0]=72.8;
                            bullets[n].value[1]=0.54;
                            bullets[n].value[2]=angle;
                            bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].update=156;
                            bullets[n].clearProtection=1;
                        }
                        n=allocateProjectile(11,1,r,g,b,0,255,0,41);
                        if(n!=-1) {
                            bullets[n].value[0]=72.8;
                            bullets[n].value[1]=-0.54;
                            bullets[n].value[2]=angle;
                            bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].update=156;
                            bullets[n].clearProtection=1;
                        }
                        n=allocateProjectile(11,1,r,g,b,0,255,0,41);
                        if(n!=-1) {
                            bullets[n].value[0]=80.60000000000001;
                            bullets[n].value[1]=0.315;
                            bullets[n].value[2]=angle;
                            bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].update=156;
                            bullets[n].clearProtection=1;
                        }
                        n=allocateProjectile(11,1,r,g,b,0,255,0,41);
                        if(n!=-1) {
                            bullets[n].value[0]=80.60000000000001;
                            bullets[n].value[1]=-0.315;
                            bullets[n].value[2]=angle;
                            bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].update=156;
                            bullets[n].clearProtection=1;
                        }
                        n=allocateProjectile(11,1,r,g,b,0,255,0,41);
                        if(n!=-1) {
                            bullets[n].value[0]=91.0;
                            bullets[n].value[1]=0.14;
                            bullets[n].value[2]=angle;
                            bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].update=156;
                            bullets[n].clearProtection=1;
                        }
                        n=allocateProjectile(11,1,r,g,b,0,255,0,41);
                        if(n!=-1) {
                            bullets[n].value[0]=91.0;
                            bullets[n].value[1]=-0.14;
                            bullets[n].value[2]=angle;
                            bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                            bullets[n].update=156;
                            bullets[n].clearProtection=1;
                        }
                        for(int j=1;j<=4;j++) {
                            n=allocateProjectile(11,1,r,g,b,0,255,0,41);
                            if(n!=-1) {
                                bullets[n].value[0]=j*26;
                                bullets[n].value[1]=0.0;
                                bullets[n].value[2]=angle;
                                bullets[n].x=enemies[boss].x+cos(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                                bullets[n].y=enemies[boss].y+sin(scratchValues[0]+bullets[n].value[2]+bullets[n].value[1])*bullets[n].value[0];
                                bullets[n].update=156;
                                bullets[n].clearProtection=1;
                            }
                        }
                    }
                    angle=atan2(player.y-enemies[boss].y,player.x-enemies[boss].x);
                    for(int i=0;i<=11;i++) {
                        n=allocateProjectile(1,0,200,0,0,0,255,1,41);
                        if(n!=-1) {
                            bullets[n].x=enemies[boss].x;
                            bullets[n].y=enemies[boss].y;
                            bullets[n].update=211;
                            bullets[n].moveX=cos(angle);
                            bullets[n].moveY=sin(angle);
                            bullets[n].speed=0.0;
                            bullets[n].value[0]=30.0;
                            bullets[n].value[1]=3.0;
                        }
                        angle+=3.1415926535898/6;
                    }
                }
                else if(sceneFrame==130) createEffect(12,GetColor(0,127,255),enemies[boss].x,enemies[boss].y);
                else if(sceneFrame==170) {
                    int n;
                    double angle=nextSequenceValue(1)?0.0:3.1415926535898;
                    for(int i=0;i<=49;i++) {
                        n=allocateProjectile(15,0,16,32,64,2,255,0,41);
                        if(n!=-1) {
                            bullets[n].value[0]=angle;
                            bullets[n].value[1]=-3.1415926535898*2/3;
                            bullets[n].value[2]=0.2;
                            bullets[n].value[3]=3.5;
                            bullets[n].x=enemies[boss].x;
                            bullets[n].y=enemies[boss].y;
                            bullets[n].speed=5.7;
                            bullets[n].angle=scratchValues[0]-3.1415926535898*2/3;
                            if(i==0) {
                                bullets[n].update=209;
                                bullets[n].counter[0]=0;
                            }
                            else {
                                bullets[n].update=210;
                                bullets[n].counter[0]=scratchCounters[0];
                            }
                            bullets[n].count=-i;
                            bullets[n].clearProtection=1;
                        }
                        scratchCounters[0]=n;
                    }
                }
                else if(sceneFrame==180) createEffect(12,GetColor(127,255,0),enemies[boss].x,enemies[boss].y);
                else if(sceneFrame==220) {
                    int n;
                    double angle=nextSequenceValue(1)?0.0:3.1415926535898;
                    for(int i=0;i<=49;i++) {
                        n=allocateProjectile(15,0,32,64,16,2,255,0,41);
                        if(n!=-1) {
                            bullets[n].value[0]=angle;
                            bullets[n].value[1]=0.0;
                            bullets[n].value[2]=0.4;
                            bullets[n].value[3]=5.0;
                            bullets[n].x=enemies[boss].x;
                            bullets[n].y=enemies[boss].y;
                            bullets[n].speed=5.6;
                            bullets[n].angle=scratchValues[0];
                            if(i==0) {
                                bullets[n].update=209;
                                bullets[n].counter[0]=72;
                            }
                            else {
                                bullets[n].update=210;
                                bullets[n].counter[0]=scratchCounters[0];
                            }
                            bullets[n].count=(-i)*2;
                            bullets[n].clearProtection=1;
                        }
                        scratchCounters[0]=n;
                    }
                }
                else if(sceneFrame==230) createEffect(12,GetColor(255,0,127),enemies[boss].x,enemies[boss].y);
                else if(sceneFrame==270) {
                    int n;
                    double angle=nextSequenceValue(1)?0.0:3.1415926535898;
                    for(int i=0;i<=49;i++) {
                        n=allocateProjectile(15,0,64,16,32,2,255,0,41);
                        if(n!=-1) {
                            bullets[n].value[0]=angle;
                            bullets[n].value[1]=3.1415926535898*2/3;
                            bullets[n].value[2]=0.3;
                            bullets[n].value[3]=8.0;
                            bullets[n].x=enemies[boss].x;
                            bullets[n].y=enemies[boss].y;
                            bullets[n].speed=5.5;
                            bullets[n].angle=scratchValues[0]+3.1415926535898*2/3;
                            if(i==0) {
                                bullets[n].update=209;
                                bullets[n].counter[0]=144;
                            }
                            else {
                                bullets[n].update=210;
                                bullets[n].counter[0]=scratchCounters[0];
                            }
                            bullets[n].count=-i*7;
                            bullets[n].clearProtection=1;
                        }
                        scratchCounters[0]=n;
                    }
                }
            }
            break;
        }
        break;
    case 6:
        switch(sceneProgress) {
        case 0:
            if(sceneFrame==1) {
                if(player.continueCount==0) playMusic(12,1);
                boss=allocateSpecialEnemy(6);
                enemies[boss].update=14;
                enemies[boss].x=192.0;
                enemies[boss].y=selectCharacter(-30,-30,478);
                enemies[boss].value[0]=192.0;
                enemies[boss].value[1]=selectCharacter(80,80,368);
            }
            else if(sceneFrame==10) beginBossIntro();
            else if(sceneFrame==60) {
                sceneProgress=1;
                sceneFrame=-1;
            }
            break;
        case 1:
            if(playerCharacter==0) {
                if(sceneFrame==0) {
                    strcpy(bossState.phaseDisplayName,"「塩生む白色の星」");
                    beginBossPhase(1,90,0,161);
                    scratchCounters[0]=15;
                    for(int i=1;i<=scratchCounters[0];i++) enemies[i].counter[0]=0;
                }
                else if(sceneFrame==60) createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                else if(sceneFrame==110) enemies[boss].value[1]=-200.0;
                else if(sceneFrame>=160) {
                    if(sceneFrame==200) {
                        enemies[boss].x=-200.0;
                        enemies[boss].value[0]=enemies[boss].x;
                    }
                    int i;
                    double xP,yP,otherX,otherY;
                    double lineOffset,halfAngle,theta;
                    if(sceneFrame<2400) {
                        switch(sceneFrame) {
                        case 160:
                            i=1;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=0;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=384.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=1.3;
                            break;
                        case 260:
                            i=2;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=1;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=448.0;
                            enemies[i].value[3]=1.2;
                            enemies[i].value[4]=0.0;
                            break;
                        case 360:
                            i=3;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=0;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=384.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=1.0;
                            break;
                        case 460:
                            i=4;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=1;
                            enemies[i].value[0]=384.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=448.0;
                            enemies[i].value[3]=-0.8;
                            enemies[i].value[4]=0.0;
                            break;
                        case 560:
                            i=5;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=0;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=448.0;
                            enemies[i].value[2]=384.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=-0.43;
                            break;
                        case 660:
                            i=6;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=1;
                            enemies[i].value[0]=384.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=448.0;
                            enemies[i].value[3]=-0.33;
                            enemies[i].value[4]=0.0;
                            break;
                        case 750:
                            i=7;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=0;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=384.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=1.3;
                            break;
                        case 840:
                            i=8;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=1;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=448.0;
                            enemies[i].value[3]=1.1;
                            enemies[i].value[4]=0.0;
                            break;
                        case 930:
                            i=9;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=0;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=384.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=1.6;
                            break;
                        case 1020:
                            i=10;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=0;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=384.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=1.0;
                            break;
                        case 1150:
                            i=11;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=1;
                            enemies[i].value[0]=384.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=448.0;
                            enemies[i].value[3]=-0.48;
                            enemies[i].value[4]=0.0;
                            break;
                        case 1170:
                            i=12;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=1;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=448.0;
                            enemies[i].value[3]=1.2;
                            enemies[i].value[4]=0.0;
                            break;
                        case 1600:
                            i=13;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=2;
                            enemies[i].value[0]=302.0;
                            enemies[i].value[1]=-96.0;
                            enemies[i].value[2]=96.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=0.87;
                            i=14;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=2;
                            enemies[i].value[0]=62.0;
                            enemies[i].value[1]=578.0;
                            enemies[i].value[2]=130.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=-0.95;
                            break;
                        case 1630:
                            i=15;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=1;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=448.0;
                            enemies[i].value[3]=1.85;
                            enemies[i].value[4]=0.0;
                            break;
                        case 1700:
                            i=1;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=0;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=384.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=2.0;
                            break;
                        case 1770:
                            i=2;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=1;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=448.0;
                            enemies[i].value[3]=2.1;
                            enemies[i].value[4]=0.0;
                            break;
                        case 1850:
                            i=3;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=0;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=384.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=1.4;
                            break;
                        }
                    }
                    else {
                        switch(sceneFrame) {
                        case 2400:
                            enemies[boss].x=-100.0;
                            enemies[boss].y=-100.0;
                            enemies[boss].value[0]=192.0;
                            enemies[boss].value[1]=192.0;
                            for(int i=1;i<=scratchCounters[0];i++) enemies[i].counter[0]=0;
                            i=1;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=0;
                            enemies[i].value[0]=0.0;
                            enemies[i].value[1]=enemies[boss].y;
                            enemies[i].value[2]=384.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=0.0;
                            i=2;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=1;
                            enemies[i].value[0]=enemies[boss].x;
                            enemies[i].value[1]=0.0;
                            enemies[i].value[2]=448.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=0.0;
                            break;
                        case 2500:
                            createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                            scratchCounters[1]=120;
                            scratchCounters[2]=1;
                            break;
                        case 2600:
                            createEffect(13,GetColor(255,255,255),player.x,player.y);
                            break;
                        case 2640:
                            i=3;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=2;
                            enemies[i].value[0]=player.x;
                            enemies[i].value[1]=player.y;
                            enemies[i].value[2]=0.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=0.0;
                            enemies[i].value[5]=300.0;
                            break;
                        case 2800:
                            createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                            break;
                        case 2840:
                            enemies[boss].value[0]=player.x;
                            enemies[boss].value[1]=player.y;
                            break;
                        case 3100:
                            createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                            break;
                        case 3140:
                            enemies[boss].value[0]=player.x;
                            enemies[boss].value[1]=player.y;
                            break;
                        case 3200:
                            createEffect(13,GetColor(255,255,255),player.x,player.y);
                            break;
                        case 3240:
                            i=4;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=2;
                            enemies[i].value[0]=player.x;
                            enemies[i].value[1]=player.y;
                            enemies[i].value[2]=0.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=0.0;
                            enemies[i].value[5]=250.0;
                            break;
                        case 3400:
                            createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                            break;
                        case 3440:
                            enemies[boss].value[0]=player.x;
                            enemies[boss].value[1]=player.y;
                            break;
                        case 3700:
                            createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                            break;
                        case 3740:
                            enemies[boss].value[0]=player.x;
                            enemies[boss].value[1]=player.y;
                            break;
                        case 3800:
                            createEffect(13,GetColor(255,255,255),player.x,player.y);
                            break;
                        case 3840:
                            i=5;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=2;
                            enemies[i].value[0]=player.x;
                            enemies[i].value[1]=player.y;
                            enemies[i].value[2]=0.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=0.0;
                            enemies[i].value[5]=200.0;
                            break;
                        case 4000:
                            createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                            break;
                        case 4040:
                            enemies[boss].value[0]=player.x;
                            enemies[boss].value[1]=player.y;
                            break;
                        case 4200:
                            createEffect(13,GetColor(255,255,255),player.x,player.y);
                            break;
                        case 4240:
                            i=6;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=2;
                            enemies[i].value[0]=player.x;
                            enemies[i].value[1]=player.y;
                            enemies[i].value[2]=0.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=0.0;
                            enemies[i].value[5]=150.0;
                            i=7;
                            enemies[i].counter[0]=1;
                            enemies[i].counter[1]=2;
                            enemies[i].value[0]=player.x;
                            enemies[i].value[1]=player.y;
                            enemies[i].value[2]=0.0;
                            enemies[i].value[3]=0.0;
                            enemies[i].value[4]=0.0;
                            enemies[i].value[5]=100.0;
                            break;
                        case 4300:
                            createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                            break;
                        case 4340:
                            enemies[boss].value[0]=192.0;
                            enemies[boss].value[1]=224.0;
                            break;
                        }
                    }
                    if(sceneFrame<2400) {
                        for(i=1;i<=scratchCounters[0];i++) {
                            if(enemies[i].counter[0]==1) {
                                enemies[i].value[0]+=enemies[i].value[3];
                                enemies[i].value[1]+=enemies[i].value[4];
                                if(enemies[i].counter[1]==0)
                                    DrawLine((int)enemies[i].value[0]+32,(int)enemies[i].value[1]+16,(int)(enemies[i].value[0]+enemies[i].value[2])+32,(int)enemies[i].value[1]+16,GetColor(255,255,255),1);
                                else if(enemies[i].counter[1]==1)
                                    DrawLine((int)enemies[i].value[0]+32,(int)enemies[i].value[1]+16,(int)enemies[i].value[0]+32,(int)(enemies[i].value[1]+enemies[i].value[2])+16,GetColor(255,255,255),1);
                                else if(enemies[i].counter[1]==2)
                                    DrawCircle((int)enemies[i].value[0]+32,(int)enemies[i].value[1]+16,(int)enemies[i].value[2],GetColor(255,255,255),0);
                            }
                        }
                    }
                    else {
                        if(sceneFrame>=2540 && --scratchCounters[2]==0) {
                            scratchCounters[1]-=2;
                            scratchCounters[2]=scratchCounters[1];
                            double angle=nextSequenceValue(6283.0)*0.001;
                            createProjectileSpread(2,0,255,255,255,2,255,enemies[boss].x,enemies[boss].y,10,3.1415926535898*2/10,2.6,angle,0,0,1,41);
                            createProjectileSpread(2,0,255,255,255,2,255,enemies[boss].x,enemies[boss].y,10,3.1415926535898*2/10,1.7,angle+3.1415926535898/10,0,0,1,41);
                        }
                        for(i=1;i<=scratchCounters[0];i++) {
                            if(enemies[i].counter[0]==1) {
                                if(i==1) enemies[i].value[1]=enemies[boss].y;
                                else if(i==2) enemies[i].value[0]=enemies[boss].x;
                                else {
                                    enemies[i].value[0]=player.x;
                                    enemies[i].value[1]=player.y;
                                    if(enemies[i].value[2]<enemies[i].value[5]) enemies[i].value[2]+=1.0;
                                }
                                if(enemies[i].counter[1]==0)
                                    DrawLine((int)enemies[i].value[0]+32,(int)enemies[i].value[1]+16,(int)(enemies[i].value[0]+enemies[i].value[2])+32,(int)enemies[i].value[1]+16,GetColor(255,255,255),1);
                                else if(enemies[i].counter[1]==1)
                                    DrawLine((int)enemies[i].value[0]+32,(int)enemies[i].value[1]+16,(int)enemies[i].value[0]+32,(int)(enemies[i].value[1]+enemies[i].value[2])+16,GetColor(255,255,255),1);
                                else if(enemies[i].counter[1]==2)
                                    DrawCircle((int)enemies[i].value[0]+32,(int)enemies[i].value[1]+16,(int)enemies[i].value[2],GetColor(255,255,255),0);
                            }
                        }
                    }
                    for(int i=1;i<=scratchCounters[0]-1;i++) {
                        if(enemies[i].counter[0]==1) {
                            for(int j=i+1;j<=scratchCounters[0];j++) {
                                if(enemies[j].counter[0]==1) {
                                    xP=-99999.0;
                                    otherX=-99999.0;
                                    if(enemies[i].counter[1]==0) {
                                        if(enemies[j].counter[1]==1) {
                                            xP=enemies[j].value[0];
                                            yP=enemies[i].value[1];
                                        }
                                        else if(enemies[j].counter[1]==2) {
                                            lineOffset=enemies[i].value[1]-enemies[j].value[1];
                                            if(abs(lineOffset)<=enemies[j].value[2]) {
                                                halfAngle=acos(abs(lineOffset)/enemies[j].value[2]);
                                                theta=lineOffset>=0.0?3.1415926535898/2:-3.1415926535898/2;
                                                xP=enemies[j].value[0]+enemies[j].value[2]*cos(theta+halfAngle);
                                                yP=enemies[j].value[1]+enemies[j].value[2]*sin(theta+halfAngle);
                                                otherX=enemies[j].value[0]+enemies[j].value[2]*cos(theta-halfAngle);
                                                otherY=enemies[j].value[1]+enemies[j].value[2]*sin(theta-halfAngle);
                                            }
                                        }
                                    }
                                    else if(enemies[i].counter[1]==1) {
                                        if(enemies[j].counter[1]==0) {
                                            xP=enemies[i].value[0];
                                            yP=enemies[j].value[1];
                                        }
                                        else if(enemies[j].counter[1]==2) {
                                            lineOffset=enemies[i].value[0]-enemies[j].value[0];
                                            if(abs(lineOffset)<=enemies[j].value[2]) {
                                                halfAngle=acos(abs(lineOffset)/enemies[j].value[2]);
                                                theta=lineOffset>=0.0?0.0:3.1415926535898;
                                                xP=enemies[j].value[0]+enemies[j].value[2]*cos(theta+halfAngle);
                                                yP=enemies[j].value[1]+enemies[j].value[2]*sin(theta+halfAngle);
                                                otherX=enemies[j].value[0]+enemies[j].value[2]*cos(theta-halfAngle);
                                                otherY=enemies[j].value[1]+enemies[j].value[2]*sin(theta-halfAngle);
                                            }
                                        }
                                    }
                                    else if(enemies[j].counter[1]==0) {
                                        lineOffset=enemies[j].value[1]-enemies[i].value[1];
                                        if(abs(lineOffset)<=enemies[i].value[2]) {
                                            halfAngle=acos(abs(lineOffset)/enemies[i].value[2]);
                                            theta=lineOffset>=0.0?3.1415926535898/2:-3.1415926535898/2;
                                            xP=enemies[i].value[0]+enemies[i].value[2]*cos(theta+halfAngle);
                                            yP=enemies[i].value[1]+enemies[i].value[2]*sin(theta+halfAngle);
                                            otherX=enemies[i].value[0]+enemies[i].value[2]*cos(theta-halfAngle);
                                            otherY=enemies[i].value[1]+enemies[i].value[2]*sin(theta-halfAngle);
                                        }
                                    }
                                    else if(enemies[j].counter[1]==1) {
                                        lineOffset=enemies[j].value[0]-enemies[i].value[0];
                                        if(abs(lineOffset)<=enemies[i].value[2]) {
                                            halfAngle=acos(abs(lineOffset)/enemies[i].value[2]);
                                            theta=lineOffset>=0.0?0.0:3.1415926535898;
                                            xP=enemies[i].value[0]+enemies[i].value[2]*cos(theta+halfAngle);
                                            yP=enemies[i].value[1]+enemies[i].value[2]*sin(theta+halfAngle);
                                            otherX=enemies[i].value[0]+enemies[i].value[2]*cos(theta-halfAngle);
                                            otherY=enemies[i].value[1]+enemies[i].value[2]*sin(theta-halfAngle);
                                        }
                                    }
                                    else if(enemies[j].counter[1]==2) {
                                        // The two moving circles stay apart. The later circles are concentric.
                                    }
                                    if(0.0<=xP && xP<=384.0 && 0.0<=yP && yP<=448.0)
                                        createProjectileSpread(4,0,255,255,255,0,255,xP,yP,1,0.0,1.5,0.0,0,0,1,41);
                                    if(0.0<=otherX && otherX<=384.0 && 0.0<=otherY && otherY<=448.0)
                                        createProjectileSpread(4,0,255,255,255,0,255,otherX,otherY,1,0.0,1.5,0.0,0,0,1,41);
                                }
                            }
                        }
                    }
                }
            }
            else if(playerCharacter==1) {
                if(sceneFrame==0) {
                    strcpy(bossState.phaseDisplayName,"「生老病死オブザーバー」");
                    beginBossPhase(1,60,0,162);
                    scratchValues[0]=-1.4707963267949;
                    scratchCounters[0]=0;
                }
                else if(sceneFrame==60) createEffect(10,GetColor(0,0,255),192.0,224.0);
                else if(sceneFrame==110) enemies[boss].value[1]=-200.0;
                else if(sceneFrame>=100 && sceneFrame<=320) {
                    if(sceneFrame==200) {
                        enemies[boss].x=-200.0;
                        enemies[boss].value[0]=enemies[boss].x;
                    }
                    if(sceneFrame%20==0) {
                        double angle,speed;
                        int enemyIndex;
                        int markerIndex=createEnemyMarker(14,1,1410065407,142,nextSequenceValue(200.0)*0.1+182.0,nextSequenceValue(200.0)*0.1+214.0);
                        for(int i=0;i<=1;i++) {
                            angle=scratchValues[0];
                            speed=nextSequenceValue(100.0)*0.01+1.2;
                            enemyIndex=allocateBasicEnemy();
                            if(enemyIndex!=-1) {
                                enemies[enemyIndex].kind=effects[markerIndex].enemyKind;
                                enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                                enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                                enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                                enemies[enemyIndex].x=effects[markerIndex].x;
                                enemies[enemyIndex].y=effects[markerIndex].y;
                                enemies[enemyIndex].unknown72=cos(angle)*speed;
                                enemies[enemyIndex].unknown80=sin(angle)*speed;
                            }
                            scratchValues[0]+=nextSequenceValue(100.0)*0.001+0.4;
                        }
                    }
                }
                else if(sceneFrame==2400) {
                    enemies[boss].x=192.0;
                    enemies[boss].value[0]=enemies[boss].x;
                    enemies[boss].value[1]=80.0;
                }
                else if(sceneFrame==2600) {
                    int n;
                    double angle=nextSequenceValue(6283.0)*0.001;
                    for(int i=0;i<=59;i++) {
                        n=allocateProjectile(2,1,0,0,0,0,255,1,41);
                        if(n!=-1) {
                            bullets[n].x=enemies[boss].x;
                            bullets[n].y=enemies[boss].y;
                            bullets[n].moveX=cos(angle)*0.35;
                            bullets[n].moveY=sin(angle)*0.29;
                            bullets[n].update=213;
                            bullets[n].clearProtection=1;
                        }
                        angle+=3.1415926535898*2/60;
                    }
                }
                else if(sceneFrame>=2700 && sceneFrame%50==0) {
                    double speed;
                    int enemyIndex;
                    int enemyKind=nextSequenceValue(4);
                    int markerIndex=createEnemyMarker(14,enemyKind,1410065407,143,enemies[boss].x,enemies[boss].y);
                    double angle=scratchValues[0];
                    for(int i=0;i<=4;i++) {
                        speed=1.0;
                        enemyIndex=allocateBasicEnemy();
                        if(enemyIndex!=-1) {
                            enemies[enemyIndex].kind=effects[markerIndex].enemyKind;
                            enemies[enemyIndex].maxHealth=effects[markerIndex].enemyHealth;
                            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
                            enemies[enemyIndex].update=effects[markerIndex].enemyUpdate;
                            enemies[enemyIndex].x=effects[markerIndex].x;
                            enemies[enemyIndex].y=effects[markerIndex].y;
                            enemies[enemyIndex].unknown72=cos(angle)*speed;
                            enemies[enemyIndex].unknown80=sin(angle)*speed;
                        }
                        angle+=3.1415926535898*2/5;
                    }
                    scratchValues[0]+=nextSequenceValue(100.0)*0.001+0.4;
                }
                if(sceneFrame>=400 && sceneFrame<=2600) {
                    if(sceneFrame%300==100) {
                        createEffect(10,GetColor(0,0,255),8.0,8.0);
                        createEffect(10,GetColor(0,0,255),8.0,440.0);
                        createEffect(10,GetColor(0,0,255),376.0,8.0);
                        createEffect(10,GetColor(0,0,255),376.0,440.0);
                    }
                    else if(sceneFrame%300==140) {
                        createProjectileSpread(2,0,0,0,255,2,255,8.0,8.0,1,0.0,2.0,0.0,0,0,1,41);
                        createProjectileSpread(2,0,0,0,255,2,255,8.0,440.0,1,0.0,2.0,0.0,0,0,1,41);
                        createProjectileSpread(2,0,0,0,255,2,255,376.0,8.0,1,0.0,2.0,0.0,0,0,1,41);
                        createProjectileSpread(2,0,0,0,255,2,255,376.0,440.0,1,0.0,2.0,0.0,0,0,1,41);
                    }
                }
            }
            else {
                if(sceneFrame==0) {
                    strcpy(bossState.phaseDisplayName,"「地の塩、世の光」");
                    beginBossPhase(1,60,0,163);
                }
                else if(sceneFrame==60) createEffect(12,GetColor(0,0,255),enemies[boss].x,enemies[boss].y);
                else if(sceneFrame==100) {
                    scratchValues[0]=192.0;
                    scratchValues[1]=0.05;
                    scratchValues[2]=0.0;
                    int n=allocateProjectile(18,0,0,0,255,2,255,1,41);
                    if(n!=-1) {
                        bullets[n].x=enemies[boss].x;
                        bullets[n].y=enemies[boss].y;
                        bullets[n].update=214;
                        bullets[n].clearProtection=1;
                        bullets[n].speed=0.0;
                        bullets[n].counter[0]=nextSequenceValue(1);
                        bullets[n].value[0]=bullets[n].counter[0]?3.1415926535898:0.0;
                        bullets[n].value[1]=0.0;
                    }
                    enemies[boss].unknown44=0;
                }
                else if(sceneFrame==110) enemies[boss].value[1]=648.0;
                else if(sceneFrame==200) {
                    enemies[boss].x=-200.0;
                    enemies[boss].value[0]=enemies[boss].x;
                }
                else if(sceneFrame==1500) {
                    scratchValues[1]=0.045;
                    scratchValues[2]=0.0;
                }
                else if(sceneFrame==1600) {
                    enemies[boss].x=192.0;
                    enemies[boss].y=-200.0;
                    enemies[boss].value[0]=enemies[boss].x;
                    enemies[boss].value[1]=80.0;
                    bossState.effectX=enemies[boss].x;
                    bossState.effectY=enemies[boss].y;
                }
                else if(sceneFrame==1660) createEffect(12,GetColor(255,0,0),enemies[boss].x,enemies[boss].y);
                else if(sceneFrame==1700) {
                    int n=allocateProjectile(18,0,255,0,0,2,255,1,41);
                    if(n!=-1) {
                        bullets[n].x=enemies[boss].x;
                        bullets[n].y=enemies[boss].y;
                        bullets[n].update=216;
                        bullets[n].clearProtection=1;
                        bullets[n].value[0]=15.0;
                        bullets[n].value[1]=bullets[n].x;
                        bullets[n].value[2]=bullets[n].y;
                        bullets[n].value[3]=0.4;
                        bullets[n].counter[0]=90;
                    }
                    enemies[boss].unknown44=0;
                }
                else if(sceneFrame==1710) enemies[boss].value[1]=-200.0;
                else if(sceneFrame==2900) {
                    enemies[boss].x=player.x>=192.0?-200:584;
                    enemies[boss].y=192.0;
                    enemies[boss].value[0]=enemies[boss].x<=192.0?30:354;
                    enemies[boss].value[1]=enemies[boss].y;
                    bossState.effectX=enemies[boss].x;
                    bossState.effectY=enemies[boss].y;
                }
                else if(sceneFrame==2960) createEffect(12,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
                else if(sceneFrame==3000) {
                    int n=allocateProjectile(18,0,0,255,0,2,255,1,41);
                    if(n!=-1) {
                        bullets[n].x=enemies[boss].x;
                        bullets[n].y=enemies[boss].y;
                        bullets[n].update=218;
                        bullets[n].clearProtection=1;
                    }
                    enemies[boss].unknown44=0;
                }
                if(sceneFrame>=100) {
                    scratchValues[1]*=0.998;
                    if(sceneFrame<1500) scratchValues[2]+=0.0085;
                }
            }
            break;
        }
        break;
    case 7:
        switch(sceneProgress) {
        case 0:
            if(sceneFrame==1) {
                if(player.continueCount==0) playMusic(14,1);
                boss=allocateSpecialEnemy(7);
                enemies[boss].x=selectCharacter(192,999999,192);
                enemies[boss].y=selectCharacter(-30,-999999,-30);
                if(playerCharacter==1) enemies[boss].update=0;
                else {
                    enemies[boss].update=14;
                    enemies[boss].value[0]=192.0;
                    enemies[boss].value[1]=selectCharacter(80,80,224);
                }
            }
            else if(sceneFrame==10) {
                if(playerCharacter!=1) beginBossIntro();
            }
            else if(sceneFrame==60) {
                sceneProgress=1;
                sceneFrame=-1;
            }
            break;
        case 1:
            if(playerCharacter==0) {
                if(sceneFrame==0) {
                    strcpy(bossState.phaseDisplayName,"「死を生む黒色の星」");
                    beginBossPhase(1,90,0,164);
                }
                else if(sceneFrame==100) createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                else if(sceneFrame==140) {
                    createEffect(14,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                    int n=allocateProjectile(18,0,255,255,255,0,255,1,41);
                    if(n!=-1) {
                        bullets[n].x=enemies[boss].x;
                        bullets[n].y=enemies[boss].y;
                        bullets[n].value[0]=nextSequenceValue(6283.0)*0.001;
                        bullets[n].counter[0]=0;
                        bullets[n].update=219;
                        bullets[n].clearProtection=1;
                    }
                    for(int i=0;i<=11;i++) {
                        createProjectileSpread(11,0,240,240,240,0,255,enemies[boss].x,enemies[boss].y,1,0.0,i*0.5+3.5,0.0,0,0,1,41);
                        createProjectileSpread(11,0,240,240,240,0,255,enemies[boss].x+35.0,enemies[boss].y+8.0,1,0.0,i*0.5+3.5,0.0,0,0,1,41);
                        createProjectileSpread(11,0,240,240,240,0,255,enemies[boss].x-35.0,enemies[boss].y+8.0,1,0.0,i*0.5+3.5,0.0,0,0,1,41);
                        createProjectileSpread(11,0,240,240,240,0,255,enemies[boss].x+80.0,enemies[boss].y+20.0,1,0.0,i*0.5+3.5,0.0,0,0,1,41);
                        createProjectileSpread(11,0,240,240,240,0,255,enemies[boss].x-80.0,enemies[boss].y+20.0,1,0.0,i*0.5+3.5,0.0,0,0,1,41);
                    }
                    enemies[boss].update=0;
                    enemies[boss].x=999999.0;
                    enemies[boss].y=-999999.0;
                }
            }
            else if(playerCharacter==1) {
                if(sceneFrame==0) {
                    strcpy(bossState.phaseDisplayName,"「死生有命リボルター」");
                    beginBossPhase(1,60,0,165);
                    bossState.effectMode=0;
                    scratchCounters[1]=0;
                    scratchCounters[2]=41;
                    scratchCounters[3]=1;
                }
                else if(sceneFrame==100) createEffect(10,GetColor(255,255,255),192.0,140.0);
                else if(sceneFrame==140) {
                    createEffect(14,GetColor(255,255,255),192.0,140.0);
                    int n=allocateProjectile(30,0,255,255,255,0,255,1,41);
                    if(n!=-1) {
                        bullets[n].x=192.0;
                        bullets[n].y=140.0;
                        bullets[n].update=224;
                        bullets[n].clearProtection=1;
                        bullets[n].angle=1.0;
                    }
                }
                else if(sceneFrame==300) createEffect(10,GetColor(255,255,255),192.0,140.0);
                if(sceneFrame>=200 && scratchCounters[2]>=1) {
                    scratchCounters[2]--;
                    if(scratchCounters[2]==40) createEffect(10,GetColor(0,0,0),192.0,140.0);
                    else if(scratchCounters[2]==0) {
                        createEffect(14,GetColor(0,0,0),192.0,140.0);
                        int n=allocateSpecialEnemy(7);
                        enemies[n].update=144;
                        enemies[n].x=192.0;
                        enemies[n].y=140.0;
                        enemies[n].maxHealth=50;
                        enemies[n].health=50;
                        enemies[n].counter[0]=38;
                        enemies[n].counter[1]=0;
                        scratchCounters[0]=n;
                        bossState.specialCounter=2;
                        bossState.specialIndex=0;
                    }
                }
            }
            else {
                if(sceneFrame==0) {
                    strcpy(bossState.phaseDisplayName,"「もっと光を」");
                    beginBossPhase(1,60,0,166);
                }
                else if(sceneFrame==100) createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                if(sceneFrame>=140) {
                    if(sceneFrame==140) {
                        double angle;
                        int n;
                        enemies[boss].value[0]=nextSequenceValue(6283.0)*0.001;
                        for(int i=0;i<30;i++) {
                            n=allocateProjectile(37,3,0,0,0,1,255,0,41);
                            if(n!=-1) {
                                angle=enemies[boss].value[0]+i*(3.1415926535898*2/30);
                                bullets[n].update=226;
                                bullets[n].value[0]=nextSequenceValue(1)?nextSequenceValue(100.0)*0.0001+0.003:-(nextSequenceValue(100.0)*0.0001+0.003);
                                bullets[n].x=192.0;
                                bullets[n].y=224.0;
                                bullets[n].moveX=cos(angle)*3.0;
                                bullets[n].moveY=sin(angle)*3.0;
                                bullets[n].angle=nextSequenceValue(6283.0)*0.001;
                                bullets[n].unknown60=1;
                                bullets[n].clearProtection=1;
                            }
                        }
                        enemies[boss].value[0]=nextSequenceValue(6283.0)*0.001;
                        for(int i=0;i<30;i++) {
                            n=allocateProjectile(37,2,0,0,0,1,255,0,41);
                            if(n!=-1) {
                                angle=enemies[boss].value[0]+i*(3.1415926535898*2/30);
                                bullets[n].update=226;
                                bullets[n].value[0]=nextSequenceValue(1)?nextSequenceValue(100.0)*0.0001+0.003:-(nextSequenceValue(100.0)*0.0001+0.003);
                                bullets[n].x=192.0;
                                bullets[n].y=224.0;
                                bullets[n].moveX=cos(angle)*1.5;
                                bullets[n].moveY=sin(angle)*1.5;
                                bullets[n].angle=nextSequenceValue(6283.0)*0.001;
                                bullets[n].unknown60=1;
                                bullets[n].clearProtection=1;
                            }
                        }
                        enemies[boss].update=0;
                        enemies[boss].x=999999.0;
                        enemies[boss].y=-999999.0;
                        scratchCounters[0]=10;
                        scratchCounters[1]=10;
                        scratchCounters[2]=nextSequenceValue(1);
                    }
                    if(sceneFrame%45==0) {
                        int kind;
                        if(sceneFrame<=1800) kind=nextSequenceValue(2);
                        else kind=nextSequenceValue(4);
                        boss=allocateBasicEnemy();
                        if(boss!=-1) {
                            enemies[boss].kind=kind+100;
                            enemies[boss].maxHealth=120;
                            enemies[boss].health=120;
                            enemies[boss].unknown28=0;
                            enemies[boss].update=kind+146;
                            if(scratchCounters[2]!=0) {
                                enemies[boss].x=-20.0;
                                enemies[boss].unknown72=1.0;
                            }
                            else {
                                enemies[boss].x=404.0;
                                enemies[boss].unknown72=-1.0;
                            }
                            enemies[boss].y=sceneFrame<=1800?nextSequenceValue(26000.0)*0.01+10.0:nextSequenceValue(28000.0)*0.01+10.0;
                            enemies[boss].count=nextSequenceValue(99);
                        }
                        scratchCounters[2]=1-scratchCounters[2];
                    }
                    if(sceneFrame%140==0) {
                        double angle;
                        int n;
                        enemies[boss].value[0]=nextSequenceValue(6283.0)*0.001;
                        for(int i=0;i<scratchCounters[0];i++) {
                            n=allocateProjectile(37,3,0,0,0,1,255,0,41);
                            if(n!=-1) {
                                angle=enemies[boss].value[0]+3.1415926535898*2/scratchCounters[0]*i;
                                bullets[n].update=226;
                                bullets[n].value[0]=nextSequenceValue(1)?nextSequenceValue(100.0)*0.0001+0.003:-(nextSequenceValue(100.0)*0.0001+0.003);
                                bullets[n].x=192.0;
                                bullets[n].y=224.0;
                                bullets[n].moveX=cos(angle)*0.3;
                                bullets[n].moveY=sin(angle)*0.3;
                                bullets[n].angle=nextSequenceValue(6283.0)*0.001;
                                bullets[n].unknown60=1;
                                bullets[n].clearProtection=1;
                            }
                        }
                        if(scratchCounters[0]<26) scratchCounters[0]++;
                    }
                    else if(sceneFrame%140==70 && sceneFrame>=1800) {
                        double angle;
                        int n;
                        enemies[boss].value[0]=nextSequenceValue(6283.0)*0.001;
                        for(int i=0;i<scratchCounters[1];i++) {
                            n=allocateProjectile(37,2,0,0,0,1,255,0,41);
                            if(n!=-1) {
                                angle=enemies[boss].value[0]+3.1415926535898*2/scratchCounters[1]*i;
                                bullets[n].update=226;
                                bullets[n].value[0]=nextSequenceValue(1)?nextSequenceValue(100.0)*0.0001+0.003:-(nextSequenceValue(100.0)*0.0001+0.003);
                                bullets[n].x=192.0;
                                bullets[n].y=224.0;
                                bullets[n].moveX=cos(angle)*0.3;
                                bullets[n].moveY=sin(angle)*0.3;
                                bullets[n].angle=nextSequenceValue(6283.0)*0.001;
                                bullets[n].unknown60=1;
                                bullets[n].clearProtection=1;
                            }
                        }
                        if(scratchCounters[1]<14) scratchCounters[1]++;
                    }
                    double distance,distanceX,distanceY,originX,originY;
                    for(int i=1000;i<3000;i++) {
                        if(bullets[i].active!=1) continue;
                        distanceX=player.x-bullets[i].x;
                        distanceY=player.y-bullets[i].y;
                        distance=sqrt(distanceX*distanceX+distanceY*distanceY);
                        if(distance<=96.0) bullets[i].blendParam-=192-(int)distance;
                    
                    }
                    if(playerShot==0) {
                        if(CheckStatePadOrKey(configpad.shot)!=0) {
                            if(CheckStatePadOrKey(configpad.slow)==0) {
                                for(int i=0;i<=2;i++) {
                                    originX=options[i].x-32.0;
                                    originY=options[i].y-16.0;
                                    for(int j=1000;j<3000;j++) {
                                        if(bullets[j].active!=1) continue;
                                        distanceX=originX-bullets[j].x;
                                        distanceY=originY-bullets[j].y;
                                        distance=sqrt(distanceX*distanceX+distanceY*distanceY);
                                        if(distance<=50.0) bullets[j].blendParam-=255;
                                        else if(distance<=255.0) bullets[j].blendParam-=255-(int)((distance-50.0)/175.0*255.0);
                                    
                                    }
                                }
                            }
                            else {
                                for(int i=0;i<=2;i++) {
                                    originX=options[i].x-32.0;
                                    originY=options[i].y-16.0;
                                    for(int j=1000;j<2000;j++) {
                                        if(bullets[j].active!=1) continue;
                                        distanceX=originX-bullets[j].x;
                                        distanceY=originY-bullets[j].y;
                                        distance=sqrt(distanceX*distanceX+distanceY*distanceY);
                                        if(distance<=250.0) bullets[j].blendParam-=250-(int)distance;
                                    
                                    }
                                    for(int j=2000;j<3000;j++) {
                                        if(bullets[j].active!=1) continue;
                                        distanceX=originX-bullets[j].x;
                                        distanceY=originY-bullets[j].y;
                                        distance=sqrt(distanceX*distanceX+distanceY*distanceY);
                                        if(distance<=250.0) bullets[j].blendParam-=90-(int)(distance/25.0*9.0);
                                    
                                    }
                                }
                            }
                        }
                        for(int i=0;i<80;i++) {
                            if(moving[i].active!=1) continue;
                            originX=moving[i].x;
                            originY=moving[i].y;
                            for(int j=1000;j<2000;j++) {
                                if(bullets[j].active!=1) continue;
                                distanceX=originX-bullets[j].x;
                                distanceY=originY-bullets[j].y;
                                distance=sqrt(distanceX*distanceX+distanceY*distanceY);
                                if(distance<=100.0) {
                                    bullets[j].blendParam-=20-(int)(distance/5.0);
                                    if(moving[i].y-player.y<=60.0) bullets[j].blendParam-=15;
                                }
                            
                            }
                            for(int j=2000;j<3000;j++) {
                                if(bullets[j].active!=1) continue;
                                distanceX=originX-bullets[j].x;
                                distanceY=originY-bullets[j].y;
                                distance=sqrt(distanceX*distanceX+distanceY*distanceY);
                                if(distance<=100.0) {
                                    bullets[j].blendParam-=20-(int)(distance/5.0);
                                    if(moving[i].y-player.y<=60.0) bullets[j].blendParam-=15;
                                }
                            
                            }
                        
                        }
                    }
                    else if(playerShot==1) {
                        if(CheckStatePadOrKey(configpad.shot)!=0) {
                            double dx=player.x-enemies[boss].x,dy=player.y-enemies[boss].y;
                            double distance=sqrt(dx*dx+dy*dy);
                            for(int i=0;i<=3;i++) {
                                originX=options[i].x-32.0;
                                originY=options[i].y-16.0;
                                for(int j=2000;j<3000;j++) {
                                    if(bullets[j].active!=1) continue;
                                    distanceX=player.x-bullets[j].x;
                                    distanceY=player.y-bullets[j].y;
                                    distance=abs(options[i].currentOffsetY-sqrt(distanceX*distanceX+distanceY*distanceY));
                                    if(distance<=15.0) bullets[j].blendParam-=255;
                                    else if(distance<=30.0) bullets[j].blendParam-=255-(int)((distance-15.0)/15.0*255.0);
                                
                                }
                            }
                        }
                    }
                    else {
                        for(int i=0;i<16;i++) {
                            if(moving[i].active!=1) continue;
                            originX=moving[i].x;
                            originY=moving[i].y;
                            for(int j=1000;j<2000;j++) {
                                if(bullets[j].active!=1) continue;
                                distanceX=originX-bullets[j].x;
                                distanceY=originY-bullets[j].y;
                                distance=sqrt(distanceX*distanceX+distanceY*distanceY);
                                if(distance<=moving[i].scale*60.0) bullets[j].blendParam-=(int)((moving[i].scale*60.0-distance)*0.3);
                            
                            }
                            for(int j=2000;j<3000;j++) {
                                if(bullets[j].active!=1) continue;
                                distanceX=originX-bullets[j].x;
                                distanceY=originY-bullets[j].y;
                                distance=sqrt(distanceX*distanceX+distanceY*distanceY);
                                if(distance<=moving[i].scale*50.0) bullets[j].blendParam-=255;
                                else if(distance<=moving[i].scale*100.0) bullets[j].blendParam-=255-(int)((distance-moving[i].scale*50.0)/(moving[i].scale*50.0)*255.0);
                            
                            }
                        
                        }
                    }
                    for(int i=0;i<50;i++) {
                        if(effects[i].active!=1) continue;
                        originX=effects[i].x-32.0;
                        originY=effects[i].y-16.0;
                        for(int j=2000;j<3000;j++) {
                            if(bullets[j].active!=1) continue;
                            distanceX=originX-bullets[j].x;
                            distanceY=originY-bullets[j].y;
                            distance=sqrt(distanceX*distanceX+distanceY*distanceY);
                            if(distance<=effects[i].frame*6) bullets[j].blendParam-=255;
                        
                        }
                    
                    }
                }
            }
            break;
        }
        break;
    }
    if(sceneProgress==2) {
        if(sceneFrame==1) {
            if(bossState.phaseResult==0) sceneProgress=3;
            bossState.specialDisplayValue=255;
            bossState.specialStatus=0;
            if(enemies[boss].kind-10==7 && playerCharacter==1) {
                enemies[scratchCounters[0]].update=0;
                enemies[scratchCounters[0]].unknown40=1;
                enemies[scratchCounters[0]].unknown44=0;
            }
        }
        else if(sceneFrame==32) {
            if(enemies[boss].kind-10==7) {
                if(playerCharacter==0) createEffect(1,GetColor(0,0,0),192.0,80.0);
                else if(playerCharacter==1 && enemies[scratchCounters[0]].active==1) {
                    enemies[scratchCounters[0]].health=0;
                    enemies[scratchCounters[0]].unknown28=0;
                    enemies[scratchCounters[0]].active=0;
                    createEffect(1,GetColor(0,0,0),enemies[scratchCounters[0]].x,enemies[scratchCounters[0]].y);
                }
            }
            removeBoss(0);
        }
        else if(sceneFrame==256) ending.fade=1;
        else if(sceneFrame==511) {
            pauseSceneMovies();
            stopMusic();
            scene=10;
            returnToTitle();
            initializeTitle();
        }
    }
    else if(sceneProgress==3) {
        if(sceneFrame==32) {
            enemies[boss].update=17;
            if(enemies[boss].y>214.0 && enemies[boss].y<234.0 && enemies[boss].x>182.0 && enemies[boss].x<202.0) {
                enemies[boss].value[0]=enemies[boss].x<=player.x?-160:544;
                enemies[boss].value[1]=enemies[boss].y-60.0+nextSequenceValue(1200.0)*0.1;
            }
            else {
                if(enemies[boss].x<96.0) {
                    enemies[boss].value[0]=-160.0;
                    if(enemies[boss].y<=324.0) enemies[boss].value[1]=enemies[boss].y-nextSequenceValue(500.0)*0.1;
                    else enemies[boss].value[1]=enemies[boss].y+nextSequenceValue(500.0)*0.1;
                }
                else if(enemies[boss].x>288.0) {
                    enemies[boss].value[0]=544.0;
                    if(enemies[boss].y<=324.0) enemies[boss].value[1]=enemies[boss].y-nextSequenceValue(500.0)*0.1;
                    else enemies[boss].value[1]=enemies[boss].y+nextSequenceValue(500.0)*0.1;
                }
                else {
                    enemies[boss].value[0]=enemies[boss].x-60.0+nextSequenceValue(1200.0)*0.1;
                    if(enemies[boss].y<324.0) enemies[boss].value[1]=-160.0;
                    else enemies[boss].value[1]=608.0;
                }
            }
            enemies[boss].value[2]=nextSequenceValue(100.0)*0.1+30.0;
            enemies[boss].value[3]=nextSequenceValue(100.0)*0.1+30.0;
        }
        else if(sceneFrame==140) removeBoss(2);
        else if(sceneFrame==170) {
            suppressMusicBanner=6;
            menuValues[MENU_STATE]=0;
            menuValues[MENU_PAUSE_SELECTION]=0;
        }
    }
}
