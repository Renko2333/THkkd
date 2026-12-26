#include "../../shared_state.h"
#include "stage.h"
#include <math.h>
#include <string.h>

void stageOneFinalEncounter()
{
    int enemy=bossState.specialIndex;
    switch(sceneProgress) {
    case 0:
        if(sceneFrame==1) {
            initializeDialogue(2);
            backgroundCounters[0]=1;
            backgroundCounters[1]=255;
            SeekMovieToGraph(sceneGraphs[3],0);
            PlayMovieToGraph(sceneGraphs[3],1,0);
        }
        break;
    case 1:
        if(sceneFrame==1) beginBossIntro();
        else if(sceneFrame==10) createEffect(12,GetColor(0,255,255),enemies[enemy].x,enemies[enemy].y);
        else if(sceneFrame==50) {
            enemies[enemy].counter[0]=1;
            beginBossPhase(0,30,sceneMultiplier*8500,-10);
            enemies[enemy].value[1]=-1.5707963267949;
            enemies[enemy].counter[1]=0;
            enemies[enemy].counter[2]=0;
            scratchCounters[1]=selectDifficulty(100,80,48,42,0,0);
            scratchCounters[2]=selectDifficulty(3,4,5,5,0,0);
            scratchValues[0]=3.0;
            scratchValues[1]=0.7;
            scratchValues[2]=selectDifficulty(3.4,3.0,2.6,2.2,0.0,0.0)*1.3/scratchCounters[1]+0.5235987755983;
            scratchValues[3]=selectDifficulty(3.6,4.1,4.6,5.1,0.0,0.0);
        }
        break;
    case 2:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=difficulty<=1?160:100;
        }
        else if(sceneFrame==60) {
            switch(difficulty) {
            case 0: strcpy(bossState.phaseDisplayName,"遺符「アモンの石」");break;
            case 1: strcpy(bossState.phaseDisplayName,"遺符「アモンの石」");break;
            case 2: strcpy(bossState.phaseDisplayName,"遺志「石に刻まれた遺伝子」");break;
            case 3: strcpy(bossState.phaseDisplayName,"遺志「石に刻まれた遺伝子」");break;
            }
            beginBossPhase(1,40,selectDifficulty(18000,18000,12000,12000,0,0)*sceneMultiplier,15);
            enemies[enemy].count=-40;
            enemies[enemy].update=37;
            enemies[enemy].counter[0]=0;
            enemies[enemy].counter[1]=0;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=difficulty<=1?160:100;
            scratchValues[0]=0.0;
            scratchValues[1]=0.0;
            scratchValues[2]=0.0;
            if(difficulty>=2) scratchValues[3]=0.0;
        }
        else if(sceneFrame==100) {
            if(difficulty<=1) createEffect(12,GetColor(255,96,0),enemies[enemy].x,enemies[enemy].y);
            else createEffect(12,GetColor(255,0,0),enemies[enemy].x,enemies[enemy].y);
        }
        break;
    case 3:
        if(sceneFrame==20) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=142.0;
            enemies[enemy].value[1]=140.0;
        }
        else if(sceneFrame==120) createEffect(12,GetColor(0,255,255),enemies[enemy].x,enemies[enemy].y);
        else if(sceneFrame==160) {
            beginBossPhase(0,30,sceneMultiplier*9000,-10);
            enemies[enemy].x=142.0;
            enemies[enemy].y=140.0;
            enemies[enemy].update=38;
            enemies[enemy].value[0]=3.1415926535898;
            enemies[enemy].value[1]=-1.5707963267949;
            enemies[enemy].counter[1]=0;
            enemies[enemy].counter[2]=0;
            enemies[enemy].counter[3]=0;
            enemies[enemy].counter[4]=selectDifficulty(294,258,186,171,0,0);
            enemies[enemy].counter[5]=0;
            enemies[enemy].counter[6]=selectDifficulty(7,9,11,12,0,0);
            scratchCounters[1]=selectDifficulty(98,86,62,57,0,0);
            scratchCounters[2]=1;
            scratchValues[0]=3.0;
            scratchValues[1]=0.7;
            scratchValues[2]=selectDifficulty(0.165,0.172,0.179,0.186,0.0,0.0);
            scratchValues[3]=selectDifficulty(4.1,4.6,5.1,5.1,0.0,0.0);
            scratchValues[4]=selectDifficulty(0.0,0.008,0.013,0.015,0.0,0.0);
        }
        break;
    case 4:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=selectDifficulty(242,242,192,192,0,0);
            enemies[enemy].value[1]=selectDifficulty(140,140,35,428,0,0);
        }
        else if(sceneFrame==60) {
            switch(difficulty) {
            case 0: strcpy(bossState.phaseDisplayName,"渦輪「ラッセンのバブルリング」");break;
            case 1: strcpy(bossState.phaseDisplayName,"渦輪「ラッセンのバブルリング」");break;
            case 2: strcpy(bossState.phaseDisplayName,"揚水「アルキメデスポンプ」");break;
            case 3: strcpy(bossState.phaseDisplayName,"昇降「エッシャースクリュー」");break;
            }
            beginBossPhase(1,selectDifficulty(40,40,48,48,0,0),selectDifficulty(10000,10000,8500,9000,0,0)*sceneMultiplier,19);
            if(difficulty<=1) {
                enemies[enemy].update=39;
                enemies[enemy].counter[0]=0;
                enemies[enemy].counter[1]=selectDifficulty(40,90,20,20,0,0);
                enemies[enemy].value[0]=-1.5707963267949;
                // Original writes across this 10-double region into following physical record.
                enemies[enemy].value[10]=242.0;
                enemies[enemy].value[11]=140.0;
            }
            else if(difficulty==2) {
                enemies[enemy].update=40;
                enemies[enemy].counter[0]=0;
                enemies[enemy].value[0]=0.0;
                enemies[enemy].value[1]=0.0;
            }
            else {
                enemies[enemy].update=41;
                enemies[enemy].counter[0]=0;
                enemies[enemy].value[0]=0.0;
            }
        }
        break;
    case 5:
        if(sceneFrame==1) {
            enemies[enemy].update=14;
            enemies[enemy].value[0]=192.0;
            enemies[enemy].value[1]=224.0;
        }
        else if(sceneFrame==200) {
            createEffect(12,GetColor(0,255,255),enemies[enemy].x,enemies[enemy].y);
            switch(difficulty) {
            case 0: strcpy(bossState.phaseDisplayName,"渦符「ナルトスパウト」");break;
            case 1: strcpy(bossState.phaseDisplayName,"渦符「ナルトスパウト」");break;
            case 2: strcpy(bossState.phaseDisplayName,"渦流「海に潜る龍の尾」");break;
            case 3: strcpy(bossState.phaseDisplayName,"渦流「海に潜る龍の尾」");break;
            }
            beginBossPhase(1,40,24000,23);
            enemies[enemy].x=192.0;
            enemies[enemy].y=224.0;
            enemies[enemy].update=42;
            enemies[enemy].counter[0]=selectDifficulty(8,8,10,15,0,0);
            scratchValues[0]=-0.034;
            scratchValues[1]=selectDifficulty(0.00004,0.00007,0.00007,0.00009,0.0,0.0);
            scratchCounters[0]=selectDifficulty(80,65,55,50,0,0);
        }
        break;
    case 6:
        if(sceneFrame==32) removeBoss(0);
        else if(sceneFrame==196) initializeDialogue(3);
        break;
    case 7:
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
