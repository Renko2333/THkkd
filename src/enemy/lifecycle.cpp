#include "../modules/enemy-lifecycle/abi_fixture.h"
#include "../modules/enemy-lifecycle/lifecycle.h"
#include "../shared_state.h"
// Semantic candidates independently recovered from original executable instructions.
// No original source identifier or declaration is claimed.
#include "../modules/boss-phase/fixture.h"
#include "../modules/scalar-helpers/scalar.h"
#include "../modules/boss-cycle/cycle.h"
#include <math.h>
#include <string.h>
#include "../all_bindings.h"

int enemyInsidePlayfield(int index)
{
    if (0.0 < enemies[index].x && enemies[index].x < 384.0 &&
        0.0 < enemies[index].y && enemies[index].y < 448.0)
        return 1;
    return 0;
}

int allocateBasicEnemy()
{
    for (int i=0; i<80; i++)
    {
        if (enemies[i].active==0)
        {
            enemies[i].active=1;
            enemies[i].count=0;
            enemies[i].kind=0;
            enemies[i].maxHealth=60;
            enemies[i].health=60;
            enemies[i].unknown28=1;
            enemies[i].serial=enemySerial;
            enemies[i].unknown40=0;
            enemySerial++;
            if (enemySerial==1000) enemySerial=0;
            return i;
        }
    }
    return -1;
}

int allocateSpecialEnemy(int kind)
{
    for (int i=0; i<80; i++)
    {
        if (enemies[i].active==0)
        {
            enemies[i].active=1;
            enemies[i].kind=kind+10;
            enemies[i].count=0;
            bossState.specialFlag=1;
            bossState.specialIndex=i;
            bossState.specialData=bossPortraitGraphs[kind][0];
            bossState.specialEnabled=1;
            bossState.specialDisplayValue=255;
            bossState.specialCounter=0;
            bossState.specialStatus=0;
            bossState.specialKind=kind;
            enemies[i].serial=1000;
            enemies[i].unknown40=1;
            enemies[i].unknown44=0;
            enemies[i].unknown48=0;
            enemies[i].unknown52=0;
            switch (sceneMode)
            {
            case 0:
                if (subMode==1) bossState.specialLevel=0;
                else bossState.specialLevel=1;
                break;
            case 1:
                if (subMode==1) bossState.specialLevel=0;
                else bossState.specialLevel=2;
                break;
            case 2:
                if (subMode==1) bossState.specialLevel=0;
                else bossState.specialLevel=2;
                break;
            case 3:
                if (subMode==1) bossState.specialLevel=0;
                else bossState.specialLevel=3;
                break;
            case 4:
                if (subMode==1) bossState.specialLevel=0;
                else bossState.specialLevel=3;
                break;
            case 5:
                if (subMode==1) bossState.specialLevel=0;
                else bossState.specialLevel=4;
                break;
            case 6:
                if (subMode==1) bossState.specialLevel=2;
                else if (sceneProgress==0) bossState.specialLevel=9;
                else bossState.specialLevel=0;
                break;
            case 7:
                bossState.specialLevel=0;
                break;
            }
            return i;
        }
    }
    return -1;
}

int countEnemiesInsidePlayfield()
{
    int count=0;
    for (int i=0; i<80; i++)
    {
        if (enemies[i].active==1 && enemyInsidePlayfield(i))
            count++;
    }
    return count;
}

void beginBossIntro()
{
    bossState.introMode = 1;
    bossState.introVelocity = 16.0;
    bossState.introDamping = 1.0;
    bossState.introOffset = 0.0;
    bossState.introAngle = 0.0;
    bossState.introPercent = 0.0;
    bossState.introVariant = 0;
}

void finishBossPhase(int outcome)
{
    if (bossState.specialCounter == 2)
        startSceneMovies(0);
    sceneProgress++;
    sceneFrame = 0;
    enemies[bossState.specialIndex].update = 0;
    enemies[bossState.specialIndex].unknown40 = 1;
    enemies[bossState.specialIndex].unknown44 = 0;
    if (bossState.specialCounter == 2)
        bossState.specialLevel--;
    switch (outcome) {
    case 0:
        if (bossState.specialCounter == 2) {
            if (difficulty == 5)
                saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][0]++;
            else
                saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][0]++;
            bossState.phaseResultTimer = 160;
            if (bossState.phaseMiss != 0 || bossState.phaseBomb != 0)
                bossState.phaseResult = 0;
            else {
                bossState.phaseResult = 1;
                if (difficulty == 5)
                    saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][1]++;
                else
                    saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][1]++;
                player.score += bossState.bonus;
            }
            saveSpellRecords();
        }
        if (bossState.phaseMiss == 0)
            createEnemyDrops(bossState.specialIndex);
        createEffect(2,GetColor(255,255,255),enemies[bossState.specialIndex].x,enemies[bossState.specialIndex].y);
        if (sceneMode == 6 && subMode == 1 && sceneProgress == 2) {
            clearAllProjectiles(0);
            for (int i=0;i<3000;i++)
                if (bullets[i].kind == 18) {
                    bullets[i].update = 25;
                    break;
                }
        } else {
            clearAllProjectiles(100);
            clearAllProjectiles(101);
        }
        break;
    case 1:
        if (bossState.specialCounter == 2) {
            if (difficulty == 5)
                saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][0]++;
            else
                saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][0]++;
            if (enemies[bossState.specialIndex].maxHealth != 0) {
                bossState.phaseResultTimer = 160;
                bossState.phaseResult = 0;
            } else {
                bossState.phaseResultTimer = 160;
                if (bossState.phaseMiss != 0 || bossState.phaseBomb != 0)
                    bossState.phaseResult = 0;
                else {
                    bossState.phaseResult = 1;
                    player.score += bossState.bonus;
                    if (difficulty == 5)
                        saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][1]++;
                    else
                        saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][1]++;
                }
                if (bossState.phaseMiss == 0)
                    createEnemyDrops(bossState.specialIndex);
            }
            saveSpellRecords();
        }
        if (sceneMode == 6 && subMode == 1 && sceneProgress == 2) {
            clearAllProjectiles(0);
            for (int j=0;j<3000;j++)
                if (bullets[j].kind == 18) {
                    bullets[j].update = 25;
                    break;
                }
        } else {
            clearAllProjectiles(100);
            clearAllProjectiles(101);
        }
        break;
    }
    bossState.specialCounter = 0;
    bossState.effectMode = 0;
    for (int k=0;k<80;k++)
        if (enemies[k].active == 1)
            if (enemies[k].kind <= 9 || enemies[k].kind >= 100) {
                enemies[k].health = 0;
                enemies[k].unknown28 = 0;
                checkEnemyDeath(k);
            }
}

void beginBossPhase(int spell,int duration,int hp,int record)
{
    int i = bossState.specialIndex;
    enemies[i].maxHealth = hp;
    enemies[i].health = hp;
    enemies[i].count = 0;
    enemies[i].unknown40 = 0;
    bossState.phaseMiss = 0;
    bossState.phaseBomb = 0;
    bossState.specialEnabled = 1;
    bossState.phaseSeconds = duration - 1;
    bossState.phaseFrame = 0;
    bossState.phaseDuration = duration;
    bossState.damageDelay = 2;
    bossState.specialStatus = 0;
    if (spell == 0) {
        bossState.specialCounter = 1;
    } else {
        pauseSceneMovies();
        bossState.specialCounter = 2;
        bossState.phaseTitleActive = 1;
        bossState.titleSlide = 512.0;
        bossState.titleOpacity = 255.0;
        bossState.titleX = 384.0;
        bossState.titleY = 424.0;
        bossState.effectMode = 1;
        bossState.effectScale = 0.0;
        bossState.effectX = enemies[i].x;
        bossState.effectY = enemies[i].y;
        bossState.effectDecay = 0.84 / (duration * 60.0);
        bossState.spellRecordIndex = difficulty >= 4 ? record : record + difficulty;
        bossState.bonus = difficulty == 5 ? 8000000 : (sceneMode + difficulty + 1) * 2000000;
        if (enemies[bossState.specialIndex].maxHealth != 0)
            bossState.bonusDecay = (int)ceil(bossState.bonus / (bossState.phaseDuration - 5.0) * 0.075 / 60.0) * 10;
        else
            bossState.bonusDecay = 0;
    }
    switch (enemies[i].kind - 10) {
    case 0: strcpy(bossState.bossDisplayName,"Susanomori Konoha");break;
    case 1: strcpy(bossState.bossDisplayName,"Uzushima Naruko");break;
    case 2: strcpy(bossState.bossDisplayName,"Amazu Miyo");break;
    case 3: strcpy(bossState.bossDisplayName,"Minazuki Tubame");break;
    case 4: strcpy(bossState.bossDisplayName,"Sindou Kasumi");break;
    case 5: strcpy(bossState.bossDisplayName,"Yaobi Megumi");break;
    case 6: strcpy(bossState.bossDisplayName,"Yaobi Mikoto");break;
    case 7: strcpy(bossState.bossDisplayName,"Kanpukugu xxxx");break;
    }
}

void removeBoss(int mode)
{
    int i=bossState.specialIndex;
    int j;
    switch (mode) {
    case 0:
        for(j=0;j<100;j++) {
            if (items[j].active == 0)
                continue;
            if (items[j].moveState == 0)
                items[j].moveState = 1;
        }
        // Original fallthrough.
    case 1:
        bossState.specialFlag = 0;
        enemies[i].active = 0;
        bossState.introMode = 0;
        startScreenShake(10,8);
        switch (enemies[i].kind - 10) {
        case 0: createEffect(1,GetColor(0,221,0),enemies[i].x,enemies[i].y);break;
        case 1: createEffect(1,GetColor(255,128,0),enemies[i].x,enemies[i].y);break;
        case 2: createEffect(1,GetColor(0,255,255),enemies[i].x,enemies[i].y);break;
        case 3: createEffect(1,GetColor(128,128,128),enemies[i].x,enemies[i].y);break;
        case 4: createEffect(1,GetColor(221,0,255),enemies[i].x,enemies[i].y);break;
        case 5: createEffect(1,GetColor(255,0,0),enemies[i].x,enemies[i].y);break;
        case 6: createEffect(1,GetColor(0,0,255),enemies[i].x,enemies[i].y);break;
        case 7: createEffect(1,GetColor(0,0,0),enemies[i].x,enemies[i].y);break;
        }
        break;
    case 2:
        bossState.specialFlag = 0;
        enemies[i].active = 0;
        bossState.introMode = 0;
        break;
    }
}

void updateEnemies()
{
    switch(sceneMode) {
    case 0:
        switch(subMode) {
        case 0: stageZeroOpening();break;
        case 1: stageZeroMiddleEncounter();break;
        case 2: stageZeroLaterWaves();break;
        case 3: stageZeroFinalEncounter();break;
        }
        break;
    case 1:
        switch(subMode) {
        case 0: stageOneOpening();break;
        case 1: stageOneMiddleEncounter();break;
        case 2: stageOneLaterWaves();break;
        case 3: stageOneFinalEncounter();break;
        }
        break;
    case 2:
        switch(subMode) {
        case 0: stageTwoOpening();break;
        case 1: stageTwoMiddleEncounter();break;
        case 2: stageTwoLaterWaves();break;
        case 3: stageTwoFinalEncounter();break;
        }
        break;
    case 3:
        switch(subMode) {
        case 0: stageThreeOpening();break;
        case 1: stageThreeMiddleEncounter();break;
        case 2: stageThreeLaterWaves();break;
        case 3: stageThreeFinalEncounter();break;
        }
        break;
    case 4:
        switch(subMode) {
        case 0: stageFourOpening();break;
        case 1: stageFourMiddleEncounter();break;
        case 2: stageFourLaterWaves();break;
        case 3: stageFourFinalEncounter();break;
        }
        break;
    case 5:
        switch(subMode) {
        case 0: stageFiveOpening();break;
        case 1: stageFiveMiddleEncounter();break;
        case 2:
        case 3: stageFiveFinalEncounter();break;
        }
        break;
    case 6:
        switch(subMode) {
        case 0: stageSixOpening();break;
        case 1: stageSixMiddleEncounter();break;
        case 2: stageSixLaterWaves();break;
        case 3: updateSpecialStageScript();break;
        }
        break;
    case 7: updateSpecialChallenge();break;
    }
    for(int i=0;i<80;i++) {
        if(enemies[i].active==1) {
            enemyUpdateHandlers[enemies[i].update](i);
            enemies[i].count++;
            if(enemies[i].kind>=10 && enemies[i].kind<=99) continue;
            if(enemies[i].x==enemies[i].unknown120) {
                    enemies[i].unknown16=0;
                    enemies[i].unknown32=(int)floor(enemies[i].count*0.1)%2;
                } else {
                    enemies[i].unknown16=enemies[i].x<enemies[i].unknown120?1:2;
                    enemies[i].unknown32=(int)floor(enemies[i].count*0.1)%2+2;
                }
            enemies[i].unknown120=enemies[i].x;
        }
    }
}

