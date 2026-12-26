#include "../all_bindings.h"
#include "../shared_state.h"

void turnAdjacentBoardCells(int x, int y)
{
    int scan_column, scan_row, fill_column, fill_row;
    if (bullets[y * 10 + x].counter[9] != 0)
        return;
    bullets[y * 10 + x].counter[9] = 1;

    for (scan_column = x - 1; scan_column >= 0; scan_column--) {
        if (bullets[y * 10 + scan_column].counter[9] == 1) {
            for (fill_column = x - 1; fill_column > scan_column; fill_column--)
                bullets[y * 10 + fill_column].counter[9] = 1;
            break;
        } else if (bullets[y * 10 + scan_column].counter[9] == 0)
            break;
    }
    for (scan_column = x + 1; scan_column <= 7; scan_column++) {
        if (bullets[y * 10 + scan_column].counter[9] == 1) {
            for (fill_column = x + 1; fill_column < scan_column; fill_column++)
                bullets[y * 10 + fill_column].counter[9] = 1;
            break;
        } else if (bullets[y * 10 + scan_column].counter[9] == 0)
            break;
    }
    for (scan_row = y - 1; scan_row >= 0; scan_row--) {
        if (bullets[scan_row * 10 + x].counter[9] == 1) {
            for (fill_row = y - 1; fill_row > scan_row; fill_row--)
                bullets[fill_row * 10 + x].counter[9] = 1;
            break;
        } else if (bullets[scan_row * 10 + x].counter[9] == 0)
            break;
    }
    for (scan_row = y + 1; scan_row <= 11; scan_row++) {
        if (bullets[scan_row * 10 + x].counter[9] == 1) {
            for (fill_row = y + 1; fill_row < scan_row; fill_row++)
                bullets[fill_row * 10 + x].counter[9] = 1;
            break;
        } else if (bullets[scan_row * 10 + x].counter[9] == 0)
            break;
    }
    for (scan_column = x - 1, scan_row = y - 1; scan_column >= 0 && scan_row >= 0; scan_column--, scan_row--) {
        if (bullets[scan_row * 10 + scan_column].counter[9] == 1) {
            for (fill_column = x - 1, fill_row = y - 1; fill_column > scan_column; fill_column--, fill_row--)
                bullets[fill_row * 10 + fill_column].counter[9] = 1;
            break;
        } else if (bullets[scan_row * 10 + scan_column].counter[9] == 0)
            break;
    }
    for (scan_column = x - 1, scan_row = y + 1; scan_column >= 0 && scan_row <= 11; scan_column--, scan_row++) {
        if (bullets[scan_row * 10 + scan_column].counter[9] == 1) {
            for (fill_column = x - 1, fill_row = y + 1; fill_column > scan_column; fill_column--, fill_row++)
                bullets[fill_row * 10 + fill_column].counter[9] = 1;
            break;
        } else if (bullets[scan_row * 10 + scan_column].counter[9] == 0)
            break;
    }
    for (scan_column = x + 1, scan_row = y - 1; scan_column <= 7 && scan_row >= 0; scan_column++, scan_row--) {
        if (bullets[scan_row * 10 + scan_column].counter[9] == 1) {
            for (fill_column = x + 1, fill_row = y - 1; fill_column < scan_column; fill_column++, fill_row--)
                bullets[fill_row * 10 + fill_column].counter[9] = 1;
            break;
        } else if (bullets[scan_row * 10 + scan_column].counter[9] == 0)
            break;
    }
    for (scan_column = x + 1, scan_row = y + 1; scan_column <= 7 && scan_row <= 11; scan_column++, scan_row++) {
        if (bullets[scan_row * 10 + scan_column].counter[9] == 1) {
            for (fill_column = x + 1, fill_row = y + 1; fill_column < scan_column; fill_column++, fill_row++)
                bullets[fill_row * 10 + fill_column].counter[9] = 1;
            break;
        } else if (bullets[scan_row * 10 + scan_column].counter[9] == 0)
            break;
    }
}

void updateSpecialStageScript()
{
    int boss = bossState.specialIndex;
    switch (sceneProgress)
    {
    case 0:
        if (sceneFrame == 1)
            initializeDialogue(13);
        if (CheckStatePadOrKey(configpad.left) > 0)
            nextSequenceValue(1.0);
        if (CheckStatePadOrKey(configpad.right) > 0)
        {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if (CheckStatePadOrKey(configpad.up) > 0)
        {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if (CheckStatePadOrKey(configpad.down) > 0)
        {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if (CheckStatePadOrKey(configpad.slow) > 0)
        {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        break;
    case 1:
        {
            if (sceneFrame == 1)
            {
                enemies[boss].update = 14;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 80.0;
                beginBossIntro();
            }
            else if (sceneFrame == 81)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 80.0;
                enemies[boss].value[2] = 40.0;
                enemies[boss].value[3] = 40.0;
                beginBossPhase(0,40,sceneMultiplier*17000,-10);
                createEffect(12,GetColor(0,0,255),enemies[boss].x,enemies[boss].y);
                scratchCounters[0] = nextSequenceValue(1)*2-1;
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            if (sceneFrame >= 120)
            {
                nextSequenceValue(1.0);
                if (CheckStatePadOrKey(configpad.left) > 0)
                {
                    nextSequenceValue(1.0);
                    nextSequenceValue(1.0);
                    nextSequenceValue(1.0);
                    nextSequenceValue(1.0);
                    nextSequenceValue(1.0);
                }
                if (CheckStatePadOrKey(configpad.right) > 0)
                {
                    nextSequenceValue(1.0);
                    nextSequenceValue(1.0);
                    nextSequenceValue(1.0);
                    nextSequenceValue(1.0);
                }
                if (CheckStatePadOrKey(configpad.up) > 0)
                    nextSequenceValue(1.0);
                if (CheckStatePadOrKey(configpad.down) > 0)
                {
                    nextSequenceValue(1.0);
                    nextSequenceValue(1.0);
                }
                if (CheckStatePadOrKey(configpad.slow) > 0)
                {
                    nextSequenceValue(1.0);
                    nextSequenceValue(1.0);
                    nextSequenceValue(1.0);
                }
                if (sceneFrame%170 == 120)
                {
                    int leftShotIndex, rightShotIndex, slot;
                    double rotationAngle = nextSequenceValue(6283.0)*0.001;
                    int leftController = allocateProjectile(18,1,0,0,255,2,255,1,41);
                    if (leftController != -1)
                    {
                        bullets[leftController].x = enemies[boss].x;
                        bullets[leftController].y = enemies[boss].y;
                        bullets[leftController].update = 117;
                        bullets[leftController].angle = rotationAngle;
                        bullets[leftController].moveY = 1.5;
                        bullets[leftController].value[0] = 20.0;
                        bullets[leftController].value[1] = scratchCounters[0]*0.033;
                        bullets[leftController].value[9] = 528.0;
                        bullets[leftController].clearProtection = 1;
                    }
                    int rightController = allocateProjectile(18,1,0,0,255,2,255,1,41);
                    if (rightController != -1)
                    {
                        bullets[rightController].x = enemies[boss].x;
                        bullets[rightController].y = enemies[boss].y;
                        bullets[rightController].update = 117;
                        bullets[rightController].angle = rotationAngle;
                        bullets[rightController].moveY = 1.5;
                        bullets[rightController].value[0] = 364.0;
                        bullets[rightController].value[1] = scratchCounters[0]*0.033;
                        bullets[rightController].value[9] = 528.0;
                        bullets[rightController].clearProtection = 1;
                    }
                    for (int i=0; i<=7; i++)
                    {
                        leftShotIndex = allocateProjectile(1,2,0,0,255,0,255,1,41);
                        if (leftShotIndex != -1)
                        {
                            bullets[leftShotIndex].counter[0] = leftController;
                            bullets[leftShotIndex].counter[1] = i;
                            bullets[leftShotIndex].value[0] = bullets[leftShotIndex].counter[1]*(3.1415926535898/4.0);
                            bullets[leftShotIndex].value[1] = 50.0;
                            bullets[leftShotIndex].angle = bullets[bullets[leftShotIndex].counter[0]].angle+bullets[leftShotIndex].value[0];
                            bullets[leftShotIndex].x = bullets[bullets[leftShotIndex].counter[0]].x+cos(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                            bullets[leftShotIndex].y = bullets[bullets[leftShotIndex].counter[0]].y+sin(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                            bullets[leftShotIndex].update = 118;
                            bullets[leftShotIndex].clearProtection = 1;
                        }
                        rightShotIndex = allocateProjectile(1,2,0,0,255,0,255,1,41);
                        if (rightShotIndex != -1)
                        {
                            bullets[rightShotIndex].counter[0] = rightController;
                            bullets[rightShotIndex].counter[1] = i;
                            bullets[rightShotIndex].value[0] = bullets[rightShotIndex].counter[1]*(3.1415926535898/4.0);
                            bullets[rightShotIndex].value[1] = 50.0;
                            bullets[rightShotIndex].angle = bullets[bullets[rightShotIndex].counter[0]].angle+bullets[rightShotIndex].value[0];
                            bullets[rightShotIndex].x = bullets[bullets[rightShotIndex].counter[0]].x+cos(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                            bullets[rightShotIndex].y = bullets[bullets[rightShotIndex].counter[0]].y+sin(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                            bullets[rightShotIndex].update = 118;
                            bullets[rightShotIndex].clearProtection = 1;
                        }
                        if (i == 0 || i == 4)
                        {
                            for (int j=1; j<10; j++)
                            {
                                slot = allocateProjectile(0,3,0,0,255,0,255,1,41);
                                if (slot != -1)
                                {
                                    bullets[slot].counter[0] = leftShotIndex;
                                    bullets[slot].counter[1] = rightShotIndex;
                                    bullets[slot].value[0] = j/10.0;
                                    bullets[slot].x = -500.0;
                                    bullets[slot].y = -500.0;
                                    bullets[slot].update = 119;
                                }
                            }
                        }
                    }
                    scratchCounters[0] *= -1;
                }
                if (sceneFrame%300 == 119)
                {
                    enemies[boss].value[0] = player.x;
                    enemies[boss].value[1] = nextSequenceValue(500.0)*0.1+70.0;
                    if (enemies[boss].value[0] < 130.0)
                        enemies[boss].value[0] = 130.0;
                    else if (enemies[boss].value[0] > 254.0)
                        enemies[boss].value[0] = 254.0;
                    enemies[boss].value[0] = enemies[boss].value[0]+(nextSequenceValue(60.0)+(-30.0));
                }
            }
        }
        break;
    case 2:
        {
            if (player.bombTimer != 0)
            {
                bossState.specialStatus = 1;
                bossState.specialEnabled = 0;
            }
            else
            {
                bossState.specialStatus = 0;
                bossState.specialEnabled = 1;
            }
            if (playerCharacter == 0)
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 90.0;
                    enemies[boss].value[2] = 30.0;
                    enemies[boss].value[3] = 30.0;
                }
                else if (sceneFrame == 150)
                {
                    strcpy(bossState.phaseDisplayName,"玉手箱「四方死期のびっくり箱庭」");
                    beginBossPhase(1,57,sceneMultiplier*20000,125);
                    scratchCounters[1] = 3;
                }
                if (sceneFrame >= 250)
                {
                    scratchCounters[0] = sceneFrame%420;
                    if (scratchCounters[0] == 250)
                    {
                        if (scratchCounters[1] == 0)
                        {
                            scratchCounters[1] = 1;
                            scratchCounters[2] = 255;
                            scratchCounters[3] = 0;
                            scratchCounters[4] = 0;
                        }
                        else if (scratchCounters[1] == 1)
                        {
                            scratchCounters[1] = 2;
                            scratchCounters[2] = 255;
                            scratchCounters[3] = 255;
                            scratchCounters[4] = 0;
                        }
                        else if (scratchCounters[1] == 2)
                        {
                            scratchCounters[1] = 3;
                            scratchCounters[2] = 0;
                            scratchCounters[3] = 255;
                            scratchCounters[4] = 0;
                        }
                        else
                        {
                            scratchCounters[1] = 0;
                            scratchCounters[2] = 0;
                            scratchCounters[3] = 0;
                            scratchCounters[4] = 255;
                        }
                        createEffect(12,GetColor(scratchCounters[2],scratchCounters[3],scratchCounters[4]),enemies[boss].x,enemies[boss].y);
                        scratchValues[0] = nextSequenceValue(1200.0)*0.001+(-2.1707963267949);
                        scratchValues[1] = scratchValues[0];
                        enemies[boss].value[0] = cos(scratchValues[0])*150.0+192.0;
                        enemies[boss].value[1] = sin(scratchValues[0])*150.0+224.0;
                        enemies[boss].unknown44 = 3;
                        enemies[boss].unknown48 = 0;
                        enemies[boss].unknown52 = 0;
                    }
                    else if (scratchCounters[0] >= 290 || scratchCounters[0] <= 50)
                    {
                        int projectileIndex;
                        double cx,cy, rad, radius;
                        int spawnCount = sceneFrame%4 == 0 ? 1 : 1;
                        for (int i=0; i<=spawnCount; i++)
                        {
                            do
                            {
                                rad = nextSequenceValue(6283.0)*0.001;
                                radius = nextSequenceValue(1300.0)*0.1;
                                cx = cos(scratchValues[i%2])*220.0+192.0+cos(rad)*radius;
                                cy = sin(scratchValues[i%2])*220.0+224.0+sin(rad)*radius;
                            } while (cx < 0.0 || 384.0 < cx || cy < 0.0 || 448.0 < cy);
                            projectileIndex = allocateProjectile(4,0,scratchCounters[2],scratchCounters[3],scratchCounters[4],0,255,1,41);
                            if (projectileIndex != -1)
                            {
                                bullets[projectileIndex].x = cx;
                                bullets[projectileIndex].y = cy;
                                rad = nextSequenceValue(6283.0)*0.001;
                                bullets[projectileIndex].moveX = cos(rad);
                                bullets[projectileIndex].moveY = sin(rad);
                                bullets[projectileIndex].value[0] = 0.0;
                                bullets[projectileIndex].update = 128;
                            }
                        }
                        scratchValues[0] += 3.1415926535898/90.0;
                        scratchValues[1] -= 3.1415926535898/90.0;
                        if (scratchCounters[0] == 20)
                            createEffect(12,GetColor(255-scratchCounters[2],255-scratchCounters[3],255-scratchCounters[4]),enemies[boss].x,enemies[boss].y);
                    }
                    else if (scratchCounters[0] == 60)
                    {
                        int slot = allocateProjectile(18,0,255-scratchCounters[2],255-scratchCounters[3],255-scratchCounters[4],2,255,0,41);
                        if (slot != -1)
                        {
                            bullets[slot].x = enemies[boss].x;
                            bullets[slot].y = enemies[boss].y;
                            bullets[slot].update = 129;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                }
            }
            else if (playerCharacter == 1)
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 150.0;
                    enemies[boss].value[2] = 30.0;
                    enemies[boss].value[3] = 30.0;
                }
                else if (sceneFrame == 150)
                {
                    strcpy(bossState.phaseDisplayName,"玉手箱「パンドーラーの亀」");
                    beginBossPhase(1,61,27000,126);
                    scratchValues[0] = 192.0;
                    scratchValues[1] = 150.0;
                    scratchValues[2] = nextSequenceValue(6283.0)*0.001+(-3.1415926535898/2.0);
                    scratchValues[3] = 0.0;
                    if (nextSequenceValue(1) != 0)
                        scratchValues[3] *= -1.0;
                    scratchValues[4] = 80.0;
                    scratchValues[5] = scratchValues[0];
                    scratchValues[6] = scratchValues[1];
                }
                else if (sceneFrame == 240)
                {
                    createEffect(10,GetColor(0,127,255),192.0,150.0);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 280)
                {
                    int slot;
                    for (int i=0; i<=5; i++)
                    {
                        slot = allocateProjectile(1,3,0,127,255,2,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = i;
                            bullets[slot].value[0] = bullets[slot].counter[0]*(3.1415926535898/3.0);
                            bullets[slot].value[1] = scratchValues[4];
                            bullets[slot].x = cos(scratchValues[2]+bullets[slot].value[0])*bullets[slot].value[1]+scratchValues[0];
                            bullets[slot].y = sin(scratchValues[2]+bullets[slot].value[0])*bullets[slot].value[1]+scratchValues[1];
                            bullets[slot].update = 130;
                            bullets[slot].clearProtection = 1;
                            scratchCounters[i] = slot;
                        }
                    }
                    for (int i=0; i<=5; i++)
                    {
                        for (int j=1; j<=4; j++)
                        {
                            slot = allocateProjectile(9,2,0,127,255,2,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].counter[0] = i;
                                bullets[slot].counter[1] = i==5 ? 0 : i+1;
                                bullets[slot].counter[2] = j;
                                bullets[slot].x = bullets[scratchCounters[bullets[slot].counter[0]]].x+(bullets[scratchCounters[bullets[slot].counter[1]]].x-bullets[scratchCounters[bullets[slot].counter[0]]].x)/5.0*bullets[slot].counter[2];
                                bullets[slot].y = bullets[scratchCounters[bullets[slot].counter[0]]].y+(bullets[scratchCounters[bullets[slot].counter[1]]].y-bullets[scratchCounters[bullets[slot].counter[0]]].y)/5.0*bullets[slot].counter[2];
                                bullets[slot].update = 131;
                                bullets[slot].clearProtection = 1;
                            }
                        }
                    }
                    slot = allocateProjectile(9,3,64,255,64,2,255,1,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = nextSequenceValue(6283.0)*0.001;
                        bullets[slot].value[1] = 0.0;
                        bullets[slot].value[2] = 0.0;
                        bullets[slot].x = cos(bullets[slot].value[0])*0.0+scratchValues[0];
                        bullets[slot].y = sin(bullets[slot].value[0])*0.0+scratchValues[1];
                        bullets[slot].update = 133;
                        bullets[slot].clearProtection = 1;
                    }
                    createEffect(14,GetColor(64,64,255),enemies[boss].x,enemies[boss].y);
                }
                if (sceneFrame >= 320)
                {
                    approachValue(&scratchValues[0],scratchValues[5],30.0);
                    approachValue(&scratchValues[1],scratchValues[6],30.0);
                    scratchCounters[6] = sceneFrame%940;
                    if (scratchCounters[6] >= 320 && scratchCounters[6] <= 559)
                    {
                        if (scratchCounters[6]%4 == 0)
                        {
                            int i = (scratchCounters[6]-320)/40;
                            int slot = allocateProjectile(9,0,255,0,0,2,255,0,41);
                            if (slot != -1)
                            {
                                bullets[slot].x = bullets[scratchCounters[i]].x;
                                bullets[slot].y = bullets[scratchCounters[i]].y;
                                bullets[slot].value[0] = cos(i*(3.1415926535898/3.0)+scratchValues[2])*4.0;
                                bullets[slot].value[1] = sin(i*(3.1415926535898/3.0)+scratchValues[2])*4.0;
                                bullets[slot].counter[0] = 9;
                                bullets[slot].update = 132;
                            }
                        }
                    }
                    else if (scratchCounters[6] >= 620 && scratchCounters[6] <= 860)
                    {
                        if (scratchCounters[6] == 620)
                            scratchValues[3] = 0.0;
                        scratchValues[2] += scratchValues[3];
                        approachValue(&scratchValues[3],0.05,40.0);
                        if (scratchCounters[6]%40 < 20 && scratchCounters[6]%3 == 0)
                        {
                            int slot = allocateProjectile(9,1,200,0,250,2,255,0,41);
                            if (slot != -1)
                            {
                                bullets[slot].x = bullets[scratchCounters[0]].x;
                                bullets[slot].y = bullets[scratchCounters[0]].y;
                                bullets[slot].value[0] = cos(scratchValues[2])*2.0;
                                bullets[slot].value[1] = sin(scratchValues[2])*2.0;
                                bullets[slot].counter[0] = 4;
                                bullets[slot].update = 132;
                            }
                        }
                    }
                    else if (scratchCounters[6] >= 861 && scratchCounters[6] <= 920)
                    {
                        scratchValues[2] += scratchValues[3];
                        approachValue(&scratchValues[3],0.0,30.0);
                        if (scratchCounters[6]%40 < 20 && scratchCounters[6]%3 == 0)
                        {
                            int slot = allocateProjectile(9,1,200,0,250,2,255,0,41);
                            if (slot != -1)
                            {
                                bullets[slot].x = bullets[scratchCounters[0]].x;
                                bullets[slot].y = bullets[scratchCounters[0]].y;
                                bullets[slot].value[0] = cos(scratchValues[2])*2.0;
                                bullets[slot].value[1] = sin(scratchValues[2])*2.0;
                                bullets[slot].counter[0] = 4;
                                bullets[slot].update = 132;
                            }
                        }
                    }
                    else if (scratchCounters[6] == 100)
                    {
                        scratchValues[5] = nextSequenceValue(1600.0)*0.1+112.0;
                        scratchValues[6] = nextSequenceValue(800.0)*0.1+110.0;
                    }
                    else if (scratchCounters[6] == 200)
                    {
                        enemies[boss].value[0] = nextSequenceValue(1200.0)*0.1+132.0;
                        enemies[boss].value[1] = nextSequenceValue(400.0)*0.1+130.0;
                    }
                }
            }
            else
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 224.0;
                    enemies[boss].value[2] = 40.0;
                    enemies[boss].value[3] = 40.0;
                }
                else if (sceneFrame == 150)
                {
                    strcpy(bossState.phaseDisplayName,"玉手箱「忌々しきプレゼント」");
                    beginBossPhase(1,70,sceneMultiplier*7000,127);
                }
                else if (sceneFrame == 250)
                {
                    createEffect(10,GetColor(255,255,255),192.0,224.0);
                    scratchCounters[0] = 60;
                    scratchValues[2] = 192.0;
                    scratchValues[3] = 224.0;
                    scratchValues[0] = scratchValues[2];
                    scratchValues[1] = scratchValues[3];
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                if (sceneFrame >= 290)
                {
                    if (sceneFrame == 290)
                        createEffect(14,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                    approachValue(&scratchValues[2],player.x,20.0);
                    approachValue(&scratchValues[3],player.y,20.0);
                    approachValue(&scratchValues[0],scratchValues[2],40.0);
                    approachValue(&scratchValues[1],scratchValues[3],40.0);
                    if (sceneFrame%4 == 0)
                    {
                        double phaseOffset = nextSequenceValue(6283.0)*0.001;
                        double theta = nextSequenceValue(6283.0)*0.001;
                        double radius = nextSequenceValue(600.0)*0.1;
                        int color = nextSequenceValue(97);
                        scratchCounters[1] = nextSequenceValue(80)+120;
                        createProjectileSpread(0,0,color+157,color+97,color+97,0,255,cos(phaseOffset)*radius+scratchValues[0],sin(phaseOffset)*radius+scratchValues[1],1,0.0,2.0,theta,1,2,1,41);
                    }
                    else if (sceneFrame%4 == 2)
                    {
                        double phaseOffset = nextSequenceValue(6283.0)*0.001;
                        double theta = nextSequenceValue(6283.0)*0.001;
                        double radius = nextSequenceValue(600.0)*0.1;
                        int color = nextSequenceValue(97);
                        scratchCounters[1] = nextSequenceValue(80)+120;
                        createProjectileSpread(0,0,color+97,color+97,color+157,0,255,192.0-scratchValues[0]+192.0+cos(phaseOffset)*radius,224.0-scratchValues[1]+224.0+sin(phaseOffset)*radius,1,0.0,2.0,theta,1,2,1,41);
                    }
                    if (sceneFrame%300 == 269)
                    {
                        enemies[boss].value[0] = player.x;
                        enemies[boss].value[1] = nextSequenceValue(500.0)*0.1+100.0;
                        if (enemies[boss].value[0] < 130.0)
                            enemies[boss].value[0] = 130.0;
                        else if (enemies[boss].value[0] > 254.0)
                            enemies[boss].value[0] = 254.0;
                        enemies[boss].value[0] = enemies[boss].value[0]+(nextSequenceValue(60.0)+(-30.0));
                    }
                }
            }
        }
        break;
    case 3:
        {
            if (sceneFrame == 40)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 80.0;
                enemies[boss].value[2] = 40.0;
                enemies[boss].value[3] = 40.0;
                beginBossPhase(0,40,sceneMultiplier*16000,-10);
                createEffect(12,GetColor(0,255,255),enemies[boss].x,enemies[boss].y);
                scratchCounters[0] = nextSequenceValue(1)*2-1;
                scratchCounters[1] = nextSequenceValue(3);
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            if (sceneFrame >= 80)
            {
                if (sceneFrame%170 == 80)
                {
                    int leftShotIndex, rightShotIndex, slot;
                    double rotationAngle = nextSequenceValue(6283.0)*0.001;
                    int leftController = allocateProjectile(18,1,0,255,255,2,255,1,41);
                    if (leftController != -1)
                    {
                        bullets[leftController].x = enemies[boss].x;
                        bullets[leftController].y = enemies[boss].y;
                        bullets[leftController].update = 117;
                        bullets[leftController].angle = rotationAngle;
                        bullets[leftController].moveY = 1.5;
                        bullets[leftController].value[0] = 20.0;
                        bullets[leftController].value[1] = 0.033;
                        if (scratchCounters[1] <=1)
                            bullets[leftController].value[1] *= -1.0;
                        bullets[leftController].value[9] = 528.0;
                        bullets[leftController].clearProtection = 1;
                    }
                    int rightController = allocateProjectile(18,1,0,255,255,2,255,1,41);
                    if (rightController != -1)
                    {
                        bullets[rightController].x = enemies[boss].x;
                        bullets[rightController].y = enemies[boss].y;
                        bullets[rightController].update = 117;
                        bullets[rightController].angle = scratchCounters[0]*(3.1415926535898/2.0)+rotationAngle;
                        bullets[rightController].moveY = 1.5;
                        bullets[rightController].value[0] = 364.0;
                        bullets[rightController].value[1] = 0.033;
                        if (scratchCounters[1] <=1)
                            bullets[rightController].value[1] *= -1.0;
                        bullets[rightController].value[9] = 528.0;
                        bullets[rightController].clearProtection = 1;
                    }
                    for (int i=0; i<=7; i++)
                    {
                        leftShotIndex = allocateProjectile(1,2,0,255,255,0,255,1,41);
                        if (leftShotIndex != -1)
                        {
                            bullets[leftShotIndex].counter[0] = leftController;
                            bullets[leftShotIndex].counter[1] = i;
                            bullets[leftShotIndex].value[0] = bullets[leftShotIndex].counter[1]*(3.1415926535898/4.0);
                            bullets[leftShotIndex].value[1] = 50.0;
                            bullets[leftShotIndex].angle = bullets[bullets[leftShotIndex].counter[0]].angle+bullets[leftShotIndex].value[0];
                            bullets[leftShotIndex].x = bullets[bullets[leftShotIndex].counter[0]].x+cos(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                            bullets[leftShotIndex].y = bullets[bullets[leftShotIndex].counter[0]].y+sin(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                            bullets[leftShotIndex].update = 118;
                            bullets[leftShotIndex].clearProtection = 1;
                        }
                        rightShotIndex = allocateProjectile(1,2,0,255,255,0,255,1,41);
                        if (rightShotIndex != -1)
                        {
                            bullets[rightShotIndex].counter[0] = rightController;
                            bullets[rightShotIndex].counter[1] = i;
                            bullets[rightShotIndex].value[0] = bullets[rightShotIndex].counter[1]*(3.1415926535898/4.0);
                            bullets[rightShotIndex].value[1] = 50.0;
                            bullets[rightShotIndex].angle = bullets[bullets[rightShotIndex].counter[0]].angle+bullets[rightShotIndex].value[0];
                            bullets[rightShotIndex].x = bullets[bullets[rightShotIndex].counter[0]].x+cos(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                            bullets[rightShotIndex].y = bullets[bullets[rightShotIndex].counter[0]].y+sin(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                            bullets[rightShotIndex].update = 118;
                            bullets[rightShotIndex].clearProtection = 1;
                        }
                        if (i == 0 || i == 4)
                        {
                            for (int j=1; j<8; j++)
                            {
                                slot = allocateProjectile(0,3,0,255,255,0,255,1,41);
                                if (slot != -1)
                                {
                                    bullets[slot].counter[0] = leftShotIndex;
                                    bullets[slot].counter[1] = rightShotIndex;
                                    bullets[slot].value[0] = j/8.0;
                                    bullets[slot].x = -500.0;
                                    bullets[slot].y = -500.0;
                                    bullets[slot].update = 119;
                                }
                            }
                        }
                    }
                    scratchCounters[0] *= -1;
                    scratchCounters[1]++;
                    if (scratchCounters[1] == 4)
                        scratchCounters[1] = 0;
                }
                if (sceneFrame%300 == 79)
                {
                    enemies[boss].value[0] = player.x;
                    enemies[boss].value[1] = nextSequenceValue(500.0)*0.1+70.0;
                    if (enemies[boss].value[0] < 130.0)
                        enemies[boss].value[0] = 130.0;
                    else if (enemies[boss].value[0] > 254.0)
                        enemies[boss].value[0] = 254.0;
                    enemies[boss].value[0] = enemies[boss].value[0]+(nextSequenceValue(60.0)+(-30.0));
                }
            }
        }
        break;
    case 4:
        {
            if (player.bombTimer != 0)
            {
                bossState.specialStatus = 1;
                bossState.specialEnabled = 0;
            }
            else
            {
                bossState.specialStatus = 0;
                bossState.specialEnabled = 1;
            }
            if (playerCharacter == 0)
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 120.0;
                    enemies[boss].value[2] = 30.0;
                    enemies[boss].value[3] = 30.0;
                }
                else if (sceneFrame == 150)
                {
                    strcpy(bossState.phaseDisplayName,"直毘「ハイアーセルフ」");
                    beginBossPhase(1,60,sceneMultiplier*23000,128);
                    scratchCounters[1] = 1;
                }
                if (sceneFrame >= 250)
                {
                    scratchCounters[0] = sceneFrame%600;
                    if (scratchCounters[0] == 250)
                    {
                        scratchValues[0] = nextSequenceValue(200.0)*0.1+40.0;
                        scratchValues[1] = nextSequenceValue(200.0)*0.1+40.0;
                        createEffect(10,GetColor(255,0,0),scratchValues[0],scratchValues[1]);
                        scratchCounters[1] *= -1;
                    }
                    else if (scratchCounters[0] == 290)
                    {
                        int bulletIndex;
                        double theta;
                        double angle = nextSequenceValue(6283.0)*0.001;
                        for (int i=0; i<=31; i++)
                        {
                            bulletIndex = allocateProjectile(1,2,255,0,0,0,255,0,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].update = 134;
                                bullets[bulletIndex].x = scratchValues[0];
                                bullets[bulletIndex].y = scratchValues[1];
                                theta = i*(3.1415926535898/16.0)*scratchCounters[1]+angle;
                                bullets[bulletIndex].moveX = cos(theta)*20.0;
                                bullets[bulletIndex].moveY = sin(theta)*20.0;
                                bullets[bulletIndex].counter[0] = 32;
                                bullets[bulletIndex].counter[1] = i;
                            }
                        }
                    }
                    else if (scratchCounters[0] == 350)
                    {
                        scratchValues[0] = 344.0-nextSequenceValue(200.0)*0.1;
                        scratchValues[1] = nextSequenceValue(200.0)*0.1+40.0;
                        createEffect(10,GetColor(255,0,0),scratchValues[0],scratchValues[1]);
                    }
                    else if (scratchCounters[0] == 390)
                    {
                        int bulletIndex;
                        double theta;
                        double angle = nextSequenceValue(6283.0)*0.001;
                        for (int i=0; i<=31; i++)
                        {
                            bulletIndex = allocateProjectile(1,2,255,0,0,0,255,0,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].update = 134;
                                bullets[bulletIndex].x = scratchValues[0];
                                bullets[bulletIndex].y = scratchValues[1];
                                theta = i*(3.1415926535898/16.0)*scratchCounters[1]+angle;
                                bullets[bulletIndex].moveX = cos(theta)*20.0;
                                bullets[bulletIndex].moveY = sin(theta)*20.0;
                                bullets[bulletIndex].counter[0] = 32;
                                bullets[bulletIndex].counter[1] = i;
                            }
                        }
                    }
                    else if (scratchCounters[0] == 450)
                    {
                        scratchValues[0] = 344.0-nextSequenceValue(200.0)*0.1;
                        scratchValues[1] = 408.0-nextSequenceValue(200.0)*0.1;
                        createEffect(10,GetColor(255,0,0),scratchValues[0],scratchValues[1]);
                    }
                    else if (scratchCounters[0] == 490)
                    {
                        int bulletIndex;
                        double theta;
                        double angle = nextSequenceValue(6283.0)*0.001;
                        for (int i=0; i<=31; i++)
                        {
                            bulletIndex = allocateProjectile(1,3,255,0,0,0,255,0,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].update = 134;
                                bullets[bulletIndex].x = scratchValues[0];
                                bullets[bulletIndex].y = scratchValues[1];
                                theta = i*(3.1415926535898/16.0)*scratchCounters[1]+angle;
                                bullets[bulletIndex].moveX = cos(theta)*20.0;
                                bullets[bulletIndex].moveY = sin(theta)*20.0;
                                bullets[bulletIndex].counter[0] = 32;
                                bullets[bulletIndex].counter[1] = i;
                            }
                        }
                    }
                    else if (scratchCounters[0] == 550)
                    {
                        scratchValues[0] = nextSequenceValue(200.0)*0.1+40.0;
                        scratchValues[1] = 408.0-nextSequenceValue(200.0)*0.1;
                        createEffect(10,GetColor(255,0,0),scratchValues[0],scratchValues[1]);
                    }
                    else if (scratchCounters[0] == 590)
                    {
                        int bulletIndex;
                        double theta;
                        double angle = nextSequenceValue(6283.0)*0.001;
                        for (int i=0; i<=31; i++)
                        {
                            bulletIndex = allocateProjectile(1,3,255,0,0,0,255,0,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].update = 134;
                                bullets[bulletIndex].x = scratchValues[0];
                                bullets[bulletIndex].y = scratchValues[1];
                                theta = i*(3.1415926535898/16.0)*scratchCounters[1]+angle;
                                bullets[bulletIndex].moveX = cos(theta)*20.0;
                                bullets[bulletIndex].moveY = sin(theta)*20.0;
                                bullets[bulletIndex].counter[0] = 32;
                                bullets[bulletIndex].counter[1] = i;
                            }
                        }
                    }
                    else if (scratchCounters[0] == 50)
                    {
                        createEffect(12,GetColor(255,0,255),enemies[boss].x,enemies[boss].y);
                        enemies[boss].unknown44 = 3;
                        enemies[boss].unknown48 = 0;
                        enemies[boss].unknown52 = 0;
                    }
                    else if (scratchCounters[0] == 90)
                    {
                        int bulletIndex;
                        double theta;
                        double angle = atan2(player.y-enemies[boss].y,player.x-enemies[boss].y)-3.1415926535898;
                        for (int i=0; i<=47; i++)
                        {
                            bulletIndex = allocateProjectile(2,1,255,0,255,2,255,0,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].update = 134;
                                bullets[bulletIndex].x = enemies[boss].x;
                                bullets[bulletIndex].y = enemies[boss].y;
                                theta = angle-i*(3.1415926535898/24.0)*scratchCounters[1];
                                bullets[bulletIndex].moveX = cos(theta)*65.0;
                                bullets[bulletIndex].moveY = sin(theta)*65.0;
                                bullets[bulletIndex].counter[0] = 96;
                                bullets[bulletIndex].counter[1] = i*2;
                            }
                        }
                    }
                    else if (scratchCounters[0] == 150)
                    {
                        enemies[boss].value[0] = nextSequenceValue(260.0)+62.0;
                        enemies[boss].value[1] = nextSequenceValue(400.0)*0.1+120.0;
                    }
                }
            }
            else if (playerCharacter == 1)
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 80.0;
                    enemies[boss].value[2] = 30.0;
                    enemies[boss].value[3] = 30.0;
                }
                else if (sceneFrame == 150)
                {
                    strcpy(bossState.phaseDisplayName,"交信「オーバーシャドウ」");
                    beginBossPhase(1,60,sceneMultiplier*17000,129);
                }
                else if (sceneFrame == 250)
                {
                    createEffect(13,GetColor(0,0,255),player.x,player.y);
                    scratchValues[0] = -3.1415926535898*2.0/3.0;
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                if (sceneFrame >= 290)
                {
                    if (sceneFrame%2 == 0)
                    {
                        int slot = allocateProjectile(12,1,0,0,255,0,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].update = 135;
                            bullets[slot].moveX = cos(scratchValues[0])*5.0;
                            bullets[slot].moveY = sin(scratchValues[0])*5.0;
                            bullets[slot].x = bullets[slot].moveX*16.0+player.x;
                            bullets[slot].y = bullets[slot].moveY*16.0+player.y;
                            bullets[slot].angle = atan2(bullets[slot].y-player.y,bullets[slot].x-player.x);
                            bullets[slot].value[0] = -bullets[slot].moveX*4.0;
                            bullets[slot].value[1] = -bullets[slot].moveY*4.0;
                            bullets[slot].counter[0] = 30;
                            bullets[slot].counter[1] = 0;
                            bullets[slot].counter[2] = sceneFrame%8 == 0;
                        }
                        scratchValues[0] += 0.09;
                    }
                    if (sceneFrame%200 == 80)
                    {
                        enemies[boss].value[0] = nextSequenceValue(280.0)+52.0;
                        enemies[boss].value[1] = nextSequenceValue(300.0)*0.1+80.0;
                    }
                }
            }
            else
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 120.0;
                    enemies[boss].value[2] = 30.0;
                    enemies[boss].value[3] = 30.0;
                }
                else if (sceneFrame == 160)
                {
                    strcpy(bossState.phaseDisplayName,"高次「アセンデッドマスター」");
                    beginBossPhase(1,60,sceneMultiplier*20000,130);
                }
                else if (sceneFrame == 260)
                {
                    scratchValues[0] = 0.0;
                    scratchValues[1] = -75.0;
                    scratchValues[2] = nextSequenceValue(360.0)*0.1;
                    scratchValues[3] = 0.0;
                    scratchValues[4] = nextSequenceValue(80.0)*0.1+(-2.0);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                if (sceneFrame >= 290)
                {
                    scratchCounters[0] = sceneFrame%270;
                    if (scratchCounters[0] == 20)
                    {
                        if (scratchValues[1] < 420.0)
                            scratchValues[1] += 125.0;
                        scratchValues[2] = nextSequenceValue(300.0)*0.1;
                        scratchValues[3] = nextSequenceValue(100.0)*0.01+scratchValues[3];
                        scratchValues[4] = nextSequenceValue(80.0)*0.1+(-2.0);
                        createEffect(10,GetColor(255,127,0),30.0,scratchValues[1]+scratchValues[2]);
                    }
                    else if (scratchCounters[0] >= 60 && scratchCounters[0] <= 79)
                    {
                        int slot = allocateProjectile(1,0,255,127,0,0,255,0,41);
                        if (slot != -1)
                        {
                            bullets[slot].update = 134;
                            bullets[slot].x = 0.0+scratchValues[4]+(scratchCounters[0]-60)*20;
                            bullets[slot].y = scratchValues[1]+scratchValues[2]+sin(scratchValues[3])*4.0;
                            bullets[slot].moveX = 0.0;
                            bullets[slot].moveY = sin(scratchValues[3])*2.0+(-50.0);
                            bullets[slot].counter[0] = 50;
                            bullets[slot].counter[1] = 49;
                        }
                        scratchValues[3] += 0.5;
                    }
                    else if (scratchCounters[0] == 155)
                    {
                        if (scratchValues[1] < 420.0)
                            scratchValues[1] += 125.0;
                        scratchValues[2] = nextSequenceValue(300.0)*0.1;
                        scratchValues[3] = nextSequenceValue(100.0)*0.01+scratchValues[3];
                        scratchValues[4] = nextSequenceValue(80.0)*0.1+(-2.0);
                        createEffect(10,GetColor(0,255,127),354.0,scratchValues[1]+scratchValues[2]);
                    }
                    else if (scratchCounters[0] >= 195 && scratchCounters[0] <= 214)
                    {
                        int slot = allocateProjectile(1,0,0,255,127,0,255,0,41);
                        if (slot != -1)
                        {
                            bullets[slot].update = 134;
                            bullets[slot].x = (384.0-scratchValues[4])-(scratchCounters[0]-195)*20;
                            bullets[slot].y = scratchValues[1]+scratchValues[2]+sin(scratchValues[3])*4.0;
                            bullets[slot].moveX = 0.0;
                            bullets[slot].moveY = sin(scratchValues[3])*2.0+(-50.0);
                            bullets[slot].counter[0] = 50;
                            bullets[slot].counter[1] = 49;
                        }
                        scratchValues[3] += 0.5;
                    }
                    else if (scratchCounters[0] == 19)
                    {
                        enemies[boss].value[0] = nextSequenceValue(100.0)+142.0;
                        enemies[boss].value[1] = nextSequenceValue(400.0)*0.1+100.0;
                    }
                }
            }
        }
        break;
    case 5:
        {
            if (sceneFrame == 40)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 80.0;
                enemies[boss].value[2] = 40.0;
                enemies[boss].value[3] = 40.0;
                beginBossPhase(0,40,sceneMultiplier*15000,-10);
                createEffect(12,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
                scratchCounters[0] = nextSequenceValue(1)*2-1;
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            if (sceneFrame >= 80)
            {
                if (sceneFrame%170 == 80)
                {
                    int leftShotIndex, rightShotIndex, slot;
                    double rotationAngle = nextSequenceValue(6283.0)*0.001;
                    int leftController = allocateProjectile(scratchCounters[0]==1 ? 18 : 26,1,0,255,0,2,255,1,41);
                    if (leftController != -1)
                    {
                        bullets[leftController].x = enemies[boss].x;
                        bullets[leftController].y = enemies[boss].y;
                        bullets[leftController].update = 117;
                        bullets[leftController].angle = rotationAngle;
                        bullets[leftController].moveY = 1.5;
                        bullets[leftController].value[0] = scratchCounters[0]==1 ? 20 : 40;
                        bullets[leftController].value[1] = scratchCounters[0]*0.033;
                        bullets[leftController].value[9] = 568.0;
                        bullets[leftController].clearProtection = 1;
                    }
                    int rightController = allocateProjectile(scratchCounters[0]==1 ? 26 : 18,1,0,255,0,2,255,1,41);
                    if (rightController != -1)
                    {
                        bullets[rightController].x = enemies[boss].x;
                        bullets[rightController].y = enemies[boss].y;
                        bullets[rightController].update = 117;
                        bullets[rightController].angle = rotationAngle;
                        bullets[rightController].moveY = 1.5;
                        bullets[rightController].value[0] = scratchCounters[0]==1 ? 344 : 364;
                        bullets[rightController].value[1] = scratchCounters[0]*0.033;
                        bullets[rightController].value[9] = 568.0;
                        bullets[rightController].clearProtection = 1;
                    }
                    for (int i=0; i<=7; i++)
                    {
                        leftShotIndex = allocateProjectile(1,2,0,255,0,0,255,1,41);
                        if (leftShotIndex != -1)
                        {
                            bullets[leftShotIndex].counter[0] = leftController;
                            bullets[leftShotIndex].counter[1] = i;
                            bullets[leftShotIndex].value[0] = bullets[leftShotIndex].counter[1]*(3.1415926535898/4.0);
                            bullets[leftShotIndex].value[1] = scratchCounters[0]==1 ? 50.0 : 90.0;
                            bullets[leftShotIndex].angle = bullets[bullets[leftShotIndex].counter[0]].angle+bullets[leftShotIndex].value[0];
                            bullets[leftShotIndex].x = bullets[bullets[leftShotIndex].counter[0]].x+cos(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                            bullets[leftShotIndex].y = bullets[bullets[leftShotIndex].counter[0]].y+sin(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                            bullets[leftShotIndex].update = 118;
                            bullets[leftShotIndex].clearProtection = 1;
                        }
                        rightShotIndex = allocateProjectile(1,2,0,255,0,0,255,1,41);
                        if (rightShotIndex != -1)
                        {
                            bullets[rightShotIndex].counter[0] = rightController;
                            bullets[rightShotIndex].counter[1] = i;
                            bullets[rightShotIndex].value[0] = bullets[rightShotIndex].counter[1]*(3.1415926535898/4.0);
                            bullets[rightShotIndex].value[1] = scratchCounters[0]==1 ? 90.0 : 50.0;
                            bullets[rightShotIndex].angle = bullets[bullets[rightShotIndex].counter[0]].angle+bullets[rightShotIndex].value[0];
                            bullets[rightShotIndex].x = bullets[bullets[rightShotIndex].counter[0]].x+cos(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                            bullets[rightShotIndex].y = bullets[bullets[rightShotIndex].counter[0]].y+sin(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                            bullets[rightShotIndex].update = 118;
                            bullets[rightShotIndex].clearProtection = 1;
                        }
                        if (i == 0 || i == 4)
                        {
                            for (int j=1; j<9; j++)
                            {
                                slot = allocateProjectile(0,3,0,255,0,0,255,1,41);
                                if (slot != -1)
                                {
                                    bullets[slot].counter[0] = leftShotIndex;
                                    bullets[slot].counter[1] = rightShotIndex;
                                    bullets[slot].value[0] = j/9.0;
                                    bullets[slot].x = -500.0;
                                    bullets[slot].y = -500.0;
                                    bullets[slot].update = 119;
                                }
                            }
                        }
                    }
                    scratchCounters[0] *= -1;
                }
                if (sceneFrame%300 == 79)
                {
                    enemies[boss].value[0] = player.x;
                    enemies[boss].value[1] = nextSequenceValue(500.0)*0.1+70.0;
                    if (enemies[boss].value[0] < 130.0)
                        enemies[boss].value[0] = 130.0;
                    else if (enemies[boss].value[0] > 254.0)
                        enemies[boss].value[0] = 254.0;
                    enemies[boss].value[0] = enemies[boss].value[0]+(nextSequenceValue(60.0)+(-30.0));
                }
            }
        }
        break;
    case 6:
        {
            if (player.bombTimer != 0)
            {
                bossState.specialStatus = 1;
                bossState.specialEnabled = 0;
            }
            else
            {
                bossState.specialStatus = 0;
                bossState.specialEnabled = 1;
            }
            if (playerCharacter == 0)
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 344.0;
                    enemies[boss].value[1] = 80.0;
                    enemies[boss].value[2] = 30.0;
                    enemies[boss].value[3] = 30.0;
                }
                else if (sceneFrame == 150)
                {
                    strcpy(bossState.phaseDisplayName,"再生「アカシックレコードプレイヤー」");
                    beginBossPhase(1,60,sceneMultiplier*20000,131);
                }
                else if (sceneFrame == 210)
                {
                    createEffect(12,GetColor(255,0,0),enemies[boss].x,enemies[boss].y);
                    scratchValues[0] = 0.02;
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 250)
                {
                    int slot = allocateProjectile(26,1,255,0,0,2,255,1,41);
                    if (slot != -1)
                    {
                        bullets[slot].x = enemies[boss].x;
                        bullets[slot].y = enemies[boss].y;
                        bullets[slot].update = 140;
                        bullets[slot].clearProtection = 1;
                    }
                    enemies[boss].update = 0;
                }
            }
            else if (playerCharacter == 1)
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 80.0;
                    enemies[boss].value[2] = 30.0;
                    enemies[boss].value[3] = 30.0;
                }
                else if (sceneFrame == 150)
                {
                    strcpy(bossState.phaseDisplayName,"早送「特別急行ブルームスター」");
                    beginBossPhase(1,60,sceneMultiplier*16000,132);
                }
                else if (sceneFrame == 210)
                {
                    createEffect(12,GetColor(0,0,255),enemies[boss].x,enemies[boss].y);
                    scratchCounters[1] = nextSequenceValue(1)*2-1;
                    scratchValues[2] = -3.1415926535898/4.0;
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame >= 250)
                {
                    scratchCounters[0] = sceneFrame%250;
                    scratchValues[0] = 280.0;
                    scratchValues[1] = 190.0;
                    scratchValues[2] -= 0.0075;
                    scratchValues[3] = enemies[boss].x+cos(scratchValues[2])*180.0;
                    scratchValues[4] = enemies[boss].y+sin(scratchValues[2])*180.0;
                    for (double angle=0.0; angle<3.1415926535898*2.0; angle+=0.0015)
                    {
                        DrawPixel((int)(cos(angle)*scratchValues[0]*cos(scratchValues[2])-sin(angle)*scratchValues[1]*sin(scratchValues[2])+scratchValues[3]+32.0),
                                  (int)(cos(angle)*scratchValues[0]*sin(scratchValues[2])+sin(angle)*scratchValues[1]*cos(scratchValues[2])+scratchValues[4]+16.0),
                                  GetColor(255,255,255));
                    }
                    if (scratchCounters[0] == 0)
                    {
                        int slot = allocateProjectile(26,1,0,0,255,2,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].value[0] = 3.1415926535898;
                            bullets[slot].value[1] = scratchCounters[1]*0.06;
                            bullets[slot].x = cos(bullets[slot].value[0])*scratchValues[0]*cos(scratchValues[2])-sin(bullets[slot].value[0])*scratchValues[1]*sin(scratchValues[2])+scratchValues[3];
                            bullets[slot].y = cos(bullets[slot].value[0])*scratchValues[0]*sin(scratchValues[2])+sin(bullets[slot].value[0])*scratchValues[1]*cos(scratchValues[2])+scratchValues[4];
                            bullets[slot].update = 142;
                            bullets[slot].clearProtection = 1;
                        }
                        scratchCounters[1] *= -1;
                    }
                }
            }
            else if (sceneFrame == 1)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 110.0;
                enemies[boss].value[2] = 30.0;
                enemies[boss].value[3] = 30.0;
            }
            else if (sceneFrame == 150)
            {
                strcpy(bossState.phaseDisplayName,"巻戻「リターン嬰児」");
                beginBossPhase(1,60,sceneMultiplier*24000,133);
                scratchCounters[3] = nextSequenceValue(1)*2-1;
            }
            else if (sceneFrame >= 210)
            {
                scratchCounters[2] = sceneFrame%600;
                if (scratchCounters[2] == 210)
                {
                    createEffect(12,GetColor(255,255,0),enemies[boss].x,enemies[boss].y);
                    scratchCounters[3] *= -1;
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (scratchCounters[2] >= 250 && scratchCounters[2] <= 400)
                {
                    if (scratchCounters[2]%10 == 0)
                    {
                        int slot = allocateProjectile(18,1,255,255,0,0,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].counter[1] = (scratchCounters[2]-160)/2+40;
                            bullets[slot].value[0] = nextSequenceValue(4240.0)*0.1+(-20.0);
                            bullets[slot].value[1] = 0.0+nextSequenceValue(600.0)*0.1;
                            bullets[slot].value[2] = nextSequenceValue(60.0)*0.01+1.2707963267949;
                            bullets[slot].x = bullets[slot].value[0];
                            bullets[slot].y = bullets[slot].value[1];
                            bullets[slot].moveX = cos(bullets[slot].value[2])*4.8;
                            bullets[slot].moveY = sin(bullets[slot].value[2])*4.8;
                            bullets[slot].angle = bullets[slot].value[2];
                            bullets[slot].update = 143;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                }
                else if (scratchCounters[2] == 460)
                {
                    createEffect(12,GetColor(0,255,255),enemies[boss].x,enemies[boss].y);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (scratchCounters[2] >= 500 && scratchCounters[2] <= 548)
                {
                    if (scratchCounters[2]%2 == 0)
                    {
                        if (scratchCounters[2] == 500)
                        {
                            scratchValues[0] = nextSequenceValue(6283.0)*0.001;
                            scratchValues[1] = nextSequenceValue(6283.0)*0.001;
                        }
                        int slot;
                        for (int i=0; i<=4; i++)
                        {
                            double radiusX = i*30+25;
                            double radiusY = i*18+15;
                            double startAngle = i*0.08*scratchCounters[3]+scratchValues[0];
                            slot = allocateProjectile(9,0,0,255,255,2,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].x = cos(scratchValues[1])*radiusX*cos(startAngle)-sin(scratchValues[1])*radiusY*sin(startAngle)+enemies[boss].x;
                                bullets[slot].y = cos(scratchValues[1])*radiusX*sin(startAngle)+sin(scratchValues[1])*radiusY*cos(startAngle)+enemies[boss].y;
                                double movementAngle = atan2(bullets[slot].y-enemies[boss].y,bullets[slot].x-enemies[boss].x)-scratchCounters[3]*0.9;
                                double speed = sqrt((bullets[slot].x-enemies[boss].x)*(bullets[slot].x-enemies[boss].x)+(bullets[slot].y-enemies[boss].y)*(bullets[slot].y-enemies[boss].y))*0.03;
                                bullets[slot].moveX = cos(movementAngle)*(1.8+speed);
                                bullets[slot].moveY = sin(movementAngle)*(1.8+speed);
                                bullets[slot].count = scratchCounters[2]-550;
                                bullets[slot].counter[0] = 0;
                                bullets[slot].counter[1] = 60;
                                if (i == 0)
                                    bullets[slot].clearProtection = 1;
                                if (bullets[slot].moveX >= 0.0)
                                {
                                    if (bullets[slot].moveY >= 0.0)
                                        bullets[slot].update = 11;
                                    else
                                        bullets[slot].update = 10;
                                }
                                else
                                {
                                    if (bullets[slot].moveY >= 0.0)
                                        bullets[slot].update = 9;
                                    else
                                        bullets[slot].update = 8;
                                }
                            }
                        }
                        scratchValues[1] += 3.1415926535898*2.0/25.0;
                    }
                }
                else if (scratchCounters[2] == 160)
                {
                    enemies[boss].value[0] = nextSequenceValue(260.0)+62.0;
                    enemies[boss].value[1] = nextSequenceValue(400.0)*0.1+90.0;
                }
            }
        }
        break;
    case 7:
        {
            if (sceneFrame == 40)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 80.0;
                enemies[boss].value[2] = 40.0;
                enemies[boss].value[3] = 40.0;
                beginBossPhase(0,40,sceneMultiplier*16000,-10);
                scratchCounters[0] = nextSequenceValue(1)*2-1;
                scratchValues[0] = nextSequenceValue(6283.0)*0.001;
                createEffect(10,GetColor(255,255,0),scratchCounters[0]==1 ? 20 : 364,20.0);
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            if (sceneFrame >= 80)
            {
                if (sceneFrame%100 == 80)
                {
                    int parent;
                    int bulletIndex;
                    int childIndex;
                    if (sceneFrame == 80)
                    {
                        parent = allocateProjectile(18,1,255,255,0,2,255,0,41);
                        if (parent != -1)
                        {
                            bullets[parent].x = scratchCounters[0]==1 ? 20 : 364;
                            bullets[parent].y = -80.0;
                            bullets[parent].update = 120;
                            bullets[parent].angle = scratchValues[0];
                            bullets[parent].moveY = 1.5;
                            bullets[parent].value[9] = 678.0;
                            bullets[parent].clearProtection = 1;
                        }
                        for (int i=0; i<=7; i++)
                        {
                            bulletIndex = allocateProjectile(1,2,255,255,0,0,255,0,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].counter[0] = parent;
                                bullets[bulletIndex].counter[1] = i;
                                bullets[bulletIndex].value[0] = bullets[bulletIndex].counter[1]*(3.1415926535898/4.0);
                                bullets[bulletIndex].value[1] = 50.0;
                                bullets[bulletIndex].angle = bullets[bullets[bulletIndex].counter[0]].angle+bullets[bulletIndex].value[0];
                                bullets[bulletIndex].x = bullets[bullets[bulletIndex].counter[0]].x+cos(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                                bullets[bulletIndex].y = bullets[bullets[bulletIndex].counter[0]].y+sin(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                                bullets[bulletIndex].update = 118;
                                bullets[bulletIndex].clearProtection = 1;
                            }
                            if (i == 0)
                                scratchCounters[1] = bulletIndex;
                            else if (i == 4)
                                scratchCounters[2] = bulletIndex;
                        }
                        scratchCounters[0] *= -1;
                    }
                    parent = allocateProjectile(18,1,255,255,0,2,255,0,41);
                    if (parent != -1)
                    {
                        bullets[parent].x = scratchCounters[0]==1 ? 20 : 364;
                        bullets[parent].y = -230.0;
                        bullets[parent].update = 120;
                        bullets[parent].angle = scratchValues[0];
                        bullets[parent].moveY = 1.5;
                        bullets[parent].value[9] = 678.0;
                        bullets[parent].clearProtection = 1;
                    }
                    scratchCounters[3] = scratchCounters[1];
                    scratchCounters[4] = scratchCounters[2];
                    for (int i=0; i<=7; i++)
                    {
                        bulletIndex = allocateProjectile(1,2,255,255,0,0,255,0,41);
                        if (bulletIndex != -1)
                        {
                            bullets[bulletIndex].counter[0] = parent;
                            bullets[bulletIndex].counter[1] = i;
                            bullets[bulletIndex].value[0] = bullets[bulletIndex].counter[1]*(3.1415926535898/4.0);
                            bullets[bulletIndex].value[1] = 50.0;
                            bullets[bulletIndex].angle = bullets[bullets[bulletIndex].counter[0]].angle+bullets[bulletIndex].value[0];
                            bullets[bulletIndex].x = bullets[bullets[bulletIndex].counter[0]].x+cos(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                            bullets[bulletIndex].y = bullets[bullets[bulletIndex].counter[0]].y+sin(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                            bullets[bulletIndex].update = 118;
                            bullets[bulletIndex].clearProtection = 1;
                        }
                        if (i == 0)
                        {
                            for (int j=1; j<9; j++)
                            {
                                childIndex = allocateProjectile(0,3,255,255,0,0,255,0,41);
                                if (childIndex != -1)
                                {
                                    bullets[childIndex].counter[0] = scratchCounters[3];
                                    bullets[childIndex].counter[1] = bulletIndex;
                                    bullets[childIndex].value[0] = j/9.0;
                                    bullets[childIndex].x = -500.0;
                                    bullets[childIndex].y = -500.0;
                                    bullets[childIndex].update = 119;
                                }
                            }
                            scratchCounters[1] = bulletIndex;
                        }
                        else if (i == 4)
                        {
                            for (int j=1; j<9; j++)
                            {
                                childIndex = allocateProjectile(0,3,255,255,0,0,255,0,41);
                                if (childIndex != -1)
                                {
                                    bullets[childIndex].counter[0] = scratchCounters[4];
                                    bullets[childIndex].counter[1] = bulletIndex;
                                    bullets[childIndex].value[0] = j/9.0;
                                    bullets[childIndex].x = -500.0;
                                    bullets[childIndex].y = -500.0;
                                    bullets[childIndex].update = 119;
                                }
                            }
                            scratchCounters[2] = bulletIndex;
                        }
                    }
                    scratchCounters[0] *= -1;
                }
                scratchValues[0] += 0.033;
                if (sceneFrame%300 == 79)
                {
                    enemies[boss].value[0] = player.x;
                    enemies[boss].value[1] = nextSequenceValue(500.0)*0.1+70.0;
                    if (enemies[boss].value[0] < 130.0)
                        enemies[boss].value[0] = 130.0;
                    else if (enemies[boss].value[0] > 254.0)
                        enemies[boss].value[0] = 254.0;
                    enemies[boss].value[0] = enemies[boss].value[0]+(nextSequenceValue(60.0)+(-30.0));
                }
            }
        }
        break;
    case 8:
        nextSequenceValue(0.0);
        if (playerCharacter == 0)
        {
            if (sceneFrame == 1)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 60.0;
                enemies[boss].value[2] = 30.0;
                enemies[boss].value[3] = 30.0;
                bossState.specialStatus = 2;
            }
            else if (sceneFrame == 60)
            {
                bubbles[0].active = 1;
                soundRequests[18] = 1;
                bubbles[0].x = 192.0;
                bubbles[0].y = 224.0;
                bubbles[0].radius = 800.0;
                bubbles[0].targetRadius = 32.0;
                bubbles[0].red = 1.0;
                bubbles[0].green = 0.6;
                bubbles[0].blue = 1.0;
                bubbles[0].update = 146;
                bubbles[0].rangeMarker = 0;
                bubbles[0].counter[0] = 0;
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            if (bubbles[0].targetRadius+1.0 > bubbles[0].radius && markBubblesContainingPlayer() != 0)
            {
                sceneProgress++;
                sceneFrame = 0;
                bubbles[0].counter[0] = 1;
                bubbles[0].radius = bubbles[0].targetRadius;
            }
        }
        else if (playerCharacter == 1)
        {
            if (sceneFrame == 1)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 80.0;
                enemies[boss].value[2] = 30.0;
                enemies[boss].value[3] = 30.0;
                bossState.specialStatus = 2;
            }
            else if (sceneFrame == 60)
            {
                bubbles[0].active = 1;
                soundRequests[18] = 1;
                bubbles[0].x = 192.0;
                bubbles[0].y = 224.0;
                bubbles[0].radius = 800.0;
                bubbles[0].targetRadius = 32.0;
                bubbles[0].red = 1.0;
                bubbles[0].green = 1.0;
                bubbles[0].blue = 1.0;
                bubbles[0].update = 149;
                bubbles[0].rangeMarker = 0;
                bubbles[0].counter[0] = 0;
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            if (bubbles[0].targetRadius+1.0 > bubbles[0].radius && markBubblesContainingPlayer() != 0)
            {
                sceneProgress++;
                sceneFrame = 0;
                bubbles[0].counter[0] = 1;
                bubbles[0].radius = bubbles[0].targetRadius;
            }
        }
        else
        {
            if (sceneFrame == 1)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 40.0;
                enemies[boss].value[1] = 60.0;
                enemies[boss].value[2] = 30.0;
                enemies[boss].value[3] = 30.0;
                bossState.specialStatus = 2;
            }
            else if (sceneFrame == 60)
            {
                scratchValues[1] = 0.0;
                bubbles[0].active = 1;
                soundRequests[18] = 1;
                bubbles[0].x = 344.0;
                bubbles[0].y = 224.0;
                bubbles[0].radius = 800.0;
                bubbles[0].targetRadius = 32.0;
                bubbles[0].red = 1.0;
                bubbles[0].green = 1.0;
                bubbles[0].blue = 1.0;
                bubbles[0].update = 151;
                bubbles[0].rangeMarker = 0;
                bubbles[0].counter[0] = 0;
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            if (bubbles[0].targetRadius+1.0 > bubbles[0].radius && markBubblesContainingPlayer() != 0)
            {
                sceneProgress++;
                sceneFrame = 0;
                bubbles[0].counter[0] = 1;
                bubbles[0].radius = bubbles[0].targetRadius;
            }
        }
        break;
    case 9:
        {
            if (player.bombTimer != 0)
            {
                bossState.specialStatus = 1;
                bossState.specialEnabled = 0;
            }
            else
            {
                bossState.specialStatus = 0;
                bossState.specialEnabled = 1;
            }
            if (playerCharacter == 0)
            {
                if (sceneFrame == 1)
                {
                    strcpy(bossState.phaseDisplayName,"宇宙「バルクブレーン」");
                    beginBossPhase(1,76,sceneMultiplier*25000,134);
                    enemies[boss].unknown40 = 1;
                }
                else if (sceneFrame == 60)
                {
                    createEffect(12,GetColor(200,0,200),enemies[boss].x,enemies[boss].y);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 100)
                {
                    bubbles[0].targetRadius = 180.0;
                    soundRequests[18] = 1;
                    scratchValues[0] = nextSequenceValue(6283.0)*0.001;
                    scratchValues[1] = nextSequenceValue(6283.0)*0.001;
                    scratchValues[2] = nextSequenceValue(6283.0)*0.001;
                    scratchValues[3] = 3.1415926535898;
                    scratchValues[5] = 0.0;
                    scratchValues[6] = 8.0;
                    scratchValues[7] = 0.0;
                    scratchValues[10] = 0.0038;
                    scratchValues[11] = 0.0048;
                    scratchValues[12] = 0.0058;
                }
                else if (sceneFrame == 160)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 224.0;
                    enemies[boss].value[2] = 20.0;
                    enemies[boss].value[3] = 20.0;
                }
                else if (sceneFrame == 220)
                {
                    bubbles[0].update = 147;
                    bubbles[0].value[0] = 0.0;
                    int slot;
                    for (int i=1; i<=9; i++)
                    {
                        for (int j=0; j<=9; j++)
                        {
                            slot = allocateProjectile(9,0,255-i*25,0,i*25,2,255,1,41);
                            if (slot != -1)
                            {
                                spherePoints[i*10+j].x = (float)(cos(j*(3.1415926535898*2.0/10.0))*sin(i*(3.1415926535898/10.0)));
                                spherePoints[i*10+j].y = (float)(sin(j*(3.1415926535898*2.0/10.0))*sin(i*(3.1415926535898/10.0)));
                                spherePoints[i*10+j].z = (float)cos(i*(3.1415926535898/10.0));
                                bullets[slot].x = spherePoints[j].x*scratchValues[5]+bubbles[0].x;
                                bullets[slot].y = spherePoints[j].y*scratchValues[5]+bubbles[0].y;
                                bullets[slot].update = 25;
                                bullets[slot].clearProtection = 1;
                                bullets[i*10+j].counter[9] = slot;
                            }
                        }
                    }
                    for (int i=0; i<=1; i++)
                    {
                        slot = allocateProjectile(1,0,255-i*255,0,i*255,2,255,1,41);
                        if (slot != -1)
                        {
                            spherePoints[i].x = 0.0f;
                            spherePoints[i].y = 0.0f;
                            spherePoints[i].z = (float)cos(i*3.1415926535898);
                            bullets[slot].x = spherePoints[i].x*scratchValues[5]+bubbles[0].x;
                            bullets[slot].y = spherePoints[i].y*scratchValues[5]+bubbles[0].y;
                            bullets[slot].update = 25;
                            bullets[slot].clearProtection = 1;
                            bullets[i].counter[9] = slot;
                        }
                    }
                }
                else if (sceneFrame == 260)
                    enemies[boss].value[1] = 50.0;
                if (sceneFrame >= 220)
                {
                    scratchValues[0] += 0.003;
                    scratchValues[1] += 0.004;
                    scratchValues[2] += 0.005;
                    scratchValues[3] += 0.0152;
                    approachValue(&scratchValues[5],scratchValues[6],150.0);
                    approachValue(&scratchValues[6],180.0,150.0);
                    int slot;
                    for (int i=1; i<=9; i++)
                    {
                        for (int j=0; j<=9; j++)
                        {
                            VectorRotationX(&spherePoints[i*10+j],&spherePoints[i*10+j],sin(scratchValues[0])*0.0025+scratchValues[10]);
                            VectorRotationY(&spherePoints[i*10+j],&spherePoints[i*10+j],sin(scratchValues[1])*0.0025+scratchValues[11]);
                            VectorRotationZ(&spherePoints[i*10+j],&spherePoints[i*10+j],sin(scratchValues[2])*0.0025+scratchValues[12]);
                            slot = bullets[i*10+j].counter[9];
                            bullets[slot].x = spherePoints[i*10+j].x*scratchValues[5]+bubbles[0].x;
                            bullets[slot].y = spherePoints[i*10+j].y*scratchValues[5]+bubbles[0].y;
                            bullets[slot].blendParam = (int)(spherePoints[i*10+j].z*86.5/1.732)+168;
                        }
                    }
                    for (int i=0; i<=1; i++)
                    {
                        VectorRotationX(&spherePoints[i],&spherePoints[i],sin(scratchValues[0])*0.0025+scratchValues[10]);
                        VectorRotationY(&spherePoints[i],&spherePoints[i],sin(scratchValues[1])*0.0025+scratchValues[11]);
                        VectorRotationZ(&spherePoints[i],&spherePoints[i],sin(scratchValues[2])*0.0025+scratchValues[12]);
                        slot = bullets[i].counter[9];
                        bullets[slot].x = spherePoints[i].x*scratchValues[5]+bubbles[0].x;
                        bullets[slot].y = spherePoints[i].y*scratchValues[5]+bubbles[0].y;
                        bullets[slot].blendParam = (int)(spherePoints[i].z*100.0+145.0);
                    }
                }
            }
            else if (playerCharacter == 1)
            {
                if (sceneFrame == 1)
                {
                    strcpy(bossState.phaseDisplayName,"生命「鶏と卵の因果」");
                    beginBossPhase(1,76,sceneMultiplier*19000,135);
                    enemies[boss].unknown40 = 1;
                }
                else if (sceneFrame == 60)
                {
                    createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 100)
                {
                    bubbles[0].targetRadius = 120.0;
                    soundRequests[18] = 1;
                }
                else if (sceneFrame == 160)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 224.0;
                    enemies[boss].value[2] = 20.0;
                    enemies[boss].value[3] = 20.0;
                    createEffect(12,GetColor(255,0,0),enemies[boss].x,enemies[boss].y);
                    scratchValues[0] = nextSequenceValue(6283.0)*0.001;
                    scratchValues[1] = 0.001;
                    scratchValues[2] = 200.0;
                    scratchValues[3] = 0.0;
                    scratchCounters[10] = -1;
                    scratchCounters[11] = 60;
                }
                else if (sceneFrame == 200)
                {
                    int slot;
                    for (int i=0; i<=4; i++)
                    {
                        slot = allocateProjectile(2,1,255,0,0,2,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].value[0] = (i*3.1415926535898*2.0)/5.0;
                            bullets[slot].value[2] = scratchValues[2];
                            bullets[slot].x = cos(scratchValues[0]+bullets[slot].value[0])*bullets[slot].value[2]+bubbles[0].x;
                            bullets[slot].y = sin(scratchValues[0]+bullets[slot].value[0])*bullets[slot].value[2]+bubbles[0].y;
                            bullets[slot].update = 148;
                            bullets[slot].clearProtection = 1;
                            bullets[slot].counter[0] = 0;
                            bullets[slot].counter[1] = 0;
                            scratchCounters[i] = slot;
                        }
                    }
                    slot = allocateProjectile(18,1,255,240,0,0,255,1,41);
                    if (slot != -1)
                    {
                        bullets[slot].x = 192.0;
                        bullets[slot].y = 224.0;
                        bullets[slot].update = 150;
                        bullets[slot].clearProtection = 1;
                    }
                    enemies[boss].value[1] = 60.0;
                }
                if (sceneFrame >=211 && sceneFrame <=270)
                    scratchValues[1] += 0.00023;
                if (sceneFrame >=211)
                {
                    scratchValues[0] = sin(scratchValues[3])*0.006+scratchValues[1]+scratchValues[0];
                    scratchValues[3] += 0.01;
                    scratchCounters[11]--;
                    if (scratchCounters[11] == 0)
                    {
                        scratchCounters[10]++;
                        if (scratchCounters[10] == 5)
                        {
                            for (int i=0; i<=4; i++)
                            {
                                bullets[scratchCounters[i]].counter[0] = 1;
                                bullets[scratchCounters[i]].counter[1] = 1;
                            }
                            scratchCounters[10] = -1;
                            scratchCounters[11] = 90;
                        }
                        else
                        {
                            bullets[scratchCounters[scratchCounters[10]]].counter[0] = 1;
                            if (scratchCounters[10] == 4)
                                scratchCounters[11] = 90;
                            else
                                scratchCounters[11] = 60;
                        }
                    }
                }
            }
            else
            {
                if (sceneFrame == 1)
                {
                    strcpy(bossState.phaseDisplayName,"命題「冷たい方程式」");
                    beginBossPhase(1,90,sceneMultiplier*17000,136);
                    enemies[boss].unknown40 = 1;
                }
                else if (sceneFrame == 60)
                {
                    createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 100)
                {
                    bubbles[0].targetRadius = 160.0;
                    soundRequests[18] = 1;
                    scratchCounters[2] = 50;
                    scratchValues[0] = 0.00001;
                }
                if (sceneFrame >= 150)
                {
                    if (scratchCounters[2] >=1)
                    {
                        scratchCounters[2]--;
                        if (scratchCounters[2] == 40)
                            createEffect(15,GetColor(255,0,255),bubbles[0].x,bubbles[0].y);
                        else if (scratchCounters[2] == 0)
                        {
                            int effect = createEnemyMarker(14,5,99999999,136,bubbles[0].x,bubbles[0].y);
                            int slot = allocateBasicEnemy();
                            if (slot != -1)
                            {
                                enemies[slot].kind = effects[effect].enemyKind;
                                enemies[slot].maxHealth = effects[effect].enemyHealth;
                                enemies[slot].health = enemies[slot].maxHealth;
                                enemies[slot].update = effects[effect].enemyUpdate;
                                enemies[slot].x = effects[effect].x;
                                enemies[slot].y = effects[effect].y;
                                enemies[slot].counter[0] = 60;
                                enemies[slot].counter[1] = enemies[slot].counter[0];
                                enemies[slot].value[0] = 0.2855993321445273;
                                enemies[slot].value[1] = 3.1415926535898/8.0;
                            }
                            if (bubbles[0].x <= 192.0)
                                enemies[boss].value[0] = 344.0;
                            else
                                enemies[boss].value[0] = 40.0;
                        }
                    }
                    else if (bubbles[0].targetRadius > 20.0)
                        bubbles[0].targetRadius -= 0.03;
                }
            }
        }
        break;
    case 10:
        {
            if (sceneFrame == 40)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 80.0;
                enemies[boss].value[2] = 40.0;
                enemies[boss].value[3] = 40.0;
                beginBossPhase(0,40,sceneMultiplier*17000,-10);
                createEffect(12,GetColor(255,0,0),enemies[boss].x,enemies[boss].y);
                scratchCounters[0] = nextSequenceValue(1)*2-1;
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            if (sceneFrame >= 80)
            {
                if (sceneFrame%160 == 80)
                {
                    int leftShotIndex, rightShotIndex, slot;
                    double rotationAngle = nextSequenceValue(6283.0)*0.001;
                    int leftController = allocateProjectile(18,1,255,0,0,2,255,1,41);
                    if (leftController != -1)
                    {
                        bullets[leftController].x = enemies[boss].x;
                        bullets[leftController].y = enemies[boss].y;
                        bullets[leftController].update = 117;
                        bullets[leftController].angle = rotationAngle;
                        bullets[leftController].moveY = 1.6;
                        bullets[leftController].value[0] = 20.0;
                        bullets[leftController].value[1] = scratchCounters[0]*0.05;
                        bullets[leftController].value[9] = 528.0;
                        bullets[leftController].clearProtection = 1;
                    }
                    int rightController = allocateProjectile(18,1,255,0,0,2,255,1,41);
                    if (rightController != -1)
                    {
                        bullets[rightController].x = enemies[boss].x;
                        bullets[rightController].y = enemies[boss].y;
                        bullets[rightController].update = 117;
                        bullets[rightController].angle = rotationAngle;
                        bullets[rightController].moveY = 1.6;
                        bullets[rightController].value[0] = 364.0;
                        bullets[rightController].value[1] = scratchCounters[0]*0.05;
                        bullets[rightController].value[9] = 528.0;
                        bullets[rightController].clearProtection = 1;
                    }
                    for (int i=0; i<=15; i++)
                    {
                        leftShotIndex = allocateProjectile(1,2,255,0,0,0,255,1,41);
                        if (leftShotIndex != -1)
                        {
                            bullets[leftShotIndex].counter[0] = leftController;
                            bullets[leftShotIndex].counter[1] = i;
                            bullets[leftShotIndex].value[0] = bullets[leftShotIndex].counter[1]*(3.1415926535898/8.0);
                            bullets[leftShotIndex].value[1] = 50.0;
                            bullets[leftShotIndex].angle = bullets[bullets[leftShotIndex].counter[0]].angle+bullets[leftShotIndex].value[0];
                            bullets[leftShotIndex].x = bullets[bullets[leftShotIndex].counter[0]].x+cos(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                            bullets[leftShotIndex].y = bullets[bullets[leftShotIndex].counter[0]].y+sin(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                            bullets[leftShotIndex].update = 118;
                            bullets[leftShotIndex].clearProtection = 1;
                        }
                        rightShotIndex = allocateProjectile(1,2,255,0,0,0,255,1,41);
                        if (rightShotIndex != -1)
                        {
                            bullets[rightShotIndex].counter[0] = rightController;
                            bullets[rightShotIndex].counter[1] = i;
                            bullets[rightShotIndex].value[0] = bullets[rightShotIndex].counter[1]*(3.1415926535898/8.0);
                            bullets[rightShotIndex].value[1] = 50.0;
                            bullets[rightShotIndex].angle = bullets[bullets[rightShotIndex].counter[0]].angle+bullets[rightShotIndex].value[0];
                            bullets[rightShotIndex].x = bullets[bullets[rightShotIndex].counter[0]].x+cos(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                            bullets[rightShotIndex].y = bullets[bullets[rightShotIndex].counter[0]].y+sin(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                            bullets[rightShotIndex].update = 118;
                            bullets[rightShotIndex].clearProtection = 1;
                        }
                        if (i >=6 && i <=10)
                        {
                            for (int j=1; j<7; j++)
                            {
                                slot = allocateProjectile(0,3,255,0,0,0,255,1,41);
                                if (slot != -1)
                                {
                                    bullets[slot].counter[0] = leftShotIndex;
                                    bullets[slot].counter[1] = rightShotIndex;
                                    bullets[slot].value[0] = j/7.0;
                                    bullets[slot].x = -500.0;
                                    bullets[slot].y = -500.0;
                                    bullets[slot].update = 119;
                                }
                            }
                        }
                    }
                    scratchCounters[0] *= -1;
                }
                if (sceneFrame%300 == 79)
                {
                    enemies[boss].value[0] = player.x;
                    enemies[boss].value[1] = nextSequenceValue(500.0)*0.1+70.0;
                    if (enemies[boss].value[0] < 130.0)
                        enemies[boss].value[0] = 130.0;
                    else if (enemies[boss].value[0] > 254.0)
                        enemies[boss].value[0] = 254.0;
                    enemies[boss].value[0] = enemies[boss].value[0]+(nextSequenceValue(60.0)+(-30.0));
                }
            }
        }
        break;
    case 11:
        {
            if (player.bombTimer != 0)
            {
                bossState.specialStatus = 1;
                bossState.specialEnabled = 0;
            }
            else
            {
                bossState.specialStatus = 0;
                bossState.specialEnabled = 1;
            }
            if (playerCharacter == 0)
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 120.0;
                    enemies[boss].value[2] = 30.0;
                    enemies[boss].value[3] = 30.0;
                }
                else if (sceneFrame == 80)
                {
                    createEffect(12,GetColor(0,0,255),enemies[boss].x,enemies[boss].y);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 110)
                {
                    createEffect(12,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
                    scratchCounters[3] = nextSequenceValue(1);
                    scratchValues[0] = -3.1415926535898/2.0;
                }
                else if (sceneFrame == 150)
                {
                    strcpy(bossState.phaseDisplayName,"迷路「パラレルラビリンス」");
                    beginBossPhase(1,90,sceneMultiplier*24000,137);
                    enemies[boss].value[0] = -230.0;
                    enemies[boss].value[1] = 0.0;
                    enemies[boss].value[2] = 60.0;
                    enemies[boss].value[3] = 30.0;
                }
                else if (sceneFrame >= 280)
                {
                    if (sceneFrame == 900)
                    {
                        enemies[boss].value[0] = 212.0;
                        enemies[boss].value[1] = 90.0;
                        enemies[boss].value[2] = 100.0;
                        enemies[boss].value[3] = 30.0;
                    }
                    else if (sceneFrame == 1160)
                    {
                        createEffect(12,GetColor(255,0,0),enemies[boss].x,enemies[boss].y);
                        enemies[boss].value[0] = 192.0;
                        enemies[boss].unknown44 = 3;
                        enemies[boss].unknown48 = 0;
                        enemies[boss].unknown52 = 0;
                    }
                    else if (sceneFrame >= 1200 && sceneFrame%6 == 0)
                    {
                        createProjectileSpread(12,2,255,0,0,0,255,enemies[boss].x,enemies[boss].y-50.0,2,3.1415926535898,1.5,scratchValues[0],1,0,1,41);
                        createProjectileSpread(12,2,255,0,0,0,255,enemies[boss].x,enemies[boss].y-50.0,2,3.1415926535898,1.7,-scratchValues[0]*1.3,1,0,1,41);
                        scratchValues[0] += 0.18;
                    }
                    if (sceneFrame%240 == 40)
                    {
                        int slot;
                        double spreadOffset = nextSequenceValue(800.0)*0.01;
                        double sideSpeed = nextSequenceValue(400.0)*0.001+1.2;
                        int below = nextSequenceValue(24);
                        int above = nextSequenceValue(24);
                        for (int i=0; i<=24; i++)
                        {
                            slot = allocateProjectile(21,1,0,0,255,0,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].x = 0.0-spreadOffset+i*16;
                                bullets[slot].y = -8.0;
                                bullets[slot].moveX = sideSpeed;
                                bullets[slot].moveY = 0.4;
                                bullets[slot].update = 152;
                                bullets[slot].clearProtection = 1;
                                bullets[slot].counter[0] = 0;
                            }
                            if (i == below)
                            {
                                for (int j=1; j<=2; j++)
                                {
                                    slot = allocateProjectile(21,1,0,0,255,0,255,1,41);
                                    if (slot != -1)
                                    {
                                        bullets[slot].x = 0.0-spreadOffset+i*16;
                                        bullets[slot].y = j*16-8;
                                        bullets[slot].moveX = sideSpeed;
                                        bullets[slot].moveY = 0.4;
                                        bullets[slot].update = 152;
                                        bullets[slot].clearProtection = 1;
                                        bullets[slot].counter[0] = 0;
                                    }
                                }
                            }
                            if (i == above)
                            {
                                for (int j=1; j<=2; j++)
                                {
                                    slot = allocateProjectile(21,1,0,0,255,0,255,1,41);
                                    if (slot != -1)
                                    {
                                        bullets[slot].x = 0.0-spreadOffset+i*16;
                                        bullets[slot].y = -8-j*16;
                                        bullets[slot].moveX = sideSpeed;
                                        bullets[slot].moveY = 0.4;
                                        bullets[slot].update = 152;
                                        bullets[slot].clearProtection = 1;
                                        bullets[slot].counter[0] = 0;
                                    }
                                }
                            }
                        }
                    }
                    else if (sceneFrame%240 == 160)
                    {
                        int slot;
                        double spreadOffset = nextSequenceValue(800.0)*0.01;
                        double sideSpeed = nextSequenceValue(400.0)*0.001+1.2;
                        int below = nextSequenceValue(24);
                        int above = nextSequenceValue(24);
                        for (int i=0; i<=24; i++)
                        {
                            slot = allocateProjectile(21,1,0,255,0,0,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].x = 384.0+spreadOffset-i*16;
                                bullets[slot].y = -8.0;
                                bullets[slot].moveX = -sideSpeed;
                                bullets[slot].moveY = 0.4;
                                bullets[slot].update = 153;
                                bullets[slot].clearProtection = 1;
                                bullets[slot].counter[0] = 1;
                            }
                            if (i == below)
                            {
                                for (int j=1; j<=2; j++)
                                {
                                    slot = allocateProjectile(21,1,0,255,0,0,255,1,41);
                                    if (slot != -1)
                                    {
                                        bullets[slot].x = 384.0+spreadOffset-i*16;
                                        bullets[slot].y = j*16-8;
                                        bullets[slot].moveX = -sideSpeed;
                                        bullets[slot].moveY = 0.4;
                                        bullets[slot].update = 153;
                                        bullets[slot].clearProtection = 1;
                                        bullets[slot].counter[0] = 1;
                                    }
                                }
                            }
                            if (i == above)
                            {
                                for (int j=1; j<=2; j++)
                                {
                                    slot = allocateProjectile(21,1,0,255,0,0,255,1,41);
                                    if (slot != -1)
                                    {
                                        bullets[slot].x = 384.0+spreadOffset-i*16;
                                        bullets[slot].y = -8-j*16;
                                        bullets[slot].moveX = -sideSpeed;
                                        bullets[slot].moveY = 0.4;
                                        bullets[slot].update = 153;
                                        bullets[slot].clearProtection = 1;
                                        bullets[slot].counter[0] = 1;
                                    }
                                }
                            }
                        }
                    }
                    if (sceneFrame%100 == 0)
                    {
                        scratchCounters[3] = 1-scratchCounters[3];
                        soundRequests[44] = 1;
                    }
                }
            }
            else if (playerCharacter == 1)
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 120.0;
                    enemies[boss].value[2] = 30.0;
                    enemies[boss].value[3] = 30.0;
                }
                else if (sceneFrame == 100)
                {
                    createEffect(12,GetColor(255,255,255),enemies[boss].x,enemies[boss].y);
                    scratchCounters[0] = 0;
                    scratchCounters[1] = 0;
                    scratchCounters[2] = 0;
                    bullets[1000].value[9] = -48.0;
                    int bulletIndex;
                    for (int i=0; i<=7; i++)
                    {
                        for (int j=0; j<=11; j++)
                        {
                            bulletIndex = j*10+200+i;
                            bullets[bulletIndex].active = 1;
                            bullets[bulletIndex].count = 0;
                            bullets[bulletIndex].lifecycleCount = 0;
                            bullets[bulletIndex].unknown20 = 0;
                            bullets[bulletIndex].kind = 28;
                            bullets[bulletIndex].blendMode = 0;
                            bullets[bulletIndex].blendParam = 255;
                            bullets[bulletIndex].clearProtection = 1;
                            bullets[bulletIndex].unknown60 = 1;
                            bullets[bulletIndex].unknown112 = 1.0;
                            bullets[bulletIndex].unknown56 = bulletIndex;
                            setBulletColor(bulletIndex,254,254,254);
                            bullets[bulletIndex].counter[9] = 0;
                            bullets[bulletIndex].counter[0] = i;
                            bullets[bulletIndex].counter[1] = j;
                            bullets[bulletIndex].x = bullets[bulletIndex].counter[0]*48-2976;
                            bullets[bulletIndex].y = bullets[1000].value[9]+24.0+bullets[bulletIndex].counter[1]*48;
                            bullets[bulletIndex].update = 155;
                            bulletIndex = j*10+i;
                            bullets[bulletIndex].active = 1;
                            bullets[bulletIndex].count = 0;
                            bullets[bulletIndex].lifecycleCount = 0;
                            bullets[bulletIndex].unknown20 = 0;
                            bullets[bulletIndex].kind = 27;
                            bullets[bulletIndex].blendMode = 0;
                            bullets[bulletIndex].blendParam = 255;
                            bullets[bulletIndex].clearProtection = 1;
                            bullets[bulletIndex].unknown60 = 0;
                            bullets[bulletIndex].unknown112 = 1.0;
                            bullets[bulletIndex].unknown56 = bulletIndex;
                            setBulletColor(bulletIndex,0,0,0);
                            bullets[bulletIndex].counter[9] = 0;
                            bullets[bulletIndex].counter[0] = i;
                            bullets[bulletIndex].counter[1] = j;
                            bullets[bulletIndex].x = bullets[bulletIndex].counter[0]*48-2976;
                            bullets[bulletIndex].y = bullets[1000].value[9]+24.0+bullets[bulletIndex].counter[1]*48;
                            bullets[bulletIndex].update = 154;
                        }
                    }
                }
                else if (sceneFrame == 240)
                {
                    strcpy(bossState.phaseDisplayName,"反転「リバーシブルユニバース」");
                    beginBossPhase(1,90,sceneMultiplier*24000,138);
                    enemies[boss].value[0] = 614.0;
                    enemies[boss].value[1] = 0.0;
                    enemies[boss].value[2] = 60.0;
                    enemies[boss].value[3] = 30.0;
                }
                if (sceneFrame >= 140)
                {
                    if (sceneFrame >= 320)
                    {
                        if (sceneFrame == 700)
                        {
                            enemies[boss].value[0] = 172.0;
                            enemies[boss].value[1] = 72.0;
                            enemies[boss].value[2] = 100.0;
                            enemies[boss].value[3] = 30.0;
                        }
                        else if (sceneFrame == 960)
                        {
                            createEffect(12,GetColor(0,0,255),enemies[boss].x,enemies[boss].y);
                            enemies[boss].value[0] = 192.0;
                            enemies[boss].unknown44 = 3;
                            enemies[boss].unknown48 = 0;
                            enemies[boss].unknown52 = 0;
                        }
                        else if (sceneFrame >= 1000 && sceneFrame%60 == 0)
                        {
                            for (int i=0; i<=1; i++)
                            {
                                createProjectileSpread(12,2,0,0,255,0,255,enemies[boss].x,enemies[boss].y+20.0,9,3.1415926535898*2.0/9.0,i*0.4+1.2,3.1415926535898,0,0,1,41);
                                createProjectileSpread(12,2,0,0,255,0,255,enemies[boss].x,enemies[boss].y+20.0,9,3.1415926535898*2.0/9.0,i*0.4+2.4,0.0,0,0,1,41);
                            }
                        }
                        bullets[1000].value[9] += 0.8;
                        if (bullets[1000].value[9] >= 0.0)
                        {
                            bullets[1000].value[9] -= 48.0;
                            for (int i=0; i<=7; i++)
                            {
                                for (int j=11; j>=1; j--)
                                    bullets[j*10+i].counter[9] = bullets[(j-1)*10+i].counter[9];
                                bullets[i].counter[9] = 0;
                            }
                            scratchCounters[2]++;
                            if (scratchCounters[2]%6 <=2)
                            {
                                int slot;
                                if (scratchCounters[2]%6 <=1)
                                {
                                    for (int i=0; i<=2; i++)
                                    {
                                        do { slot = nextSequenceValue(7); } while (bullets[slot].counter[9] != 0);
                                        bullets[slot].counter[9] = 1;
                                    }
                                }
                                for (int i=0; i<=2; i++)
                                {
                                    do { slot = nextSequenceValue(7); } while (bullets[slot].counter[9] != 0);
                                    bullets[slot].counter[9] = -1;
                                }
                            }
                            else if (scratchCounters[2]%6 == 4)
                            {
                                for (int i=0; i<=7; i++)
                                    bullets[i].counter[9] = -1;
                            }
                            else if (scratchCounters[2]%6 == 5)
                            {
                                int slot;
                                for (int i=0; i<=2; i++)
                                {
                                    do { slot = nextSequenceValue(7); } while (bullets[slot].counter[9] != 0);
                                    bullets[slot].counter[9] = 1;
                                }
                                for (int i=0; i<=2; i++)
                                {
                                    do { slot = nextSequenceValue(7); } while (bullets[slot].counter[9] != 0);
                                    bullets[slot].counter[9] = -1;
                                }
                            }
                        }
                        if (sceneFrame%180 == 0)
                            createEffect(13,GetColor(255,255,255),player.x,player.y);
                        if (sceneFrame%180 == 40)
                        {
                            int column = (int)(player.x/48.0);
                            if (column < 0)
                                column = 0;
                            if (column > 7)
                                column = 7;
                            int row = (int)((player.y-bullets[1000].value[9])/48.0);
                            if (row < 0)
                                row = 0;
                            if (row > 11)
                                row = 11;
                            turnAdjacentBoardCells(column,row);
                            soundRequests[44] = 1;
                        }
                    }
                    for (int i=1; i<=8; i++)
                        DrawLine(i*48+32,16,i*48+32,scratchCounters[0]+16,0xffffff,1);
                    for (int i=1; i<=10; i++)
                        DrawLine(32,(int)(16.0+bullets[1000].value[9]+0.0+i*48),scratchCounters[1]+32,(int)(16.0+bullets[1000].value[9]+0.0+i*48),0xffffff,1);
                    if (scratchCounters[0] <=448)
                        scratchCounters[0] += 4;
                    if (scratchCounters[1] <=384)
                        scratchCounters[1] += 4;
                }
            }
            else
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 120.0;
                    enemies[boss].value[2] = 30.0;
                    enemies[boss].value[3] = 30.0;
                }
                else if (sceneFrame == 80)
                {
                    strcpy(bossState.phaseDisplayName,"重層「グラヴィティレイヤー」");
                    beginBossPhase(1,90,sceneMultiplier*20000,139);
                }
                else if (sceneFrame == 180)
                {
                    createEffect(12,GetColor(0,0,255),enemies[boss].x,enemies[boss].y);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 220)
                {
                    scratchValues[0] = atan2(player.y-enemies[boss].y,player.x-enemies[boss].x);
                    scratchValues[1] = 1.6;
                    scratchValues[2] = 3.9415926535898;
                    scratchValues[3] = 296.0;
                    scratchCounters[0] = -1;
                    int slot = allocateProjectile(11,1,0,0,255,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 72.8;
                        bullets[slot].value[1] = 0.54;
                        bullets[slot].value[2] = -3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,0,0,255,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 72.8;
                        bullets[slot].value[1] = -0.54;
                        bullets[slot].value[2] = -3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,0,0,255,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 80.60000000000001;
                        bullets[slot].value[1] = 0.315;
                        bullets[slot].value[2] = -3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,0,0,255,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 80.60000000000001;
                        bullets[slot].value[1] = -0.315;
                        bullets[slot].value[2] = -3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,0,0,255,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 91.0;
                        bullets[slot].value[1] = 0.14;
                        bullets[slot].value[2] = -3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,0,0,255,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 91.0;
                        bullets[slot].value[1] = -0.14;
                        bullets[slot].value[2] = -3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    for (int i=1; i<=4; i++)
                    {
                        slot = allocateProjectile(11,1,0,0,255,0,255,0,41);
                        if (slot != -1)
                        {
                            bullets[slot].value[0] = i*26;
                            bullets[slot].value[1] = 0.0;
                            bullets[slot].value[2] = -3.1415926535898*2.0/3.0;
                            bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                            bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                            bullets[slot].update = 156;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                }
                else if (sceneFrame == 230)
                    createEffect(12,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
                else if (sceneFrame == 270)
                {
                    int slot = allocateProjectile(11,1,0,255,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 72.8;
                        bullets[slot].value[1] = 0.54;
                        bullets[slot].value[2] = 0.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,0,255,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 72.8;
                        bullets[slot].value[1] = -0.54;
                        bullets[slot].value[2] = 0.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,0,255,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 80.60000000000001;
                        bullets[slot].value[1] = 0.315;
                        bullets[slot].value[2] = 0.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,0,255,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 80.60000000000001;
                        bullets[slot].value[1] = -0.315;
                        bullets[slot].value[2] = 0.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,0,255,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 91.0;
                        bullets[slot].value[1] = 0.14;
                        bullets[slot].value[2] = 0.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,0,255,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 91.0;
                        bullets[slot].value[1] = -0.14;
                        bullets[slot].value[2] = 0.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    for (int i=1; i<=4; i++)
                    {
                        slot = allocateProjectile(11,1,0,255,0,0,255,0,41);
                        if (slot != -1)
                        {
                            bullets[slot].value[0] = i*26;
                            bullets[slot].value[1] = 0.0;
                            bullets[slot].value[2] = 0.0;
                            bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                            bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                            bullets[slot].update = 156;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                }
                else if (sceneFrame == 280)
                    createEffect(12,GetColor(255,0,0),enemies[boss].x,enemies[boss].y);
                else if (sceneFrame == 320)
                {
                    int slot = allocateProjectile(11,1,255,0,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 72.8;
                        bullets[slot].value[1] = 0.54;
                        bullets[slot].value[2] = 3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,255,0,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 72.8;
                        bullets[slot].value[1] = -0.54;
                        bullets[slot].value[2] = 3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,255,0,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 80.60000000000001;
                        bullets[slot].value[1] = 0.315;
                        bullets[slot].value[2] = 3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,255,0,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 80.60000000000001;
                        bullets[slot].value[1] = -0.315;
                        bullets[slot].value[2] = 3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,255,0,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 91.0;
                        bullets[slot].value[1] = 0.14;
                        bullets[slot].value[2] = 3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    slot = allocateProjectile(11,1,255,0,0,0,255,0,41);
                    if (slot != -1)
                    {
                        bullets[slot].value[0] = 91.0;
                        bullets[slot].value[1] = -0.14;
                        bullets[slot].value[2] = 3.1415926535898*2.0/3.0;
                        bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                        bullets[slot].update = 156;
                        bullets[slot].clearProtection = 1;
                    }
                    for (int i=1; i<=4; i++)
                    {
                        slot = allocateProjectile(11,1,255,0,0,0,255,0,41);
                        if (slot != -1)
                        {
                            bullets[slot].value[0] = i*26;
                            bullets[slot].value[1] = 0.0;
                            bullets[slot].value[2] = 3.1415926535898*2.0/3.0;
                            bullets[slot].x = enemies[boss].x+cos(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                            bullets[slot].y = enemies[boss].y+sin(scratchValues[0]+bullets[slot].value[2]+bullets[slot].value[1])*bullets[slot].value[0];
                            bullets[slot].update = 156;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                }
                else if (sceneFrame >= 340)
                {
                    if (sceneFrame%2 == 0)
                    {
                        scratchValues[2] += 0.08;
                        double cx = cos(scratchValues[2])*scratchValues[3]+192.0;
                        double cy = sin(scratchValues[2])*scratchValues[3]+224.0;
                        if (cx < 0.0)
                            cx = 0.0;
                        else if (cx > 384.0)
                            cx = 384.0;
                        if (cy < 0.0)
                            cy = 0.0;
                        else if (cy > 448.0)
                            cy = 448.0;
                        scratchCounters[0]++;
                        int slot;
                        if (scratchCounters[0] <=3)
                        {
                            slot = allocateProjectile(0,3,0,0,128,0,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].x = cx;
                                bullets[slot].y = cy;
                                bullets[slot].value[0] = -3.1415926535898*2.0/3.0;
                                bullets[slot].update = 157;
                            }
                        }
                        else if (scratchCounters[0] >= 4 && scratchCounters[0] <= 7)
                        {
                            slot = allocateProjectile(0,3,0,128,0,0,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].x = cx;
                                bullets[slot].y = cy;
                                bullets[slot].value[0] = 0.0;
                                bullets[slot].update = 157;
                            }
                        }
                        else
                        {
                            if (scratchCounters[0] == 11)
                                scratchCounters[0] = -1;
                            slot = allocateProjectile(0,3,128,0,0,0,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].x = cx;
                                bullets[slot].y = cy;
                                bullets[slot].value[0] = 3.1415926535898*2.0/3.0;
                                bullets[slot].update = 157;
                            }
                        }
                    }
                }
                if (sceneFrame >= 220)
                    scratchValues[0] = atan2(player.y-enemies[boss].y,player.x-enemies[boss].x);
                if (sceneFrame >= 600 && sceneFrame%400 == 200)
                {
                    enemies[boss].value[0] = nextSequenceValue(100.0)+142.0;
                    enemies[boss].value[1] = enemies[boss].y > 224.0 ? nextSequenceValue(40.0)+60.0 : 388.0-nextSequenceValue(40.0);
                    enemies[boss].value[2] = 170.0;
                    enemies[boss].value[3] = 170.0;
                }
            }
        }
        break;
    case 12:
        {
            if (sceneFrame == 40)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 80.0;
                enemies[boss].value[2] = 40.0;
                enemies[boss].value[3] = 40.0;
                beginBossPhase(0,60,sceneMultiplier*12000,-10);
                scratchCounters[0] = nextSequenceValue(1)*2-1;
                scratchValues[0] = nextSequenceValue(6283.0)*0.001;
                createEffect(10,GetColor(255,0,255),scratchCounters[0]*90+192,20.0);
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            if (sceneFrame >= 80)
            {
                if (sceneFrame%150 == 80)
                {
                    int bulletIndex;
                    int parent = allocateProjectile(26,1,255,0,255,2,255,0,41);
                    if (parent != -1)
                    {
                        bullets[parent].x = scratchCounters[0]*90+192;
                        bullets[parent].y = -150.0;
                        bullets[parent].update = 121;
                        bullets[parent].angle = scratchCounters[0]*scratchValues[0]+3.1415926535898/16.0;
                        bullets[parent].moveY = 1.2;
                        bullets[parent].counter[0] = scratchCounters[0];
                        bullets[parent].value[9] = 598.0;
                        bullets[parent].clearProtection = 1;
                    }
                    for (int i=0; i<=7; i++)
                    {
                        for (int j=0; j<=2; j++)
                        {
                            bulletIndex = allocateProjectile(1,2,255,0,255,0,255,0,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].counter[0] = parent;
                                bullets[bulletIndex].counter[1] = i;
                                bullets[bulletIndex].value[0] = bullets[bulletIndex].counter[1]*(3.1415926535898/4.0)+3.1415926535898/2.0;
                                bullets[bulletIndex].value[1] = j*20.0+90.0;
                                bullets[bulletIndex].angle = bullets[bullets[bulletIndex].counter[0]].angle+bullets[bulletIndex].value[0];
                                bullets[bulletIndex].x = bullets[bullets[bulletIndex].counter[0]].x+cos(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                                bullets[bulletIndex].y = bullets[bullets[bulletIndex].counter[0]].y+sin(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                                bullets[bulletIndex].update = 118;
                                bullets[bulletIndex].clearProtection = 1;
                            }
                        }
                    }
                    scratchCounters[0] *= -1;
                }
                scratchValues[0] += 0.021;
                if (sceneFrame%300 == 79)
                {
                    enemies[boss].value[0] = player.x;
                    enemies[boss].value[1] = nextSequenceValue(100.0)*0.1+70.0;
                    if (enemies[boss].value[0] < 130.0)
                        enemies[boss].value[0] = 130.0;
                    else if (enemies[boss].value[0] > 254.0)
                        enemies[boss].value[0] = 254.0;
                    enemies[boss].value[0] = enemies[boss].value[0]+(nextSequenceValue(60.0)+(-30.0));
                }
            }
        }
        break;
    case 13:
        nextSequenceValue(0.0);
        if (playerCharacter == 0)
        {
            if (sceneFrame == 1)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 76.0;
                enemies[boss].value[2] = 30.0;
                enemies[boss].value[3] = 30.0;
                bossState.specialStatus = 2;
            }
            else if (sceneFrame == 60)
            {
                bubbles[1].active = 1;
                soundRequests[18] = 1;
                bubbles[1].value[0] = 3.1415926535898*2.0/5.0;
                bubbles[1].value[1] = 280.0;
                bubbles[1].value[2] = 0.0062;
                bubbles[1].value[3] = 0.0;
                bubbles[1].x = cos(bubbles[1].value[0])*bubbles[1].value[1]+192.0;
                bubbles[1].y = sin(bubbles[1].value[0])*bubbles[1].value[1]+90.0;
                bubbles[1].radius = 800.0;
                bubbles[1].targetRadius = 80.0;
                bubbles[1].red = 0.9;
                bubbles[1].green = 0.2;
                bubbles[1].blue = 0.7;
                bubbles[1].update = 158;
                bubbles[1].rangeMarker = 0;
                bubbles[1].counter[0] = 0;
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            if (bubbles[1].targetRadius+1.0 > bubbles[1].radius && markBubblesContainingPlayer() != 0)
            {
                sceneProgress++;
                sceneFrame = 0;
                bubbles[0].radius = bubbles[0].targetRadius;
            }
        }
        else if (playerCharacter == 1)
        {
            if (sceneFrame == 1)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 224.0;
                enemies[boss].value[2] = 30.0;
                enemies[boss].value[3] = 30.0;
                bossState.specialStatus = 2;
            }
            else if (sceneFrame >= 60 && sceneFrame <= 210 && sceneFrame%10 == 0)
            {
                int i = sceneFrame/10-6;
                double angle = i*(3.1415926535898/8.0)+3.1415926535898/2.0;
                bubbles[i].active = 1;
                soundRequests[18] = 1;
                bubbles[i].x = cos(angle)*150.0+192.0;
                bubbles[i].y = sin(angle)*150.0+224.0;
                bubbles[i].radius = 800.0;
                bubbles[i].targetRadius = 20.0;
                bubbles[i].red = 0.5;
                bubbles[i].green = 0.5;
                bubbles[i].blue = 0.5;
                bubbles[i].update = 163;
                bubbles[i].rangeMarker = 0;
                bubbles[i].counter[0] = 0;
                bubbles[i].counter[1] = 0;
                if (sceneFrame == 60)
                {
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
            }
            if (sceneFrame >= 210)
            {
                if (bubbles[15].targetRadius+1.0 > bubbles[15].radius && markBubblesContainingPlayer() != 0)
                {
                    sceneProgress++;
                    sceneFrame = 0;
                    for (int i=0; i<=15; i++)
                    {
                        bubbles[i].counter[0] = 1;
                        bubbles[i].radius = bubbles[i].targetRadius;
                    }
                }
            }
        }
        else
        {
            if (sceneFrame == 1)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 224.0;
                enemies[boss].value[2] = 30.0;
                enemies[boss].value[3] = 30.0;
                bossState.specialStatus = 2;
            }
            else if (sceneFrame >= 60 && sceneFrame <= 198 && sceneFrame%6 == 0)
            {
                int i = sceneFrame/6-10;
                double angle = i*(3.1415926535898/12.0)-3.1415926535898/6.0;
                bubbles[i].active = 1;
                soundRequests[18] = 1;
                bubbles[i].value[0] = angle;
                bubbles[i].value[1] = 65.0;
                bubbles[i].value[2] = bubbles[i].value[0];
                bubbles[i].value[3] = bubbles[i].value[1];
                bubbles[i].value[4] = 100.0;
                bubbles[i].value[5] = 100.0;
                bubbles[i].x = cos(bubbles[i].value[0])*bubbles[i].value[1]+192.0;
                bubbles[i].y = sin(bubbles[i].value[0])*bubbles[i].value[1]+224.0;
                bubbles[i].radius = 800.0;
                bubbles[i].targetRadius = 30.0;
                if (i <=3)
                {
                    bubbles[i].red = 1.0;
                    bubbles[i].green = i*0.25;
                    bubbles[i].blue = 0.0;
                }
                else if (i <=7)
                {
                    bubbles[i].red = 1.0-(i-4)*0.25;
                    bubbles[i].green = 1.0;
                    bubbles[i].blue = 0.0;
                }
                else if (i <=11)
                {
                    bubbles[i].red = 0.0;
                    bubbles[i].green = 1.0;
                    bubbles[i].blue = (i-8)*0.25;
                }
                else if (i <=15)
                {
                    bubbles[i].red = 0.0;
                    bubbles[i].green = 1.0-(i-12)*0.25;
                    bubbles[i].blue = 1.0;
                }
                else if (i <=19)
                {
                    bubbles[i].red = (i-16)*0.25;
                    bubbles[i].green = 0.0;
                    bubbles[i].blue = 1.0;
                }
                else
                {
                    bubbles[i].red = 1.0;
                    bubbles[i].green = 0.0;
                    bubbles[i].blue = 1.0-(i-20)*0.25;
                }
                bubbles[i].update = 166;
                bubbles[i].rangeMarker = 0;
                bubbles[i].counter[0] = 0;
                if (sceneFrame == 60)
                {
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
            }
            if (sceneFrame >= 198)
            {
                if (bubbles[23].targetRadius+1.0 > bubbles[23].radius && markBubblesContainingPlayer() != 0)
                {
                    sceneProgress++;
                    sceneFrame = 0;
                    for (int i=0; i<=23; i++)
                    {
                        bubbles[i].counter[0] = 1;
                        bubbles[i].radius = bubbles[i].targetRadius;
                    }
                }
            }
        }
        break;
    case 14:
        {
            if (player.bombTimer != 0)
            {
                bossState.specialStatus = 1;
                bossState.specialEnabled = 0;
            }
            else
            {
                bossState.specialStatus = 0;
                bossState.specialEnabled = 1;
            }
            if (playerCharacter == 0)
            {
                if (sceneFrame == 1)
                {
                    strcpy(bossState.phaseDisplayName,"八百比流特別演出「宙の舞」");
                    beginBossPhase(1,70,20000,140);
                    scratchValues[0] = nextSequenceValue(6283.0)*0.001;
                }
                else if (sceneFrame == 120)
                {
                    for (int i=0; i<=4; i++)
                    {
                        if (i == 1)
                            continue;
                        bubbles[i].active = 1;
                        bubbles[i].value[0] = i*(3.1415926535898*2.0/5.0);
                        bubbles[i].value[1] = 280.0;
                        bubbles[i].value[2] = 0.0062;
                        bubbles[i].value[3] = 0.0;
                        bubbles[i].x = cos(bubbles[i].value[0])*bubbles[i].value[1]+192.0;
                        bubbles[i].y = sin(bubbles[i].value[0])*bubbles[i].value[1]+90.0;
                        bubbles[i].radius = 0.0;
                        bubbles[i].targetRadius = 80.0;
                        bubbles[i].red = 0.9;
                        bubbles[i].green = 0.2;
                        bubbles[i].blue = 0.7;
                        bubbles[i].update = 158;
                        bubbles[i].rangeMarker = 0;
                        bubbles[i].counter[0] = 0;
                    }
                    for (int i=10; i<=14; i++)
                    {
                        bubbles[i].active = 1;
                        bubbles[i].value[0] = i*(3.1415926535898*2.0/5.0);
                        bubbles[i].value[1] = 145.0;
                        bubbles[i].value[2] = -0.0048;
                        bubbles[i].value[3] = 0.0;
                        bubbles[i].x = cos(bubbles[i].value[0])*bubbles[i].value[1]+192.0;
                        bubbles[i].y = sin(bubbles[i].value[0])*bubbles[i].value[1]+90.0;
                        bubbles[i].radius = 0.0;
                        bubbles[i].targetRadius = 80.0;
                        bubbles[i].red = 0.9;
                        bubbles[i].green = 0.2;
                        bubbles[i].blue = 0.7;
                        bubbles[i].update = 158;
                        bubbles[i].rangeMarker = 0;
                        bubbles[i].counter[0] = 0;
                    }
                    soundRequests[18] = 1;
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 240)
                {
                    createEffect(12,GetColor(240,0,200),enemies[boss].x,enemies[boss].y);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 280)
                {
                    for (int i=0; i<=4; i++)
                    {
                        bubbles[i].counter[0] = 1;
                        bubbles[i].radius = bubbles[i].targetRadius;
                        bubbles[i+10].counter[0] = 1;
                        bubbles[i+10].radius = bubbles[i+10].targetRadius;
                    }
                }
                else if (sceneFrame == 540)
                {
                    createEffect(12,GetColor(200,0,240),enemies[boss].x,enemies[boss].y);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                if (sceneFrame >= 580 && sceneFrame%20 == 0)
                {
                    int slot;
                    for (int i=0; i<=11; i++)
                    {
                        slot = allocateProjectile(0,0,200,0,240,0,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].value[0] = i*(3.1415926535898/6.0)+scratchValues[0];
                            bullets[slot].value[1] = 40.0;
                            bullets[slot].x = enemies[boss].x+cos(bullets[slot].value[0])*bullets[slot].value[1];
                            bullets[slot].y = enemies[boss].y+sin(bullets[slot].value[0])*bullets[slot].value[1];
                            bullets[slot].update = 159;
                        }
                    }
                    scratchValues[0] -= nextSequenceValue(180.0)*0.001+0.11;
                }
            }
            else if (playerCharacter == 1)
            {
                if (sceneFrame == 1)
                {
                    strcpy(bossState.phaseDisplayName,"八百比流特別監修「死の舞踏」");
                    beginBossPhase(1,70,6000,141);
                    bossState.damageDelay = 9;
                    scratchCounters[1] = 0;
                    scratchValues[0] = 20.4203522483337;
                    scratchCounters[2] = 0;
                    scratchValues[1] = 0.0;
                    scratchCounters[3] = 0;
                }
                else if (sceneFrame == 120)
                {
                    createEffect(12,GetColor(255,255,255),192.0,224.0);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 500)
                {
                    createEffect(12,GetColor(0,0,255),192.0,224.0);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                if (sceneFrame >= 160 && sceneFrame%20 == 0)
                {
                    for (int i=0; i<=15; i++)
                    {
                        if (i == scratchCounters[0]%16)
                        {
                            bubbles[i].counter[1] = 100;
                            bubbles[i].red = 1.0;
                            bubbles[i].green = 1.0;
                            bubbles[i].blue = 1.0;
                            soundRequests[18] = 1;
                        }
                    }
                    scratchCounters[0]++;
                }
                if (sceneFrame >= 540 && sceneFrame%10 == 0)
                {
                    if (scratchCounters[3] != 0)
                        scratchCounters[3]--;
                    scratchCounters[2]++;
                    if (scratchCounters[2]%8 <=5 && scratchCounters[3] == 0)
                    {
                        int slot = allocateProjectile(2,1,0,0,255,2,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].moveX = cos(scratchValues[0])*3.2;
                            bullets[slot].moveY = sin(scratchValues[0])*3.2;
                            bullets[slot].x = enemies[boss].x;
                            bullets[slot].y = enemies[boss].y;
                            bullets[slot].update = 164;
                        }
                    }
                    if (scratchCounters[1] == 0)
                    {
                        scratchValues[0] -= 0.22;
                        if (scratchValues[0] < 3.1415926535898/2.0)
                        {
                            scratchCounters[1] = 1;
                            scratchCounters[3] = 6;
                        }
                    }
                    else
                    {
                        scratchValues[0] += 0.22;
                        if (scratchValues[0] > 20.4203522483337)
                        {
                            scratchCounters[1] = 0;
                            scratchCounters[3] = 6;
                        }
                    }
                    if (sceneFrame%20 == 0)
                    {
                        int slot;
                        for (int i=0; i<=2; i++)
                        {
                            slot = allocateProjectile(3,2,255,127,255,0,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].value[0] = atan2(player.y-enemies[boss].y,player.x-enemies[boss].x)+0.65+i*0.15;
                                bullets[slot].value[1] = 40.0;
                                bullets[slot].x = enemies[boss].x+cos(bullets[slot].value[0])*bullets[slot].value[1];
                                bullets[slot].y = enemies[boss].y+sin(bullets[slot].value[0])*bullets[slot].value[1];
                                bullets[slot].update = 165;
                            }
                        }
                    }
                }
            }
            else
            {
                if (sceneFrame == 1)
                {
                    strcpy(bossState.phaseDisplayName,"八百比流特別協賛「リンネ転生輪舞」");
                    beginBossPhase(1,77,20000,142);
                }
                if (sceneFrame >= 120)
                {
                    int frame = sceneFrame%1800-120;
                    if (frame <= -1)
                        frame += 1800;
                    if (frame == 0)
                    {
                        createEffect(12,GetColor(255,255,255),192.0,224.0);
                        enemies[boss].unknown44 = 3;
                        enemies[boss].unknown48 = 0;
                        enemies[boss].unknown52 = 0;
                    }
                    else if (frame == 40)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4+1].value[3] = 127.0;
                            bubbles[i*4+2].value[3] = 127.0;
                            bubbles[i*4+3].value[3] = 127.0;
                            bubbles[i*4+1].value[5] = 100.0;
                            bubbles[i*4+2].value[5] = 100.0;
                            bubbles[i*4+3].value[5] = 100.0;
                        }
                        for (int i=0; i<=23; i++)
                        {
                            if (i%2 == 0)
                                createProjectileSpread(10,0,(int)(bubbles[i].red*254.0),(int)(bubbles[i].green*254.0),(int)(bubbles[i].blue*254.0),0,255,enemies[boss].x,enemies[boss].y,1,0.0,0.24,bubbles[i].value[0],1,0,1,41);
                            createProjectileSpread(10,0,(int)(bubbles[i].red*254.0),(int)(bubbles[i].green*254.0),(int)(bubbles[i].blue*254.0),0,255,enemies[boss].x,enemies[boss].y,1,0.0,0.46,bubbles[i].value[0],1,0,1,41);
                            createProjectileSpread(10,0,(int)(bubbles[i].red*254.0),(int)(bubbles[i].green*254.0),(int)(bubbles[i].blue*254.0),0,255,enemies[boss].x,enemies[boss].y,1,0.0,0.68,bubbles[i].value[0],1,0,1,41);
                        }
                    }
                    else if (frame == 120)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4+2].value[3] = 190.0;
                            bubbles[i*4+2].value[5] = 100.0;
                        }
                    }
                    else if (frame == 180)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4].value[2] -= 3.6651914291881003;
                            bubbles[i*4].value[4] = 590.0;
                        }
                    }
                    else if (frame == 220)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4+1].value[2] += 3.1415926535898*2.0/3.0;
                            bubbles[i*4+3].value[2] += 3.1415926535898*2.0/3.0;
                            bubbles[i*4+1].value[4] = 540.0;
                            bubbles[i*4+3].value[4] = 540.0;
                        }
                    }
                    else if (frame == 260)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4+2].value[2] -= 3.1415926535898/2.0;
                            bubbles[i*4+2].value[4] = 480.0;
                        }
                    }
                    else if (frame == 550)
                    {
                        for (int i=0; i<=23; i++)
                            createProjectileSpread(10,0,(int)(bubbles[i].red*254.0),(int)(bubbles[i].green*254.0),(int)(bubbles[i].blue*254.0),0,255,enemies[boss].x,enemies[boss].y,1,0.0,0.29,bubbles[i].value[0],1,0,1,41);
                    }
                    else if (frame == 650)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4+2].value[3] = 127.0;
                            bubbles[i*4+2].value[5] = 100.0;
                        }
                    }
                    else if (frame == 720)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4+1].value[3] = 65.0;
                            bubbles[i*4+2].value[3] = 65.0;
                            bubbles[i*4+3].value[3] = 65.0;
                            bubbles[i*4+1].value[5] = 100.0;
                            bubbles[i*4+2].value[5] = 100.0;
                            bubbles[i*4+3].value[5] = 100.0;
                        }
                        for (int i=0; i<=23; i++)
                            createProjectileSpread(10,0,(int)(bubbles[i].red*254.0),(int)(bubbles[i].green*254.0),(int)(bubbles[i].blue*254.0),0,255,enemies[boss].x,enemies[boss].y,1,0.0,0.38,bubbles[i].value[0],1,0,1,41);
                    }
                    else if (frame == 900)
                    {
                        createEffect(12,GetColor(255,255,255),192.0,224.0);
                        enemies[boss].unknown44 = 3;
                        enemies[boss].unknown48 = 0;
                        enemies[boss].unknown52 = 0;
                    }
                    else if (frame == 940)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4].value[3] = 127.0;
                            bubbles[i*4+1].value[3] = 127.0;
                            bubbles[i*4+2].value[3] = 127.0;
                            bubbles[i*4].value[5] = 100.0;
                            bubbles[i*4+1].value[5] = 100.0;
                            bubbles[i*4+2].value[5] = 100.0;
                        }
                        for (int i=0; i<=23; i++)
                        {
                            if (i%2 == 1)
                                createProjectileSpread(10,0,(int)(bubbles[i].red*254.0),(int)(bubbles[i].green*254.0),(int)(bubbles[i].blue*254.0),0,255,enemies[boss].x,enemies[boss].y,1,0.0,0.24,bubbles[i].value[0],1,0,1,41);
                            createProjectileSpread(10,0,(int)(bubbles[i].red*254.0),(int)(bubbles[i].green*254.0),(int)(bubbles[i].blue*254.0),0,255,enemies[boss].x,enemies[boss].y,1,0.0,0.46,bubbles[i].value[0],1,0,1,41);
                            createProjectileSpread(10,0,(int)(bubbles[i].red*254.0),(int)(bubbles[i].green*254.0),(int)(bubbles[i].blue*254.0),0,255,enemies[boss].x,enemies[boss].y,1,0.0,0.68,bubbles[i].value[0],1,0,1,41);
                        }
                    }
                    else if (frame == 1020)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4+1].value[3] = 190.0;
                            bubbles[i*4+1].value[5] = 100.0;
                        }
                    }
                    else if (frame == 1080)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4+3].value[2] += 3.1415926535898*4.0/3.0;
                            bubbles[i*4+3].value[4] = 590.0;
                        }
                    }
                    else if (frame == 1120)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4].value[2] -= 3.1415926535898*5.0/6.0;
                            bubbles[i*4+2].value[2] -= 3.1415926535898*5.0/6.0;
                            bubbles[i*4].value[4] = 540.0;
                            bubbles[i*4+2].value[4] = 540.0;
                        }
                    }
                    else if (frame == 1160)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4+1].value[2] += 3.1415926535898/3.0;
                            bubbles[i*4+1].value[4] = 480.0;
                        }
                    }
                    else if (frame == 1450)
                    {
                        for (int i=0; i<=23; i++)
                            createProjectileSpread(10,0,(int)(bubbles[i].red*254.0),(int)(bubbles[i].green*254.0),(int)(bubbles[i].blue*254.0),0,255,enemies[boss].x,enemies[boss].y,1,0.0,0.29,bubbles[i].value[0],1,0,1,41);
                    }
                    else if (frame == 1550)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4+1].value[3] = 127.0;
                            bubbles[i*4+1].value[5] = 100.0;
                        }
                    }
                    else if (frame == 1620)
                    {
                        soundRequests[18] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bubbles[i*4].value[3] = 65.0;
                            bubbles[i*4+1].value[3] = 65.0;
                            bubbles[i*4+2].value[3] = 65.0;
                            bubbles[i*4].value[5] = 100.0;
                            bubbles[i*4+1].value[5] = 100.0;
                            bubbles[i*4+2].value[5] = 100.0;
                        }
                        for (int i=0; i<=23; i++)
                            createProjectileSpread(10,0,(int)(bubbles[i].red*254.0),(int)(bubbles[i].green*254.0),(int)(bubbles[i].blue*254.0),0,255,enemies[boss].x,enemies[boss].y,1,0.0,0.38,bubbles[i].value[0],1,0,1,41);
                    }
                }
            }
        }
        break;
    case 15:
        {
            if (sceneFrame == 40)
            {
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 190.0;
                enemies[boss].value[2] = 40.0;
                enemies[boss].value[3] = 40.0;
                beginBossPhase(0,60,sceneMultiplier*18000,-10);
                createEffect(10,GetColor(64,64,64),50.0,90.0);
                createEffect(10,GetColor(64,64,64),334.0,90.0);
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            if (sceneFrame >= 80)
            {
                if (sceneFrame == 80)
                {
                    int leftShotIndex, rightShotIndex;
                    int leftController = allocateProjectile(26,1,64,64,64,0,255,1,41);
                    if (leftController != -1)
                    {
                        bullets[leftController].x = 50.0;
                        bullets[leftController].y = 90.0;
                        bullets[leftController].update = 122;
                        bullets[leftController].angle = -3.1415926535898/2.0;
                        bullets[leftController].value[0] = 0.45;
                        bullets[leftController].value[1] = -93.0;
                        bullets[leftController].value[2] = 0.0;
                        bullets[leftController].clearProtection = 1;
                    }
                    int rightController = allocateProjectile(26,1,64,64,64,0,255,1,41);
                    if (rightController != -1)
                    {
                        bullets[rightController].x = 334.0;
                        bullets[rightController].y = 90.0;
                        bullets[rightController].update = 122;
                        bullets[rightController].angle = -3.1415926535898/2.0;
                        bullets[rightController].value[0] = -0.45;
                        bullets[rightController].value[1] = 93.0;
                        bullets[rightController].value[2] = 0.0;
                        bullets[rightController].clearProtection = 1;
                    }
                    scratchCounters[0] = leftController;
                    scratchCounters[1] = rightController;
                    scratchValues[0] = 3.0;
                    scratchValues[1] = 0.94;
                    for (int i=0; i<=7; i++)
                    {
                        leftShotIndex = allocateProjectile(33,2,0,0,0,0,255,1,41);
                        if (leftShotIndex != -1)
                        {
                            bullets[leftShotIndex].counter[0] = leftController;
                            bullets[leftShotIndex].counter[1] = i;
                            bullets[leftShotIndex].value[0] = bullets[leftShotIndex].counter[1]*(3.1415926535898/4.0);
                            bullets[leftShotIndex].value[1] = 75.0;
                            bullets[leftShotIndex].angle = bullets[bullets[leftShotIndex].counter[0]].angle+bullets[leftShotIndex].value[0];
                            bullets[leftShotIndex].x = bullets[bullets[leftShotIndex].counter[0]].x+cos(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                            bullets[leftShotIndex].y = bullets[bullets[leftShotIndex].counter[0]].y+sin(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                            bullets[leftShotIndex].update = 118;
                            bullets[leftShotIndex].clearProtection = 1;
                        }
                        rightShotIndex = allocateProjectile(33,2,0,0,0,0,255,1,41);
                        if (rightShotIndex != -1)
                        {
                            bullets[rightShotIndex].counter[0] = rightController;
                            bullets[rightShotIndex].counter[1] = i;
                            bullets[rightShotIndex].value[0] = bullets[rightShotIndex].counter[1]*(3.1415926535898/4.0);
                            bullets[rightShotIndex].value[1] = 75.0;
                            bullets[rightShotIndex].angle = bullets[bullets[rightShotIndex].counter[0]].angle+bullets[rightShotIndex].value[0];
                            bullets[rightShotIndex].x = bullets[bullets[rightShotIndex].counter[0]].x+cos(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                            bullets[rightShotIndex].y = bullets[bullets[rightShotIndex].counter[0]].y+sin(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                            bullets[rightShotIndex].update = 118;
                            bullets[rightShotIndex].clearProtection = 1;
                        }
                        if (i == 0)
                        {
                            leftShotIndex = allocateProjectile(20,2,0,0,0,0,255,1,41);
                            if (leftShotIndex != -1)
                            {
                                bullets[leftShotIndex].counter[0] = leftController;
                                bullets[leftShotIndex].counter[1] = i;
                                bullets[leftShotIndex].value[0] = bullets[leftShotIndex].counter[1]*(3.1415926535898/4.0);
                                bullets[leftShotIndex].value[1] = 30.0;
                                bullets[leftShotIndex].angle = bullets[bullets[leftShotIndex].counter[0]].angle+bullets[leftShotIndex].value[0];
                                bullets[leftShotIndex].x = bullets[bullets[leftShotIndex].counter[0]].x+cos(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                                bullets[leftShotIndex].y = bullets[bullets[leftShotIndex].counter[0]].y+sin(bullets[leftShotIndex].angle)*bullets[leftShotIndex].value[1];
                                bullets[leftShotIndex].update = 118;
                                bullets[leftShotIndex].clearProtection = 1;
                            }
                            rightShotIndex = allocateProjectile(20,2,0,0,0,0,255,1,41);
                            if (rightShotIndex != -1)
                            {
                                bullets[rightShotIndex].counter[0] = rightController;
                                bullets[rightShotIndex].counter[1] = i;
                                bullets[rightShotIndex].value[0] = bullets[rightShotIndex].counter[1]*(3.1415926535898/4.0);
                                bullets[rightShotIndex].value[1] = 30.0;
                                bullets[rightShotIndex].angle = bullets[bullets[rightShotIndex].counter[0]].angle+bullets[rightShotIndex].value[0];
                                bullets[rightShotIndex].x = bullets[bullets[rightShotIndex].counter[0]].x+cos(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                                bullets[rightShotIndex].y = bullets[bullets[rightShotIndex].counter[0]].y+sin(bullets[rightShotIndex].angle)*bullets[rightShotIndex].value[1];
                                bullets[rightShotIndex].update = 118;
                                bullets[rightShotIndex].clearProtection = 1;
                            }
                        }
                    }
                }
                if (abs(bullets[scratchCounters[1]].x-bullets[scratchCounters[0]].x) <= 187.0)
                {
                    if (sceneFrame%5 == 0)
                        createProjectileSpread(0,2,nextSequenceValue(255),nextSequenceValue(255),nextSequenceValue(255),0,255,(bullets[scratchCounters[0]].x+bullets[scratchCounters[1]].x)/2.0,bullets[scratchCounters[0]].y-8.0+nextSequenceValue(160.0)*0.1,2,3.1415926535898,nextSequenceValue(100.0)*0.01+1.3,nextSequenceValue(120.0)*0.01+(-0.6),1,1,0,41);
                    if (sceneFrame%9 == 0)
                        createProjectileSpread(0,2,nextSequenceValue(255),nextSequenceValue(255),nextSequenceValue(255),0,255,(bullets[scratchCounters[0]].x+bullets[scratchCounters[1]].x)/2.0,bullets[scratchCounters[0]].y-8.0+nextSequenceValue(160.0)*0.1,2,3.1415926535898,nextSequenceValue(100.0)*0.01+1.5,nextSequenceValue(80.0)*0.01+(-0.4),1,1,0,41);
                    if (sceneFrame%7 == 0)
                        createProjectileSpread(4,3,nextSequenceValue(255),nextSequenceValue(255),nextSequenceValue(255),0,255,(bullets[scratchCounters[0]].x+bullets[scratchCounters[1]].x)/2.0,bullets[scratchCounters[0]].y-8.0+nextSequenceValue(160.0)*0.1,2,3.1415926535898,nextSequenceValue(100.0)*0.01+0.9,nextSequenceValue(150.0)*0.01+(-0.75),1,1,0,41);
                }
                if (sceneFrame%300 == 79)
                {
                    enemies[boss].value[0] = player.x;
                    enemies[boss].value[1] = nextSequenceValue(500.0)*0.1+180.0;
                    if (enemies[boss].value[0] < 130.0)
                        enemies[boss].value[0] = 130.0;
                    else if (enemies[boss].value[0] > 254.0)
                        enemies[boss].value[0] = 254.0;
                    enemies[boss].value[0] = enemies[boss].value[0]+(nextSequenceValue(60.0)+(-30.0));
                }
            }
        }
        break;
    case 16:
        {
            if (player.bombTimer != 0)
            {
                bossState.specialStatus = 1;
                bossState.specialEnabled = 0;
            }
            else
            {
                bossState.specialStatus = 0;
                bossState.specialEnabled = 1;
            }
            if (playerCharacter == 0)
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 150.0;
                    enemies[boss].value[2] = 20.0;
                    enemies[boss].value[3] = 20.0;
                }
                else if (sceneFrame == 150)
                {
                    int slot = allocateProjectile(29,3,255,255,255,0,255,1,41);
                    if (slot != -1)
                    {
                        bullets[slot].counter[0] = 0;
                        bullets[slot].counter[1] = 0;
                        bullets[slot].value[0] = 80.0;
                        bullets[slot].x = 192.0;
                        bullets[slot].y = 150.0;
                        bullets[slot].update = 168;
                        bullets[slot].unknown60 = 1;
                        bullets[slot].clearProtection = 1;
                    }
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 210)
                {
                    bossState.introMode = 4;
                    scratchValues[0] = enemies[boss].x;
                    scratchValues[1] = enemies[boss].y;
                    scratchValues[2] = 200.0;
                    enemies[boss].update = 0;
                    enemies[boss].x = 90000.0;
                    enemies[boss].y = 90000.0;
                }
                else if (sceneFrame == 300)
                {
                    strcpy(bossState.phaseDisplayName,"因果律操作「次元転移弾スカイラーク」");
                    beginBossPhase(1,100,0,143);
                }
                else if (sceneFrame == 380)
                {
                    createEffect(10,GetColor(255,127,0),60.0,0.0);
                    createEffect(10,GetColor(255,127,0),324.0,0.0);
                    createEffect(10,GetColor(255,127,0),192.0,0.0);
                }
                else if (sceneFrame >= 420 && sceneFrame <= 1999)
                {
                    if (sceneFrame%2 != 0)
                    {
                        int slot = allocateProjectile(0,0,255,127,0,0,255,0,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].moveX = nextSequenceValue(200.0)*0.001+(-0.1);
                            bullets[slot].moveY = nextSequenceValue(500.0)*0.001+2.0;
                            bullets[slot].x = nextSequenceValue(4240.0)*0.1+(-20.0);
                            bullets[slot].y = -8.0;
                            bullets[slot].update = 167;
                        }
                    }
                    if (sceneFrame == 600)
                    {
                        int slot = allocateProjectile(29,3,255,255,255,0,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].counter[1] = 1;
                            bullets[slot].value[0] = 80.0;
                            bullets[slot].x = scratchValues[0];
                            bullets[slot].y = scratchValues[1];
                            bullets[slot].update = 168;
                            bullets[slot].unknown60 = 1;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                    else if (sceneFrame == 800)
                    {
                        int slot = allocateProjectile(29,3,255,255,255,0,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].counter[1] = 1;
                            bullets[slot].value[0] = 100.0;
                            bullets[slot].x = scratchValues[0];
                            bullets[slot].y = scratchValues[1];
                            bullets[slot].update = 168;
                            bullets[slot].unknown60 = 1;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                    else if (sceneFrame == 1000)
                    {
                        int slot = allocateProjectile(29,3,255,255,255,0,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].counter[1] = 1;
                            bullets[slot].value[0] = 120.0;
                            bullets[slot].x = scratchValues[0];
                            bullets[slot].y = scratchValues[1];
                            bullets[slot].update = 168;
                            bullets[slot].unknown60 = 1;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                    else if (sceneFrame == 1200)
                    {
                        int slot = allocateProjectile(29,3,255,255,255,0,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].counter[1] = 1;
                            bullets[slot].value[0] = 140.0;
                            bullets[slot].x = scratchValues[0];
                            bullets[slot].y = scratchValues[1];
                            bullets[slot].update = 168;
                            bullets[slot].unknown60 = 1;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                    else if (sceneFrame == 1400)
                    {
                        int slot = allocateProjectile(29,3,255,255,255,0,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].counter[1] = 1;
                            bullets[slot].value[0] = 160.0;
                            bullets[slot].x = scratchValues[0];
                            bullets[slot].y = scratchValues[1];
                            bullets[slot].update = 168;
                            bullets[slot].unknown60 = 1;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                    else if (sceneFrame == 1600)
                    {
                        int slot = allocateProjectile(29,3,255,255,255,0,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].counter[1] = 1;
                            bullets[slot].value[0] = 250.0;
                            bullets[slot].x = scratchValues[0];
                            bullets[slot].y = scratchValues[1];
                            bullets[slot].update = 168;
                            bullets[slot].unknown60 = 1;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                    else if (sceneFrame == 1999)
                    {
                        clearAllProjectiles(100);
                        scratchValues[10] = -60.0;
                        scratchValues[11] = 444.0;
                    }
                    if (sceneFrame >= 210)
                    {
                        approachValue(&scratchValues[0],player.x,scratchValues[2]);
                        approachValue(&scratchValues[1],100.0,scratchValues[2]);
                        approachValue(&scratchValues[2],1.0,50.0);
                    }
                }
                else if (sceneFrame >= 2000 && sceneFrame <= 3999)
                {
                    if (sceneFrame == 2000)
                    {
                        createEffect(10,GetColor(0,200,40),10.0,0.0);
                        createEffect(10,GetColor(230,0,0),374.0,0.0);
                    }
                    if (sceneFrame%3 == 0 && sceneFrame <=3860)
                    {
                        int slot = allocateProjectile(16,0,0,200,40,0,255,0,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].moveX = 0.0;
                            bullets[slot].moveY = 1.4;
                            bullets[slot].x = scratchValues[10];
                            bullets[slot].y = -8.0;
                            bullets[slot].update = 167;
                            bullets[slot].angle = 3.1415926535898/2.0;
                        }
                        slot = allocateProjectile(16,0,230,0,0,0,255,0,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].moveX = 0.0;
                            bullets[slot].moveY = 1.9;
                            bullets[slot].x = scratchValues[11];
                            bullets[slot].y = -8.0;
                            bullets[slot].update = 167;
                            bullets[slot].angle = 3.1415926535898/2.0;
                        }
                    }
                    scratchValues[10] += 1.95;
                    if (scratchValues[10] > 444.0)
                        scratchValues[10] -= 504.0;
                    scratchValues[11] -= 2.37;
                    if (scratchValues[11] < -60.0)
                        scratchValues[11] += 504.0;
                    if (sceneFrame%200 == 100 && sceneFrame <=3860)
                    {
                        int slot = allocateProjectile(29,3,255,255,255,0,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].counter[1] = 1;
                            bullets[slot].value[0] = 140.0;
                            bullets[slot].x = scratchValues[0];
                            bullets[slot].y = scratchValues[1];
                            bullets[slot].update = 168;
                            bullets[slot].unknown60 = 1;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                    if (sceneFrame == 3999)
                    {
                        clearAllProjectiles(100);
                        scratchCounters[0] = 0;
                    }
                    approachValue(&scratchValues[0],player.x,scratchValues[2]);
                    approachValue(&scratchValues[1],100.0,scratchValues[2]);
                    approachValue(&scratchValues[2],1.0,50.0);
                }
                else if (sceneFrame >= 4000)
                {
                    if (sceneFrame < 5500)
                    {
                        if (sceneFrame%250 == 90)
                        {
                            if (scratchCounters[0] == 0)
                            {
                                createEffect(10,GetColor(0,0,255),0.0,0.0);
                                createEffect(10,GetColor(0,0,255),0.0,448.0);
                                createEffect(10,GetColor(0,0,255),384.0,0.0);
                                createEffect(10,GetColor(0,0,255),384.0,448.0);
                            }
                            else
                            {
                                createEffect(10,GetColor(255,255,0),0.0,0.0);
                                createEffect(10,GetColor(255,255,0),0.0,448.0);
                                createEffect(10,GetColor(255,255,0),384.0,0.0);
                                createEffect(10,GetColor(255,255,0),384.0,448.0);
                            }
                        }
                        else if (sceneFrame%250 == 130)
                        {
                            double angle = nextSequenceValue(6283.0)*0.001;
                            int bulletIndex;
                            if (scratchCounters[0] == 0)
                            {
                                for (int i=0; i<=79; i++)
                                {
                                    bulletIndex = allocateProjectile(12,0,0,0,255,0,255,0,41);
                                    if (bulletIndex != -1)
                                    {
                                        bullets[bulletIndex].counter[0] = 0;
                                        bullets[bulletIndex].moveX = cos(angle)*1.1;
                                        bullets[bulletIndex].moveY = sin(angle)*1.1;
                                        bullets[bulletIndex].x = cos(angle+3.1415926535898)*310.0+192.0;
                                        bullets[bulletIndex].y = sin(angle+3.1415926535898)*310.0+224.0;
                                        bullets[bulletIndex].update = 169;
                                        bullets[bulletIndex].angle = angle;
                                    }
                                    angle += 3.1415926535898*2.0/80.0;
                                }
                            }
                            else
                            {
                                for (int i=0; i<=79; i++)
                                {
                                    bulletIndex = allocateProjectile(12,0,255,255,0,0,255,0,41);
                                    if (bulletIndex != -1)
                                    {
                                        bullets[bulletIndex].counter[0] = 0;
                                        bullets[bulletIndex].moveX = cos(angle)*1.1;
                                        bullets[bulletIndex].moveY = sin(angle)*1.1;
                                        bullets[bulletIndex].x = cos(angle+3.1415926535898)*310.0+192.0;
                                        bullets[bulletIndex].y = sin(angle+3.1415926535898)*310.0+224.0;
                                        bullets[bulletIndex].update = 169;
                                        bullets[bulletIndex].angle = angle;
                                    }
                                    angle += 3.1415926535898*2.0/80.0;
                                }
                            }
                            scratchCounters[0] = 1-scratchCounters[0];
                        }
                    }
                    else if (sceneFrame == 5720)
                    {
                        createEffect(10,GetColor(255,0,255),0.0,0.0);
                        createEffect(10,GetColor(255,0,255),0.0,448.0);
                        createEffect(10,GetColor(255,0,255),384.0,0.0);
                        createEffect(10,GetColor(255,0,255),384.0,448.0);
                    }
                    else if (sceneFrame == 5760)
                    {
                        int bulletIndex;
                        double angle;
                        for (int i=0; i<=79; i++)
                        {
                            if (i <=3)
                            {
                                angle = nextSequenceValue(6283.0)*0.001;
                                for (int j=0; j<=109; j++)
                                {
                                    bulletIndex = allocateProjectile(12,0,255,0,255,0,255,0,41);
                                    if (bulletIndex != -1)
                                    {
                                        bullets[bulletIndex].counter[0] = 0;
                                        bullets[bulletIndex].moveX = cos(angle)*1.415;
                                        bullets[bulletIndex].moveY = sin(angle)*1.415;
                                        bullets[bulletIndex].x = cos(angle+3.1415926535898)*(i*10+310)+192.0;
                                        bullets[bulletIndex].y = sin(angle+3.1415926535898)*(i*10+310)+224.0;
                                        bullets[bulletIndex].update = 169;
                                        bullets[bulletIndex].angle = angle;
                                    }
                                    angle += 3.1415926535898*2.0/110.0;
                                }
                            }
                            else
                            {
                                for (int j=0; j<=5; j++)
                                {
                                    angle = j*(3.1415926535898/3.0);
                                    bulletIndex = allocateProjectile(12,0,255,0,255,0,255,0,41);
                                    if (bulletIndex != -1)
                                    {
                                        bullets[bulletIndex].counter[0] = 0;
                                        bullets[bulletIndex].moveX = cos(angle)*1.415;
                                        bullets[bulletIndex].moveY = sin(angle)*1.415;
                                        bullets[bulletIndex].x = cos(angle+3.1415926535898)*(i*10+310)+192.0;
                                        bullets[bulletIndex].y = sin(angle+3.1415926535898)*(i*10+310)+224.0;
                                        bullets[bulletIndex].update = 169;
                                        bullets[bulletIndex].angle = angle;
                                    }
                                }
                            }
                        }
                    }
                    if (sceneFrame%200 == 100)
                    {
                        int slot = allocateProjectile(29,3,255,255,255,0,255,1,41);
                        if (slot != -1)
                        {
                            bullets[slot].counter[0] = 0;
                            bullets[slot].counter[1] = 2;
                            bullets[slot].value[0] = 100.0;
                            bullets[slot].x = scratchValues[0];
                            bullets[slot].y = scratchValues[1];
                            bullets[slot].update = 168;
                            bullets[slot].unknown60 = 1;
                            bullets[slot].clearProtection = 1;
                        }
                    }
                    if (sceneFrame == 4000)
                        scratchValues[2] = 120.0;
                    approachValue(&scratchValues[0],player.x,scratchValues[2]);
                    approachValue(&scratchValues[1],player.y,scratchValues[2]);
                    approachValue(&scratchValues[2],1.0,20.0);
                }
            }
            else if (playerCharacter == 1)
            {
                if (sceneFrame >= 60 && sceneFrame <=339)
                {
                    if (sceneFrame <=109)
                        scratchValues[11] += 7.0;
                    else if (sceneFrame >= 290)
                        scratchValues[10] += 7.0;
                    double angle, dirX, dirY;
                    for (int i=0; i<=10; i++)
                    {
                        angle = i*(3.1415926535898*2.0/11.0)-3.1415926535898/2.0;
                        dirX = cos(angle);
                        dirY = sin(angle);
                        DrawLine((int)(dirX*scratchValues[10])+224,(int)(dirY*scratchValues[10])+166,(int)(dirX*scratchValues[11])+224,(int)(dirY*scratchValues[11])+166,0xffff,1);
                    }
                }
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 150.0;
                    enemies[boss].value[2] = 20.0;
                    enemies[boss].value[3] = 20.0;
                    scratchValues[10] = 0.0;
                    scratchValues[11] = 0.0;
                }
                else if (sceneFrame == 110)
                {
                    strcpy(bossState.phaseDisplayName,"因果律操作「確率変動弾メイルシュトローム砲」");
                    beginBossPhase(1,80,0,144);
                }
                else if (sceneFrame == 200)
                {
                    createEffect(10,GetColor(0,255,255),192.0,150.0);
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                }
                else if (sceneFrame == 240)
                {
                    createProjectileSpread(2,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,4.8,-3.1415926535898/2.0,1,0,1,41);
                    createProjectileSpread(2,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,4.6,-3.1415926535898/2.0,1,0,1,41);
                    createProjectileSpread(2,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,4.3,-3.1415926535898/2.0,1,0,1,41);
                    createProjectileSpread(2,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,3.9,-3.1415926535898/2.0,1,0,1,41);
                    createProjectileSpread(2,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,3.4,-3.1415926535898/2.0,1,0,1,41);
                    createProjectileSpread(2,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,2.8,-3.1415926535898/2.0,1,0,1,41);
                    createProjectileSpread(1,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,4.8,-3.1415926535898/2.0,1,0,1,41);
                    createProjectileSpread(1,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,4.6,-3.1415926535898/2.0,1,0,1,41);
                    createProjectileSpread(1,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,4.3,-3.1415926535898/2.0,1,0,1,41);
                    createProjectileSpread(1,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,3.9,-3.1415926535898/2.0,1,0,1,41);
                    createProjectileSpread(1,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,3.4,-3.1415926535898/2.0,1,0,1,41);
                    createProjectileSpread(1,0,0,255,255,2,255,192.0,150.0,11,3.1415926535898*2.0/11.0,2.8,-3.1415926535898/2.0,1,0,1,41);
                }
                else if (sceneFrame == 245)
                {
                    enemies[boss].update = 0;
                    enemies[boss].x = 90000.0;
                    enemies[boss].y = 90000.0;
                }
                else if (sceneFrame >= 280 && sceneFrame <= 349)
                    approachValue(&scratchValues[1],224.0,20.0);
                else if (sceneFrame >= 350)
                {
                    if (sceneFrame == 350)
                    {
                        scratchValues[0] = 192.0;
                        scratchValues[1] = 224.0;
                        createEffect(10,GetColor(0,255,255),scratchValues[0],scratchValues[1]);
                        enemies[boss].unknown44 = 3;
                        enemies[boss].unknown48 = 0;
                        enemies[boss].unknown52 = 0;
                    }
                    else if (sceneFrame == 390)
                    {
                        int slot = 0;
                        bullets[slot].active = 2;
                        bullets[slot].count = 0;
                        bullets[slot].lifecycleCount = 0;
                        bullets[slot].unknown20 = 0;
                        bullets[slot].kind = 30;
                        bullets[slot].blendMode = 2;
                        bullets[slot].blendParam = 255;
                        bullets[slot].clearProtection = 1;
                        bullets[slot].unknown60 = 0;
                        bullets[slot].unknown112 = 1.0;
                        bullets[slot].unknown56 = slot;
                        setBulletColor(slot,0,127,127);
                        soundRequests[41] = 1;
                        for (int i=0; i<=5; i++)
                        {
                            bullets[slot].counter[i] = 0;
                            bullets[1].counter[i] = 0;
                        }
                        bullets[slot].x = scratchValues[0];
                        bullets[slot].y = scratchValues[1];
                        bullets[slot].update = 170;
                        scratchCounters[0] = 0;
                    }
                    else if (sceneFrame == 410)
                    {
                        for (int i=0; i<=5; i++)
                        {
                            bullets[0].counter[i] = 1;
                            bullets[0].value[i] = 0.0;
                        }
                    }
                    else if (sceneFrame == 720)
                    {
                        for (int i=0; i<=5; i++)
                        {
                            bullets[1].counter[i] = 1;
                            bullets[1].value[i] = 270.0;
                        }
                    }
                    else if (sceneFrame == 760)
                    {
                        createEffect(10,GetColor(64,255,0),scratchValues[0],scratchValues[1]);
                        scratchCounters[0] = 99;
                    }
                    else if (sceneFrame >= 800 && sceneFrame <= 1150)
                    {
                        if (sceneFrame%50 == 0)
                        {
                            scratchCounters[0]++;
                            int slot = scratchCounters[0];
                            bullets[slot].active = 1;
                            bullets[slot].count = 0;
                            bullets[slot].lifecycleCount = 0;
                            bullets[slot].unknown20 = 0;
                            bullets[slot].kind = 2;
                            bullets[slot].blendMode = 2;
                            bullets[slot].blendParam = 255;
                            bullets[slot].clearProtection = 1;
                            bullets[slot].unknown60 = 0;
                            bullets[slot].unknown112 = 1.0;
                            bullets[slot].unknown56 = slot;
                            setBulletColor(slot,32,200,0);
                            soundRequests[41] = 1;
                            bullets[slot].counter[0] = -1;
                            bullets[slot].counter[1] = 0;
                            bullets[slot].counter[2] = 1;
                            bullets[slot].counter[3] = 1;
                            bullets[slot].counter[4] = 0;
                            bullets[slot].value[0] = bullets[1].value[scratchCounters[0]-100];
                            switch (sceneFrame)
                            {
                            case 800: bullets[slot].value[1] = 60.0; break;
                            case 850: bullets[slot].value[1] = -60.0; break;
                            case 900: bullets[slot].value[1] = 53.0; break;
                            case 950: bullets[slot].value[1] = -53.0; break;
                            case 1000: bullets[slot].value[1] = 49.0; break;
                            case 1050: bullets[slot].value[1] = -42.0; break;
                            case 1100: bullets[slot].value[1] = 42.0; break;
                            case 1150: bullets[slot].value[1] = -35.0; break;
                            }
                            bullets[slot].x = scratchValues[0];
                            bullets[slot].y = scratchValues[1];
                            bullets[slot].update = 25;
                        }
                    }
                    else if (sceneFrame >= 1600 && sceneFrame <= 2600)
                    {
                        if (sceneFrame == 1600)
                            createEffect(10,GetColor(255,0,0),scratchValues[0],scratchValues[1]);
                        else if (sceneFrame >= 1640 && sceneFrame <= 1899)
                        {
                            if (sceneFrame%6 == 0)
                            {
                                scratchCounters[0]++;
                                int slot = scratchCounters[0];
                                bullets[slot].active = 2;
                                bullets[slot].count = 0;
                                bullets[slot].lifecycleCount = 0;
                                bullets[slot].unknown20 = 0;
                                bullets[slot].kind = 3;
                                bullets[slot].blendMode = 0;
                                bullets[slot].blendParam = 255;
                                bullets[slot].clearProtection = 1;
                                bullets[slot].unknown60 = 0;
                                bullets[slot].unknown112 = 1.0;
                                bullets[slot].unknown56 = slot;
                                setBulletColor(slot,255,0,0);
                                soundRequests[41] = 1;
                                bullets[slot].counter[0] = -1;
                                bullets[slot].counter[1] = 0;
                                bullets[slot].counter[2] = 1;
                                bullets[slot].counter[3] = 1;
                                bullets[slot].counter[4] = 0;
                                bullets[slot].value[0] = bullets[1].value[scratchCounters[0]-100];
                                bullets[slot].value[1] = -100.0;
                                bullets[slot].x = scratchValues[0];
                                bullets[slot].y = scratchValues[1];
                                bullets[slot].update = 25;
                            }
                        }
                        else if (sceneFrame == 2100)
                            createEffect(10,GetColor(0,0,255),scratchValues[0],scratchValues[1]);
                        else if (sceneFrame >= 2140 && sceneFrame <=2399 && sceneFrame%6 == 0)
                        {
                            scratchCounters[0]++;
                            int slot = scratchCounters[0];
                            bullets[slot].active = 2;
                            bullets[slot].count = 0;
                            bullets[slot].lifecycleCount = 0;
                            bullets[slot].unknown20 = 0;
                            bullets[slot].kind = 3;
                            bullets[slot].blendMode = 0;
                            bullets[slot].blendParam = 255;
                            bullets[slot].clearProtection = 1;
                            bullets[slot].unknown60 = 0;
                            bullets[slot].unknown112 = 1.0;
                            bullets[slot].unknown56 = slot;
                            setBulletColor(slot,0,0,255);
                            soundRequests[41] = 1;
                            bullets[slot].counter[0] = -1;
                            bullets[slot].counter[1] = 0;
                            bullets[slot].counter[2] = 1;
                            bullets[slot].counter[3] = 1;
                            bullets[slot].counter[4] = 0;
                            bullets[slot].value[0] = bullets[1].value[scratchCounters[0]-100];
                            bullets[slot].value[1] = 120.0;
                            bullets[slot].x = scratchValues[0];
                            bullets[slot].y = scratchValues[1];
                            bullets[slot].update = 25;
                        }
                    }
                    else if (sceneFrame >= 3000)
                    {
                        if (sceneFrame%200 <=39)
                        {
                            if (sceneFrame%200 == 0)
                                createEffect(10,GetColor(255,0,255),scratchValues[0],scratchValues[1]);
                            double distance = sqrt((scratchValues[0]-player.x)*(scratchValues[0]-player.x)+(scratchValues[1]-player.y)*(scratchValues[1]-player.y));
                            int ringIndex;
                            if (distance <= 80.0) ringIndex = 0;
                            else if (distance <= 120.0) ringIndex = 1;
                            else if (distance <= 160.0) ringIndex = 2;
                            else if (distance <= 200.0) ringIndex = 3;
                            else if (distance <= 240.0) ringIndex = 4;
                            else ringIndex = 5;
                            for (int i=0; i<=5; i++)
                                if (i == ringIndex)
                                    bullets[0].counter[i] = 2;
                                else
                                    bullets[0].counter[i] = 1;
                        }
                        else if (sceneFrame%200 == 40)
                        {
                            double distance = sqrt((scratchValues[0]-player.x)*(scratchValues[0]-player.x)+(scratchValues[1]-player.y)*(scratchValues[1]-player.y));
                            int ringIndex;
                            if (distance <= 80.0) ringIndex = 0;
                            else if (distance <= 120.0) ringIndex = 1;
                            else if (distance <= 160.0) ringIndex = 2;
                            else if (distance <= 200.0) ringIndex = 3;
                            else if (distance <= 240.0) ringIndex = 4;
                            else ringIndex = 5;
                            bullets[0].counter[ringIndex] = 2;
                            double spreadOffset = scratchCounters[0]%2 == 0 ? -80 : 80;
                            double angle = atan2(player.y-scratchValues[1],player.x-scratchValues[0]);
                            scratchCounters[0]++;
                            int bulletIndex = scratchCounters[0];
                            bullets[bulletIndex].active = 2;
                            bullets[bulletIndex].count = 0;
                            bullets[bulletIndex].lifecycleCount = 0;
                            bullets[bulletIndex].unknown20 = 0;
                            bullets[bulletIndex].kind = 1;
                            bullets[bulletIndex].blendMode = 0;
                            bullets[bulletIndex].blendParam = 255;
                            bullets[bulletIndex].clearProtection = 1;
                            bullets[bulletIndex].unknown60 = 0;
                            bullets[bulletIndex].unknown112 = 1.0;
                            bullets[bulletIndex].unknown56 = bulletIndex;
                            setBulletColor(bulletIndex,127,0,127);
                            soundRequests[41] = 1;
                            bullets[bulletIndex].counter[0] = -1;
                            bullets[bulletIndex].counter[1] = ringIndex;
                            bullets[bulletIndex].counter[2] = 0;
                            bullets[bulletIndex].counter[3] = 1;
                            bullets[bulletIndex].counter[4] = 0;
                            bullets[bulletIndex].value[0] = radiansToDegrees(angle);
                            bullets[bulletIndex].value[1] = spreadOffset;
                            bullets[bulletIndex].x = scratchValues[0];
                            bullets[bulletIndex].y = scratchValues[1];
                            bullets[bulletIndex].moveX = cos(angle)*2.0;
                            bullets[bulletIndex].moveY = sin(angle)*2.0;
                            bullets[bulletIndex].update = 25;
                            angle += 3.1415926535898*2.0/3.0;
                            scratchCounters[0]++;
                            bulletIndex = scratchCounters[0];
                            bullets[bulletIndex].active = 2;
                            bullets[bulletIndex].count = 0;
                            bullets[bulletIndex].lifecycleCount = 0;
                            bullets[bulletIndex].unknown20 = 0;
                            bullets[bulletIndex].kind = 1;
                            bullets[bulletIndex].blendMode = 0;
                            bullets[bulletIndex].blendParam = 255;
                            bullets[bulletIndex].clearProtection = 1;
                            bullets[bulletIndex].unknown60 = 0;
                            bullets[bulletIndex].unknown112 = 1.0;
                            bullets[bulletIndex].unknown56 = bulletIndex;
                            setBulletColor(bulletIndex,127,0,127);
                            soundRequests[41] = 1;
                            bullets[bulletIndex].counter[0] = -1;
                            bullets[bulletIndex].counter[1] = ringIndex;
                            bullets[bulletIndex].counter[2] = 0;
                            bullets[bulletIndex].counter[3] = 1;
                            bullets[bulletIndex].counter[4] = 0;
                            bullets[bulletIndex].value[0] = radiansToDegrees(angle);
                            bullets[bulletIndex].value[1] = spreadOffset;
                            bullets[bulletIndex].x = scratchValues[0];
                            bullets[bulletIndex].y = scratchValues[1];
                            bullets[bulletIndex].moveX = cos(angle)*2.0;
                            bullets[bulletIndex].moveY = sin(angle)*2.0;
                            bullets[bulletIndex].update = 25;
                            angle += 3.1415926535898*2.0/3.0;
                            scratchCounters[0]++;
                            bulletIndex = scratchCounters[0];
                            bullets[bulletIndex].active = 2;
                            bullets[bulletIndex].count = 0;
                            bullets[bulletIndex].lifecycleCount = 0;
                            bullets[bulletIndex].unknown20 = 0;
                            bullets[bulletIndex].kind = 1;
                            bullets[bulletIndex].blendMode = 0;
                            bullets[bulletIndex].blendParam = 255;
                            bullets[bulletIndex].clearProtection = 1;
                            bullets[bulletIndex].unknown60 = 0;
                            bullets[bulletIndex].unknown112 = 1.0;
                            bullets[bulletIndex].unknown56 = bulletIndex;
                            setBulletColor(bulletIndex,127,0,127);
                            soundRequests[41] = 1;
                            bullets[bulletIndex].counter[0] = -1;
                            bullets[bulletIndex].counter[1] = ringIndex;
                            bullets[bulletIndex].counter[2] = 0;
                            bullets[bulletIndex].counter[3] = 1;
                            bullets[bulletIndex].counter[4] = 0;
                            bullets[bulletIndex].value[0] = radiansToDegrees(angle);
                            bullets[bulletIndex].value[1] = spreadOffset;
                            bullets[bulletIndex].x = scratchValues[0];
                            bullets[bulletIndex].y = scratchValues[1];
                            bullets[bulletIndex].moveX = cos(angle)*2.0;
                            bullets[bulletIndex].moveY = sin(angle)*2.0;
                            bullets[bulletIndex].update = 25;
                        }
                    }
                }
            }
            else
            {
                if (sceneFrame == 1)
                {
                    enemies[boss].update = 17;
                    enemies[boss].value[0] = 192.0;
                    enemies[boss].value[1] = 150.0;
                    enemies[boss].value[2] = 20.0;
                    enemies[boss].value[3] = 20.0;
                }
                else if (sceneFrame == 60)
                {
                    bossState.introMode = 4;
                    scratchValues[0] = 192.0;
                    scratchValues[1] = 150.0;
                    scratchValues[2] = 1.0;
                    scratchValues[3] = 1.0;
                    scratchValues[4] = 400.0;
                    scratchCounters[0] = 1;
                    scratchCounters[1] = 20;
                    scratchCounters[2] = scratchCounters[1];
                }
                else if (sceneFrame >= 61 && sceneFrame <= 299)
                {
                    enemies[boss].x = scratchCounters[0]*scratchValues[2]+192.0;
                    scratchCounters[2]--;
                    if (scratchCounters[2] == 0)
                    {
                        scratchValues[2] += scratchValues[3];
                        scratchValues[3] += 0.15;
                        scratchCounters[0] *= -1;
                        if (scratchCounters[1] >= 2)
                        {
                            scratchCounters[1]--;
                            scratchCounters[2] = scratchCounters[1];
                        }
                        else
                            scratchCounters[2] = 1;
                    }
                    enemies[boss].unknown44 = 3;
                    enemies[boss].unknown48 = 0;
                    enemies[boss].unknown52 = 0;
                    approachValue(&scratchValues[0],192.0,scratchValues[4]);
                    approachValue(&scratchValues[1],-250.0,scratchValues[4]);
                    approachValue(&scratchValues[4],160.0,50.0);
                }
                else if (sceneFrame == 300)
                {
                    enemies[boss].update = 0;
                    enemies[boss].x = 90000.0;
                    enemies[boss].y = 90000.0;
                }
                else if (sceneFrame == 350)
                {
                    strcpy(bossState.phaseDisplayName,"因果律操作「時空振動弾ディー・ウェポン」");
                    beginBossPhase(1,100,0,145);
                    scratchCounters[0] = -1;
                    scratchCounters[1] = 0;
                    scratchCounters[3] = (int)(nextSequenceValue(6283.0)*0.001);
                    scratchCounters[4] = (int)(nextSequenceValue(6283.0)*0.001);
                    for (int i=2000; i<=2005; i++)
                    {
                        bullets[i].active = 1;
                        bullets[i].count = 0;
                        bullets[i].lifecycleCount = 0;
                        bullets[i].unknown20 = 0;
                        bullets[i].kind = 0;
                        bullets[i].blendMode = 1;
                        bullets[i].blendParam = 0;
                        bullets[i].clearProtection = 1;
                        bullets[i].unknown60 = 1;
                        bullets[i].unknown112 = 1.0;
                        bullets[i].unknown56 = i;
                        switch (i)
                        {
                        case 2000: setBulletColor(i,255,0,0); break;
                        case 2001: setBulletColor(i,0,255,0); break;
                        case 2002: setBulletColor(i,0,0,255); break;
                        case 2003:
                            setBulletColor(i,0,255,255);
                            bullets[i].counter[3] = 200;
                            bullets[i].counter[4] = 400;
                            break;
                        case 2004:
                            setBulletColor(i,255,0,255);
                            bullets[i].counter[3] = 400;
                            bullets[i].counter[4] = 0;
                            break;
                        case 2005:
                            setBulletColor(i,255,255,0);
                            bullets[i].counter[3] = 0;
                            bullets[i].counter[4] = 200;
                            break;
                        }
                        soundRequests[40] = 1;
                        bullets[i].counter[0] = 0;
                        bullets[i].counter[1] = (i-2000)*200;
                        bullets[i].update = 171;
                    }
                }
                if (sceneFrame >= 360)
                {
                    if (sceneFrame <=3200)
                    {
                        if (sceneFrame%480 == 360)
                        {
                            switch (scratchCounters[1])
                            {
                            case 0:
                                scratchValues[2] = 30.0;
                                scratchValues[3] = -16.0;
                                scratchCounters[2] = 100;
                                bullets[2000].value[0] = 0.0;
                                break;
                            case 1:
                                scratchValues[2] = 30.0;
                                scratchValues[3] = -16.0;
                                scratchCounters[2] = 100;
                                bullets[2000].value[0] = 0.0;
                                break;
                            case 2:
                                scratchValues[2] = 80.0;
                                scratchValues[3] = -16.0;
                                scratchCounters[2] = 100;
                                break;
                            case 3:
                                scratchValues[2] = 192.0;
                                scratchValues[3] = -16.0;
                                scratchCounters[2] = 100;
                                break;
                            case 4:
                                scratchValues[2] = 182.0;
                                scratchValues[3] = -16.0;
                                scratchCounters[2] = 100;
                                break;
                            case 5:
                                scratchValues[2] = 304.0;
                                scratchValues[3] = -16.0;
                                scratchCounters[2] = 67;
                                break;
                            }
                            bullets[2000].counter[0] = 1;
                            bullets[2000].counter[2] = -1;
                            bullets[2000].counter[3] = scratchCounters[1];
                            bullets[2000].counter[5] = scratchCounters[2];
                            bullets[2000].counter[9] = (int)scratchValues[2];
                            bullets[2000].counter[8] = 0;
                            bullets[2000].x = scratchValues[2];
                            bullets[2000].y = scratchValues[3];
                            bullets[2000].count = 0;
                            switch (scratchCounters[1])
                            {
                            case 0:
                                scratchValues[2] = 354.0;
                                scratchValues[3] = -16.0;
                                bullets[2002].value[0] = 0.0;
                                break;
                            case 1:
                                scratchValues[2] = 369.0;
                                scratchValues[3] = -16.0;
                                bullets[2002].value[0] = 0.0;
                                break;
                            case 2: scratchValues[2] = 304.0; scratchValues[3] = -16.0; break;
                            case 3: scratchValues[2] = 192.0; scratchValues[3] = -16.0; break;
                            case 4: scratchValues[2] = 202.0; scratchValues[3] = -16.0; break;
                            case 5: scratchValues[2] = 80.0; scratchValues[3] = -16.0; break;
                            }
                            bullets[2002].counter[0] = 1;
                            bullets[2002].counter[2] = 1;
                            bullets[2002].counter[3] = -scratchCounters[1];
                            bullets[2002].counter[5] = scratchCounters[2];
                            bullets[2002].counter[9] = (int)scratchValues[2];
                            bullets[2002].counter[8] = 0;
                            bullets[2002].x = scratchValues[2];
                            bullets[2002].y = scratchValues[3];
                            bullets[2002].count = 0;
                            switch (scratchCounters[1])
                            {
                            case 0: scratchValues[2] = 192.0; scratchValues[3] = -16.0; break;
                            case 1: scratchValues[2] = 192.0; scratchValues[3] = -16.0; break;
                            case 2: scratchValues[2] = 192.0; scratchValues[3] = -16.0; break;
                            case 3: scratchValues[2] = 192.0; scratchValues[3] = -16.0; break;
                            case 4: scratchValues[2] = 192.0; scratchValues[3] = -16.0; break;
                            case 5: scratchValues[2] = 192.0; scratchValues[3] = -16.0; break;
                            }
                            bullets[2004].counter[0] = 2;
                            bullets[2004].counter[5] = scratchCounters[2];
                            bullets[2004].counter[9] = (int)scratchValues[2];
                            bullets[2004].counter[8] = 0;
                            bullets[2004].x = scratchValues[2];
                            bullets[2004].y = scratchValues[3];
                            bullets[2004].count = 0;
                            scratchCounters[1]++;
                        }
                    }
                    else if (sceneFrame <=4400)
                    {
                        if (sceneFrame == 3300)
                        {
                            int slot = 2000;
                            scratchValues[2] = -16.0;
                            scratchValues[3] = 100.0;
                            scratchCounters[2] = 83;
                            bullets[slot].counter[0] = 3;
                            bullets[slot].counter[2] = -1;
                            bullets[slot].counter[3] = scratchCounters[1];
                            bullets[slot].counter[5] = scratchCounters[2];
                            bullets[slot].counter[9] = (int)scratchValues[3];
                            bullets[slot].counter[8] = 0;
                            bullets[slot].x = scratchValues[2];
                            bullets[slot].y = scratchValues[3];
                            bullets[slot].count = 0;
                        }
                        else if (sceneFrame == 3500)
                        {
                            int slot = 2001;
                            scratchValues[2] = 400.0;
                            scratchValues[3] = 348.0;
                            scratchCounters[2] = 83;
                            bullets[slot].counter[0] = 3;
                            bullets[slot].counter[2] = 1;
                            bullets[slot].counter[3] = -scratchCounters[1];
                            bullets[slot].counter[5] = scratchCounters[2];
                            bullets[slot].counter[9] = (int)scratchValues[3];
                            bullets[slot].counter[8] = 0;
                            bullets[slot].x = scratchValues[2];
                            bullets[slot].y = scratchValues[3];
                            bullets[slot].count = 0;
                        }
                        else if (sceneFrame == 3600)
                        {
                            int slot = 2005;
                            scratchValues[2] = 400.0;
                            scratchValues[3] = 224.0;
                            scratchCounters[2] = 83;
                            bullets[slot].counter[0] = 4;
                            bullets[slot].counter[5] = scratchCounters[2];
                            bullets[slot].counter[6] = -scratchCounters[1];
                            bullets[slot].counter[7] = nextSequenceValue(7);
                            bullets[slot].counter[9] = (int)scratchValues[3];
                            bullets[slot].counter[8] = 0;
                            bullets[slot].x = scratchValues[2];
                            bullets[slot].y = scratchValues[3];
                            bullets[slot].count = 0;
                            scratchCounters[1]++;
                        }
                        else if (sceneFrame == 3700)
                        {
                            int slot = 2002;
                            scratchValues[2] = -16.0;
                            scratchValues[3] = 100.0;
                            scratchCounters[2] = 83;
                            bullets[slot].counter[0] = 3;
                            bullets[slot].counter[2] = -1;
                            bullets[slot].counter[3] = scratchCounters[1];
                            bullets[slot].counter[5] = scratchCounters[2];
                            bullets[slot].counter[9] = (int)scratchValues[3];
                            bullets[slot].counter[8] = 0;
                            bullets[slot].value[1] = nextSequenceValue(6283.0)*0.001;
                            bullets[slot].x = scratchValues[2];
                            bullets[slot].y = scratchValues[3];
                            bullets[slot].count = 0;
                        }
                        else if (sceneFrame == 3800)
                        {
                            int slot = 2003;
                            scratchValues[2] = -16.0;
                            scratchValues[3] = 224.0;
                            scratchCounters[2] = 83;
                            bullets[slot].counter[0] = 4;
                            bullets[slot].counter[5] = scratchCounters[2];
                            bullets[slot].counter[6] = scratchCounters[1];
                            bullets[slot].counter[7] = nextSequenceValue(7);
                            bullets[slot].counter[9] = (int)scratchValues[3];
                            bullets[slot].counter[8] = 0;
                            bullets[slot].x = scratchValues[2];
                            bullets[slot].y = scratchValues[3];
                            bullets[slot].count = 0;
                        }
                        else if (sceneFrame == 3900)
                        {
                            int slot = 2000;
                            scratchValues[2] = 400.0;
                            scratchValues[3] = 348.0;
                            scratchCounters[2] = 83;
                            bullets[slot].counter[0] = 3;
                            bullets[slot].counter[2] = 1;
                            bullets[slot].counter[3] = -scratchCounters[1];
                            bullets[slot].counter[5] = scratchCounters[2];
                            bullets[slot].counter[9] = (int)scratchValues[3];
                            bullets[slot].counter[8] = 0;
                            bullets[slot].value[1] = nextSequenceValue(6283.0)*0.001;
                            bullets[slot].x = scratchValues[2];
                            bullets[slot].y = scratchValues[3];
                            bullets[slot].count = 0;
                        }
                        else if (sceneFrame == 4000)
                        {
                            int slot = 2004;
                            scratchValues[2] = 400.0;
                            scratchValues[3] = 224.0;
                            scratchCounters[2] = 83;
                            bullets[slot].counter[0] = 4;
                            bullets[slot].counter[5] = scratchCounters[2];
                            bullets[slot].counter[6] = -scratchCounters[1];
                            bullets[slot].counter[7] = nextSequenceValue(7);
                            bullets[slot].counter[9] = (int)scratchValues[3];
                            bullets[slot].counter[8] = 0;
                            bullets[slot].x = scratchValues[2];
                            bullets[slot].y = scratchValues[3];
                            bullets[slot].count = 0;
                            scratchCounters[1]++;
                        }
                        else if (sceneFrame == 4100)
                        {
                            int slot = 2001;
                            scratchValues[2] = -16.0;
                            scratchValues[3] = 100.0;
                            scratchCounters[2] = 83;
                            bullets[slot].counter[0] = 3;
                            bullets[slot].counter[2] = -1;
                            bullets[slot].counter[3] = scratchCounters[1];
                            bullets[slot].counter[5] = scratchCounters[2];
                            bullets[slot].counter[6] = nextSequenceValue(1);
                            bullets[slot].counter[9] = (int)scratchValues[3];
                            bullets[slot].counter[8] = 0;
                            bullets[slot].value[0] = nextSequenceValue(6)*5-15;
                            bullets[slot].value[1] = 0.0;
                            bullets[slot].x = scratchValues[2];
                            bullets[slot].y = scratchValues[3];
                            bullets[slot].count = 0;
                        }
                        else if (sceneFrame == 4200)
                        {
                            int slot = 2005;
                            scratchValues[2] = -16.0;
                            scratchValues[3] = 224.0;
                            scratchCounters[2] = 83;
                            bullets[slot].counter[0] = 4;
                            bullets[slot].counter[5] = scratchCounters[2];
                            bullets[slot].counter[6] = scratchCounters[1];
                            bullets[slot].counter[7] = nextSequenceValue(7);
                            bullets[slot].counter[9] = (int)scratchValues[3];
                            bullets[slot].counter[8] = 0;
                            bullets[slot].x = scratchValues[2];
                            bullets[slot].y = scratchValues[3];
                            bullets[slot].count = 0;
                        }
                        else if (sceneFrame == 4300)
                        {
                            int slot = 2002;
                            scratchValues[2] = 400.0;
                            scratchValues[3] = 348.0;
                            scratchCounters[2] = 83;
                            bullets[slot].counter[0] = 3;
                            bullets[slot].counter[2] = 1;
                            bullets[slot].counter[3] = -scratchCounters[1];
                            bullets[slot].counter[5] = scratchCounters[2];
                            bullets[slot].counter[9] = (int)scratchValues[3];
                            bullets[slot].counter[8] = 0;
                            bullets[slot].value[0] = 40.0;
                            bullets[slot].x = scratchValues[2];
                            bullets[slot].y = scratchValues[3];
                            bullets[slot].count = 0;
                        }
                        else if (sceneFrame == 4400)
                        {
                            int slot = 2003;
                            scratchValues[2] = 400.0;
                            scratchValues[3] = 224.0;
                            scratchCounters[2] = 83;
                            bullets[slot].counter[0] = 4;
                            bullets[slot].counter[5] = scratchCounters[2];
                            bullets[slot].counter[6] = -scratchCounters[1];
                            bullets[slot].counter[7] = nextSequenceValue(7);
                            bullets[slot].counter[9] = (int)scratchValues[3];
                            bullets[slot].counter[8] = 0;
                            bullets[slot].x = scratchValues[2];
                            bullets[slot].y = scratchValues[3];
                            bullets[slot].count = 0;
                            scratchCounters[1]++;
                        }
                    }
                    else
                    {
                        if (sceneFrame >= 4588 && sceneFrame <= 4800)
                        {
                            for (int i=0; i<3000; i++)
                            {
                                if (bullets[i].active == 1 && bullets[i].kind == 21 && bullets[i].blue == 255)
                                {
                                    if (bullets[i].x+20.0 >= (4800-sceneFrame)*2)
                                        clearProjectile(i,100);
                                }
                            }
                        }
                        if (sceneFrame == 4800)
                        {
                            clearAllProjectiles(100);
                            nextSequenceValue(6283.0);
                            nextSequenceValue(6283.0);
                            scratchCounters[0] = 0;
                            scratchCounters[1] = 0;
                            scratchValues[8] = 64.0;
                            scratchValues[9] = 320.0;
                            scratchValues[2] = 192.0;
                            scratchValues[3] = nextSequenceValue(6283.0)*0.001;
                            scratchValues[4] = scratchValues[3];
                            scratchValues[5] = 0.0165;
                            scratchValues[6] = 0.0244;
                            scratchValues[7] = 80.0;
                            scratchValues[10] = 1.9;
                        }
                        else if (sceneFrame == 4860)
                        {
                            createEffect(10,GetColor(255,0,0),scratchValues[8],0.0);
                            createEffect(10,GetColor(0,0,255),scratchValues[9],0.0);
                        }
                        if (sceneFrame >= 4900)
                        {
                            if (sceneFrame%180 >= 140)
                            {
                                scratchCounters[1] = 1;
                                if (sceneFrame%180 == 140)
                                    soundRequests[44] = 1;
                            }
                            else
                            {
                                scratchCounters[1] = 0;
                                if (sceneFrame%180 == 100)
                                    createEffect(10,GetColor(255,0,255),scratchValues[2],0.0);
                                else if (sceneFrame%180 == 0)
                                    soundRequests[44] = 1;
                            }
                            DrawLine((int)(32.0+scratchValues[8]),16,(int)(32.0+scratchValues[8]),scratchCounters[0]+16,GetColor(255,0,0),1);
                            DrawLine((int)(32.0+scratchValues[9]),16,(int)(32.0+scratchValues[9]),scratchCounters[0]+16,GetColor(0,0,255),1);
                            DrawLine((int)(32.0+scratchValues[2]),16,(int)(32.0+scratchValues[2]),scratchCounters[0]+16,GetColor(255,0,255),1);
                            if (scratchCounters[0] < 448)
                                scratchCounters[0] += 8;
                            if (sceneFrame%2 == 0)
                            {
                                int leftController = allocateProjectile(0,0,255,0,0,0,255,0,41);
                                if (leftController != -1)
                                {
                                    bullets[leftController].counter[0] = 0;
                                    bullets[leftController].y = -20.0;
                                    bullets[leftController].update = 192;
                                    bullets[leftController].clearProtection = 1;
                                }
                                int rightController = allocateProjectile(0,0,0,0,255,0,255,0,41);
                                if (rightController != -1)
                                {
                                    bullets[rightController].counter[0] = 0;
                                    bullets[rightController].y = -20.0;
                                    bullets[rightController].update = 192;
                                    bullets[rightController].clearProtection = 1;
                                }
                                int linkSlot = allocateProjectile(9,0,255,0,255,2,255,0,41);
                                if (linkSlot != -1)
                                {
                                    bullets[linkSlot].x = -999999.0;
                                    bullets[linkSlot].y = -20.0;
                                    bullets[linkSlot].update = 193;
                                    bullets[linkSlot].clearProtection = 1;
                                    bullets[linkSlot].counter[0] = leftController;
                                    bullets[linkSlot].counter[1] = rightController;
                                }
                                bullets[leftController].x = sin(scratchValues[3])*scratchValues[7]+scratchValues[8];
                                bullets[rightController].x = sin(scratchValues[4])*scratchValues[7]+scratchValues[9];
                            }
                            scratchValues[8] += 0.02;
                            scratchValues[9] -= 0.02;
                            scratchValues[3] += scratchValues[5];
                            scratchValues[4] += scratchValues[6];
                            scratchValues[5] += 0.000005;
                            scratchValues[7] += 0.005;
                            scratchValues[10] += 0.0011;
                            if (sceneFrame >= 5200)
                            {
                                scratchValues[5] += 0.000034;
                                if (sceneFrame >= 5500)
                                    scratchValues[6] += 0.000035;
                            }
                        }
                    }
                }
            }
        }
        break;
    case 17:
        {
            if (player.bombTimer != 0)
            {
                bossState.specialStatus = 1;
                bossState.specialEnabled = 0;
            }
            else
            {
                bossState.specialStatus = 0;
                bossState.specialEnabled = 1;
            }
            if (sceneFrame == 1)
            {
                enemies[boss].x = 90000.0;
                enemies[boss].y = 90000.0;
                enemies[boss].update = 0;
                bossState.introMode = 2;
            }
            if (playerCharacter == 0)
            {
                if (sceneFrame == 200)
                {
                    strcpy(bossState.phaseDisplayName,"「集中豪無　白」");
                    beginBossPhase(1,62,0,146);
                    enemies[boss].update = 0;
                }
                else if (sceneFrame == 300)
                {
                    createEffect(10,GetColor(254,254,254),192.0,224.0);
                    scratchValues[0] = 0.05;
                    scratchCounters[0] = 6;
                }
                if (sceneFrame >= 340 && sceneFrame%150 == 40)
                {
                    createEffect(14,GetColor(254,254,254),192.0,224.0);
                    enemies[boss].value[0] = nextSequenceValue(6283.0)*0.001;
                    enemies[boss].value[1] = nextSequenceValue(6283.0)*0.001;
                    int slot;
                    for (int i=0; i<=15; i++)
                    {
                        for (int j=0; j<=9; j++)
                        {
                            slot = allocateProjectile(14,2,254,254,254,0,255,0,41);
                            if (slot != -1)
                            {
                                bullets[slot].update = 177;
                                bullets[slot].value[0] = enemies[boss].value[0]+j*(3.1415926535898*2.0/10.0);
                                bullets[slot].value[1] = enemies[boss].value[1];
                                bullets[slot].value[2] = 0.01;
                                bullets[slot].value[3] = 1.0;
                                bullets[slot].x = 192.0;
                                bullets[slot].y = 224.0;
                                bullets[slot].angle = bullets[slot].value[0]+sin(bullets[slot].value[1])*0.1;
                                bullets[slot].count = -2-i*5;
                            }
                        }
                        enemies[boss].value[1] += scratchValues[0];
                    }
                    scratchValues[0] *= -1.0;
                    if (sceneFrame >= 700)
                    {
                        enemies[boss].value[0] = nextSequenceValue(6283.0)*0.001;
                        double angle;
                        for (int i=0; i<scratchCounters[0]; i++)
                        {
                            slot = allocateProjectile(31,1,254,254,254,0,255,1,41);
                            if (slot != -1)
                            {
                                angle = enemies[boss].value[0]+(3.1415926535898*2.0/scratchCounters[0])*i;
                                bullets[slot].update = 178;
                                bullets[slot].value[0] = nextSequenceValue(6283.0)*0.001;
                                bullets[slot].value[1] = nextSequenceValue(1) != 0 ? nextSequenceValue(100.0)*0.0001+0.003 : -(nextSequenceValue(100.0)*0.0001+0.003);
                                bullets[slot].x = 192.0;
                                bullets[slot].y = 224.0;
                                bullets[slot].moveX = cos(angle)*0.3;
                                bullets[slot].moveY = sin(angle)*0.3;
                                bullets[slot].angle = nextSequenceValue(6283.0)*0.001;
                                bullets[slot].unknown60 = 1;
                                bullets[slot].clearProtection = 1;
                            }
                        }
                        scratchCounters[0] += 2;
                    }
                }
            }
            else if (playerCharacter == 1)
            {
                if (sceneFrame == 200)
                {
                    strcpy(bossState.phaseDisplayName,"「集中豪無　黒」");
                    beginBossPhase(1,62,0,147);
                    enemies[boss].update = 0;
                }
                else if (sceneFrame == 300)
                {
                    createEffect(13,GetColor(0,0,0),player.x,player.y);
                    scratchCounters[0] = 1;
                    scratchValues[4] = 300.0;
                }
                if (sceneFrame >= 340)
                {
                    if (sceneFrame%340 <=27)
                    {
                        if (sceneFrame%340 == 0)
                        {
                            scratchValues[0] = player.x;
                            scratchValues[1] = player.y;
                            scratchValues[2] = atan2(224.0-player.y,192.0-player.x);
                            scratchValues[3] = 0.0;
                            scratchCounters[0] *= -1;
                            scratchValues[4] -= 20.0;
                        }
                        int projectileIndex;
                        int orb;
                        double radius;
                        for (int i=0; i<=3; i++)
                        {
                            radius = i*30+160;
                            projectileIndex = allocateProjectile(14,2,0,0,0,0,255,0,41);
                            if (projectileIndex != -1)
                            {
                                bullets[projectileIndex].update = 179;
                                bullets[projectileIndex].value[0] = 0.0;
                                bullets[projectileIndex].x = cos(scratchValues[2])*radius+scratchValues[0];
                                bullets[projectileIndex].y = sin(scratchValues[2])*radius+scratchValues[1];
                                bullets[projectileIndex].angle = atan2(scratchValues[1]-bullets[projectileIndex].y,scratchValues[0]-bullets[projectileIndex].x)+(0.3-i*0.1)*scratchCounters[0];
                                bullets[projectileIndex].moveX = cos(bullets[projectileIndex].angle)*0.7;
                                bullets[projectileIndex].moveY = sin(bullets[projectileIndex].angle)*0.7;
                                bullets[projectileIndex].count = sceneFrame%340-28;
                            }
                            scratchCounters[0] *= -1;
                        }
                        for (int i=0; i<=2; i++)
                        {
                            orb = allocateProjectile(31,1,0,0,0,0,255,1,41);
                            if (orb != -1)
                            {
                                bullets[orb].update = 180;
                                bullets[orb].value[0] = 0.0;
                                bullets[orb].value[1] = nextSequenceValue(1) != 0 ? nextSequenceValue(100.0)*0.0001+0.003 : -(nextSequenceValue(100.0)*0.0001+0.003);
                                bullets[orb].x = cos(scratchValues[2])*(i*60+scratchValues[4])+scratchValues[0];
                                bullets[orb].y = sin(scratchValues[2])*(i*60+scratchValues[4])+scratchValues[1];
                                bullets[orb].moveX = -cos(bullets[projectileIndex].angle)*0.2;
                                bullets[orb].moveY = -sin(bullets[projectileIndex].angle)*0.2;
                                bullets[orb].angle = nextSequenceValue(6283.0)*0.001;
                                bullets[orb].count = sceneFrame%340-28;
                                bullets[orb].unknown60 = 1;
                                bullets[orb].clearProtection = 1;
                            }
                        }
                        scratchValues[2] += 3.1415926535898/14.0;
                    }
                    else if (sceneFrame%340 == 300)
                        createEffect(13,GetColor(0,0,0),player.x,player.y);
                }
            }
            else
            {
                if (sceneFrame == 200)
                {
                    strcpy(bossState.phaseDisplayName,"「集中豪無　虹」");
                    beginBossPhase(1,62,0,148);
                    enemies[boss].update = 0;
                    scratchCounters[1] = nextSequenceValue(5);
                }
                else if (sceneFrame == 300)
                {
                    createEffect(10,GetColor(254,254,254),20.0,20.0);
                    createEffect(10,GetColor(254,254,254),364.0,20.0);
                    scratchCounters[0] = nextSequenceValue(5);
                    scratchValues[0] = nextSequenceValue(1) != 0 ? 25.0 : -25.0;
                    scratchValues[1] = scratchValues[0] > 0.0 ? -80.0-nextSequenceValue(99.0)*0.1 : nextSequenceValue(99.0)*0.1+464.0;
                    scratchCounters[2] = 0;
                    scratchValues[2] = scratchValues[0] > 0.0 ? -30.0 : 30.0;
                    scratchValues[3] = scratchValues[0] > 0.0 ? 464 : -80;
                    scratchValues[4] = 140.0;
                    scratchCounters[3] = 2;
                    scratchCounters[4] = scratchCounters[0];
                }
                if (sceneFrame >= 340)
                {
                    if (sceneFrame%scratchCounters[3] == 0)
                    {
                        int redChannel,greenChannel,blueChannel;
                        switch (scratchCounters[0])
                        {
                        case 0: redChannel=0; greenChannel=0; blueChannel=255; break;
                        case 1: redChannel=0; greenChannel=255; blueChannel=255; break;
                        case 2: redChannel=0; greenChannel=255; blueChannel=0; break;
                        case 3: redChannel=255; greenChannel=255; blueChannel=0; break;
                        case 4: redChannel=255; greenChannel=0; blueChannel=0; break;
                        case 5: redChannel=255; greenChannel=0; blueChannel=255; break;
                        }
                        createProjectileSpread(14,2,redChannel,greenChannel,blueChannel,0,255,scratchValues[1],-8.0,1,0.0,1.9,scratchValues[0]>0.0 ? 3.1415926535898/2.0-0.1 : 3.1415926535898/2.0+0.1,1,0,1,41);
                        scratchValues[1] += scratchValues[0];
                        if (scratchValues[0] > 0.0)
                        {
                            if (384.0+scratchValues[4] < scratchValues[1])
                            {
                                scratchValues[0] *= -1.0;
                                scratchValues[1] = nextSequenceValue(249.0)*0.1+464.0;
                                scratchCounters[0]++;
                                if (scratchCounters[0] == 6)
                                    scratchCounters[0] = 0;
                            }
                        }
                        else if (0.0-scratchValues[4] > scratchValues[1])
                        {
                            scratchValues[0] *= -1.0;
                            scratchValues[1] = -80.0-nextSequenceValue(249.0)*0.1;
                            scratchCounters[0]++;
                            if (scratchCounters[0] == 6)
                                scratchCounters[0] = 0;
                        }
                    }
                    if (sceneFrame >= 2430)
                    {
                        if (sceneFrame == 3100)
                        {
                            scratchCounters[3] = 1;
                            scratchValues[4] = 350.0;
                        }
                        if (sceneFrame%100 == 0)
                        {
                            scratchCounters[1]++;
                            if (scratchCounters[1] == 6)
                                scratchCounters[1] = 0;
                            switch (scratchCounters[1])
                            {
                            case 0: backgroundValues[7]=0.0; backgroundValues[8]=0.0; backgroundValues[9]=1.0; break;
                            case 1: backgroundValues[7]=0.0; backgroundValues[8]=1.0; backgroundValues[9]=1.0; break;
                            case 2: backgroundValues[7]=0.0; backgroundValues[8]=1.0; backgroundValues[9]=0.0; break;
                            case 3: backgroundValues[7]=1.0; backgroundValues[8]=1.0; backgroundValues[9]=0.0; break;
                            case 4: backgroundValues[7]=1.0; backgroundValues[8]=0.0; backgroundValues[9]=0.0; break;
                            case 5: backgroundValues[7]=1.0; backgroundValues[8]=0.0; backgroundValues[9]=1.0; break;
                            }
                        }
                    }
                    else
                    {
                        if (sceneFrame%100 == 0)
                        {
                            scratchCounters[1]++;
                            if (scratchCounters[1] == 6)
                                scratchCounters[1] = 0;
                            switch (scratchCounters[1])
                            {
                            case 0: backgroundValues[7]=0.0; backgroundValues[8]=0.0; backgroundValues[9]=1.0; break;
                            case 1: backgroundValues[7]=0.0; backgroundValues[8]=1.0; backgroundValues[9]=1.0; break;
                            case 2: backgroundValues[7]=0.0; backgroundValues[8]=1.0; backgroundValues[9]=0.0; break;
                            case 3: backgroundValues[7]=1.0; backgroundValues[8]=1.0; backgroundValues[9]=0.0; break;
                            case 4: backgroundValues[7]=1.0; backgroundValues[8]=0.0; backgroundValues[9]=0.0; break;
                            case 5: backgroundValues[7]=1.0; backgroundValues[8]=0.0; backgroundValues[9]=1.0; break;
                            }
                            backgroundValues[7] *= 0.3;
                            backgroundValues[8] *= 0.3;
                            backgroundValues[9] *= 0.3;
                        }
                        if (sceneFrame >= 900 && sceneFrame%13 == 0)
                        {
                            int redChannel,greenChannel,blueChannel;
                            int bulletIndex;
                            switch (scratchCounters[4])
                            {
                            case 0: redChannel=0; greenChannel=0; blueChannel=255; break;
                            case 1: redChannel=0; greenChannel=255; blueChannel=255; break;
                            case 2: redChannel=0; greenChannel=255; blueChannel=0; break;
                            case 3: redChannel=255; greenChannel=255; blueChannel=0; break;
                            case 4: redChannel=255; greenChannel=0; blueChannel=0; break;
                            case 5: redChannel=255; greenChannel=0; blueChannel=255; break;
                            }
                            for (int i=0; i<=2; i++)
                            {
                                bulletIndex = allocateProjectile(31,1,redChannel,greenChannel,blueChannel,0,255,0,41);
                                if (bulletIndex != -1)
                                {
                                    bullets[bulletIndex].update = 181;
                                    bullets[bulletIndex].value[0] = 0.0;
                                    bullets[bulletIndex].value[1] = nextSequenceValue(1) != 0 ? nextSequenceValue(100.0)*0.0001+0.003 : -(nextSequenceValue(100.0)*0.0001+0.003);
                                    bullets[bulletIndex].x = scratchValues[3]-10.0+nextSequenceValue(2000.0)*0.01;
                                    bullets[bulletIndex].y = i*40+518;
                                    bullets[bulletIndex].moveX = 0.0;
                                    bullets[bulletIndex].moveY = -0.6;
                                    bullets[bulletIndex].angle = nextSequenceValue(6283.0)*0.001;
                                    bullets[bulletIndex].unknown60 = 1;
                                    bullets[bulletIndex].clearProtection = 1;
                                }
                            }
                            scratchValues[3] += scratchValues[2];
                            if (scratchValues[2] > 0.0)
                            {
                                if (scratchValues[3] > 464.0)
                                {
                                    scratchValues[2] *= -1.0;
                                    scratchCounters[4]++;
                                    if (scratchCounters[4] == 6)
                                        scratchCounters[4] = 0;
                                }
                            }
                            else if (scratchValues[3] < -80.0)
                            {
                                scratchValues[2] *= -1.0;
                                scratchCounters[4]++;
                                if (scratchCounters[4] == 6)
                                    scratchCounters[4] = 0;
                            }
                        }
                    }
                }
            }
        }
        break;
    case 18:
        if (sceneFrame == 60 || sceneFrame == 70)
        {
            double spreadAngle = nextSequenceValue(6283.0)*0.001;
            int redChannel,greenChannel,blueChannel;
            int bulletIndex;
            double phaseAngle, velocity;
            switch (playerCharacter)
            {
            case 0: redChannel=254; greenChannel=254; blueChannel=254; break;
            case 1: redChannel=0; greenChannel=0; blueChannel=0; break;
            case 2: redChannel=(int)backgroundValues[7]*255; greenChannel=(int)backgroundValues[8]*255; blueChannel=(int)backgroundValues[9]*255; break;
            }
            for (int i=0; i<=31; i++)
            {
                bulletIndex = allocateProjectile(31,3,redChannel,greenChannel,blueChannel,0,255,1,41);
                if (bulletIndex != -1)
                {
                    phaseAngle = i*(3.1415926535898/16.0)+spreadAngle+nextSequenceValue(50.0)*0.001-0.1;
                    bullets[bulletIndex].update = 178;
                    bullets[bulletIndex].value[0] = nextSequenceValue(6283.0)*0.001;
                    bullets[bulletIndex].value[1] = nextSequenceValue(1) != 0 ? nextSequenceValue(200.0)*0.0001-0.01 : -nextSequenceValue(200.0)*0.0001-0.01;
                    velocity = nextSequenceValue(100.0)*0.003+0.6;
                    bullets[bulletIndex].moveX = cos(phaseAngle)*velocity;
                    bullets[bulletIndex].moveY = sin(phaseAngle)*velocity;
                    bullets[bulletIndex].x = bullets[bulletIndex].moveX*4.0+192.0;
                    bullets[bulletIndex].y = bullets[bulletIndex].moveY*4.0+224.0;
                    bullets[bulletIndex].angle = nextSequenceValue(6283.0)*0.001;
                    bullets[bulletIndex].unknown60 = 1;
                    bullets[bulletIndex].clearProtection = 1;
                }
            }
        }
        else if (sceneFrame == 80)
        {
            enemies[boss].x = 192.0;
            enemies[boss].y = 224.0;
            bossState.introMode = 2;
        }
        else if (sceneFrame == 180)
        {
            sceneProgress++;
            sceneFrame = 0;
        }
        break;
    case 19:
        {
            if (sceneFrame == 40)
            {
                nextBulletSlot[0] = 0;
                nextBulletSlot[1] = 0;
                nextBulletSlot[2] = 1000;
                nextBulletSlot[3] = 2000;
                enemies[boss].update = 17;
                enemies[boss].value[0] = 192.0;
                enemies[boss].value[1] = 224.0;
                enemies[boss].value[2] = 20.0;
                enemies[boss].value[3] = 20.0;
                beginBossPhase(0,70,sceneMultiplier*23000,-10);
                scratchValues[0] = 0.0045;
                scratchValues[3] = -0.009;
                scratchValues[10] = 210.0;
                scratchCounters[0] = 18;
                scratchCounters[1] = 6;
                scratchValues[1] = scratchValues[3]-(scratchValues[0]-scratchValues[3])*scratchCounters[0]/scratchCounters[1];
                scratchValues[2] = scratchValues[3]-(scratchValues[0]-scratchValues[3])*scratchCounters[0]/scratchCounters[2];
                scratchValues[4] = 0.0;
                createEffect(10,GetColor(32,32,32),192.0,224.0);
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            else if (sceneFrame == 80)
                createProjectileSpread(2,3,0,0,0,0,255,192.0,224.0,16,3.1415926535898/8.0,1.1,0.0,0,0,1,41);
            else if (sceneFrame == 170)
            {
                createEffect(10,GetColor(255,255,255),192.0,224.0);
                enemies[boss].unknown44 = 3;
                enemies[boss].unknown48 = 0;
                enemies[boss].unknown52 = 0;
            }
            else if (sceneFrame == 210)
            {
                int bulletIndex;
                int parent = allocateProjectile(26,1,255,255,255,2,255,1,41);
                if (parent != -1)
                {
                    bullets[parent].x = 192.0;
                    bullets[parent].y = 224.0;
                    bullets[parent].update = 123;
                    bullets[parent].angle = 0.0;
                    bullets[parent].clearProtection = 1;
                }
                for (int i=0; i<scratchCounters[0]; i++)
                {
                    for (int j=0; j<=2; j++)
                    {
                        bulletIndex = allocateProjectile(1,2,255,255,255,0,255,1,41);
                        if (bulletIndex != -1)
                        {
                            bullets[bulletIndex].counter[0] = parent;
                            bullets[bulletIndex].counter[1] = i;
                            bullets[bulletIndex].value[0] = (3.1415926535898*2.0/scratchCounters[0])*bullets[bulletIndex].counter[1];
                            bullets[bulletIndex].value[1] = j*20.0+100.0;
                            bullets[bulletIndex].angle = bullets[bullets[bulletIndex].counter[0]].angle+bullets[bulletIndex].value[0];
                            bullets[bulletIndex].x = bullets[bullets[bulletIndex].counter[0]].x+cos(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                            bullets[bulletIndex].y = bullets[bullets[bulletIndex].counter[0]].y+sin(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                            bullets[bulletIndex].update = 118;
                            bullets[bulletIndex].clearProtection = 1;
                        }
                    }
                }
            }
            else if (sceneFrame == 260)
            {
                int redChannel,greenChannel,blueChannel;
                double theta;
                for (int i=0; i<=2; i++)
                {
                    switch(i)
                    {
                    case 0: redChannel=0; greenChannel=255; blueChannel=0; break;
                    case 1: redChannel=255; greenChannel=0; blueChannel=0; break;
                    case 2: redChannel=0; greenChannel=0; blueChannel=255; break;
                    }
                    theta = i*(3.1415926535898*2.0/3.0)+(-3.1415926535898/2.0);
                    createEffect(10,GetColor(redChannel,greenChannel,blueChannel),cos(theta)*scratchValues[10]+192.0,sin(theta)*scratchValues[10]+224.0);
                }
                createEffect(10,GetColor(0,0,0),192.0,224.0);
                createEffect(10,GetColor(0,255,255),cos(3.1415926535898*4.0/3.0)*170.0+192.0,sin(3.1415926535898*4.0/3.0)*170.0+224.0);
                createEffect(10,GetColor(255,255,0),cos(3.1415926535898*4.0/3.0)*170.0+192.0+cos(-3.1415926535898/6.0)*140.0,sin(3.1415926535898*4.0/3.0)*170.0+224.0+sin(-3.1415926535898/6.0)*140.0);
                createEffect(10,GetColor(255,0,255),317.0,164.0);
            }
            else if (sceneFrame == 300)
            {
                int parent;
                int bulletIndex;
                int redChannel,greenChannel,blueChannel;
                double theta;
                for (int i=0; i<=2; i++)
                {
                    switch(i)
                    {
                    case 0: redChannel=0; greenChannel=255; blueChannel=0; break;
                    case 1: redChannel=255; greenChannel=0; blueChannel=0; break;
                    case 2: redChannel=0; greenChannel=0; blueChannel=255; break;
                    }
                    theta = i*(3.1415926535898*2.0/3.0)+(-3.1415926535898/2.0);
                    parent = allocateProjectile(18,1,redChannel,greenChannel,blueChannel,2,255,1,41);
                    if (parent != -1)
                    {
                        bullets[parent].x = cos(theta)*scratchValues[10]+192.0;
                        bullets[parent].y = sin(theta)*scratchValues[10]+224.0;
                        bullets[parent].update = 124;
                        bullets[parent].angle = theta;
                        bullets[parent].value[0] = theta;
                        bullets[parent].clearProtection = 1;
                    }
                    for (int j=0; j<scratchCounters[1]; j++)
                    {
                        for (int k=0; k<=2; k++)
                        {
                            bulletIndex = allocateProjectile(1,2,redChannel,greenChannel,blueChannel,0,255,1,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].counter[0] = parent;
                                bullets[bulletIndex].counter[1] = j;
                                bullets[bulletIndex].value[0] = (3.1415926535898*2.0/scratchCounters[1])*bullets[bulletIndex].counter[1];
                                bullets[bulletIndex].value[1] = k*20.0+50.0;
                                bullets[bulletIndex].angle = bullets[bullets[bulletIndex].counter[0]].angle+bullets[bulletIndex].value[0];
                                bullets[bulletIndex].x = bullets[bullets[bulletIndex].counter[0]].x+cos(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                                bullets[bulletIndex].y = bullets[bullets[bulletIndex].counter[0]].y+sin(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                                bullets[bulletIndex].update = 118;
                                bullets[bulletIndex].clearProtection = 1;
                            }
                        }
                    }
                }
                parent = allocateProjectile(18,1,0,0,0,0,255,1,41);
                if (parent != -1)
                {
                    bullets[parent].x = 192.0;
                    bullets[parent].y = 224.0;
                    bullets[parent].update = 125;
                    bullets[parent].angle = 0.0;
                    bullets[parent].clearProtection = 1;
                }
                for (int i=0; i<scratchCounters[1]; i++)
                {
                    for (int j=0; j<=3; j++)
                    {
                        bulletIndex = allocateProjectile(1,2,0,0,0,0,255,1,41);
                        if (bulletIndex != -1)
                        {
                            bullets[bulletIndex].counter[0] = parent;
                            bullets[bulletIndex].counter[1] = i;
                            bullets[bulletIndex].value[0] = (3.1415926535898*2.0/scratchCounters[1])*bullets[bulletIndex].counter[1];
                            bullets[bulletIndex].value[1] = j*20.0+50.0;
                            bullets[bulletIndex].angle = bullets[bullets[bulletIndex].counter[0]].angle+bullets[bulletIndex].value[0];
                            bullets[bulletIndex].x = bullets[bullets[bulletIndex].counter[0]].x+cos(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                            bullets[bulletIndex].y = bullets[bullets[bulletIndex].counter[0]].y+sin(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                            bullets[bulletIndex].update = 118;
                            bullets[bulletIndex].clearProtection = 1;
                        }
                        if (i == 0 && j == 0)
                            scratchCounters[3] = bulletIndex;
                        else if (i == 3 && j == 0)
                            scratchCounters[4] = bulletIndex;
                    }
                }
                parent = allocateProjectile(18,2,0,255,255,0,255,1,41);
                if (parent != -1)
                {
                    bullets[parent].x = cos(3.1415926535898*4.0/3.0)*170.0+192.0;
                    bullets[parent].y = sin(3.1415926535898*4.0/3.0)*170.0+224.0;
                    bullets[parent].update = 126;
                    bullets[parent].angle = 3.1415926535898/6.0;
                    bullets[parent].clearProtection = 1;
                }
                for (int i=0; i<scratchCounters[1]; i++)
                {
                    for (int j=0; j<=2; j++)
                    {
                        bulletIndex = allocateProjectile(1,3,0,255,255,0,255,1,41);
                        if (bulletIndex != -1)
                        {
                            bullets[bulletIndex].counter[0] = parent;
                            bullets[bulletIndex].counter[1] = i;
                            bullets[bulletIndex].value[0] = (3.1415926535898*2.0/scratchCounters[1])*bullets[bulletIndex].counter[1];
                            bullets[bulletIndex].value[1] = j*20.0+50.0;
                            bullets[bulletIndex].angle = bullets[bullets[bulletIndex].counter[0]].angle+bullets[bulletIndex].value[0];
                            bullets[bulletIndex].x = bullets[bullets[bulletIndex].counter[0]].x+cos(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                            bullets[bulletIndex].y = bullets[bullets[bulletIndex].counter[0]].y+sin(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                            bullets[bulletIndex].update = 118;
                            bullets[bulletIndex].clearProtection = 1;
                        }
                    }
                }
                parent = allocateProjectile(2,2,255,255,0,0,255,1,41);
                if (parent != -1)
                {
                    bullets[parent].x = cos(3.1415926535898*4.0/3.0)*170.0+192.0+cos(-3.1415926535898/6.0)*140.0;
                    bullets[parent].y = sin(3.1415926535898*4.0/3.0)*170.0+224.0+sin(-3.1415926535898/6.0)*140.0;
                    bullets[parent].update = 125;
                    bullets[parent].angle = 0.0;
                    bullets[parent].clearProtection = 1;
                }
                for (int i=0; i<scratchCounters[1]; i++)
                {
                    for (int j=0; j<=2; j++)
                    {
                        bulletIndex = allocateProjectile(0,3,255,255,0,0,255,1,41);
                        if (bulletIndex != -1)
                        {
                            bullets[bulletIndex].counter[0] = parent;
                            bullets[bulletIndex].counter[1] = i;
                            bullets[bulletIndex].value[0] = (3.1415926535898*2.0/scratchCounters[1])*bullets[bulletIndex].counter[1];
                            bullets[bulletIndex].value[1] = j*10.0+30.0;
                            bullets[bulletIndex].angle = bullets[bullets[bulletIndex].counter[0]].angle+bullets[bulletIndex].value[0];
                            bullets[bulletIndex].x = bullets[bullets[bulletIndex].counter[0]].x+cos(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                            bullets[bulletIndex].y = bullets[bullets[bulletIndex].counter[0]].y+sin(bullets[bulletIndex].angle)*bullets[bulletIndex].value[1];
                            bullets[bulletIndex].update = 118;
                            bullets[bulletIndex].clearProtection = 1;
                        }
                    }
                }
                int pairedSlot;
                for (int i=1; i<12; i++)
                {
                    pairedSlot = allocateProjectile(0,3,255,0,255,0,255,1,41);
                    if (pairedSlot != -1)
                    {
                        bullets[pairedSlot].counter[0] = scratchCounters[3];
                        bullets[pairedSlot].x = -500.0;
                        bullets[pairedSlot].y = -500.0;
                        bullets[pairedSlot].value[0] = i;
                        bullets[pairedSlot].update = 127;
                        bullets[pairedSlot].clearProtection = 1;
                    }
                }
                for (int i=1; i<12; i++)
                {
                    pairedSlot = allocateProjectile(0,3,255,0,255,0,255,1,41);
                    if (pairedSlot != -1)
                    {
                        bullets[pairedSlot].counter[0] = scratchCounters[4];
                        bullets[pairedSlot].x = -500.0;
                        bullets[pairedSlot].y = -500.0;
                        bullets[pairedSlot].value[0] = i;
                        bullets[pairedSlot].update = 127;
                        bullets[pairedSlot].clearProtection = 1;
                    }
                }
            }
            if (sceneFrame >= 331 && sceneFrame <= 1000)
            {
                if (scratchValues[4] < 1.0)
                    scratchValues[4] += 0.004;
            }
            else if (sceneFrame >= 1600)
            {
                if (scratchValues[4] > -1.1)
                    scratchValues[4] -= 0.01;
            }
        }
        break;
    case 20:
        if (player.bombTimer != 0)
        {
            bossState.specialStatus = 1;
            bossState.specialEnabled = 0;
        }
        else
        {
            bossState.specialStatus = 0;
            bossState.specialEnabled = 1;
        }
        if (sceneFrame == 100)
        {
            int itemSlot;
            double angle;
            double speed;
            double theta;
            for (int i=0; i<=2; i++)
            {
                theta = nextSequenceValue(6283.0)*0.001;
                for (int j=0; j<=19; j++)
                {
                    itemSlot = findItemSlot();
                    if (itemSlot != -1)
                    {
                        items[itemSlot].active = 1;
                        items[itemSlot].collectState = 0;
                        items[itemSlot].kind = 0;
                        items[itemSlot].count = 0;
                        items[itemSlot].moveState = 0;
                        items[itemSlot].x = enemies[boss].x;
                        if (items[itemSlot].x < 0.0)
                            items[itemSlot].x = 0.0;
                        else if (items[itemSlot].x > 384.0)
                            items[itemSlot].x = 384.0;
                        items[itemSlot].y = enemies[boss].y;
                        angle = j*3.1415926535898*2.0/20.0+theta;
                        speed = (i*12+48)/20.0;
                        items[itemSlot].moveX = cos(angle)*speed;
                        items[itemSlot].moveY = sin(angle)*speed;
                        items[itemSlot].fallSpeed = -3.0;
                    }
                }
            }
            itemSlot = findItemSlot();
            if (itemSlot != -1)
            {
                items[itemSlot].active = 1;
                items[itemSlot].collectState = 0;
                items[itemSlot].kind = 1;
                items[itemSlot].count = 0;
                items[itemSlot].moveState = 0;
                items[itemSlot].x = enemies[boss].x;
                if (items[itemSlot].x < 0.0)
                    items[itemSlot].x = 0.0;
                else if (items[itemSlot].x > 384.0)
                    items[itemSlot].x = 384.0;
                items[itemSlot].y = enemies[boss].y;
                angle = 0.0;
                speed = 0.0;
                items[itemSlot].moveX = cos(angle)*speed;
                items[itemSlot].moveY = sin(angle)*speed;
                items[itemSlot].fallSpeed = -3.0;
            }
        }
        else if (sceneFrame == 130)
        {
            enemies[boss].update = 17;
            enemies[boss].value[0] = selectCharacter(192,nextSequenceValue(1)?20:364,192);
            enemies[boss].value[1] = selectCharacter(90,120,140);
            enemies[boss].value[2] = 16.0;
            enemies[boss].value[3] = 16.0;
        }
        if (playerCharacter == 0)
        {
            if (sceneFrame == 200)
            {
                strcpy(bossState.phaseDisplayName,"未来「|=L|+ｖЯ[-」");
                beginBossPhase(1,90,sceneMultiplier*27000,149);
            }
            else if (sceneFrame == 300)
            {
                createEffect(12,GetColor(255,0,0),enemies[boss].x,enemies[boss].y);
                createEffect(13,GetColor(255,0,0),player.x,player.y);
            }
            if (sceneFrame >= 340)
            {
                if (sceneFrame == 340)
                {
                    scratchValues[0] = enemies[boss].x;
                    scratchValues[1] = enemies[boss].y;
                    scratchValues[2] = player.x;
                    scratchValues[3] = player.y;
                    scratchCounters[0] = 100;
                    scratchCounters[1] = 90000;
                    scratchCounters[2] = 0;
                    createEffect(14,GetColor(255,0,0),scratchValues[0],scratchValues[1]);
                    createEffect(14,GetColor(255,0,0),scratchValues[2],scratchValues[3]);
                    int parent, bulletIndex;
                    double parentDirection = nextSequenceValue(6283.0)*0.001;
                    double innerDirection = nextSequenceValue(6283.0)*0.001;
                    for (int i=0; i<=15; i++)
                    {
                        parent = allocateProjectile(1,0,255,0,0,2,255,1,41);
                        if (parent != -1)
                        {
                            bullets[parent].value[0] = i*(3.1415926535898/8.0)+parentDirection;
                            bullets[parent].value[1] = 600.0;
                            bullets[parent].x = cos(bullets[parent].value[0])*bullets[parent].value[1]+scratchValues[2];
                            bullets[parent].y = sin(bullets[parent].value[0])*bullets[parent].value[1]+scratchValues[3];
                            bullets[parent].update = 183;
                            bullets[parent].clearProtection = 1;
                        }
                        bulletIndex = allocateProjectile(1,0,255,0,0,2,255,1,41);
                        if (bulletIndex != -1)
                        {
                            bullets[bulletIndex].counter[0] = parent;
                            bullets[bulletIndex].counter[1] = i;
                            bullets[bulletIndex].counter[2] = (i%2)*60;
                            bullets[bulletIndex].value[0] = i*(3.1415926535898/8.0)+innerDirection;
                            bullets[bulletIndex].value[1] = 50.0;
                            bullets[bulletIndex].x = cos(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[1]+scratchValues[0];
                            bullets[bulletIndex].y = sin(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[1]+scratchValues[1];
                            bullets[bulletIndex].update = 182;
                            bullets[bulletIndex].clearProtection = 1;
                        }
                    }
                }
                approachValue(&scratchValues[0],enemies[boss].x,100.0);
                approachValue(&scratchValues[1],enemies[boss].y,100.0);
                approachValue(&scratchValues[2],enemies[boss].x,150.0);
                approachValue(&scratchValues[3],enemies[boss].y,150.0);
                if (sceneFrame%50 == 0)
                {
                    createProjectileSpread(16,0,255,0,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,2.0,0.0,0,0,1,41);
                    createProjectileSpread(16,0,255,0,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,1.7,3.1415926535898/16.0,0,0,1,41);
                }
                if (sceneFrame%400 == 339)
                {
                    enemies[boss].value[0] = nextSequenceValue(1600.0)*0.1+112.0;
                    enemies[boss].value[1] = nextSequenceValue(400.0)*0.1+70.0;
                }
                if (enemies[boss].health <= 9000)
                {
                    if (scratchCounters[1] > 9000)
                    {
                        clearAllProjectiles(0);
                        scratchCounters[2] = 0;
                    }
                }
                else if (enemies[boss].health <= 18000 && scratchCounters[1] > 18000)
                {
                    clearAllProjectiles(0);
                    scratchCounters[2] = 0;
                }
                scratchCounters[1] = enemies[boss].health;
                scratchCounters[2]++;
            }
        }
        else if (playerCharacter == 1)
        {
            if (sceneFrame == 200)
            {
                strcpy(bossState.phaseDisplayName,"過去「|7Д5\"|\"」");
                beginBossPhase(1,90,sceneMultiplier*33000,150);
                enemies[boss].update = 0;
                scratchCounters[1] = 90000;
            }
            if (sceneFrame >= 300)
            {
                if (sceneFrame%300 == 0)
                {
                    createEffect(12,GetColor(0,0,255),enemies[boss].x,enemies[boss].y);
                    createEffect(13,GetColor(0,0,255),player.x,player.y);
                }
                else if (sceneFrame%300 == 40)
                {
                    createEffect(14,GetColor(0,0,255),enemies[boss].x,enemies[boss].y);
                    createEffect(14,GetColor(0,0,255),player.x,player.y);
                    double x;
                    if (enemies[boss].x <= 192.0)
                        x = 364.0-nextSequenceValue(200.0)*0.1;
                    else
                        x = nextSequenceValue(200.0)*0.1+20.0;
                    scratchValues[0] = (x-enemies[boss].x)/220.0;
                    scratchValues[1] = nextSequenceValue(600.0)*0.1+90.0;
                }
                else if (sceneFrame%300 >= 80 && sceneFrame%300 <=299)
                {
                    enemies[boss].x += scratchValues[0];
                    approachValue(&enemies[boss].y,scratchValues[1],80.0);
                    if (enemies[boss].health > 22000)
                    {
                        if (sceneFrame%22 == 0)
                        {
                            int slot = allocateProjectile(1,0,0,0,255,2,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].counter[0] = 0;
                                bullets[slot].counter[1] = 0;
                                bullets[slot].value[0] = nextSequenceValue(600.0)*0.001+(-1.8707963267949002);
                                bullets[slot].value[1] = nextSequenceValue(280.0)*0.0001+(-0.014);
                                bullets[slot].x = enemies[boss].x;
                                bullets[slot].y = enemies[boss].y;
                                bullets[slot].update = 185;
                                bullets[slot].clearProtection = 1;
                            }
                        }
                    }
                    else if (enemies[boss].health > 11000)
                    {
                        if (sceneFrame%34 == 0)
                        {
                            int slot = allocateProjectile(1,0,0,0,255,2,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].counter[0] = 0;
                                bullets[slot].counter[1] = 1;
                                bullets[slot].value[0] = nextSequenceValue(500.0)*0.001+1.3207963267949;
                                bullets[slot].value[1] = nextSequenceValue(280.0)*0.0001+(-0.014);
                                bullets[slot].x = enemies[boss].x;
                                bullets[slot].y = enemies[boss].y;
                                bullets[slot].update = 185;
                                bullets[slot].clearProtection = 1;
                            }
                        }
                    }
                    else
                    {
                        if (sceneFrame%48 == 0)
                        {
                            int slot = allocateProjectile(1,0,0,0,255,2,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].counter[0] = 0;
                                bullets[slot].counter[1] = 2;
                                bullets[slot].value[0] = nextSequenceValue(600.0)*0.001+(-1.8707963267949002);
                                bullets[slot].value[1] = nextSequenceValue(280.0)*0.0001+(-0.014);
                                bullets[slot].x = enemies[boss].x;
                                bullets[slot].y = enemies[boss].y;
                                bullets[slot].update = 185;
                                bullets[slot].clearProtection = 1;
                            }
                        }
                        else if (sceneFrame%48 == 24)
                        {
                            int slot = allocateProjectile(1,0,0,0,255,2,255,1,41);
                            if (slot != -1)
                            {
                                bullets[slot].counter[0] = 0;
                                bullets[slot].counter[1] = 2;
                                bullets[slot].value[0] = nextSequenceValue(600.0)*0.001+1.2707963267949;
                                bullets[slot].value[1] = nextSequenceValue(280.0)*0.0001+(-0.014);
                                bullets[slot].x = enemies[boss].x;
                                bullets[slot].y = enemies[boss].y;
                                bullets[slot].update = 185;
                                bullets[slot].clearProtection = 1;
                            }
                        }
                    }
                }
                if (enemies[boss].health <= 11000)
                {
                    if (scratchCounters[1] > 11000)
                        clearAllProjectiles(100);
                }
                else if (enemies[boss].health <= 22000 && scratchCounters[1] > 22000)
                    clearAllProjectiles(100);
                scratchCounters[1] = enemies[boss].health;
            }
        }
        else
        {
            if (sceneFrame == 200)
            {
                strcpy(bossState.phaseDisplayName,"現在「9|`3§|=-//7」");
                beginBossPhase(1,90,sceneMultiplier*35000,151);
                enemies[boss].update = 0;
                scratchCounters[0] = 0;
                scratchCounters[1] = 90000;
            }
            if (sceneFrame >= 300)
            {
                if (enemies[boss].health > 21000)
                {
                    if (scratchCounters[0]%300 == 0)
                    {
                        createEffect(12,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
                        createEffect(13,GetColor(0,255,0),player.x,player.y);
                    }
                    else if (scratchCounters[0]%300 == 40)
                    {
                        createEffect(14,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
                        createEffect(14,GetColor(0,255,0),player.x,player.y);
                    }
                    else if (scratchCounters[0]%300 == 60)
                    {
                        int bulletIndex;
                        int gap = nextSequenceValue(5);
                        for (int i=0; i<=31; i++)
                        {
                            bulletIndex = allocateProjectile(1,0,0,0,255,2,255,0,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].value[0] = 0.0;
                                bullets[bulletIndex].value[1] = 3.1415926535898*5.0/6.0;
                                bullets[bulletIndex].value[2] = 0.0;
                                bullets[bulletIndex].value[3] = i*12+16;
                                bullets[bulletIndex].value[4] = 30.0;
                                bullets[bulletIndex].counter[0] = (i%6==gap);
                                bullets[bulletIndex].x = cos(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+192.0;
                                bullets[bulletIndex].y = sin(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+140.0;
                                bullets[bulletIndex].update = 187;
                                bullets[bulletIndex].clearProtection = 1;
                            }
                        }
                    }
                    else if (scratchCounters[0]%300 == 120)
                    {
                        int bulletIndex;
                        int gap = nextSequenceValue(5);
                        for (int i=0; i<=31; i++)
                        {
                            bulletIndex = allocateProjectile(1,0,255,0,0,2,255,0,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].value[0] = 0.0;
                                bullets[bulletIndex].value[1] = -3.1415926535898*5.0/6.0;
                                bullets[bulletIndex].value[2] = 0.0;
                                bullets[bulletIndex].value[3] = i*12+22;
                                bullets[bulletIndex].value[4] = 30.0;
                                bullets[bulletIndex].counter[0] = (i%6==gap);
                                bullets[bulletIndex].x = cos(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+192.0;
                                bullets[bulletIndex].y = sin(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+140.0;
                                bullets[bulletIndex].update = 187;
                                bullets[bulletIndex].clearProtection = 1;
                            }
                        }
                    }
                    else if (scratchCounters[0]%300 == 180)
                    {
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,2.0,0.0,0,0,1,41);
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,1.0,3.1415926535898/16.0,0,0,1,41);
                    }
                    else if (scratchCounters[0]%300 == 230)
                    {
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,1.75,0.0,0,0,1,41);
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,0.75,3.1415926535898/16.0,0,0,1,41);
                    }
                    else if (scratchCounters[0]%300 == 280)
                    {
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,1.5,0.0,0,0,1,41);
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,0.5,3.1415926535898/16.0,0,0,1,41);
                    }
                }
                else if (enemies[boss].health > 14000)
                {
                    if (scratchCounters[1] > 21000)
                    {
                        scratchCounters[0] = 0;
                        clearAllProjectiles(100);
                    }
                    if (scratchCounters[0]%440 == 0)
                    {
                        createEffect(12,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
                        createEffect(13,GetColor(0,255,0),player.x,player.y);
                    }
                    else if (scratchCounters[0]%440 == 40)
                    {
                        createEffect(14,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
                        createEffect(14,GetColor(0,255,0),player.x,player.y);
                    }
                    else if (scratchCounters[0]%440 == 60)
                    {
                        int bulletIndex;
                        int gap = nextSequenceValue(5);
                        for (int i=0; i<=31; i++)
                        {
                            bulletIndex = allocateProjectile(1,0,0,0,255,2,255,0,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].value[0] = 0.0;
                                bullets[bulletIndex].value[1] = 3.1415926535898*7.0/6.0;
                                bullets[bulletIndex].value[2] = 0.0;
                                bullets[bulletIndex].value[3] = i*12+16;
                                bullets[bulletIndex].value[4] = 60.0;
                                bullets[bulletIndex].counter[0] = (i%6==gap);
                                bullets[bulletIndex].x = cos(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+192.0;
                                bullets[bulletIndex].y = sin(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+140.0;
                                bullets[bulletIndex].update = 187;
                                bullets[bulletIndex].clearProtection = 1;
                            }
                        }
                    }
                    else if (scratchCounters[0]%440 == 280)
                    {
                        int bulletIndex;
                        int gap = nextSequenceValue(5);
                        for (int i=0; i<=31; i++)
                        {
                            bulletIndex = allocateProjectile(1,0,255,0,0,2,255,0,41);
                            if (bulletIndex != -1)
                            {
                                bullets[bulletIndex].value[0] = 0.0;
                                bullets[bulletIndex].value[1] = -3.1415926535898*7.0/6.0;
                                bullets[bulletIndex].value[2] = 0.0;
                                bullets[bulletIndex].value[3] = i*12+22;
                                bullets[bulletIndex].value[4] = 60.0;
                                bullets[bulletIndex].counter[0] = (i%6==gap);
                                bullets[bulletIndex].x = cos(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+192.0;
                                bullets[bulletIndex].y = sin(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+140.0;
                                bullets[bulletIndex].update = 187;
                                bullets[bulletIndex].clearProtection = 1;
                            }
                        }
                    }
                    else if (scratchCounters[0]%440 == 100 || scratchCounters[0]%440 == 320)
                    {
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,2.0,0.0,0,0,1,41);
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,1.0,3.1415926535898/16.0,0,0,1,41);
                    }
                    else if (scratchCounters[0]%440 == 160 || scratchCounters[0]%440 == 380)
                    {
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,1.5,0.0,0,0,1,41);
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,16,3.1415926535898/8.0,0.5,3.1415926535898/16.0,0,0,1,41);
                    }
                }
                else
                {
                    if (scratchCounters[1] > 14000)
                    {
                        scratchCounters[0] = 0;
                        clearAllProjectiles(100);
                    }
                    if (scratchCounters[0]%370 == 0)
                    {
                        createEffect(12,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
                        createEffect(13,GetColor(0,255,0),player.x,player.y);
                    }
                    else if (scratchCounters[0]%370 == 40)
                    {
                        createEffect(14,GetColor(0,255,0),enemies[boss].x,enemies[boss].y);
                        createEffect(14,GetColor(0,255,0),player.x,player.y);
                    }
                    else if (scratchCounters[0]%370 == 60)
                    {
                        int bulletIndex;
                        int gap = nextSequenceValue(2);
                        for (int i=0; i<=31; i++)
                        {
                            if (i%4 <=1)
                            {
                                bulletIndex = allocateProjectile(1,0,0,0,255,2,255,0,41);
                                if (bulletIndex != -1)
                                {
                                    bullets[bulletIndex].value[0] = 0.0;
                                    bullets[bulletIndex].value[1] = 3.1415926535898;
                                    bullets[bulletIndex].value[2] = 0.0;
                                    bullets[bulletIndex].value[3] = i*12+16;
                                    bullets[bulletIndex].value[4] = 40.0;
                                    bullets[bulletIndex].counter[0] = (i%3==gap);
                                    bullets[bulletIndex].x = cos(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+192.0;
                                    bullets[bulletIndex].y = sin(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+140.0;
                                    bullets[bulletIndex].update = 187;
                                    bullets[bulletIndex].clearProtection = 1;
                                }
                            }
                            else
                            {
                                bulletIndex = allocateProjectile(1,0,255,0,0,2,255,0,41);
                                if (bulletIndex != -1)
                                {
                                    bullets[bulletIndex].value[0] = 0.0;
                                    bullets[bulletIndex].value[1] = -3.1415926535898;
                                    bullets[bulletIndex].value[2] = 0.0;
                                    bullets[bulletIndex].value[3] = i*12+16;
                                    bullets[bulletIndex].value[4] = 40.0;
                                    bullets[bulletIndex].counter[0] = (i%3==gap);
                                    bullets[bulletIndex].x = cos(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+192.0;
                                    bullets[bulletIndex].y = sin(bullets[bulletIndex].value[0])*bullets[bulletIndex].value[2]+140.0;
                                    bullets[bulletIndex].update = 187;
                                    bullets[bulletIndex].clearProtection = 1;
                                }
                            }
                        }
                    }
                    if (scratchCounters[0]%80 == 0)
                    {
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,5,3.1415926535898*2.0/5.0,1.5,0.0,0,0,1,41);
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,5,3.1415926535898*2.0/5.0,0.7,3.1415926535898,0,0,1,41);
                        for (int i=1; i<=2; i++)
                        {
                            createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,5,3.1415926535898*2.0/5.0,1.5,i*0.04,0,0,1,41);
                            createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,5,3.1415926535898*2.0/5.0,1.5,i*-0.04,0,0,1,41);
                            createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,5,3.1415926535898*2.0/5.0,0.7,i*0.04+3.1415926535898,0,0,1,41);
                            createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,5,3.1415926535898*2.0/5.0,0.7,i*-0.04+3.1415926535898,0,0,1,41);
                        }
                    }
                    if (scratchCounters[0]%160 == 0)
                        createProjectileSpread(16,0,0,255,0,0,255,enemies[boss].x,enemies[boss].y,19,3.1415926535898*2.0/19.0,2.0,3.1415926535898/2.0,1,0,1,41);
                }
                scratchCounters[0]++;
                scratchCounters[1] = enemies[boss].health;
            }
        }
        break;
    case 21:
        if (sceneFrame == 32)
            removeBoss(0);
        else if (sceneFrame == 128)
            initializeDialogue(14);
        if (CheckStatePadOrKey(configpad.left) > 0)
            nextSequenceValue(1.0);
        if (CheckStatePadOrKey(configpad.right) > 0)
        {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if (CheckStatePadOrKey(configpad.up) > 0)
        {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if (CheckStatePadOrKey(configpad.down) > 0)
        {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        if (CheckStatePadOrKey(configpad.slow) > 0)
        {
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
            nextSequenceValue(1.0);
        }
        break;
    case 22:
        if (player.bombTimer != 0)
        {
            bossState.specialStatus = 1;
            bossState.specialEnabled = 0;
        }
        else
        {
            bossState.specialStatus = 0;
            bossState.specialEnabled = 1;
        }
        if (sceneFrame == 1)
        {
            beginBossIntro();
            bossState.introVariant = 1;
        }
        else if (sceneFrame == 30)
        {
            enemies[scratchCounters[3]].value[0] += 30.0;
            enemies[scratchCounters[4]].value[0] -= 30.0;
            enemies[scratchCounters[2]].value[1] += 40.0;
            enemies[scratchCounters[3]].value[1] += 50.0;
            enemies[scratchCounters[4]].value[1] += 50.0;
        }
        else if (sceneFrame == 100)
        {
            scratchCounters[5] = 0;
            strcpy(bossState.phaseDisplayName,"_/][|<v(_)「§[]D4(3 7!{V}3」");
            beginBossPhase(1,150,sceneMultiplier*16000,152);
            enemies[scratchCounters[3]].maxHealth = 13000;
            enemies[scratchCounters[3]].health = 13000;
            enemies[scratchCounters[4]].maxHealth = 13000;
            enemies[scratchCounters[4]].health = 13000;
        }
        else if (sceneFrame == 160)
        {
            for (int i=2; i<=4; i++)
            {
                enemies[scratchCounters[i]].update = 137;
                enemies[scratchCounters[i]].counter[1] = 0;
                enemies[scratchCounters[i]].counter[2] = 1;
                enemies[scratchCounters[i]].value[0] = nextSequenceValue(6283.0)*0.001;
                enemies[scratchCounters[i]].value[1] = nextSequenceValue(6283.0)*0.001;
                enemies[scratchCounters[i]].value[2] = i*0.0065+0.021+3.1415926535898;
                enemies[scratchCounters[i]].value[3] = i*0.0042+0.021+3.1415926535898;
                enemies[scratchCounters[i]].count = (i==2?0:60);
            }
            bullets[scratchCounters[0]].counter[1] = 1;
            bullets[scratchCounters[1]].counter[1] = 1;
        }
        break;
    case 23:
        if (sceneFrame == 1)
        {
            for (int i=2; i<=4; i++)
                enemies[scratchCounters[i]].update = 0;
            clearAllProjectiles(100);
        }
        else if (sceneFrame == 32)
        {
            bossState.specialFlag = 0;
            bossState.introMode = 0;
            startScreenShake(10,8);
            for (int i=0; i<80; i++)
            {
                if (enemies[i].active == 1)
                {
                    createEffect(1,GetColor(0,0,0),enemies[i].x,enemies[i].y);
                    enemies[i].active = 0;
                }
            }
            clearAllProjectiles(100);
        }
        else if (sceneFrame == 33)
            clearAllProjectiles(100);
        else if (sceneFrame == 196)
        {
            sceneProgress++;
            sceneFrame = 0;
        }
        break;
    case 24:
        if (sceneFrame == 128)
            initializeDialogue(15);
        break;
    case 25:
        if (sceneFrame == 1)
            awardStageClearBonus();
        else if (sceneFrame == 256)
            ending.fade = 1;
        else if (sceneFrame == 511)
        {
            pauseSceneMovies();
            stopMusic();
            scene = 10;
            returnToTitle();
            initializeTitle();
        }
        break;
    }
}

