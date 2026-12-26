#include "../shared_state.h"
#include "../modules/boss-cycle/cycle.h"
#include <math.h>
#include <string.h>
#include "../all_bindings.h"
#include "../modules/player-life/fixture.h"
#include "../modules/player-hit-graze/player-hit.h"

#include "../modules/entity-primitives/entity.h"
#include "../modules/geometry-slot/geometry.h"
#include "../scalar-helpers/scalar.h"

int enemyCollisionExtent(int category)
{
    if (category <= 4)
        return 16;
    else if (category == 5)
        return 24;
    else if (category <= 19)
        return 32;
    else
        return 16;
}

int circlesOverlap(double x1, double y1, double x2, double y2, double radius1, double radius2)
{
    double deltaX = x1 - x2;
    double deltaY = y1 - y2;
    double radius = radius1 + radius2;
    if (deltaX * deltaX + deltaY * deltaY < radius * radius)
        return 1;
    return 0;
}

int findItemSlot()
{
    for (int i = 0; i < 100; i++)
    {
        if (items[i].active == 0)
            return i;
    }
    return -1;
}

void setOptionParameters(Option *option, double rate, double secondRate, double distance, double secondDistance)
{
    option->rate = rate;
    option->secondRate = secondRate;
    option->distance = distance;
    option->secondDistance = secondDistance;
}

void checkEnemyDeath(int index)
{
    if (enemies[index].health <= 0) {
    if (enemies[index].kind >= 100) {
        enemies[index].active = 0;
        switch (enemies[index].kind - 100) {
        case 0: createEffect(0,GetColor(255,0,0),enemies[index].x,enemies[index].y);break;
        case 1: createEffect(0,GetColor(0,0,255),enemies[index].x,enemies[index].y);break;
        case 2: createEffect(0,GetColor(0,255,0),enemies[index].x,enemies[index].y);break;
        case 3: createEffect(0,GetColor(0,255,255),enemies[index].x,enemies[index].y);break;
        case 4: createEffect(0,GetColor(255,128,0),enemies[index].x,enemies[index].y);break;
        case 5: createEffect(0,GetColor(255,0,255),enemies[index].x,enemies[index].y);break;
        }
    } else if (enemies[index].kind >= 10) {
        if (sceneMode == 6 && subMode == 3 && sceneProgress == 22) {
            scratchCounters[5]++;
            if (scratchCounters[5] == 3) {
                enemies[scratchCounters[2]].update = 0;
                enemies[scratchCounters[3]].update = 0;
                enemies[scratchCounters[4]].update = 0;
                enemies[scratchCounters[2]].unknown40 = 1;
                enemies[scratchCounters[3]].unknown40 = 1;
                enemies[scratchCounters[4]].unknown40 = 1;
                enemies[scratchCounters[2]].unknown44 = 0;
                enemies[scratchCounters[3]].unknown44 = 0;
                enemies[scratchCounters[4]].unknown44 = 0;
                finishBossPhase(0);
            } else {
                int n = allocateProjectile(18,1,0,0,0,0,255,0,41);
                if (n != -1) {
                    bullets[n].x = enemies[index].x;
                    bullets[n].y = enemies[index].y;
                    bullets[n].update = 191;
                    bullets[n].value[0] = enemies[index].value[0];
                    bullets[n].value[1] = enemies[index].value[1];
                    bullets[n].value[2] = enemies[index].value[2];
                    bullets[n].value[3] = enemies[index].value[3];
                    bullets[n].value[4] = 100.0;
                    bullets[n].value[5] = player.x;
                    bullets[n].value[6] = player.y;
                    bullets[n].counter[0] = 0;
                    bullets[n].counter[1] = 180;
                    bullets[n].counter[2] = nextSequenceValue(1) * 2 - 1;
                    bullets[n].clearProtection = 1;
                }
                startScreenShake(10,8);
                createEffect(1,GetColor(0,0,0),enemies[index].x,enemies[index].y);
                enemies[index].active = 0;
            }
        } else if (sceneMode == 7 && subMode == 7 && playerCharacter == 1) {
            int n;
            double angle,radius;
            for (int i=0;i<=9;i++) {
                angle = nextSequenceValue(6283.0) * 0.001;
                radius = nextSequenceValue(1) ? nextSequenceValue(500.0) * 0.1 : nextSequenceValue(300.0) * 0.1 + 20.0;
                n = allocateProjectile(35 + (i > 4),3,255,255,255,0,255,0,41);
                if (n != -1) {
                    bullets[n].x = enemies[index].x + cos(angle) * radius;
                    bullets[n].y = enemies[index].y + sin(angle) * radius;
                    bullets[n].value[0] = nextSequenceValue(6283.0) * 0.001;
                    bullets[n].value[1] = nextSequenceValue(6283.0) * 0.001;
                    bullets[n].value[2] = nextSequenceValue(100.0) * 0.00001 + 0.009;
                    bullets[n].value[3] = nextSequenceValue(6283.0) * 0.001;
                    bullets[n].value[4] = scratchCounters[1] * 60.0 + 30.0;
                    bullets[n].value[5] = nextSequenceValue(1) ? nextSequenceValue(200.0) * 0.0001 + 0.01 : -0.01 - nextSequenceValue(200.0) * 0.0001;
                    bullets[n].value[6] = nextSequenceValue(6283.0) * 0.001;
                    bullets[n].value[7] = nextSequenceValue(300.0) * 0.0001 + 0.01;
                    bullets[n].value[8] = 4.0;
                    bullets[n].counter[0] = -1;
                    bullets[n].update = 225;
                    bullets[n].clearProtection = 1;
                }
            }
            scratchCounters[1]++;
            scratchCounters[2] = 90;
            startScreenShake(10,8);
            createEffect(1,GetColor(0,0,0),enemies[index].x,enemies[index].y);
            enemies[index].active = 0;
        } else if (bossState.specialCounter != 0 && enemies[index].maxHealth != 0) {
            finishBossPhase(0);
        }
    } else {
        enemies[index].active = 0;
        switch (enemies[index].kind) {
        case 0: createEffect(0,GetColor(255,0,0),enemies[index].x,enemies[index].y);break;
        case 1: createEffect(0,GetColor(0,0,255),enemies[index].x,enemies[index].y);break;
        case 2: createEffect(0,GetColor(0,255,0),enemies[index].x,enemies[index].y);break;
        case 3: createEffect(0,GetColor(0,255,255),enemies[index].x,enemies[index].y);break;
        case 4: createEffect(0,GetColor(255,128,0),enemies[index].x,enemies[index].y);break;
        case 5: createEffect(0,GetColor(255,0,255),enemies[index].x,enemies[index].y);break;
        }
        if (sceneMode == 5 && subMode == 3 && sceneProgress == 11 && enemies[index].unknown28 != 0) {
            switch (enemies[index].kind) {
            case 0: createProjectileSpread(4,0,255,0,0,0,255,enemies[index].x,enemies[index].y,scratchCounters[2],0.02,scratchValues[0],0,0,0,1,41);break;
            case 1: createProjectileSpread(4,0,0,0,255,0,255,enemies[index].x,enemies[index].y,scratchCounters[2],0.07,scratchValues[0],0,0,0,1,41);break;
            case 2: createProjectileSpread(4,0,0,255,0,0,255,enemies[index].x,enemies[index].y,scratchCounters[2],0.12,scratchValues[0],0,0,0,1,41);break;
            case 3: createProjectileSpread(0,0,0,255,255,0,255,enemies[index].x,enemies[index].y,scratchCounters[3],0.05,scratchValues[0],0,0,0,1,41);break;
            case 4: createProjectileSpread(1,0,255,255,0,0,255,enemies[index].x,enemies[index].y,scratchCounters[4],0.05,scratchValues[0],0,0,0,1,41);break;
            case 5: createProjectileSpread(2,0,255,0,255,2,255,enemies[index].x,enemies[index].y,scratchCounters[5],0.75,scratchValues[0],0,0,0,1,41);break;
            }
            if (player.bombTimer == 0)
                createEnemyDrops(index);
        } else {
            createEnemyDrops(index);
        }
    }
}
}

int attackOverlapsEnemy(int attack,int enemy,int left,int right,int top,int bottom)
{
    if (moving[attack].x-left > enemies[enemy].x+enemyCollisionExtent(enemies[enemy].kind) ||
        moving[attack].x+right < enemies[enemy].x-enemyCollisionExtent(enemies[enemy].kind) ||
        moving[attack].y-top > enemies[enemy].y+enemyCollisionExtent(enemies[enemy].kind) ||
        moving[attack].y+bottom < enemies[enemy].y-enemyCollisionExtent(enemies[enemy].kind))
        return 0;
    return 1;
}

void createEnemyDrops(int index)
{
    double angle,speed;
    int slot, type;
    if (enemies[index].kind >= 10) {
        double x,y;
        if (sceneMode == 6 && subMode == 3 && (sceneProgress == 17 || sceneProgress == 18)) {
            x = 192.0;
            y = 100.0;
        } else if (sceneMode == 7 && subMode == 7) {
            if (playerCharacter == 0) {
                x = 192.0;
                y = 80.0;
            } else if (playerCharacter == 1) {
                x = enemies[scratchCounters[0]].x;
                y = enemies[scratchCounters[0]].y;
            } else {
                x = 192.0;
                y = 224.0;
            }
        } else {
            x = enemies[index].x;
            y = enemies[index].y;
        }
        for (int i=0;i<=2;i++) {
            slot = findItemSlot();
            if (slot != -1) {
                items[slot].active = 1;
                items[slot].collectState = 0;
                items[slot].count = 0;
                items[slot].moveState = 0;
                if (i >= 1) {
                    items[slot].kind = 5;
                    items[slot].x = i * 48 + x - 72.0;
                    items[slot].y = y + 20.0;
                } else {
                    items[slot].kind = 7;
                    items[slot].x = x;
                    items[slot].y = y - 4.0;
                }
                items[slot].moveX = 0.0;
                items[slot].moveY = 0.0;
                items[slot].fallSpeed = -3.0;
            }
        }
        for (int i=0;i<=19;i++) {
            slot = findItemSlot();
            if (slot != -1) {
                items[slot].active = 1;
                items[slot].collectState = 0;
                items[slot].kind = 3;
                items[slot].count = 0;
                items[slot].moveState = 0;
                items[slot].x = x;
                if (items[slot].x < 0.0)
                    items[slot].x = 0.0;
                else if (items[slot].x > 384.0)
                    items[slot].x = 384.0;
                items[slot].y = y;
                angle = degreesToRadians(nextSequenceValue(359.0));
                speed = (nextSequenceValue(32.0) + 48.0) / 20.0;
                items[slot].moveX = cos(angle) * speed;
                items[slot].moveY = sin(angle) * speed;
                items[slot].fallSpeed = -3.0;
            }
        }
        for (int i=0;i<=9;i++) {
            slot = findItemSlot();
            if (slot != -1) {
                items[slot].active = 1;
                items[slot].collectState = 0;
                items[slot].kind = 0;
                items[slot].count = 0;
                items[slot].moveState = 0;
                items[slot].x = x;
                if (items[slot].x < 0.0)
                    items[slot].x = 0.0;
                else if (items[slot].x > 384.0)
                    items[slot].x = 384.0;
                items[slot].y = y;
                angle = degreesToRadians(nextSequenceValue(359.0));
                speed = (nextSequenceValue(32.0) + 48.0) / 20.0;
                items[slot].moveX = cos(angle) * speed;
                items[slot].moveY = sin(angle) * speed;
                items[slot].fallSpeed = -3.0;
            }
        }
    }
    if (enemies[index].kind == 5) {
        if (enemies[index].unknown28 >= 1) {
            for (int i=0;i<=2;i++) {
                slot = findItemSlot();
                if (slot != -1) {
                    items[slot].active = 1;
                    if (sceneMode == 5 && subMode == 3 && sceneProgress == 11)
                        items[slot].collectState = 1;
                    else
                        items[slot].collectState = 0;
                    items[slot].count = 0;
                    items[slot].moveState = 0;
                    if (i >= 1) {
                        items[slot].kind = 5;
                        items[slot].x = enemies[index].x + i * 48 - 72.0;
                        items[slot].y = enemies[index].y + 20.0;
                    } else {
                        items[slot].kind = 7;
                        items[slot].x = enemies[index].x;
                        items[slot].y = enemies[index].y - 4.0;
                    }
                    items[slot].moveX = 0.0;
                    items[slot].moveY = 0.0;
                    items[slot].fallSpeed = -3.0;
                }
            }
        }
    } else {
        switch (enemies[index].kind) {
        case 0:
            type = sceneMode == 5 && subMode == 3 && sceneProgress == 11 ? 0 : (player.power < 400 ? 0 : 4);
            break;
        case 1: type = 3; break;
        case 2: type = 4; break;
        case 3: type = 5; break;
        case 4: type = 7; break;
        default: return;
        }
        for (int i=0;i<enemies[index].unknown28;i++) {
            slot = findItemSlot();
            if (slot != -1) {
                items[slot].active = 1;
                if (sceneMode == 5 && subMode == 3 && sceneProgress == 11)
                    items[slot].collectState = 1;
                else
                    items[slot].collectState = 0;
                items[slot].kind = type;
                items[slot].count = 0;
                items[slot].moveState = 0;
                items[slot].x = enemies[index].x;
                if (items[slot].x < 0.0)
                    items[slot].x = 0.0;
                else if (items[slot].x > 384.0)
                    items[slot].x = 384.0;
                items[slot].y = enemies[index].y;
                if (enemies[index].unknown28 == 1) {
                    angle = 0.0;
                    speed = 0.0;
                } else {
                    angle = degreesToRadians(nextSequenceValue(359.0));
                    speed = nextSequenceValue(60.0) / 20.0;
                }
                items[slot].moveX = cos(angle) * speed;
                items[slot].moveY = sin(angle) * speed;
                items[slot].fallSpeed = -3.0;
            }
        }
    }
}

void scatterPlayerPowerItems()
{
    double direction = radiansToDegrees(atan2(-128.0,192.0-player.x));
    int type, slot;
    double angle;
    for (int i=0;i<=6;i++) {
        if (playerCharacter == 2) {
            if (player.power >= 400)
                type = i==3 ? 2 : (i==1 || i==5 ? 1 : 0);
            else if (player.power >= 320)
                type = i==1 || i==3 || i==5 ? 1 : 0;
            else if (player.power >= 225)
                type = i==2 || i==4 ? 1 : 0;
            else if (player.power >= 130)
                type = i==3;
            else
                type = 0;
        } else {
            if (player.power >= 400)
                type = i==1 || i==3 || i==5 ? 1 : 0;
            else if (player.power >= 300)
                type = i==2 || i==4 ? 1 : 0;
            else if (player.power >= 200)
                type = i==3;
            else
                type = 0;
        }
        slot = findItemSlot();
        if (slot != -1) {
            items[slot].active = 1;
            items[slot].collectState = 0;
            items[slot].kind = type;
            items[slot].count = 0;
            items[slot].moveState = 0;
            items[slot].x = player.x;
            items[slot].y = player.y;
            angle = degreesToRadians((i-3)*12 + direction);
            items[slot].moveX = cos(angle) * 8.0;
            items[slot].moveY = sin(angle) * 8.0;
            items[slot].fallSpeed = -3.0;
        }
    }
}

void damageEnemy(int index,int damage)
{
    soundRequests[22] = 1;
    if (enemies[index].kind >= 10 && enemies[index].kind <= 99 &&
        (bossState.phaseDuration - bossState.phaseSeconds <= bossState.damageDelay || bossState.specialStatus >= 1)) {
        if (bossState.specialStatus != 2)
            player.score += 10;
    } else {
        enemies[index].health -= damage;
        player.score += 10;
        checkEnemyDeath(index);
    }
}

void processPlayerHits()
{
    if (saveData.matchless && (practiceMode || false))
        return;

    for (int i = 0; i < 3000; i++)
    {
        if (bullets[i].active == 1 && bullets[i].unknown60 == 0 &&
            circlesOverlap(bullets[i].x, bullets[i].y, player.x, player.y,
                           bulletRadius[bullets[i].kind][0], player.optionRate))
        {
            if (bullets[i].kind == 34)
            {
                if (bullets[i].counter[9] == 0)
                {
                    bullets[i].counter[9] = 1;
                    player.graze++;
                    player.score += 10;
                    soundRequests[14] = 1;
                    if (player.fieldMeterPosition-- <= 0)
                    {
                        if (player.lives-- <= 0)
                        {
                            suppressMusicBanner = 5;
                            menuValues[MENU_STATE] = 0;
                            menuValues[MENU_PAUSE_SELECTION] = 0;
                        }
                        else
                            player.fieldMeterPosition += 64;
                    }
                }
            }
            else
            {
                if (bullets[i].unknown20-- == 0)
                {
                    bullets[i].unknown20 = 60;
                    player.graze++;
                    player.score += 10;
                    soundRequests[14] = 1;
                    if (player.graze % player.optionPeriod == 0)
                        player.fieldMeterPosition++;
                }
            }
            if (true)
            {
                if (circlesOverlap(bullets[i].x, bullets[i].y, player.x, player.y,
                                   bulletRadius[bullets[i].kind][1], player.optionRate))
                {
                    clearProjectile(i, 0);
                    if (player.state == 0 && player.invulnerabilityTimer == 0)
                    {
                        player.state = 1;
                        player.stateFrame = 0;
                        soundRequests[11] = 1;
                        return;
                    }
                }
            }
        }
    }

    if (player.state != 0 || player.invulnerabilityTimer != 0)
        return;

    for (int j = 0; j < 80; j++)
    {
        if (enemies[j].active == 1 && enemies[j].unknown40 == 0)
        {
            if (circlesOverlap(enemies[j].x, enemies[j].y, player.x, player.y,
                               enemyCollisionExtent(enemies[j].kind) - 8, player.optionRate))
            {
                player.state = 1;
                player.stateFrame = 0;
                soundRequests[11] = 1;
                return;
            }
        }
    }

    if (((sceneMode == 4 && subMode == 3) ||
         (sceneMode == 5 && subMode == 1 && sceneProgress == 5) ||
         (sceneMode == 5 && subMode == 3 && sceneProgress == 11) ||
         (sceneMode == 6 && subMode == 3 && (sceneProgress == 9 || sceneProgress == 14)) ||
         (sceneMode == 7 && subMode == 5 && sceneProgress == 1 && playerCharacter != 2)) &&
        bossState.specialCounter == 2 && markBubblesContainingPlayer() == 0)
    {
        player.state = 1;
        player.stateFrame = 0;
        soundRequests[11] = 1;
    }
}

void initializeOptions(int first, int count)
{
    int i;
    switch (playerCharacter * 10 + playerShot) {
    case 0:
        for (i = first; i < count; i++) {
            options[i].currentOffsetX = 0.0;
            options[i].currentOffsetY = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        if (count >= 4) {
            setOptionParameters(&options[0], -16, -20, -32, 0);
            setOptionParameters(&options[1], 16, -20, 32, 0);
            setOptionParameters(&options[2], -8, -32, -16, -32);
            setOptionParameters(&options[3], 8, -32, 16, -32);
        } else if (count >= 3) {
            setOptionParameters(&options[0], -16, -20, -32, 0);
            setOptionParameters(&options[1], 16, -20, 32, 0);
            setOptionParameters(&options[2], 0, -32, 0, -32);
        } else if (count >= 2) {
            setOptionParameters(&options[0], -16, -20, -32, 0);
            setOptionParameters(&options[1], 16, -20, 32, 0);
        } else {
            setOptionParameters(&options[0], 0, -32, 0, -32);
        }
        break;
    case 1:
        for (i = first; i < count; i++) {
            options[i].currentOffsetX = 0.0;
            options[i].currentOffsetY = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        if (count >= 4) {
            setOptionParameters(&options[0], -16, 20, -32, 0);
            setOptionParameters(&options[1], 16, 20, 32, 0);
            setOptionParameters(&options[2], -8, 32, -16, 32);
            setOptionParameters(&options[3], 8, 32, 16, 32);
        } else if (count >= 3) {
            setOptionParameters(&options[0], -16, 20, -32, 0);
            setOptionParameters(&options[1], 0, 32, 0, 32);
            setOptionParameters(&options[2], 16, 20, 32, 0);
        } else if (count >= 2) {
            setOptionParameters(&options[0], -16, 20, -32, 0);
            setOptionParameters(&options[1], 16, 20, 32, 0);
        } else {
            setOptionParameters(&options[0], 0, 32, 0, 32);
        }
        break;
    case 2:
        for (i = first; i < count; i++) {
            options[i].currentOffsetX = 0.0;
            options[i].currentOffsetY = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        if (count >= 4)
            options[0].distance = 0.5;
        else if (count >= 3)
            options[0].distance = 2.0 / 3;
        else if (count >= 2)
            options[0].distance = 1.0;
        break;
    case 10:
        for (i = first; i < count; i++) {
            options[i].x = player.x;
            options[i].y = player.y;
        }
        break;
    case 11:
        for (i = first; i < count; i++) {
            options[i].currentOffsetX = 0.0;
            options[i].currentOffsetY = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        if (count >= 4) {
            setOptionParameters(&options[0], -16, 0, -32, 0);
            setOptionParameters(&options[1], 16, 0, 32, 0);
            setOptionParameters(&options[2], -8, -32, -8, -32);
            setOptionParameters(&options[3], 8, -32, 8, -32);
        } else if (count >= 3) {
            setOptionParameters(&options[0], -16, 0, -32, 0);
            setOptionParameters(&options[1], 16, 0, 32, 0);
            setOptionParameters(&options[2], 0, -32, 0, -32);
        } else if (count >= 2) {
            setOptionParameters(&options[0], -16, 0, -32, 0);
            setOptionParameters(&options[1], 16, 0, 32, 0);
        } else {
            setOptionParameters(&options[0], 0, -32, 0, -32);
        }
        break;
    case 12:
        for (i = first; i < count; i++) {
            options[i].currentOffsetX = 0.0;
            options[i].currentOffsetY = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        if (count >= 4) {
            setOptionParameters(&options[0], -0.08, 64, -0.39, 64);
            setOptionParameters(&options[1], 0.08, 64, 0.39, 64);
            setOptionParameters(&options[2], -0.24, 64, -1.17, 64);
            setOptionParameters(&options[3], 0.24, 64, 1.17, 64);
        } else if (count >= 3) {
            setOptionParameters(&options[0], 0.0, 64, 0.0, 64);
            setOptionParameters(&options[1], -0.16, 64, -0.78, 64);
            setOptionParameters(&options[2], 0.16, 64, 0.78, 64);
        } else if (count >= 2) {
            setOptionParameters(&options[0], -0.08, 64, -0.39, 64);
            setOptionParameters(&options[1], 0.08, 64, 0.39, 64);
        } else {
            setOptionParameters(&options[0], 0.0, 64, 0.0, 64);
        }
        break;
    case 20:
        if (count >= 4)
            options[0].historyX[0] = 32.0;
        else if (count >= 3)
            options[0].historyX[0] = 24.0;
        else if (count >= 2)
            options[0].historyX[0] = 16.0;
        else
            options[0].historyX[0] = 8.0;
        break;
    case 21:
        for (i = first; i < count; i++)
            options[i].currentOffsetY = 0.0;
        if (count >= 4) {
            options[0].historyX[0] = 2.0;
            options[1].historyX[0] = 2.0;
            options[2].historyX[0] = 3.0;
            options[3].historyX[0] = 4.0;
            options[0].historyX[1] = 4.0;
            options[1].historyX[1] = 5.0;
            options[2].historyX[1] = 6.0;
            options[3].historyX[1] = 7.0;
            setOptionParameters(&options[0], 0, 112, 0, 208);
            setOptionParameters(&options[1], 0, 96, 0, 160);
            setOptionParameters(&options[2], 0, 80, 0, 112);
            setOptionParameters(&options[3], 0, 64, 0, 64);
        } else if (count >= 3) {
            options[0].historyX[0] = 2.0;
            options[1].historyX[0] = 2.0;
            options[2].historyX[0] = 3.0;
            options[0].historyX[1] = 4.0;
            options[1].historyX[1] = 5.0;
            options[2].historyX[1] = 6.0;
            setOptionParameters(&options[0], 0, 96, 0, 160);
            setOptionParameters(&options[1], 0, 80, 0, 112);
            setOptionParameters(&options[2], 0, 64, 0, 64);
        } else if (count >= 2) {
            options[0].historyX[0] = 2.0;
            options[1].historyX[0] = 2.0;
            options[0].historyX[1] = 4.0;
            options[1].historyX[1] = 5.0;
            setOptionParameters(&options[0], 0, 80, 0, 112);
            setOptionParameters(&options[1], 0, 64, 0, 64);
        } else {
            options[0].historyX[0] = 2.0;
            options[0].historyX[1] = 4.0;
            setOptionParameters(&options[0], 0, 64, 0, 64);
        }
        break;
    case 22:
        for (i = first; i < count; i++) {
            options[i].currentOffsetX = 0.0;
            options[i].x = player.x;
            options[i].y = player.y;
        }
        break;
    }
}

void processCollisions()
{
    processBombHits();
    checkPlayerAttackHits();
    processPlayerHits();
    collectItems();
}

void checkPlayerAttackHits()
{
    int i,j;
    for(i=0;i<20;i++) {
        if(small[i].active==1) {
            for(j=0;j<80;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                    if(enemies[j].y+enemyCollisionExtent(enemies[j].kind) < small[i].y-32 ||
                       enemies[j].x+enemyCollisionExtent(enemies[j].kind) < small[i].x-6 ||
                       small[i].x+6 < enemies[j].x-enemyCollisionExtent(enemies[j].kind) ||
                       small[i].y+32 < enemies[j].y-enemyCollisionExtent(enemies[j].kind))
                        continue;
                    small[i].active=0;
                    damageEnemy(j,small[i].damage);
                    break;
                }
            }
        }
    }
    switch(playerCharacter*10+playerShot) {
    case 0:
        for(i=0;i<40;i++) {
            if(moving[i].active==1) {
                for(j=0;j<80;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) && attackOverlapsEnemy(i,j,4,4,32,32)) {
                        moving[i].active=0;
                        damageEnemy(j,moving[i].damage);
                        break;
                    }
                }
            }
        }
        break;
    case 1:
        for(i=0;i<=3;i++) {
            j=options[i].targetEnemy;
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                int k,l;
                for(l=0;l<20;l++) {
                    k=i*20+l;
                    if(moving[k].active==1 && attackOverlapsEnemy(k,j,2,2,2,2)) {
                        moving[k].active=0;
                        damageEnemy(j,moving[k].damage);
                    }
                }
            }
        }
        break;
    case 2:
        for(i=0;i<40;i++) {
            if(moving[i].active==1) {
                for(j=0;j<80;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) && attackOverlapsEnemy(i,j,16,16,16,16)) {
                        moving[i].active=0;
                        damageEnemy(j,moving[i].damage);
                        break;
                    }
                }
            }
        }
        break;
    case 10:
        for(i=0;i<40;i++) {
            if(moving[i].active==1) {
                for(j=0;j<80;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) && attackOverlapsEnemy(i,j,8,8,8,8)) {
                        moving[i].active=0;
                        damageEnemy(j,moving[i].damage);
                        break;
                    }
                }
            }
        }
        break;
    case 11:
        if(CheckStatePadOrKey(configpad.shot) && dialogue.lineStep==0) {
            int optionCount;
            optionCount=(int)floor(player.power*0.01);
            for(i=0;i<optionCount;i++) {
                for(j=0;j<80;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                        if(enemies[j].x+enemyCollisionExtent(enemies[j].kind) < options[i].x-2 ||
                           options[i].x+2 < enemies[j].x-enemyCollisionExtent(enemies[j].kind) ||
                           options[i].y+8 < enemies[j].y-enemyCollisionExtent(enemies[j].kind))
                            continue;
                        damageEnemy(j,2);
                    }
                }
            }
        }
        break;
    case 12:
        for(i=0;i<40;i++) {
            if(moving[i].active==1) {
                for(j=0;j<80;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) && attackOverlapsEnemy(i,j,8,8,8,8)) {
                        moving[i].active=0;
                        damageEnemy(j,moving[i].damage);
                        break;
                    }
                }
            }
        }
        break;
    case 20:
        if(CheckStatePadOrKey(configpad.shot) && CheckStatePadOrKey(configpad.slow)==0 && player.power>=100 && dialogue.lineStep==0) {
            int damage;
            damage=(int)ceil(options[0].historyX[0]/(countEnemiesInsidePlayfield()*0.2+1.0));
            if(player.bombTimer!=0) damage=(int)ceil(damage*0.5);
            for(i=0;i<=2;i++) {
                for(j=0;j<80;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) &&
                       circlesOverlap(options[i].x,options[i].y,enemies[j].x,enemies[j].y,60,enemyCollisionExtent(enemies[j].kind)))
                        damageEnemy(j,damage);
                }
            }
        }
        for(i=0;i<80;i++) {
            if(moving[i].active==1) {
                for(j=0;j<80;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j) && attackOverlapsEnemy(i,j,8,8,8,8)) {
                        moving[i].active=0;
                        damageEnemy(j,moving[i].damage);
                        break;
                    }
                }
            }
        }
        break;
    case 21:
        if(CheckStatePadOrKey(configpad.shot) && dialogue.lineStep==0) {
            int number;
            number=(int)floor(player.power*0.01);
            for(i=0;i<number;i++) {
                int attackDamage;
                if(bossState.specialCounter!=0)
                    attackDamage=(int)ceil(options[i].historyX[1]/(countEnemiesInsidePlayfield()*0.2+1.0)+0.1);
                else
                    attackDamage=(int)ceil(options[i].historyX[0]/(countEnemiesInsidePlayfield()*0.1+1.0)+1.0);
                for(j=0;j<80;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                        double dx,dy,distance;
                        dx=player.x-enemies[j].x;
                        dy=player.y-enemies[j].y;
                        distance=sqrt(dx*dx+dy*dy);
                        if(options[i].currentOffsetY-enemyCollisionExtent(enemies[j].kind)<=distance &&
                           distance<=options[i].currentOffsetY+enemyCollisionExtent(enemies[j].kind))
                            damageEnemy(j,attackDamage);
                    }
                }
            }
        }
        break;
    case 22:
        for(i=0;i<16;i++) {
            if(moving[i].active==1) {
                for(j=0;j<80;j++) {
                    if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                        double dx,dy,distance;
                        dx=moving[i].x-enemies[j].x;
                        dy=moving[i].y-enemies[j].y;
                        distance=sqrt(dx*dx+dy*dy);
                        if(distance<=moving[i].scale*50+enemyCollisionExtent(enemies[j].kind))
                            damageEnemy(j,moving[i].damage);
                    }
                }
            }
        }
        break;
    }
}

void collectItems()
{
    int i;
    int oldPower = player.power;
    int level1 = (int)floor(oldPower * 0.01);
    for (i=0;i<100;i++) {
        if (items[i].active >= 1) {
            double dx = items[i].x - player.x;
            double dy = items[i].y - player.y;
            if (dx*dx + dy*dy < 256.0) {
                switch (items[i].kind) {
                case 0:
                    if (items[i].collectState != 0) {
                        if (items[i].collectState == 3) {
                            player.score += 10;
                            bubbles[0].targetRadius += 1.15;
                            scratchCounters[1]++;
                        } else if (items[i].collectState == 2) {
                            player.power += 5;
                            bubbles[0].targetRadius += 1.0;
                            if (bubbles[0].targetRadius > 140.0)
                                bubbles[0].targetRadius = 140.0;
                        } else {
                            player.score += 10;
                            bubbles[0].targetRadius += 1.0;
                            if (bubbles[0].targetRadius > 140.0)
                                bubbles[0].targetRadius = 140.0;
                        }
                    } else {
                        player.power += 5;
                    }
                    break;
                case 1:
                    if (items[i].collectState != 0) {
                        if (items[i].collectState == 3) {
                            player.score += 10;
                            bubbles[0].targetRadius += 3.0;
                            scratchCounters[1] += 3;
                        } else if (items[i].collectState == 2) {
                            player.power += 100;
                            bubbles[0].targetRadius += 6.0;
                            if (bubbles[0].targetRadius > 140.0)
                                bubbles[0].targetRadius = 140.0;
                        } else {
                            player.score += 10;
                            bubbles[0].targetRadius += 6.0;
                            if (bubbles[0].targetRadius > 140.0)
                                bubbles[0].targetRadius = 140.0;
                        }
                    } else {
                        player.power += 100;
                    }
                    break;
                case 2:
                    if (items[i].collectState != 0) {
                        player.score += 10;
                        bubbles[0].targetRadius += 12.0;
                        if (bubbles[0].targetRadius > 140.0)
                            bubbles[0].targetRadius = 140.0;
                    } else {
                        player.power += 400;
                    }
                    break;
                case 3:
                    if (items[i].collectState != 0) {
                        if (items[i].collectState == 3) {
                            player.score += 10;
                            bubbles[0].targetRadius += 1.15;
                            scratchCounters[1]++;
                        } else {
                            player.score += 10;
                            bubbles[0].targetRadius += 1.0;
                            if (bubbles[0].targetRadius > 140.0)
                                bubbles[0].targetRadius = 140.0;
                        }
                    } else {
                        player.score += player.fieldMeterPosition * 10 + 100;
                    }
                    break;
                case 4:
                    if (items[i].collectState != 0) {
                        if (items[i].collectState == 3) {
                            player.score += 10;
                            bubbles[0].targetRadius += 1.15;
                            scratchCounters[1]++;
                        } else {
                            player.score += 10;
                            bubbles[0].targetRadius += 1.0;
                            if (bubbles[0].targetRadius > 140.0)
                                bubbles[0].targetRadius = 140.0;
                        }
                    } else {
                        player.fieldMeterLength += selectCharacter(1,2,1);
                        player.score += 10;
                    }
                    break;
                case 5:
                    if (items[i].collectState != 0) {
                        if (items[i].collectState == 3) {
                            player.score += 10;
                            bubbles[0].targetRadius += 6.0;
                            scratchCounters[3] += 3;
                        } else {
                            player.score += 10;
                            bubbles[0].targetRadius += 4.0;
                            if (bubbles[0].targetRadius > 140.0)
                                bubbles[0].targetRadius = 140.0;
                        }
                    } else {
                        player.fieldMeterLength += selectCharacter(12,24,12);
                        player.score += 100;
                    }
                    break;
                case 6:
                    if (items[i].collectState != 0) {
                        player.score += 10;
                        bubbles[0].targetRadius += 4.0;
                        if (bubbles[0].targetRadius > 140.0)
                            bubbles[0].targetRadius = 140.0;
                    } else {
                        player.fieldMeterPosition += selectCharacter(2,1,1);
                        player.score += 100;
                    }
                    break;
                case 7:
                    if (items[i].collectState != 0) {
                        if (items[i].collectState == 3) {
                            player.score += 10;
                            bubbles[0].targetRadius += 6.0;
                            scratchCounters[3] += 3;
                        } else {
                            player.score += 10;
                            bubbles[0].targetRadius += 12.0;
                            if (bubbles[0].targetRadius > 140.0)
                                bubbles[0].targetRadius = 140.0;
                        }
                    } else {
                        player.fieldMeterPosition += selectCharacter(4,2,2);
                        player.score += 1000;
                    }
                    break;
                }
                items[i].active = 0;
            }
        }
    }
    if (player.power > 400)
        player.power = 400;
    int level2 = (int)floor(player.power * 0.01);
    if (level2 - level1 >= 1) {
        initializeOptions(level1,level2);
        soundRequests[15] = 1;
    }
    if (player.fieldMeterLength >= 384) {
        player.fieldMeterLength -= 384 - player.initialResource;
        if (player.bombs <= 7) {
            player.bombs++;
            soundRequests[17] = 1;
        }
    }
    if (player.fieldMeterPosition >= 64) {
        player.fieldMeterPosition -= 64;
        if (player.lives <= 7) {
            player.lives++;
            soundRequests[16] = 1;
        }
    }
    if (player.score > 999999999 || player.score < 0)
        player.score = 999999999;
}

