#include "../../shared_state.h"
#include "stage.h"
#include <DxLib.h>
#include <math.h>
#include <string.h>

void stageTwoFinalEncounter()
{
    int boss=bossState.specialIndex;
    switch(sceneProgress)
    {
    case 0:
        if(sceneFrame==1)
        {
            boss=allocateSpecialEnemy(3);
            enemies[boss].update=55;
            enemies[boss].x=414.0;
            enemies[boss].y=90.0;
            enemies[boss].value[0]=-2.775;
            enemies[boss].value[1]=0.0;
        }
        else if(sceneFrame==40)beginBossIntro();
        else if(sceneFrame==80)enemies[boss].update=0;
        else if(sceneFrame==130)
        {
            sceneProgress=1;
            sceneFrame=0;
        }
        break;
    case 1:
        if(sceneFrame==10)
        {
            beginBossPhase(0,30,sceneMultiplier*12000,-10);
            enemies[boss].update=56;
            enemies[boss].counter[0]=selectDifficulty(200,170,200,180,0,0);
            enemies[boss].value[0]=0.0;
            enemies[boss].value[1]=0.0;
            enemies[boss].value[2]=selectDifficulty(0.009,0.009,0.018,0.018,0.0,0.0);
            scratchCounters[0]=10;
            scratchCounters[1]=60;
            scratchCounters[2]=selectDifficulty(20,16,12,10,0,0);
            scratchValues[0]=selectDifficulty(1.5,1.6,1.7,1.7,0.0,0.0);
        }
        else if(sceneFrame==26)
            createEffect(12,GetColor(128,128,128),enemies[boss].x,enemies[boss].y);
        break;
    case 2:
        if(sceneFrame==1)initializeDialogue(5);
        break;
    case 3:
        if(sceneFrame==1)
        {
            enemies[boss].update=55;
            enemies[boss].value[0]=(192.0-enemies[boss].x)/50.0;
            enemies[boss].value[1]=(140.0-enemies[boss].y)/50.0;
        }
        else if(sceneFrame==51)
        {
            createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
            switch(difficulty)
            {
            case 0:strcpy(bossState.phaseDisplayName,"予報「スワロウアルティテュード」");break;
            case 1:strcpy(bossState.phaseDisplayName,"予報「スワロウアルティテュード」");break;
            case 2:strcpy(bossState.phaseDisplayName,"予報「つばめ式観天望気」");break;
            case 3:strcpy(bossState.phaseDisplayName,"予報「未来予知」");break;
            }
            beginBossPhase(1,40,sceneMultiplier*12000,31);
            enemies[boss].update=59;
            enemies[boss].count=70;
            enemies[boss].counter[0]=selectDifficulty(300,280,250,250,0,0);
            enemies[boss].counter[1]=selectDifficulty(14,11,7,5,0,0);
            scratchValues[0]=0.0;
            scratchValues[1]=384.0;
            scratchValues[2]=selectDifficulty(1.1,1.4,1.5,1.6,0.0,0.0);
            scratchCounters[0]=0;
        }
        break;
    case 4:
        if(sceneFrame==1)
        {
            enemies[boss].update=55;
            enemies[boss].value[0]=(192.0-enemies[boss].x)/50.0;
            enemies[boss].value[1]=(90.0-enemies[boss].y)/50.0;
        }
        else if(sceneFrame==51)
        {
            beginBossPhase(0,30,sceneMultiplier*12000,-10);
            enemies[boss].update=57;
            enemies[boss].count=40;
            scratchCounters[0]=10;
            scratchCounters[1]=60;
            scratchCounters[2]=selectDifficulty(60,38,14,10,0,0);
            scratchValues[0]=selectDifficulty(1.1,1.2,1.3,1.4,0.0,0.0);
            createEffect(10,GetColor(128,128,128),-16.0,150.0);
        }
        else if(sceneFrame==20)
        {
            createEffect(10,GetColor(128,128,128),400.0,150.0);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        break;
    case 5:
        if(sceneFrame==1)
        {
            enemies[boss].update=55;
            enemies[boss].value[0]=(192.0-enemies[boss].x)/50.0;
            enemies[boss].value[1]=(50.0-enemies[boss].y)/50.0;
        }
        else if(sceneFrame==21)
        {
            if(difficulty<=2)
            {
                scratchCounters[10]=20;
                scratchCounters[11]=80;
                scratchCounters[12]=200;
            }
            else
            {
                scratchCounters[10]=220;
                scratchCounters[11]=50;
                scratchCounters[12]=10;
            }
            createEffect(10,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),0.0,0.0);
            createEffect(10,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),0.0,448.0);
            createEffect(10,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),448.0,0.0);
            createEffect(10,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),448.0,448.0);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==51)
        {
            switch(difficulty)
            {
            case 0:strcpy(bossState.phaseDisplayName,"嵐符「大時化の大海原」");break;
            case 1:strcpy(bossState.phaseDisplayName,"嵐符「大時化の大海原」");break;
            case 2:strcpy(bossState.phaseDisplayName,"転覆「船返しの大海原」");break;
            case 3:strcpy(bossState.phaseDisplayName,"沈没「面舵一杯海上火災」");break;
            }
            beginBossPhase(1,50,selectDifficulty(23000,23000,17000,17000,0,0)*sceneMultiplier,35);
            enemies[boss].update=0;
            createEffect(12,GetColor(scratchCounters[10],scratchCounters[11],scratchCounters[12]),enemies[boss].x,enemies[boss].y);
        }
        else if(sceneFrame==60)
        {
            scratchValues[0]=1.5707963267949;
            scratchValues[4]=0.0;
            scratchValues[1]=0.0;
            scratchValues[5]=0.0;
            scratchValues[2]=0.0;
            scratchValues[6]=0.0;
            scratchValues[3]=0.0;
            scratchValues[7]=0.0;
            scratchValues[10]=0.0;
            scratchValues[11]=0.0;
            scratchValues[12]=0.0;
            scratchValues[13]=0.0;
            scratchValues[14]=300.0;
            scratchValues[20]=1.5707963267949;
        }
        else if(sceneFrame>=61)
        {
            scratchValues[0]+=sin(scratchValues[4])*0.002+0.01;
            scratchValues[2]=sin(scratchValues[6])*200.0;
            scratchValues[6]+=0.0069;
            scratchValues[3]=sin(scratchValues[7])*80.0;
            scratchValues[7]+=0.0028;
            scratchValues[14]*=0.996;
            switch(difficulty)
            {
            case 0:
                scratchValues[1]=sin(scratchValues[5])*200.0;
                scratchValues[5]+=0.001;
                scratchValues[10]=sin(scratchValues[11])*0.13;
                scratchValues[11]+=0.0088;
                scratchValues[12]=sin(scratchValues[13])*20.0+55.0+scratchValues[14];
                scratchValues[13]+=0.0007;
                break;
            case 1:
                scratchValues[1]=sin(scratchValues[5])*310.0;
                scratchValues[5]+=0.001;
                scratchValues[10]=sin(scratchValues[11])*0.31;
                scratchValues[11]+=0.0088;
                scratchValues[12]=sin(scratchValues[13])*25.0+45.0+scratchValues[14];
                scratchValues[13]+=0.011;
                break;
            case 2:
                scratchValues[1]=sin(scratchValues[5])*100.0;
                scratchValues[5]+=0.001;
                scratchValues[10]+=sin(scratchValues[11])*0.003+0.007;
                scratchValues[11]+=0.0095;
                scratchValues[12]=sin(scratchValues[13])*20.0+50.0+scratchValues[14];
                scratchValues[13]+=0.013;
                break;
            case 3:
                scratchValues[1]=sin(scratchValues[5])*100.0;
                scratchValues[5]+=0.001;
                scratchValues[10]+=sin(scratchValues[11])*0.004+0.015;
                scratchValues[11]+=0.0095;
                scratchValues[12]=sin(scratchValues[13])*25.0+40.0+scratchValues[14];
                scratchValues[13]+=0.013;
                if(sceneFrame%90==0)
                {
                    createProjectileSpread(10,0,255,16,0,2,255,enemies[boss].x,enemies[boss].y,7,0.8975979010256572,1.3,scratchValues[20],1,0,1,41);
                    scratchValues[20]-=0.3;
                }
                break;
            }
            if(sceneFrame==61)
            {
                int index;
                for(int i=0;i<=4;i++)
                {
                    for(int j=0;j<=6;j++)
                    {
                        int k;
                        double r;
                        for(k=0;k<6;k++)
                        {
                            double y, x;
                            x=(3.0-j)*240.0+cos(k*-0.5235987755983)*120.0;
                            y=i*50+sin(k*-0.5235987755983)*150.0;
                            double dx=x-(cos(scratchValues[0])*scratchValues[1]+192.0);
                            double dy=y-(sin(scratchValues[0])*scratchValues[1]+224.0);
                            double angle=atan2(dy,dx);
                            r=sqrt(dx*dx+dy*dy);
                            index=allocateProjectile(18,0,scratchCounters[10],scratchCounters[11],scratchCounters[12],2,255,1,41);
                            if(index!=-1)
                            {
                                bullets[index].update=48;
                                bullets[index].counter[0]=1;
                                bullets[index].value[0]=angle;
                                bullets[index].value[1]=r;
                                bullets[index].x=192.0+scratchValues[2]+cos(scratchValues[0])*(bullets[index].counter[0]*scratchValues[1])+cos(bullets[index].value[0]+scratchValues[10])*(bullets[index].value[1]+scratchValues[12]);
                                bullets[index].y=224.0+scratchValues[3]+sin(scratchValues[0])*(bullets[index].counter[0]*scratchValues[1])+sin(bullets[index].value[0]+scratchValues[10])*(bullets[index].value[1]+scratchValues[12]);
                                bullets[index].clearProtection=1;
                            }
                            angle+=3.1415926535898;
                            index=allocateProjectile(18,0,scratchCounters[10],scratchCounters[11],scratchCounters[12],2,255,1,41);
                            if(index!=-1)
                            {
                                bullets[index].update=48;
                                bullets[index].counter[0]=-1;
                                bullets[index].value[0]=angle;
                                bullets[index].value[1]=r;
                                bullets[index].x=192.0+scratchValues[2]+cos(scratchValues[0])*(bullets[index].counter[0]*scratchValues[1])+cos(bullets[index].value[0]+scratchValues[10])*(bullets[index].value[1]+scratchValues[12]);
                                bullets[index].y=224.0+scratchValues[3]+sin(scratchValues[0])*(bullets[index].counter[0]*scratchValues[1])+sin(bullets[index].value[0]+scratchValues[10])*(bullets[index].value[1]+scratchValues[12]);
                                bullets[index].clearProtection=1;
                            }
                        }
                    }
                }
            }
        }
        break;
    case 6:
        if(sceneFrame==1)
        {
            enemies[boss].update=55;
            enemies[boss].value[0]=(192.0-enemies[boss].x)/50.0;
            enemies[boss].value[1]=(90.0-enemies[boss].y)/50.0;
        }
        else if(sceneFrame==51)
        {
            beginBossPhase(0,30,sceneMultiplier*12000,-10);
            enemies[boss].update=58;
            scratchCounters[0]=10;
            scratchCounters[1]=60;
            scratchCounters[2]=selectDifficulty(17,15,13,12,0,0);
            scratchValues[0]=1.1;
            createEffect(12,GetColor(128,128,128),enemies[boss].x,enemies[boss].y);
        }
        break;
    case 7:
        if(sceneFrame==1)
        {
            enemies[boss].update=55;
            enemies[boss].value[0]=(192.0-enemies[boss].x)/100.0;
            enemies[boss].value[1]=(140.0-enemies[boss].y)/100.0;
        }
        else if(sceneFrame==90)
        {
            scratchValues[1]=selectDifficulty(160,150,140,130,0,0);
            createEffect(10,GetColor(255,255,255),192.0-scratchValues[1],0.0);
            createEffect(10,GetColor(255,255,255),192.0+scratchValues[1],0.0);
            enemies[boss].unknown44=3;
            enemies[boss].unknown48=0;
            enemies[boss].unknown52=0;
        }
        else if(sceneFrame==101)
        {
            switch(difficulty)
            {
            case 0:strcpy(bossState.phaseDisplayName,"付喪神「牧馬　玄上」");break;
            case 1:strcpy(bossState.phaseDisplayName,"付喪神「牧馬　玄上」");break;
            case 2:strcpy(bossState.phaseDisplayName,"付喪神「牧馬　玄上」");break;
            case 3:strcpy(bossState.phaseDisplayName,"付喪神「牧馬　玄上」");break;
            }
            beginBossPhase(1,50,26000,39);
            enemies[boss].update=0;
            enemies[boss].x=192.0;
            enemies[boss].y=140.0;
            scratchCounters[0]=selectDifficulty(160,100,80,65,0,0);
            scratchCounters[1]=selectDifficulty(8,10,13,13,0,0);
            scratchCounters[3]=0;
        }
        else if(sceneFrame>=130)
        {
            if(sceneFrame%5==0)
            {
                createProjectileSpread(14,2,255,255,255,0,255,192.0-scratchValues[1]-30.0,-8.0,1,0.0,5.5,1.5707963267949,1,0,0,41);
                createProjectileSpread(14,2,255,255,255,0,255,192.0-scratchValues[1],-8.0,1,0.0,5.5,1.5707963267949,1,0,0,41);
                createProjectileSpread(14,2,255,255,255,0,255,192.0-scratchValues[1]+30.0,-8.0,1,0.0,5.5,1.5707963267949,1,0,0,41);
                createProjectileSpread(14,2,255,255,255,0,255,192.0+scratchValues[1]-30.0,-8.0,1,0.0,5.5,1.5707963267949,1,0,0,41);
                createProjectileSpread(14,2,255,255,255,0,255,192.0+scratchValues[1],-8.0,1,0.0,5.5,1.5707963267949,1,0,0,41);
                createProjectileSpread(14,2,255,255,255,0,255,192.0+scratchValues[1]+30.0,-8.0,1,0.0,5.5,1.5707963267949,1,0,0,41);
            }
            if(sceneFrame%20==0)scratchCounters[2]=nextSequenceValue(255);
            if(sceneFrame==200)
            {
                scratchValues[0]=-260.0;
                int index=allocateProjectile(19,1,255,100,0,2,255,0,41);
                if(index!=-1)
                {
                    bullets[index].update=49;
                    bullets[index].value[0]=-1.5707963267949;
                    bullets[index].value[1]=0.01;
                    bullets[index].value[2]=-1.5707963267949;
                    bullets[index].value[3]=0.022;
                    bullets[index].value[4]=selectDifficulty(144,184,224,224,0,0);
                    bullets[index].value[5]=selectDifficulty(80,90,100,100,0,0);
                    bullets[index].x=192.0-scratchValues[1];
                    bullets[index].y=(bullets[index].value[4]+sin(bullets[index].value[0])*bullets[index].value[5])+sin(bullets[index].value[2])*bullets[index].value[5]+scratchValues[0];
                    bullets[index].clearProtection=1;
                }
                index=allocateProjectile(19,1,255,100,0,2,255,0,41);
                if(index!=-1)
                {
                    bullets[index].update=49;
                    bullets[index].value[0]=0.0;
                    bullets[index].value[1]=0.0143;
                    bullets[index].value[2]=-1.5707963267949;
                    bullets[index].value[3]=0.019;
                    bullets[index].value[4]=selectDifficulty(144,184,224,224,0,0);
                    bullets[index].value[5]=selectDifficulty(80,90,100,100,0,0);
                    bullets[index].x=192.0+scratchValues[1];
                    bullets[index].y=(bullets[index].value[4]+sin(bullets[index].value[0])*bullets[index].value[5])+sin(bullets[index].value[2])*bullets[index].value[5]+scratchValues[0];
                    bullets[index].clearProtection=1;
                }
            }
            scratchValues[0]*=0.995;
            if(sceneFrame>scratchCounters[0]+40)
            {
                if(scratchCounters[3]==0 && sceneFrame%scratchCounters[0]==0)
                {
                    scratchCounters[3]=1;
                    createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                }
                else if(sceneFrame%scratchCounters[0]==40)
                    createProjectileSpread(12,3,0,0,0,0,255,enemies[boss].x,enemies[boss].y,scratchCounters[1],6.2831853071796/scratchCounters[1],1.5,0.0,0,50,1,41);
            }
        }
        break;
    case 8:
        if(sceneFrame==32)removeBoss(0);
        else if(sceneFrame==196)initializeDialogue(6);
        break;
    case 9:
        if(sceneFrame==1)awardStageClearBonus();
        else if(sceneFrame==200)
        {
            sceneMode++;
            subMode=0;
            sceneProgress=0;
            sceneFrame=0;
            loadSceneGraphics(sceneMode);
        }
        break;
    }
}
