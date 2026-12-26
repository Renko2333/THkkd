void startStageTitle()
{
    stageTitle.stageTitleActive = 1;
    stageTitle.stageTitleFrame = 0;
    switch (sceneMode) {
    case 0: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title0.png", 0); break;
    case 1: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title1.png", 0); break;
    case 2: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title2_0.png", 0); break;
    case 3: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title3.png", 0); break;
    case 4: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title4.png", 0); break;
    case 5: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title5.png", 0); break;
    case 6: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title6.png", 0); break;
    }
}

void updateStageTitle()
{
    if (!stageTitle.stageTitleActive) return;
    if (sceneMode == 2 && stageTitle.stageTitleFrame % 6 == 0) {
        switch (stageTitle.stageTitleFrame % 36 / 6) {
        case 0: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title2_0.png", 0); break;
        case 1: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title2_1.png", 0); break;
        case 2: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title2_2.png", 0); break;
        case 3: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title2_3.png", 0); break;
        case 4: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title2_4.png", 0); break;
        case 5: stageTitle.stageTitleGraph = LoadGraph("dat/img/board/title2_5.png", 0); break;
        }
    }
    if (stageTitle.stageTitleFrame < 64) stageTitle.stageTitleAlpha += 4;
    if (stageTitle.stageTitleFrame > 192) stageTitle.stageTitleAlpha -= 4;
    if (stageTitle.stageTitleFrame > 256) {
        stageTitle.stageTitleFrame = 0;
        stageTitle.stageTitleAlpha = 0;
        stageTitle.stageTitleActive = 0;
        DeleteGraph(stageTitle.stageTitleGraph, 0);
    } else stageTitle.stageTitleFrame++;
}

void updateWhiteFlash()
{
    if (whiteFlashActive > 0) {
        if (whiteFlashMode == 0) {
            if (whiteFlashFrame == 0) whiteFlashAlpha = 0.0;
            if (whiteFlashFrame < whiteFlashDuration)
                whiteFlashAlpha += 255.0 / whiteFlashDuration;
            else
                whiteFlashAlpha -= 255.0 / whiteFlashDuration;
        }
        if (whiteFlashMode == 1) {
            if (whiteFlashFrame == 0) whiteFlashAlpha = 255.0;
            whiteFlashAlpha -= 255.0 / whiteFlashDuration;
        }
        whiteFlashFrame++;
        if (whiteFlashMode == 0 && whiteFlashFrame > whiteFlashDuration * 2) whiteFlashActive = 0;
        if (whiteFlashMode == 1 && whiteFlashFrame > whiteFlashDuration) whiteFlashActive = 0;
    }
}

void setMovementScale(double scale)
{
    player.fastSpeed = selectCharacter(4.5, 5.0, 4.5) * scale;
    player.slowSpeed = 2.0 * scale;
    player.fastDiagonalSpeed = player.fastSpeed / sqrt(2.0);
    player.slowDiagonalSpeed = player.slowSpeed / sqrt(2.0);
}

void updateItems()
{
    if (player.state == 2 && player.stateFrame <= 39) {
        for (int i=0;i<100;i++) {
            if (items[i].active == 0)
                continue;
            if (items[i].moveState == 2) {
                double angle = atan2(player.y-items[i].y,player.x-items[i].x);
                items[i].x += cos(angle) * 5.1;
                items[i].y += sin(angle) * 5.1;
            } else if (items[i].moveState == 1) {
                double angle = atan2(player.y-items[i].y,player.x-items[i].x);
                items[i].x += cos(angle) * 8.0;
                items[i].y += sin(angle) * 8.0;
            } else {
                items[i].x += items[i].moveX;
                items[i].y += items[i].moveY + items[i].fallSpeed;
                items[i].count++;
                if (items[i].count <= 39) {
                    items[i].moveX *= 0.95;
                    items[i].moveY *= 0.95;
                } else if (items[i].count == 40) {
                    items[i].moveX = 0.0;
                    items[i].moveY = 0.0;
                }
                if (items[i].fallSpeed <= 1.4)
                    items[i].fallSpeed += 0.1;
                if (items[i].y > 480.0)
                    items[i].active = 0;
            }
        }
    } else {
        for (int i=0;i<100;i++) {
            if (items[i].active == 0)
                continue;
            if (items[i].moveState == 0) {
                double dx,dy;
                if (player.fieldMeterPosition + player.fieldMeterLength >= player.y) {
                    if (items[i].y > 0.0)
                        items[i].moveState = 1;
                } else {
                    dx = player.x - items[i].x;
                    dy = player.y - items[i].y;
                    double radius = player.itemDistance + itemRadiusOffset[items[i].kind];
                    if (CheckStatePadOrKey(configpad.slow) >= 1) {
                        if (dx*dx + dy*dy <= radius*radius)
                            items[i].moveState = 2;
                    } else if (dx*dx + dy*dy <= radius*radius*0.3) {
                        items[i].moveState = 2;
                    }
                }
            }
            if (items[i].moveState == 2) {
                double angle = atan2(player.y-items[i].y,player.x-items[i].x);
                items[i].x += cos(angle) * 5.1;
                items[i].y += sin(angle) * 5.1;
            } else if (items[i].moveState == 1) {
                double angle = atan2(player.y-items[i].y,player.x-items[i].x);
                items[i].x += cos(angle) * 8.0;
                items[i].y += sin(angle) * 8.0;
            } else {
                items[i].x += items[i].moveX;
                items[i].y += items[i].moveY + items[i].fallSpeed;
                items[i].count++;
                if (items[i].count <= 39) {
                    items[i].moveX *= 0.95;
                    items[i].moveY *= 0.95;
                } else if (items[i].count == 40) {
                    items[i].moveX = 0.0;
                    items[i].moveY = 0.0;
                }
                if (items[i].fallSpeed <= 1.4)
                    items[i].fallSpeed += 0.1;
                if (items[i].y > 480.0)
                    items[i].active = 0;
            }
        }
    }
}

void awardStageClearBonus()
{
    player.clearBonus = (sceneMode + 1 + player.lives) * 1000000;
    player.score += player.clearBonus;
    player.clearBonusFrame = 180;
    if (practiceMode == 0) {
        if (saveData.stageProgress[difficulty][playerCharacter][playerShot][sceneMode] <= 1)
            saveData.stageProgress[difficulty][playerCharacter][playerShot][sceneMode] = (player.continueCount == 0 ? 2 : 1);
        saveData.highScore[difficulty][playerCharacter][playerShot] = player.score;
        saveSettingsAndScores();
    }
}
