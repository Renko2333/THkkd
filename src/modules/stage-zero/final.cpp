#include "../../shared_state.h"
#include "stage.h"
#include <DxLib.h>
#include <math.h>
#include <string.h>

void stageZeroFinalEncounter()
{
    int i,index,patternFrame,bulletMode;
    double bulletSpeed;
    int bossSlot=bossState.specialIndex;
    switch(sceneProgress)
    {
    case 0:
        if(sceneFrame==1)initializeDialogue(0);
        break;
    case 1:
    {
        patternFrame=sceneFrame%selectDifficulty(250,200,100,80,0,0);
        if(sceneFrame<=33)
        {
            if(sceneFrame==1)beginBossIntro();
            else if(sceneFrame==12)
            {
                createEffect(12,GetColor(0,255,0),enemies[bossSlot].x,enemies[bossSlot].y);
                enemies[bossSlot].unknown44=3;
                enemies[bossSlot].unknown48=0;
                enemies[bossSlot].unknown52=0;
            }
            else if(sceneFrame==33)
            {
                sceneFrame=selectDifficulty(229,179,79,51,0,0);
                scratchCounters[0]=0;
                beginBossPhase(0,30,sceneMultiplier*11000,-10);
                enemies[bossSlot].update=14;
                enemies[bossSlot].count=40;
                enemies[bossSlot].unknown44=0;
            }
            break;
        }
        else if(patternFrame<=7 || (patternFrame>=14 && patternFrame<=21))
        {
            switch(patternFrame)
            {
            case 0: goto phaseOneSingleShot;
            case 7: goto phaseOneSingleShot;
            case 14: goto phaseOneSingleShot;
            case 21:
            phaseOneSingleShot:
                scratchCounters[2]=0;break;
            case 1: goto phaseOnePairShot;
            case 6: goto phaseOnePairShot;
            case 15: goto phaseOnePairShot;
            case 20:
            phaseOnePairShot:
                scratchCounters[2]=1;break;
            case 2: goto phaseOneTripleShot;
            case 5: goto phaseOneTripleShot;
            case 16: goto phaseOneTripleShot;
            case 19:
            phaseOneTripleShot:
                scratchCounters[2]=2;break;
            case 3: goto phaseOneQuadShot;
            case 4: goto phaseOneQuadShot;
            case 17: goto phaseOneQuadShot;
            case 18:
            phaseOneQuadShot:
                scratchCounters[2]=3;break;
            }
            if(patternFrame==0 || patternFrame==14)scratchCounters[1]=nextSequenceValue(40)+250;
            double positionAngle=degreesToRadians(scratchCounters[1]-90);
            if(patternFrame<=7)
            {
                bulletSpeed=(patternFrame*2+3)*0.5;
                bulletMode=0;
            }
            else
            {
                bulletSpeed=(patternFrame*2-25)*0.5;
                bulletMode=1;
            }
            for(i=0;i<=scratchCounters[2];i++)
            {
                index=allocateProjectile(10,0,0,255,10,0,255,1,41);
                if(index!=-1)
                {
                    double offset=(scratchCounters[2]*0.5-i)*50.0;
                    bullets[index].x=enemies[bossSlot].x+cos(positionAngle)*offset;
                    bullets[index].y=enemies[bossSlot].y+sin(positionAngle)*offset;
                    double angle=degreesToRadians(scratchCounters[1]);
                    bullets[index].angle=angle;
                    bullets[index].moveX=cos(angle)*bulletSpeed;
                    bullets[index].moveY=sin(angle)*bulletSpeed;
                    bullets[index].counter[0]=bulletMode;
                    bullets[index].count=patternFrame<=7?patternFrame:patternFrame-14;
                    bullets[index].update=17;
                }
            }
        }
        if(patternFrame==selectDifficulty(148,112,26,8,0,0))
        {
            scratchCounters[0]++;
            if(scratchCounters[0]==2)
            {
                scratchCounters[0]=0;
                enemies[bossSlot].count=0;
                double aimX;
                if(player.x<120.0)aimX=120.0;
                else if(player.x>264.0)aimX=264.0;
                else aimX=player.x;
                if(aimX<enemies[bossSlot].x)
                    enemies[bossSlot].value[0]=enemies[bossSlot].x-nextSequenceValue(80.0)+20.0;
                else
                    enemies[bossSlot].value[0]=enemies[bossSlot].x+nextSequenceValue(80.0)-20.0;
                if(enemies[bossSlot].value[0]<60.0)
                    enemies[bossSlot].value[0]=60.0+nextSequenceValue(30.0);
                else if(enemies[bossSlot].value[0]>324.0)
                    enemies[bossSlot].value[0]=324.0-nextSequenceValue(30.0);
                enemies[bossSlot].value[1]=nextSequenceValue(70.0)+110.0;
            }
        }
        break;
    }
    case 2:
        if(sceneFrame==32)
        {
            switch(difficulty)
            {
            case 0:strcpy(bossState.phaseDisplayName,"ÈxïÑÅuìDèMàÍêló∑Åv");break;
            case 1:strcpy(bossState.phaseDisplayName,"ÈxïÑÅuìDèMàÍêló∑Åv");break;
            case 2:strcpy(bossState.phaseDisplayName,"ÈxïÑÅuñÿèMÇ∆ìDèMÅv");break;
            case 3:strcpy(bossState.phaseDisplayName,"ÈxïÑÅuñÿèMÇ∆ìDèMÅv");break;
            }
            beginBossPhase(1,40,sceneMultiplier*9500,3);
            enemies[bossSlot].count=0;
            enemies[bossSlot].counter[0]=0;
            enemies[bossSlot].value[0]=192.0;
            enemies[bossSlot].value[1]=90.0;
            enemies[bossSlot].update=22;
            scratchCounters[4]=10;
            scratchCounters[5]=selectDifficulty(20,20,32,32,0,0)+1;
            scratchCounters[6]=selectDifficulty(40,30,19,16,0,0);
            scratchCounters[7]=selectDifficulty(8,8,8,8,0,0);
            scratchValues[4]=selectDifficulty(2.0,2.0,2.5,2.5,0.0,0.0);
            for(i=10;i<=19;i++)scratchCounters[i]=0;
        }
        else if(sceneFrame==80)
        {
            enemies[bossSlot].value[0]=24.0;
            enemies[bossSlot].value[1]=60.0;
        }
        else if(sceneFrame>=138)
        {
            if(sceneFrame%scratchCounters[6]==0)
            {
                scratchCounters[scratchCounters[4]]=scratchCounters[5];
                scratchValues[scratchCounters[4]]=nextSequenceValue(3840.0)*0.1;
                scratchCounters[4]++;
                if(scratchCounters[4]==20)scratchCounters[4]=10;
            }
            for(i=10;i<=19;i++)
            {
                if(scratchCounters[i]!=0)
                {
                    scratchCounters[i]--;
                    if(scratchCounters[i]%scratchCounters[7]==0)
                    {
                        index=allocateProjectile(9,0,0,128,255,2,255,1,41);
                        if(index!=-1)
                        {
                            bullets[index].x=scratchValues[i];
                            bullets[index].y=4.0;
                            bullets[index].moveY=scratchValues[4];
                            bullets[index].update=18;
                        }
                    }
                }
            }
            int patternFrame=(sceneFrame-138)%selectDifficulty(350,300,228,210,0,0);
            if(sceneFrame==138)
            {
                enemies[bossSlot].count=0;
                enemies[bossSlot].value[0]=24.0;
                enemies[bossSlot].value[1]=60.0;
            }
            else if(patternFrame==6 && difficulty>=2)
            {
                double shotX,angle;
                if(enemies[bossSlot].x<192.0){shotX=16.0;angle=0.0;}
                else{shotX=368.0;angle=3.1415926535898;}
                double shotY;
                if(player.y>=224.0)
                    shotY=player.y-(4-difficulty)*64+nextSequenceValue(40.0)-20.0;
                else
                    shotY=(4-difficulty)*64+player.y+nextSequenceValue(40.0)-20.0;
                for(i=0;i<=12;i++)
                {
                    scratchCounters[0]=i*6;
                    scratchCounters[1]=i*6+1;
                    createProjectileSpread(11,1,0,255,0,2,255,shotX,shotY,1,0.0,1.12,angle,1,2,0,41);
                }
            }
            else if(patternFrame==16)
            {
                double shotX,angle;
                if(enemies[bossSlot].x<192.0){shotX=-16.0;angle=0.0;}
                else{shotX=400.0;angle=3.1415926535898;}
                scratchCounters[2]=selectDifficulty(78,60,24,24,0,0);
                for(i=0;i<=5;i++)
                {
                    scratchCounters[0]=i*5;
                    scratchCounters[1]=i*5+1;
                    scratchCounters[3]=i*scratchCounters[2]/6;
                    createProjectileSpread(11,1,187,51,0,2,255,shotX,92.0,1,0.0,2.1,angle,1,19,0,41);
                }
            }
            else if(patternFrame==48)
            {
                enemies[bossSlot].counter[0]=1;
                if(enemies[bossSlot].x<192.0)
                {
                    enemies[bossSlot].x=24.0;
                    enemies[bossSlot].value[2]=2.1;
                }
                else
                {
                    enemies[bossSlot].x=360.0;
                    enemies[bossSlot].value[2]=-2.1;
                }
            }
            else if(patternFrame==208)
            {
                enemies[bossSlot].value[2]=0.0;
                enemies[bossSlot].x=enemies[bossSlot].x<192.0?24:360;
            }
        }
        break;
    case 3:
    {
        patternFrame=(sceneFrame-40)%selectDifficulty(195,155,87,64,0,0);
        if(sceneFrame<=100)
        {
            if(sceneFrame==1)
            {
                enemies[bossSlot].update=14;
                enemies[bossSlot].value[0]=192.0;
                enemies[bossSlot].value[1]=140.0;
            }
            else if(sceneFrame==60)
            {
                createEffect(12,GetColor(0,255,0),192.0,140.0);
                enemies[bossSlot].unknown44=3;
                enemies[bossSlot].unknown48=0;
                enemies[bossSlot].unknown52=0;
            }
            else if(sceneFrame==100)
            {
                sceneFrame=selectDifficulty(194,154,86,63,0,0)+40;
                scratchCounters[4]=0;
                scratchCounters[3]=-30;
                beginBossPhase(0,30,sceneMultiplier*11000,-10);
                enemies[bossSlot].count=40;
                enemies[bossSlot].update=14;
                enemies[bossSlot].value[0]=enemies[bossSlot].x;
                enemies[bossSlot].value[1]=enemies[bossSlot].y;
                enemies[bossSlot].unknown44=0;
            }
            break;
        }
        else if(patternFrame<=7 || (patternFrame>=14 && patternFrame<=21))
        {
            switch(patternFrame)
            {
            case 0: goto phaseThreeSingleShot;
            case 7: goto phaseThreeSingleShot;
            case 14: goto phaseThreeSingleShot;
            case 21:
            phaseThreeSingleShot:
                scratchCounters[2]=0;break;
            case 1: goto phaseThreePairShot;
            case 6: goto phaseThreePairShot;
            case 15: goto phaseThreePairShot;
            case 20:
            phaseThreePairShot:
                scratchCounters[2]=1;break;
            case 2: goto phaseThreeTripleShot;
            case 5: goto phaseThreeTripleShot;
            case 16: goto phaseThreeTripleShot;
            case 19:
            phaseThreeTripleShot:
                scratchCounters[2]=2;break;
            case 3: goto phaseThreeQuadShot;
            case 4: goto phaseThreeQuadShot;
            case 17: goto phaseThreeQuadShot;
            case 18:
            phaseThreeQuadShot:
                scratchCounters[2]=3;break;
            }
            if(patternFrame==0)
            {
                scratchValues[0]=radiansToDegrees(atan2(player.y-enemies[bossSlot].y,player.x-enemies[bossSlot].x))+180.0+
                    scratchCounters[3]*selectDifficulty(1.0,0.7,1.1,1.0,0.0,0.0);
                scratchCounters[3]+=(difficulty<=1?60:30);
                if(scratchCounters[3]>=60)scratchCounters[3]=-30;
            }
            else if(patternFrame==14)scratchValues[0]=nextSequenceValue(40.0)+250.0;
            double positionAngle=degreesToRadians(scratchValues[0]-90.0);
            int shotFrame;
            if(patternFrame<=7){bulletSpeed=(patternFrame*2+3)*0.5;bulletMode=2;shotFrame=patternFrame;}
            else{bulletSpeed=(patternFrame*2-25)*0.5;bulletMode=1;shotFrame=patternFrame-14;}
            for(i=0;i<=scratchCounters[2];i++)
            {
                index=allocateProjectile(10,0,0,255,10,0,255,1,41);
                if(index!=-1)
                {
                    double offset=(scratchCounters[2]*0.5-i)*50.0;
                    bullets[index].x=enemies[bossSlot].x+cos(positionAngle)*offset;
                    bullets[index].y=enemies[bossSlot].y+sin(positionAngle)*offset;
                    double angle=degreesToRadians(scratchValues[0]);
                    bullets[index].angle=angle;
                    bullets[index].moveX=cos(angle)*bulletSpeed;
                    bullets[index].moveY=sin(angle)*bulletSpeed;
                    bullets[index].counter[0]=bulletMode;
                    if(bulletMode==2)bullets[index].value[2]=scratchValues[0];
                    bullets[index].count=shotFrame;
                    bullets[index].update=17;
                }
            }
        }
        if(patternFrame==selectDifficulty(118,102,26,8,0,0))
        {
            scratchCounters[4]++;
            if(scratchCounters[4]==2)
            {
                scratchCounters[4]=0;
                enemies[bossSlot].count=0;
                enemies[bossSlot].value[0]=nextSequenceValue(100.0)+192.0-50.0;
                enemies[bossSlot].value[1]=nextSequenceValue(60.0)+140.0-30.0;
            }
        }
        break;
    }
    case 4:
        if(sceneFrame==1)scratchCounters[0]=selectDifficulty(502,452,268,208,0,0);
        if(sceneFrame==32)
        {
            switch(difficulty)
            {
            case 0:strcpy(bossState.phaseDisplayName,"åñâ‹ÅuíKÇ∆åœÇÃîné≠ééçáÅv");break;
            case 1:strcpy(bossState.phaseDisplayName,"çáêÌÅuà¢îgíKçáêÌÅv");break;
            case 2:strcpy(bossState.phaseDisplayName,"çáêÌÅuïΩê¨íKçáêÌÅv");break;
            case 3:strcpy(bossState.phaseDisplayName,"êÌëàÅuéOåıïPíKÅv");break;
            }
            beginBossPhase(1,41,selectDifficulty(25000,19500,19500,24000,0,0),7);
            enemies[bossSlot].count=0;
            enemies[bossSlot].value[0]=192.0;
            enemies[bossSlot].value[1]=60.0;
            enemies[bossSlot].update=difficulty==3?14:23;
            scratchCounters[1]=selectDifficulty(660,660,380,380,0,0);
        }
        if(difficulty==0)
        {
            if(sceneFrame>=130 && sceneFrame<=260)
            {
                if(sceneFrame%20==0)createEffect(10,GetColor(0,255,0),0.0,(sceneFrame-130)*3.4);
                else if(sceneFrame%20==10)createEffect(10,GetColor(255,0,0),384.0,(sceneFrame-130)*3.4);
            }
            if(sceneFrame>=170 && sceneFrame<=300)
            {
                if(sceneFrame%20==0)
                {
                    index=allocateProjectile(2,1,0,255,0,2,255,0,41);
                    bullets[index].value[0]=3.1415926535898;
                    bullets[index].value[1]=92.0;
                    bullets[index].value[2]=0.0130899693899575;
                    bullets[index].x=bullets[index].value[1]+cos(bullets[index].value[0])*92.0;
                    bullets[index].y=(sceneFrame-170)*3.4;
                    bullets[index].clearProtection=1;
                    bullets[index].update=160;
                }
                else if(sceneFrame%20==10)
                {
                    index=allocateProjectile(2,1,255,0,0,2,255,0,41);
                    bullets[index].value[0]=0.0;
                    bullets[index].value[1]=292.0;
                    bullets[index].value[2]=0.0130899693899575;
                    bullets[index].x=bullets[index].value[1]+cos(bullets[index].value[0])*92.0;
                    bullets[index].y=(sceneFrame-170)*3.4;
                    bullets[index].clearProtection=1;
                    bullets[index].update=160;
                }
            }
            if(sceneFrame>=370 && sceneFrame<=500)
            {
                if(sceneFrame%20==10)createEffect(10,GetColor(0,255,0),0.0,(sceneFrame-370)*3.4);
                else if(sceneFrame%20==0)createEffect(10,GetColor(255,0,0),384.0,(sceneFrame-370)*3.4);
            }
            if(sceneFrame>=410 && sceneFrame<=540)
            {
                if(sceneFrame%20==10)
                {
                    index=allocateProjectile(2,1,0,255,0,2,255,0,41);
                    bullets[index].value[0]=3.1415926535898;
                    bullets[index].value[1]=92.0;
                    bullets[index].value[2]=0.0130899693899575;
                    bullets[index].x=bullets[index].value[1]+cos(bullets[index].value[0])*92.0;
                    bullets[index].y=(sceneFrame-410)*3.4;
                    bullets[index].clearProtection=1;
                    bullets[index].update=160;
                }
                else if(sceneFrame%20==0)
                {
                    index=allocateProjectile(2,1,255,0,0,2,255,0,41);
                    bullets[index].value[0]=0.0;
                    bullets[index].value[1]=292.0;
                    bullets[index].value[2]=0.0130899693899575;
                    bullets[index].x=bullets[index].value[1]+cos(bullets[index].value[0])*92.0;
                    bullets[index].y=(sceneFrame-410)*3.4;
                    bullets[index].clearProtection=1;
                    bullets[index].update=160;
                }
            }
        }
        else if(difficulty==1 || difficulty==2)
        {
            if(sceneFrame==88 || sceneFrame==scratchCounters[0]-40)
            {
                for(i=0;i<=13;i++)
                {
                    if(difficulty==1)
                    {
                        if(sceneFrame==88){if(i%2!=0)continue;}
                        else if(i%2==0)continue;
                    }
                    else if(sceneFrame==88){if(i>=8)continue;}
                    else if(i<=7)continue;
                    createEffect(10,GetColor(255,0,0),0.0,i*34);
                    createEffect(10,GetColor(0,255,0),384.0,i*34);
                }
            }
            else if(sceneFrame==128 || sceneFrame==scratchCounters[0])
            {
                for(i=0;i<=13;i++)
                {
                    if(difficulty==1)
                    {
                        if(sceneFrame==128){if(i%2!=0)continue;}
                        else if(i%2==0)continue;
                    }
                    else if(sceneFrame==128){if(i>=8)continue;}
                    else if(i<=7)continue;
                    index=allocateProjectile(2,1,255,0,0,2,255,0,41);
                    int pairIndex=allocateProjectile(2,1,0,255,0,2,255,0,41);
                    if(difficulty==1)bullets[pairIndex].value[7]=-0.5625;
                    else if(difficulty==2)
                    {
                        if(i%2!=0)bullets[pairIndex].value[7]=-0.8;
                        else bullets[pairIndex].value[7]=1.0;
                    }
                    bullets[index].x=-32.0;
                    bullets[index].y=i*34;
                    bullets[index].moveX=selectDifficulty(1.3,1.5,2.5,2.5,0.0,0.0);
                    bullets[index].clearProtection=1;
                    bullets[index].update=25;
                    bullets[pairIndex].x=416.0;
                    bullets[pairIndex].y=bullets[index].y;
                    bullets[pairIndex].moveX=selectDifficulty(-1.3,-1.5,-2.5,-2.5,0.0,0.0);
                    bullets[pairIndex].clearProtection=1;
                    bullets[pairIndex].counter[0]=index;
                    bullets[pairIndex].value[0]=bullets[index].moveX;
                    bullets[pairIndex].counter[1]=0;
                    bullets[pairIndex].value[1]=0.0;
                    bullets[pairIndex].value[2]=selectDifficulty(180,190,210,210,0,0);
                    bullets[pairIndex].value[3]=0.2;
                    bullets[pairIndex].update=21;
                }
            }
        }
        else
        {
            if(sceneFrame==130)createEffect(10,GetColor(0,255,0),enemies[bossSlot].x,enemies[bossSlot].y);
            if(sceneFrame>=170 && sceneFrame%4==0)
            {
                index=allocateProjectile(10,2,0,200,0,0,255,1,41);
                bullets[index].value[0]=nextSequenceValue(6283.0)*0.001;
                bullets[index].value[1]=1.0;
                bullets[index].x=enemies[bossSlot].x+cos(bullets[index].value[0])*16.0;
                bullets[index].y=enemies[bossSlot].y+sin(bullets[index].value[0])*16.0;
                bullets[index].moveX=cos(bullets[index].value[0])*1.0;
                bullets[index].moveY=sin(bullets[index].value[0])*1.0*(nextSequenceValue(60.0)+0.1)*0.01;
                bullets[index].angle=atan2(bullets[index].moveY,bullets[index].moveX);
                bullets[index].update=161;
            }
            if(sceneFrame==290)createEffect(13,GetColor(255,0,0),enemies[bossSlot].x,enemies[bossSlot].y);
            if(sceneFrame>=330 && sceneFrame%5==2)
            {
                index=allocateProjectile(10,2,200,0,0,0,255,1,41);
                bullets[index].value[0]=nextSequenceValue(6283.0)*0.001;
                bullets[index].value[1]=1.0;
                bullets[index].x=cos(bullets[index].value[0])*64.0+player.x;
                bullets[index].y=sin(bullets[index].value[0])*64.0+player.y;
                bullets[index].moveX=cos(bullets[index].value[0])*1.0;
                bullets[index].moveY=sin(bullets[index].value[0])*1.0*(nextSequenceValue(60.0)+0.1)*0.01;
                bullets[index].angle=atan2(bullets[index].moveY,bullets[index].moveX);
                bullets[index].update=162;
            }
            if(sceneFrame>=400)
            {
                if(sceneFrame%300==100)createEffect(10,GetColor(0,255,0),enemies[bossSlot].x,enemies[bossSlot].y);
                else if(sceneFrame%300==140)
                    createProjectileSpread(2,1,0,255,0,2,255,enemies[bossSlot].x,enemies[bossSlot].y,1,0.0,3.4,0.0,0,0,1,41);
            }
        }
        break;
    case 5:
        if(sceneFrame==32)removeBoss(0);
        else if(sceneFrame==196)initializeDialogue(1);
        break;
    case 6:
        if(sceneFrame==1)awardStageClearBonus();
        else if(sceneFrame==200)
        {
            sceneMode++;
            subMode=0;
            sceneProgress=0;
            sceneFrame=0;
            loadSceneGraphics(sceneMode);
            startSceneMovies(1);
        }
        break;
    }
}
