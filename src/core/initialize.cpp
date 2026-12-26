#include "../modules/save-and-menu-state/save.h"
#include "../modules/save-and-menu-state/bootstrap/bootstrap.h"
#include "../shared_state.h"
#include "../all_bindings.h"

void setBulletRadius(double *radius, double hit)
{
    radius[0] = hit + 32.0;
    radius[1] = hit;
}

void resetStage(int keepStage)
{
    sequenceIndex = 0;
    suppressMusicBanner = 0;
    enemySerial = 0;
    nextBulletSlot[0] = 0;
    nextBulletSlot[1] = 0;
    nextBulletSlot[2] = 1000;
    nextBulletSlot[3] = 2000;
    if (practiceMode == 0 && sceneMode != 6 && sceneMode != 7 && keepStage == 0)
        sceneMode = 0;
    if (0) {
        if (1) {
            sceneMode = 7;
            subMode = menuValues[MENU_STAGE];
        } else {
            sceneMode = 0;
            subMode = 3;
        }
        sceneProgress = 0;
        sceneFrame = 0;
        sceneMultiplier = 1;
    } else if (0) {
        subMode = alternateSubMode;
        sceneProgress = 0;
        sceneFrame = 0;
        sceneMultiplier = 1;
    } else {
        if (sceneMode == 7)
            subMode = menuValues[MENU_STAGE];
        else
            subMode = 0;
        sceneProgress = 0;
        sceneFrame = 0;
        sceneMultiplier = 1;
    }
    memset(&player, 0, sizeof(player));
    memset(enemies, 0, sizeof(enemies));
    memset(bullets, 0, sizeof(bullets));
    memset(small, 0, sizeof(small));
    memset(moving, 0, sizeof(moving));
    memset(options, 0, sizeof(options));
    memset(effects, 0, sizeof(effects));
    memset(bubbles, 0, sizeof(bubbles));
    memset(bombEffects, 0, sizeof(bombEffects));
    memset(&dialogue, 0, sizeof(dialogue));
    memset(&ending, 0, sizeof(ending));
    memset(&drawBrightness, 0, sizeof(drawBrightness));
    memset(&shakeState, 0, sizeof(shakeState));
    memset(&bossState, 0, sizeof(bossState));
    memset(&stageTitle, 0, sizeof(stageTitle));
    memset(items, 0, sizeof(items));
    memset(&musicBanner, 0, sizeof(musicBanner));
    dialogueTitleTimer = 0;
    memset(scratchCounters, 0, sizeof(scratchCounters));
    memset(scratchValues, 0, sizeof(scratchValues));
    memset(backgroundCounters, 0, sizeof(backgroundCounters));
    memset(backgroundValues, 0, sizeof(backgroundValues));
    player.x = 192.0;
    player.y = 384.0;
    setMovementScale(1.0);
    player.itemDistance = selectCharacter(48, 96, 48);
    player.optionRate = selectCharacter(0.1, 0.2, 0.2);
    player.optionPeriod = selectDifficulty(6, 8, 10, 12, 10, 12);
    player.initialResource = selectDifficulty(32, 0, -32, -64, -32, -64) + 128;
    player.fieldMeterLength = player.initialResource;
    if (practiceMode != 0) {
        player.lives = 8;
        player.bombs = 8;
        player.power = 200;
    } else if (difficulty == 5) {
        player.lives = 0;
        player.bombs = 0;
        player.power = 400;
        if (menuValues[MENU_STAGE] <= 4)
            bossState.spellRecordIndex = menuValues[MENU_STAGE] + 153;
        else
            bossState.spellRecordIndex = (menuValues[MENU_STAGE] - 5) * 3 + playerCharacter + 158;
    } else {
        player.lives = 2;
        player.bombs = 2;
        player.power = 200;
    }
    if (0)
        player.power = 400;
    initializeOptions(0, (int)floor(player.power * 0.01));
    switch (playerCharacter * 10 + playerShot) {
    case 0: strcpy(player.bombName, "赤符「赤外結界」"); break;
    case 1: strcpy(player.bombName, "朱符「夢想妙朱」"); break;
    case 2: strcpy(player.bombName, "緋符「陰陽緋玉」"); break;
    case 10: strcpy(player.bombName, "青符「シリウスムーヴメント」"); break;
    case 11: strcpy(player.bombName, "藍符「ブルースパーク」"); break;
    case 12: strcpy(player.bombName, "蒼符「ブルースカイサンライト」"); break;
    case 20:
        strcpy(player.bombName, "緑符「スプリングイーストウィンド」");
        options[0].historyAux[0] = 0.0;
        options[0].historyAux[1] = 1.5707963267949;
        options[0].historyAux[2] = 0.0;
        break;
    case 21: strcpy(player.bombName, "翠符「翡翠色の海」"); break;
    case 22:
        strcpy(player.bombName, "碧符「グリーンフラッシュ」");
        options[0].distance = 32.0;
        options[1].distance = 48.0;
        options[2].distance = 64.0;
        options[3].distance = 80.0;
        options[0].rate = 0.08;
        options[1].rate = 0.05;
        options[2].rate = 0.03;
        options[3].rate = 0.02;
        break;
    }
    loadSceneGraphics(sceneMode);
    startSceneMovies(1);
    drawBrightness = 255;
}

void initializeMenuAndSaveState()
{
    loadSaveData();
    initialValues[0] = 200;
    setBulletRadius(bulletRadius[0], 5.0);
    setBulletRadius(bulletRadius[1], 7.5);
    setBulletRadius(bulletRadius[2], 16.0);
    setBulletRadius(bulletRadius[3], 5.0);
    setBulletRadius(bulletRadius[4], 3.5);
    setBulletRadius(bulletRadius[5], 14.0);
    setBulletRadius(bulletRadius[6], 5.0);
    setBulletRadius(bulletRadius[7], 30.0);
    setBulletRadius(bulletRadius[8], 5.0);
    setBulletRadius(bulletRadius[9], 5.0);
    setBulletRadius(bulletRadius[10], 4.0);
    setBulletRadius(bulletRadius[11], 6.0);
    setBulletRadius(bulletRadius[12], 4.0);
    setBulletRadius(bulletRadius[13], 5.0);
    setBulletRadius(bulletRadius[14], 4.0);
    setBulletRadius(bulletRadius[15], 6.0);
    setBulletRadius(bulletRadius[16], 6.0);
    setBulletRadius(bulletRadius[18], 40.0);
    setBulletRadius(bulletRadius[19], 108.0);
    setBulletRadius(bulletRadius[20], 5.0);
    setBulletRadius(bulletRadius[21], 5.0);
    setBulletRadius(bulletRadius[22], 6.0);
    setBulletRadius(bulletRadius[23], 5.0);
    setBulletRadius(bulletRadius[24], 5.0);
    setBulletRadius(bulletRadius[25], 10.0);
    setBulletRadius(bulletRadius[26], 78.0);
    setBulletRadius(bulletRadius[27], 26.0);
    setBulletRadius(bulletRadius[28], 0.0);
    setBulletRadius(bulletRadius[29], 0.0);
    setBulletRadius(bulletRadius[30], 53.0);
    setBulletRadius(bulletRadius[31], 0.0);
    setBulletRadius(bulletRadius[32], 0.0);
    setBulletRadius(bulletRadius[33], 7.5);
    setBulletRadius(bulletRadius[34], 5.0);
    setBulletRadius(bulletRadius[35], 5.0);
    setBulletRadius(bulletRadius[36], 3.5);
    setBulletRadius(bulletRadius[37], 0.0);
    menuValues[MENU_TITLE] = 0;
    menuValues[MENU_DIFFICULTY] = 1;
    difficulty = 1;
    menuValues[MENU_CHARACTER] = 0;
    playerCharacter = 0;
    menuValues[MENU_SHOT] = 0;
    playerShot = 0;
    menuValues[MENU_STAGE] = 0;
    sceneMode = 0;
    practiceMode = 0;
    menuValues[MENU_MUSIC] = 0;
    menuValues[MENU_KEY_CONFIG] = 0;
    menuValues[MENU_OPTION] = 0;
    currentMusic = -1;
}

