#include "../all_bindings.h"

void moveUpperLeft(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX;
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    if (bullets[index].x < -32.0 || bullets[index].y < -32.0)
        bullets[index].active = 0;
}

void moveLowerLeft(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX;
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    if (bullets[index].x < -32.0 || bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void moveUpperRight(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX;
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    if (bullets[index].x > 416.0 || bullets[index].y < -32.0)
        bullets[index].active = 0;
}

void moveLowerRight(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX;
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    if (bullets[index].x > 416.0 || bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void moveScaledUpperLeft(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX * (1.0 + bullets[index].value[0]);
    bullets[index].y = bullets[index].y + bullets[index].moveY * (1.0 + bullets[index].value[0]);
    bullets[index].value[0] = bullets[index].value[0] * bullets[index].value[1];
    if (bullets[index].x < -32.0 || bullets[index].y < -32.0)
        bullets[index].active = 0;
}

void moveScaledLowerLeft(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX * (1.0 + bullets[index].value[0]);
    bullets[index].y = bullets[index].y + bullets[index].moveY * (1.0 + bullets[index].value[0]);
    bullets[index].value[0] = bullets[index].value[0] * bullets[index].value[1];
    if (bullets[index].x < -32.0 || bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void moveScaledUpperRight(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX * (1.0 + bullets[index].value[0]);
    bullets[index].y = bullets[index].y + bullets[index].moveY * (1.0 + bullets[index].value[0]);
    bullets[index].value[0] = bullets[index].value[0] * bullets[index].value[1];
    if (bullets[index].x > 416.0 || bullets[index].y < -32.0)
        bullets[index].active = 0;
}

void moveScaledLowerRight(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX * (1.0 + bullets[index].value[0]);
    bullets[index].y = bullets[index].y + bullets[index].moveY * (1.0 + bullets[index].value[0]);
    bullets[index].value[0] = bullets[index].value[0] * bullets[index].value[1];
    if (bullets[index].x > 416.0 || bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void moveRampUpperLeft(int index)
{
    if (bullets[index].count >= bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        bullets[index].y = bullets[index].y + bullets[index].moveY;
    }
    else if (bullets[index].count >= bullets[index].counter[0])
    {
        double ratio = (double)(bullets[index].count - bullets[index].counter[0]) /
                       (double)(bullets[index].counter[1] - bullets[index].counter[0]);
        bullets[index].x = bullets[index].x + bullets[index].moveX * ratio;
        bullets[index].y = bullets[index].y + bullets[index].moveY * ratio;
    }
    if (bullets[index].x < -32.0 || bullets[index].y < -32.0)
        bullets[index].active = 0;
}

void moveRampLowerLeft(int index)
{
    if (bullets[index].count >= bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        bullets[index].y = bullets[index].y + bullets[index].moveY;
    }
    else if (bullets[index].count >= bullets[index].counter[0])
    {
        double ratio = (double)(bullets[index].count - bullets[index].counter[0]) /
                       (double)(bullets[index].counter[1] - bullets[index].counter[0]);
        bullets[index].x = bullets[index].x + bullets[index].moveX * ratio;
        bullets[index].y = bullets[index].y + bullets[index].moveY * ratio;
    }
    if (bullets[index].x < -32.0 || bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void moveRampUpperRight(int index)
{
    if (bullets[index].count >= bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        bullets[index].y = bullets[index].y + bullets[index].moveY;
    }
    else if (bullets[index].count >= bullets[index].counter[0])
    {
        double ratio = (double)(bullets[index].count - bullets[index].counter[0]) /
                       (double)(bullets[index].counter[1] - bullets[index].counter[0]);
        bullets[index].x = bullets[index].x + bullets[index].moveX * ratio;
        bullets[index].y = bullets[index].y + bullets[index].moveY * ratio;
    }
    if (bullets[index].x > 416.0 || bullets[index].y < -32.0)
        bullets[index].active = 0;
}

void moveRampLowerRight(int index)
{
    if (bullets[index].count >= bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        bullets[index].y = bullets[index].y + bullets[index].moveY;
    }
    else if (bullets[index].count >= bullets[index].counter[0])
    {
        double ratio = (double)(bullets[index].count - bullets[index].counter[0]) /
                       (double)(bullets[index].counter[1] - bullets[index].counter[0]);
        bullets[index].x = bullets[index].x + bullets[index].moveX * ratio;
        bullets[index].y = bullets[index].y + bullets[index].moveY * ratio;
    }
    if (bullets[index].x > 416.0 || bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void moveBrakeChangeColor(int index)
{
    if (bullets[index].count == 80)
    {
        setBulletColor(index, 255, 170, 0);
        bullets[index].moveX = bullets[index].value[0];
        bullets[index].moveY = bullets[index].value[1];
        bullets[index].angle = bullets[index].value[2];
    }
    else
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        bullets[index].y = bullets[index].y + bullets[index].moveY;
        if (bullets[index].count <= 79)
        {
            bullets[index].moveX = bullets[index].moveX * bullets[index].value[3];
            bullets[index].moveY = bullets[index].moveY * bullets[index].value[3];
        }
        else
        {
            if (bullets[index].y > 468.0 || bullets[index].x <= -100.0 ||
                bullets[index].x >= 484.0 || bullets[index].y <= -150.0)
                bullets[index].active = 0;
        }
    }
}

void moveBounceAndSignal(int index)
{
    if (bullets[index].count <= 180)
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        bullets[index].y = bullets[index].y + bullets[index].moveY;
        if (bullets[index].x < 0.0)
            bullets[index].moveX = abs(bullets[index].moveX);
        else if (384.0 < bullets[index].x)
            bullets[index].moveX = -abs(bullets[index].moveX);
        if (bullets[index].y < 0.0)
            bullets[index].moveY = bullets[index].moveY * -1.0;
        if (bullets[index].count >= 160)
        {
            bullets[index].moveX = bullets[index].moveX * 0.95;
            bullets[index].moveY = bullets[index].moveY * 0.95;
        }
    }
    else if (bullets[index].count <= 200)
    {
        if (bullets[index].count == 182)
        {
            scratchCounters[0] = bullets[index].x < 192.0 ? 0 : 1;
            if (difficulty == 3)
            {
                enemies[bossState.specialIndex].count = 0;
                enemies[bossState.specialIndex].value[0] = scratchCounters[0] * 200 + 92;
                enemies[bossState.specialIndex].value[1] = 70.0;
            }
        }
    }
    else
    {
        bullets[index].y = bullets[index].y + 5.0;
        if (bullets[index].y > 480.0)
            bullets[index].active = 0;
    }
}

void moveBounceAndChange(int index)
{
    if (bullets[index].count <= 180)
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        bullets[index].y = bullets[index].y + bullets[index].moveY;
        if (bullets[index].x < 0.0)
            bullets[index].moveX = abs(bullets[index].moveX);
        else if (384.0 < bullets[index].x)
            bullets[index].moveX = -abs(bullets[index].moveX);
        if (bullets[index].y < 0.0)
            bullets[index].moveY = bullets[index].moveY * -1.0;
        if (bullets[index].count >= 160)
        {
            bullets[index].moveX = bullets[index].moveX * 0.95;
            bullets[index].moveY = bullets[index].moveY * 0.95;
        }
    }
    else if (bullets[index].count <= 200)
    {
        if (bullets[index].count == 200)
        {
            if ((scratchCounters[0] == 0 && bullets[index].x < 192.0) ||
                (scratchCounters[0] != 0 && bullets[index].x >= 192.0))
            {
                bullets[index].kind = 2;
                bullets[index].count = 201;
                bullets[index].blendMode = 2;
                bullets[index].update = 13;
                bullets[index].y = bullets[index].y - 5.0;
            }
        }
    }
    else
    {
        bullets[index].y = bullets[index].y + 3.5;
        if (bullets[index].y > 480.0)
            bullets[index].active = 0;
    }
}

void moveBriefTurn(int index)
{
    if (bullets[index].count >= 30 && bullets[index].count <= 45)
        bullets[index].angle = bullets[index].angle + bullets[index].value[0];
    if (bullets[index].count >= 0)
    {
        bullets[index].x = bullets[index].x + cos(bullets[index].angle) * bullets[index].speed;
        bullets[index].y = bullets[index].y + sin(bullets[index].angle) * bullets[index].speed;
    }
    if (bullets[index].x < -32.0 || bullets[index].y < -32.0 ||
        bullets[index].x > 416.0 || bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void moveOscillatingAngle(int index)
{
    if (bullets[index].count >= 0)
    {
        bullets[index].angle = bullets[index].value[1] + sin(bullets[index].value[0]) * 0.3 * bullets[index].speed / 3.5;
        bullets[index].value[0] = bullets[index].value[0] + 0.2 * bullets[index].speed / 3.5;
        bullets[index].x = bullets[index].x + cos(bullets[index].angle) * bullets[index].speed;
        bullets[index].y = bullets[index].y + sin(bullets[index].angle) * bullets[index].speed;
    }
    if (bullets[index].x < -32.0 || bullets[index].y < -32.0 ||
        bullets[index].x > 416.0 || bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void moveChangeDirectionAt40(int index)
{
    double direction, speed;
    if (bullets[index].count == 40)
    {
        if (bullets[index].counter[0] == 2)
        {
            setBulletColor(index, 0, 136, 102);
            direction = degreesToRadians(bullets[index].value[2]);
            speed = selectDifficulty(1.2, 1.4, 1.8, 1.8, 0.0, 0.0) * 0.8;
            bullets[index].moveX = -cos(direction) * speed;
            bullets[index].moveY = -sin(direction) * speed;
        }
        else if (bullets[index].counter[0] == 1)
        {
            setBulletColor(index, 238, 119, 0);
            direction = difficulty <= 1 ?
                degreesToRadians(nextSequenceValue(120.0) + 30.0) :
                degreesToRadians(nextSequenceValue(60.0) + 60.0);
            speed = selectDifficulty(1.2, 1.4, 1.8, 1.8, 0.0, 0.0);
            bullets[index].moveX = cos(direction) * speed;
            bullets[index].moveY = sin(direction) * speed;
            bullets[index].angle = direction;
        }
        else
        {
            setBulletColor(index, 221, 204, 0);
            direction = atan2(player.y - bullets[index].y, player.x - bullets[index].x);
            speed = selectDifficulty(0.9, 1.1, 1.8, 1.8, 0.0, 0.0) * 1.6;
            bullets[index].moveX = cos(direction) * speed;
            bullets[index].moveY = sin(direction) * speed;
            bullets[index].angle = direction;
        }
    }
    else
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        bullets[index].y = bullets[index].y + bullets[index].moveY;
        if (bullets[index].count >= 110)
        {
            if (bullets[index].y > 472.0 || bullets[index].x < -24.0 ||
                bullets[index].x > 408.0 || bullets[index].y <= -100.0)
                bullets[index].active = 0;
        }
    }
}

void moveDownOnly(int index)
{
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    if (bullets[index].y >= 463.0)
        bullets[index].active = 0;
}

void moveAndSpawn(int index)
{
    if (bullets[index].count >= bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        if (bullets[index].count % scratchCounters[2] == bullets[index].counter[3])
        {
            int child = allocateProjectile(0, 2, 128, 32, 0, 0, 255, 1, 41);
            if (child != -1)
            {
                bullets[child].x = bullets[index].x + nextSequenceValue(10.0) * 0.1 - 0.5;
                bullets[child].y = bullets[index].y;
                if (difficulty == 3)
                {
                    bullets[child].moveX = -bullets[index].moveX * (nextSequenceValue(120.0) * 0.01 + 0.1) * 0.5;
                    bullets[child].moveY = nextSequenceValue(300.0) * 0.01 + 0.7;
                }
                else if (difficulty == 2)
                {
                    bullets[child].moveX = -bullets[index].moveX * (nextSequenceValue(110.0) * 0.01 + 0.1) * 0.5;
                    bullets[child].moveY = nextSequenceValue(250.0) * 0.01 + 0.8;
                }
                else if (difficulty == 1)
                {
                    bullets[child].moveX = -bullets[index].moveX * (nextSequenceValue(90.0) * 0.01 + 0.1) * 0.5;
                    bullets[child].moveY = nextSequenceValue(180.0) * 0.01 + 0.9;
                }
                else
                {
                    bullets[child].moveX = -bullets[index].moveX * (nextSequenceValue(70.0) * 0.01 + 0.1) * 0.5;
                    bullets[child].moveY = 1.0 + nextSequenceValue(120.0) * 0.01;
                }
                bullets[child].update = 20;
            }
        }
    }
    else if (bullets[index].count >= bullets[index].counter[0])
    {
        double ratio = (double)(bullets[index].count - bullets[index].counter[0]) /
                       (double)(bullets[index].counter[1] - bullets[index].counter[0]);
        bullets[index].x = bullets[index].x + bullets[index].moveX * ratio;
    }
    if (bullets[index].x < -64.0 || 448.0 < bullets[index].x)
        bullets[index].active = 0;
}

void moveUntilBottom(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX;
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    if (bullets[index].y >= 463.0)
        bullets[index].active = 0;
}

void movePairedOscillation(int index)
{
    int other = bullets[index].counter[0];
    if (bullets[index].counter[1] == 0)
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        bullets[other].x = bullets[other].x + bullets[index].value[0];
        if (fabs(bullets[index].x - bullets[other].x) <= 48.0)
        {
            bullets[index].counter[1] = 1;
            bullets[index].value[4] = bullets[index].x;
            bullets[index].value[5] = bullets[other].x;
            double x = bullets[index].x;
        }
    }
    else
    {
        bullets[index].value[6] = degreesToRadians(bullets[index].value[1]);
        bullets[index].value[1] = bullets[index].value[1] + bullets[index].value[7];
        bullets[index].x = bullets[index].value[4] + sin(bullets[index].value[6]) * bullets[index].value[2];
        bullets[other].x = bullets[index].value[5] + sin(bullets[index].value[6]) * bullets[index].value[2];
    }
}

void moveHorizontalFromEnemy(int index)
{
    double y, x;
    x = enemies[bossState.specialIndex].x - bullets[index].x;
    y = enemies[bossState.specialIndex].y - bullets[index].y;
    double angle = atan2(y, x);
    double distance = sqrt(x * x + y * y);
    bullets[index].x = bullets[index].x + scratchValues[1];
    if (x >= 0.0)
        bullets[index].y = bullets[index].y + sin(angle) * distance * bullets[index].value[0];
    else
        bullets[index].y = bullets[index].y - sin(angle) * distance * bullets[index].value[0];
    if (bullets[index].x >= 393.0)
        bullets[index].active = 0;
}

void moveVerticalFromEnemy(int index)
{
    double y, x;
    x = enemies[bossState.specialIndex].x - bullets[index].x;
    y = enemies[bossState.specialIndex].y - bullets[index].y;
    double angle = atan2(y, x);
    double distance = sqrt(x * x + y * y);
    bullets[index].y = bullets[index].y + scratchValues[1];
    if (y >= 0.0)
        bullets[index].x = bullets[index].x + cos(angle) * distance * bullets[index].value[0];
    else
        bullets[index].x = bullets[index].x - cos(angle) * distance * bullets[index].value[0];
    if (bullets[index].y >= 457.0)
        bullets[index].active = 0;
}

void moveTurningRatePhases(int index)
{
    if (bullets[index].count >= 0)
    {
        bullets[index].angle = bullets[index].value[0] + bullets[index].value[1] * bullets[index].speed / 3.5;
        if (bullets[index].count <= 55)
        {
            bullets[index].value[1] = bullets[index].value[1] + bullets[index].value[2];
            bullets[index].value[2] = bullets[index].value[2] * 0.97;
        }
        else if (bullets[index].count <= 70)
        {
            bullets[index].value[1] = bullets[index].value[1] - bullets[index].value[2];
            bullets[index].value[2] = bullets[index].value[2] * bullets[index].value[3];
        }
        else
        {
            bullets[index].value[1] = bullets[index].value[1] - bullets[index].value[2];
            bullets[index].value[2] = bullets[index].value[2] + 0.0001;
        }
        bullets[index].x = bullets[index].x + cos(bullets[index].angle) * bullets[index].speed;
        bullets[index].y = bullets[index].y + sin(bullets[index].angle) * bullets[index].speed;
    }
    if (bullets[index].x < -32.0 || bullets[index].y < -32.0 ||
        bullets[index].x > 416.0 || bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void stayStillAlternate(int index)
{
}

void moveBrakeRampTurn(int index)
{
    if (bullets[index].count <= 30)
    {
        bullets[index].x = bullets[index].x + cos(bullets[index].value[0]) * bullets[index].value[1];
        bullets[index].y = bullets[index].y + sin(bullets[index].value[0]) * bullets[index].value[1];
        bullets[index].value[1] = bullets[index].value[1] * 0.92;
    }
    else if (bullets[index].count <= 150)
    {
        bullets[index].x = bullets[index].x + cos(bullets[index].value[2]) * bullets[index].value[3] * (bullets[index].count - 30) / 120.0;
        bullets[index].y = bullets[index].y + sin(bullets[index].value[2]) * bullets[index].value[3] * (bullets[index].count - 30) / 120.0;
    }
    else
    {
        bullets[index].x = bullets[index].x + cos(bullets[index].value[2]) * bullets[index].value[3];
        bullets[index].y = bullets[index].y + sin(bullets[index].value[2]) * bullets[index].value[3];
        bullets[index].value[2] = bullets[index].value[2] + 0.003;
        if (bullets[index].x < -32.0 || bullets[index].y < -32.0 ||
            bullets[index].x > 416.0 || bullets[index].y > 480.0)
            bullets[index].active = 0;
    }
}

void moveRampThenTurn(int index)
{
    if (bullets[index].count <= 120)
    {
        bullets[index].x = bullets[index].x + cos(bullets[index].value[0]) * bullets[index].value[1] * bullets[index].count / 120.0;
        bullets[index].y = bullets[index].y + sin(bullets[index].value[0]) * bullets[index].value[1] * bullets[index].count / 120.0;
    }
    else
    {
        bullets[index].x = bullets[index].x + cos(bullets[index].value[0]) * bullets[index].value[1];
        bullets[index].y = bullets[index].y + sin(bullets[index].value[0]) * bullets[index].value[1];
        bullets[index].value[0] = bullets[index].value[0] - 0.003;
        if (bullets[index].x < -32.0 || bullets[index].y < -32.0 ||
            bullets[index].x > 416.0 || bullets[index].y > 480.0)
            bullets[index].active = 0;
    }
}

void moveDelayedTurn(int index)
{
    if (bullets[index].count <= 40)
    {
        bullets[index].x = bullets[index].x + cos(bullets[index].value[0]) * bullets[index].value[1];
        bullets[index].y = bullets[index].y + sin(bullets[index].value[0]) * bullets[index].value[1];
    }
    else
    {
        bullets[index].x = bullets[index].x + cos(bullets[index].value[0]) * bullets[index].value[1];
        bullets[index].y = bullets[index].y + sin(bullets[index].value[0]) * bullets[index].value[1];
        bullets[index].value[0] = bullets[index].value[0] + bullets[index].value[2];
        if (bullets[index].x < -64.0 || bullets[index].y < -64.0 ||
            bullets[index].x > 448.0 || bullets[index].y > 512.0)
            bullets[index].active = 0;
    }
}

void moveTurnAndRelease(int index)
{
    if (bullets[index].count >= 0)
    {
        if (bullets[index].count <= 50)
        {
            bullets[index].angle = bullets[index].value[0] + bullets[index].value[1] * bullets[index].speed / 3.5;
            bullets[index].value[1] = bullets[index].value[1] - bullets[index].value[2];
            bullets[index].x = bullets[index].x + cos(bullets[index].angle) * bullets[index].speed;
            bullets[index].y = bullets[index].y + sin(bullets[index].angle) * bullets[index].speed;
        }
        else if (bullets[index].count <= 80 - bullets[index].counter[0])
        {
            bullets[index].angle = bullets[index].value[0] + bullets[index].value[1] * bullets[index].speed / 3.5;
            bullets[index].value[1] = bullets[index].value[1] + bullets[index].value[2] * 1.4;
            bullets[index].x = bullets[index].x + cos(bullets[index].angle) * bullets[index].speed * 0.8;
            bullets[index].y = bullets[index].y + sin(bullets[index].angle) * bullets[index].speed * 0.8;
            if (bullets[index].count == 80 - bullets[index].counter[0])
            {
                bullets[index].kind = 9;
                switch (difficulty)
                {
                case 0:
                    bullets[index].speed = 2.3 - bullets[index].counter[0] * 0.35;
                    break;
                case 1:
                    bullets[index].speed = 2.5 - bullets[index].counter[0] * 0.35;
                    break;
                case 2:
                    bullets[index].speed = 2.8 - bullets[index].counter[0] * 0.35;
                    break;
                case 3:
                    bullets[index].speed = 3.0 - bullets[index].counter[0] * 0.35;
                    break;
                }
                bullets[index].value[1] = bullets[index].value[1] - bullets[index].counter[0] * 0.1;
                bullets[index].angle = bullets[index].value[0] + bullets[index].value[1];
            }
        }
        else
        {
            bullets[index].x = bullets[index].x + cos(bullets[index].angle) * bullets[index].speed;
            bullets[index].y = bullets[index].y + sin(bullets[index].angle) * bullets[index].speed;
        }
        if (bullets[index].x < -64.0 || bullets[index].y < -64.0 ||
            bullets[index].x > 448.0 || bullets[index].y > 512.0)
            bullets[index].active = 0;
    }
}

void moveAlternatingTurn(int index)
{
    if (bullets[index].count >= 0)
    {
        double phase = bullets[index].count % 100;
        if (phase <= 49.0)
        {
            double speed = bullets[index].speed / (10.0 - phase * scratchValues[2]) + bullets[index].count * 0.03;
            bullets[index].angle = bullets[index].value[0] + bullets[index].value[1] * bullets[index].speed / 3.5;
            bullets[index].value[1] = bullets[index].value[1] + bullets[index].value[2];
            bullets[index].x = bullets[index].x + cos(bullets[index].angle) * speed;
            bullets[index].y = bullets[index].y + sin(bullets[index].angle) * speed;
        }
        else
        {
            double speed = bullets[index].speed / (10.0 - (phase - 50.0) * scratchValues[2]) + bullets[index].count * 0.03;
            bullets[index].angle = bullets[index].value[0] + bullets[index].value[1] * bullets[index].speed / 3.5;
            bullets[index].value[1] = bullets[index].value[1] - bullets[index].value[2];
            bullets[index].x = bullets[index].x + cos(bullets[index].angle) * speed;
            bullets[index].y = bullets[index].y + sin(bullets[index].angle) * speed;
        }
        if (bullets[index].x < -64.0 || bullets[index].y < -64.0 ||
            bullets[index].x > 448.0 || bullets[index].y > 512.0)
            bullets[index].active = 0;
    }
}

void moveOrbitWithRadiusChange(int index)
{
    if (bullets[index].count >= 0)
    {
        bullets[index].x = bullets[index].value[5] + cos(bullets[index].value[0]) * bullets[index].value[2];
        bullets[index].y = bullets[index].value[6] + sin(bullets[index].value[0]) * bullets[index].value[2];
        bullets[index].value[0] = bullets[index].value[0] + (bullets[index].value[4] + bullets[index].value[1]);
        if (bullets[index].count <= 120)
            bullets[index].value[2] = bullets[index].value[2] + bullets[index].value[3];
        else if (bullets[index].count <= 140)
        {
            bullets[index].value[2] = bullets[index].value[2] + bullets[index].value[3];
            if (bullets[index].counter[1] == 1)
            {
                bullets[index].value[1] = bullets[index].value[1] * 0.9;
                bullets[index].value[3] = bullets[index].value[3] * 0.968;
            }
            else
                bullets[index].value[1] = bullets[index].value[1] * 0.9;
        }
        else
        {
            bullets[index].value[1] = bullets[index].value[1] * 0.96;
            bullets[index].value[2] = bullets[index].value[2] + bullets[index].value[3];
        }
        if (bullets[index].value[2] < -400.0)
            bullets[index].active = 0;
    }
}

void moveHorizontalWave(int index)
{
    if (bullets[index].count >= 0)
    {
        double x = bullets[index].value[2] + sin(bullets[index].value[0]) * 150.0;
        if (x < -13.0)
            bullets[index].x = x + 384.0 + 26.0;
        else if (x > 397.0)
            bullets[index].x = x - 384.0 - 26.0;
        else
            bullets[index].x = x;
        bullets[index].value[0] = bullets[index].value[0] + bullets[index].value[1];
        if (bullets[index].value[1] <= 0.0132)
            bullets[index].value[1] = bullets[index].value[1] + 0.005;
    }
}

void moveWaveThenFall(int index)
{
    if (bullets[index].counter[0] == 0)
    {
        bullets[index].x = 192.0 + sin(bullets[index].value[0]) * 190.0;
        bullets[index].value[0] = bullets[index].value[0] + bullets[index].value[4];
        bullets[index].y = bullets[index].y + bullets[index].value[1];
        if (bullets[index].y < 16.0)
            bullets[index].counter[0] = 1;
    }
    else if (bullets[index].counter[0] == 1)
    {
        bullets[index].x = 192.0 + sin(bullets[index].value[0]) * 190.0;
        bullets[index].value[0] = bullets[index].value[0] + bullets[index].value[4];
        bullets[index].y = bullets[index].y + bullets[index].value[1];
        if (bullets[index].value[1] <= bullets[index].value[3])
        {
            bullets[index].value[1] = bullets[index].value[1] + 0.015;
            bullets[index].value[4] = bullets[index].value[4] * 0.95;
        }
        else
        {
            bullets[index].counter[0] = 2;
            setBulletColor(index,0,255,255);
        }
    }
    else
    {
        bullets[index].x = bullets[index].x + bullets[index].value[2];
        bullets[index].y = bullets[index].y + bullets[index].value[1];
        if (bullets[index].y > 456.0)
            bullets[index].active = 0;
    }
}

void moveOrbitAndSpawn(int index)
{
    bullets[index].x = 192.0 + cos(bullets[index].value[0]) * bullets[index].value[1];
    bullets[index].y = 224.0 + sin(bullets[index].value[0]) * bullets[index].value[1];
    bullets[index].value[0] = bullets[index].value[0] - scratchValues[0];
    if (bullets[index].value[1] <= 320.0)
        bullets[index].value[1] = bullets[index].value[1] + 1.0;
    if (bullets[index].count % scratchCounters[0] == 0)
    {
        int child;
        for (int i = 0; i <= 4; i++)
        {
            child = allocateProjectile(11,0,0,96,255,2,255,1,41);
            if (child != -1)
            {
                bullets[child].update = 35;
                bullets[child].count = -i * 2;
                bullets[child].value[0] = bullets[index].value[0];
                bullets[child].value[1] = bullets[index].value[1];
                bullets[child].value[2] = 0.0026;
                bullets[child].value[3] = scratchValues[1];
                bullets[child].x = 192.0 + cos(bullets[child].value[0]) * bullets[child].value[1];
                bullets[child].y = 224.0 + sin(bullets[child].value[0]) * bullets[child].value[1];
                bullets[child].value[0] = bullets[child].value[0] + bullets[child].value[2];
                bullets[child].value[2] = bullets[child].value[2] + bullets[child].value[3];
                bullets[child].value[3] = bullets[child].value[3] + 0.0000017;
                bullets[child].value[1] = bullets[child].value[1] - 1.46;
                double y, x;
                x = 192.0 + cos(bullets[child].value[0]) * bullets[child].value[1];
                y = 224.0 + sin(bullets[child].value[0]) * bullets[child].value[1];
                bullets[child].angle = atan2(y - bullets[child].y,x - bullets[child].x);
            }
        }
    }
}

void moveShrinkingOrbit(int index)
{
    if (bullets[index].count >= 0)
    {
        bullets[index].x = 192.0 + cos(bullets[index].value[0]) * bullets[index].value[1];
        bullets[index].y = 224.0 + sin(bullets[index].value[0]) * bullets[index].value[1];
        bullets[index].value[0] = bullets[index].value[0] + bullets[index].value[2];
        bullets[index].value[2] = bullets[index].value[2] + bullets[index].value[3];
        bullets[index].value[3] = bullets[index].value[3] + 0.0000017;
        bullets[index].value[1] = bullets[index].value[1] - 1.46;
        double y, x;
        x = 192.0 + cos(bullets[index].value[0]) * bullets[index].value[1];
        y = 224.0 + sin(bullets[index].value[0]) * bullets[index].value[1];
        bullets[index].angle = atan2(y - bullets[index].y,x - bullets[index].x);
        if (bullets[index].value[1] <= 0.0)
            clearProjectile(index,0);
    }
}

void moveTurnThenRelease(int index)
{
    if (bullets[index].count >= 0)
    {
        if (bullets[index].count >= 80 + bullets[index].counter[0])
        {
            if (bullets[index].count == 80 + bullets[index].counter[0])
            {
                bullets[index].kind = 9;
                bullets[index].angle = atan2(bullets[index].y - 224.0,bullets[index].x - 192.0);
                bullets[index].speed = 0.1;
                bullets[index].value[3] = 0.02 - bullets[index].counter[0] * 0.001;
            }
            bullets[index].x = bullets[index].x + cos(bullets[index].angle) * bullets[index].speed;
            bullets[index].y = bullets[index].y + sin(bullets[index].angle) * bullets[index].speed;
            bullets[index].speed = bullets[index].speed + bullets[index].value[3];
        }
        else
        {
            bullets[index].angle = bullets[index].value[0] + bullets[index].value[1]*bullets[index].speed/3.5;
            bullets[index].value[1] = bullets[index].value[1] + bullets[index].value[2];
            if (bullets[index].count >= 60)
            {
                bullets[index].x = bullets[index].x + cos(bullets[index].angle) * bullets[index].speed * 1.4;
                bullets[index].y = bullets[index].y + sin(bullets[index].angle) * bullets[index].speed * 1.4;
            }
            else if (bullets[index].count >= 20)
            {
                bullets[index].value[2] = bullets[index].value[2] * 0.972;
                bullets[index].x = bullets[index].x + cos(bullets[index].angle) * bullets[index].speed * 1.4;
                bullets[index].y = bullets[index].y + sin(bullets[index].angle) * bullets[index].speed * 1.4;
            }
            else
            {
                bullets[index].x = bullets[index].x + cos(bullets[index].angle) * bullets[index].speed * 1.7;
                bullets[index].y = bullets[index].y + sin(bullets[index].angle) * bullets[index].speed * 1.7;
            }
        }
        if (bullets[index].x < -64.0 || bullets[index].y < -64.0 || bullets[index].x > 448.0 || bullets[index].y > 512.0)
            bullets[index].active = 0;
    }
}

void moveBounceThenBurst(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].value[0];
    bullets[index].y = bullets[index].y + bullets[index].value[1];
    bullets[index].value[1] = bullets[index].value[1] + 0.09;
    if (bullets[index].x < 14.0)
    {
        bullets[index].value[0] = bullets[index].value[0] * -1.0;
        bullets[index].x = 14.0;
    }
    else if (bullets[index].x > 370.0)
    {
        bullets[index].value[0] = bullets[index].value[0] * -1.0;
        bullets[index].x = 370.0;
    }
    if (bullets[index].count == 80)
    {
        int child;
        double angle, moveSpeed;
        for (int i = 0; i <= scratchCounters[0]; i++)
        {
            child = bullets[index].counter[0] != 0 ?
                allocateProjectile(1,0,255,0,0,0,255,0,41) :
                allocateProjectile(1,0,0,255,0,0,255,0,41);
            if (child != -1)
            {
                bullets[child].update = 38;
                angle = degreesToRadians(nextSequenceValue(359.0));
                moveSpeed = nextSequenceValue(200.0)*0.01;
                bullets[child].value[0] = cos(angle)*moveSpeed;
                bullets[child].value[1] = sin(angle)*moveSpeed - 1.0;
                bullets[child].x = bullets[index].x;
                bullets[child].y = bullets[index].y;
                bullets[child].counter[0] = bullets[index].counter[0];
            }
        }
        bullets[index].active = 0;
    }
}

void moveBounceThenFan(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].value[0];
    bullets[index].y = bullets[index].y + bullets[index].value[1];
    bullets[index].value[1] = bullets[index].value[1] + 0.06;
    if (bullets[index].x < 12.0)
    {
        bullets[index].value[0] = bullets[index].value[0] * -1.0;
        bullets[index].x = 12.0;
    }
    else if (bullets[index].x > 372.0)
    {
        bullets[index].value[0] = bullets[index].value[0] * -1.0;
        bullets[index].x = 372.0;
    }
    if (bullets[index].count == 80)
    {
        int child;
        double angle, moveSpeed;
        for (int i = 0; i <= scratchCounters[1]; i++)
        {
            child = bullets[index].counter[0] != 0 ?
                allocateProjectile(0,0,255,0,0,0,255,0,41) :
                allocateProjectile(0,0,0,255,0,0,255,0,41);
            if (child != -1)
            {
                bullets[child].update = 39;
                angle = atan2(bullets[index].value[1],bullets[index].value[0]) - 0.4 + nextSequenceValue(80.0)*0.01;
                moveSpeed = nextSequenceValue(200.0)*0.01;
                bullets[child].value[0] = cos(angle)*moveSpeed;
                bullets[child].value[1] = sin(angle)*moveSpeed - 2.0;
                bullets[child].value[2] = 0.06;
                bullets[child].x = bullets[index].x;
                bullets[child].y = bullets[index].y;
            }
        }
        bullets[index].active = 0;
    }
}

void moveDampedBounce(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].value[0];
    bullets[index].y = bullets[index].y + bullets[index].value[1];
    bullets[index].value[1] = bullets[index].value[1] + bullets[index].value[2];
    bullets[index].value[2] = bullets[index].value[2] * 0.986;
    if (bullets[index].x < 8.0)
    {
        bullets[index].value[0] = bullets[index].value[0] * -1.0;
        bullets[index].x = 8.0;
    }
    else if (bullets[index].x > 376.0)
    {
        bullets[index].value[0] = bullets[index].value[0] * -1.0;
        bullets[index].x = 376.0;
    }
    if (bullets[index].y > 468.0)
        bullets[index].active = 0;
}

void moveCircleThenDisperse(int index)
{
    if (bullets[index].count <= 9)
    {
        bullets[index].x = bullets[index].x + bullets[index].value[0];
        bullets[index].y = bullets[index].y + bullets[index].value[1];
    }
    else if (bullets[index].count <= 29)
    {
        bullets[index].x = bullets[index].value[2]+cos(bullets[index].value[4])*64.0;
        bullets[index].y = bullets[index].value[3]+sin(bullets[index].value[4])*64.0;
        bullets[index].value[4] = bullets[index].value[4] + 0.314;
    }
    else if (bullets[index].count <= bullets[index].counter[0])
    {
        if (bullets[index].count == 30)
        {
            setBulletColor(index,0,255,255);
            bullets[index].blendMode = 2;
            bullets[index].kind = 9;
            double angle = degreesToRadians(nextSequenceValue(359.0));
            double radius = nextSequenceValue(580.0)*0.1;
            bullets[index].x = bullets[index].value[2]+cos(angle)*radius;
            bullets[index].y = bullets[index].value[3]+sin(angle)*radius;
        }
        else if (bullets[index].count == bullets[index].counter[0])
        {
            if (difficulty <= 2)
            {
                double offset = nextSequenceValue(260.0)*0.01 + -1.3;
                bullets[index].value[5] = atan2(player.y-bullets[index].y,player.x-bullets[index].x)+offset;
                bullets[index].value[6] = (nextSequenceValue(100.0)*0.01+1.2-fabs(offset)*0.25)*1.1;
            }
            else
            {
                double offset = nextSequenceValue(260.0)*0.01 + -1.3;
                bullets[index].value[5] = atan2(player.y-bullets[index].y,player.x-bullets[index].x)+offset;
                bullets[index].value[6] = (nextSequenceValue(230.0)*0.01+1.2-fabs(offset)*0.25)*0.7;
            }
        }
        double direction = degreesToRadians(nextSequenceValue(359.0));
        bullets[index].x = bullets[index].x+cos(direction)*1.5;
        bullets[index].y = bullets[index].y+sin(direction)*1.5;
    }
    else
    {
        bullets[index].x = bullets[index].x+cos(bullets[index].value[5])*bullets[index].value[6];
        bullets[index].y = bullets[index].y+sin(bullets[index].value[5])*bullets[index].value[6];
        if (bullets[index].x < -16.0 || bullets[index].y < -16.0 || bullets[index].x > 400.0 || bullets[index].y > 464.0)
            bullets[index].active = 0;
    }
}

void moveAimThenScale(int index)
{
    if (bullets[index].count >= 0)
    {
        if (bullets[index].count == 0)
        {
            double direction = atan2(player.y-bullets[index].y,player.x-bullets[index].x);
            bullets[index].moveX = cos(direction)*bullets[index].value[2];
            bullets[index].moveY = sin(direction)*bullets[index].value[2];
            soundRequests[43] = 1;
        }
        bullets[index].x = bullets[index].x+bullets[index].moveX*(1.0+bullets[index].value[0]);
        bullets[index].y = bullets[index].y+bullets[index].moveY*(1.0+bullets[index].value[0]);
        bullets[index].value[0] = bullets[index].value[0]*bullets[index].value[1];
        if (bullets[index].y > 480.0 || bullets[index].x < -32.0 || bullets[index].x > 416.0 || bullets[index].y < -32.0)
            bullets[index].active = 0;
    }
}

void moveScaledAndEmitPair(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX * bullets[index].value[0];
    bullets[index].y = bullets[index].y + bullets[index].moveY * bullets[index].value[0];
    bullets[index].value[0] = bullets[index].value[0] + bullets[index].value[1];
    if (difficulty >= 2)
    {
        if (bullets[index].count == 40)
            bullets[index].value[1] = bullets[index].value[1] * -0.8;
        else if (bullets[index].count >= 90)
            bullets[index].value[1] = bullets[index].value[1] * 0.99;
    }
    if (bullets[index].count % scratchCounters[2] == 0)
        createProjectileSpread(12,2,128,128,128,0,255,bullets[index].x,bullets[index].y,
                               2,3.1415926535898,scratchValues[0],bullets[index].value[2],1,2,1,41);
    if (bullets[index].y > 704.0 || bullets[index].x < -256.0 ||
        bullets[index].x > 640.0 || bullets[index].y < -256.0)
        bullets[index].active = 0;
}

void moveAndEmitPair(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX;
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    if (bullets[index].count % scratchCounters[2] == 0)
        createProjectileSpread(12,2,128,128,128,0,255,bullets[index].x,bullets[index].y,
                               2,3.1415926535898,scratchValues[0],bullets[index].value[2],1,2,1,41);
    if (bullets[index].x < -128.0 || bullets[index].x > 512.0)
        bullets[index].active = 0;
}

void moveFallingAndEmitPair(int index)
{
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    bullets[index].moveY = bullets[index].moveY + bullets[index].value[0];
    bullets[index].value[0] = bullets[index].value[0] * 0.97;
    if (bullets[index].count % scratchCounters[2] == 0)
        createProjectileSpread(12,2,128,128,128,0,255,bullets[index].x,bullets[index].y,
                               2,3.1415926535898,scratchValues[0],1.5707963267949,1,2,1,41);
    if (bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void moveThenEmit(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX;
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    if (bullets[index].count == 80)
    {
        createProjectileSpread(10,0,0,255,255,0,255,bullets[index].x,bullets[index].y,
                               1,0.0,scratchValues[2],
                               sin(scratchValues[0])*0.45+1.5707963267949-0.2+nextSequenceValue(400.0)*0.001,
                               1,0,0,41);
        bullets[index].active = 0;
    }
}

void moveAlongPath(int index)
{
    int segment = (int)floor(bullets[index].count / 5.0);
    double position = bullets[index].count % 5 + bullets[index].value[0];
    bullets[index].x = scratchValues[10+segment] + (scratchValues[10+segment+1]-scratchValues[10+segment])/5.0*position;
    bullets[index].y = scratchValues[20+segment] + (scratchValues[20+segment+1]-scratchValues[20+segment])/5.0*position;
    bullets[index].angle = atan2(scratchValues[20+segment+1]-scratchValues[20+segment],scratchValues[10+segment+1]-scratchValues[10+segment]);
    if (bullets[index].count == 29)
        bullets[index].active = 0;
}

void moveAlongSplitPath(int index)
{
    int segment = (int)floor(bullets[index].count / 5.0);
    double position = bullets[index].count % 5 + bullets[index].value[0];
    if (segment <= 2)
    {
        bullets[index].x = scratchValues[10+segment] + (scratchValues[10+segment+1]-scratchValues[10+segment])/5.0*position;
        bullets[index].y = scratchValues[20+segment] + (scratchValues[20+segment+1]-scratchValues[20+segment])/5.0*position;
        bullets[index].angle = atan2(scratchValues[20+segment+1]-scratchValues[20+segment],scratchValues[10+segment+1]-scratchValues[10+segment]);
    }
    else if (segment == 3)
    {
        bullets[index].x = scratchValues[10+3] + (scratchValues[10+7]-scratchValues[10+3])/5.0*position;
        bullets[index].y = scratchValues[20+3] + (scratchValues[20+7]-scratchValues[20+3])/5.0*position;
        bullets[index].angle = atan2(scratchValues[20+7]-scratchValues[20+3],scratchValues[10+7]-scratchValues[10+3]);
    }
    else
    {
        segment += 3;
        bullets[index].x = scratchValues[10+segment] + (scratchValues[10+segment+1]-scratchValues[10+segment])/5.0*position;
        bullets[index].y = scratchValues[20+segment] + (scratchValues[20+segment+1]-scratchValues[20+segment])/5.0*position;
        bullets[index].angle = atan2(scratchValues[20+segment+1]-scratchValues[20+segment],scratchValues[10+segment+1]-scratchValues[10+segment]);
    }
    if (bullets[index].count == 29)
        bullets[index].active = 0;
}

void moveOrbitsCombined(int index)
{
    if (difficulty <= 1)
    {
        bullets[index].x = 192.0 + scratchValues[2] + cos(scratchValues[0])*(bullets[index].counter[0]*scratchValues[1])
                            + cos(bullets[index].value[0] + scratchValues[10+0])*(bullets[index].value[1]+scratchValues[10+2]);
        bullets[index].y = 224.0 + scratchValues[3] + sin(scratchValues[0])*(bullets[index].counter[0]*scratchValues[1]*0.0001)
                            + sin(bullets[index].value[0] + scratchValues[10+0])*(bullets[index].value[1]+scratchValues[10+2]);
    }
    else
    {
        bullets[index].x = 192.0 + scratchValues[2] + cos(bullets[index].counter[0]*scratchValues[0]*2.0)*(bullets[index].counter[0]*scratchValues[1])
                            + cos(bullets[index].value[0] + scratchValues[10+0])*(bullets[index].value[1]+scratchValues[10+2]);
        bullets[index].y = 224.0 + scratchValues[3] + sin(bullets[index].counter[0]*scratchValues[0]*2.0)*(bullets[index].counter[0]*scratchValues[1])
                            + sin(bullets[index].value[0] + scratchValues[10+0])*(bullets[index].value[1]+scratchValues[10+2]);
    }
}

void moveSinePair(int index)
{
    bullets[index].y = bullets[index].value[4] + sin(bullets[index].value[0])*bullets[index].value[5]
                        + sin(bullets[index].value[2])*bullets[index].value[5] + scratchValues[0];
    bullets[index].value[0] = bullets[index].value[0] + bullets[index].value[1];
    bullets[index].value[2] = bullets[index].value[2] + bullets[index].value[3];
}

void moveBandThenEmit(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX;
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    if (bullets[index].y < -12.0 || bullets[index].y > 460.0)
        bullets[index].active = 0;
    else if (bullets[index].x < 192.0 - scratchValues[1] + bullets[index].counter[0] ||
             bullets[index].x > 192.0 + scratchValues[1] + bullets[index].counter[0])
    {
        int r,g,b;
        switch(nextSequenceValue(11))
        {
        case 0: r=0;g=0;b=255;break;
        case 1: r=128;g=0;b=255;break;
        case 2: r=255;g=0;b=255;break;
        case 3: r=255;g=0;b=128;break;
        case 4: r=255;g=0;b=0;break;
        case 5: r=255;g=128;b=0;break;
        case 6: r=255;g=255;b=0;break;
        case 7: r=128;g=255;b=0;break;
        case 8: r=0;g=255;b=0;break;
        case 9: r=0;g=255;b=128;break;
        case 10: r=0;g=255;b=255;break;
        case 11: r=0;g=128;b=255;break;
        }
        createProjectileSpread(20,3,r,g,b,0,255,bullets[index].x,bullets[index].y,
                               1,0.0,1.0 + nextSequenceValue(300.0)*0.001,0.0,0,0,1,41);
        bullets[index].active = 0;
    }
}

void moveHomingPhase(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX;
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    if (bullets[index].count >= 60 && bullets[index].count <= 86)
    {
        if (bullets[index].count == 60)
            setBulletColor(index,255,0,0);
        double direction = atan2(player.y - bullets[index].y,player.x - bullets[index].x);
        bullets[index].moveX = bullets[index].moveX + cos(direction)*scratchValues[0];
        bullets[index].moveY = bullets[index].moveY + sin(direction)*0.12;
    }
    else if (bullets[index].count >= 87 && bullets[index].count <= 130)
    {
        bullets[index].moveX = bullets[index].moveX * 0.99;
        bullets[index].moveY = bullets[index].moveY * 0.99;
    }
    if (bullets[index].y > 480.0 || bullets[index].x < -32.0 ||
        bullets[index].x > 416.0 || bullets[index].y < -64.0)
        bullets[index].active = 0;
}

void moveVerticalBand(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX;
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    if (bullets[index].y > 464.0 || bullets[index].y < -16.0)
        bullets[index].active = 0;
    bullets[index].unknown60 = (scratchCounters[3] != bullets[index].counter[0]);
}

void stayStillThird(int index)
{
}

void moveExpandingOrbitalBand(int index)
{
    bullets[index].x = 192.0+cos(bullets[index].value[0])*bullets[index].value[2];
    bullets[index].y = 224.0+sin(bullets[index].value[0])*bullets[index].value[2];
    bullets[index].value[0] = bullets[index].value[0]+bullets[index].value[1];
    bullets[index].value[2] = bullets[index].value[2]+bullets[index].value[3];
    if (bullets[index].value[2] > 330.0)
        bullets[index].active = 0;
    bullets[index].unknown60 = (scratchCounters[3] != bullets[index].counter[0]);
}

void moveOscillatingEmitter(int index)
{
    switch (bullets[index].counter[2])
    {
    case -1:
        if (bullets[index].count == 60)
        {
            bullets[index].counter[2] = 1;
            bullets[index].count = 0;
            bullets[index].value[1] = 0.0;
        }
        return;
        break;
    case -2:
        if (bullets[index].count == 60)
        {
            bullets[index].counter[2] = 3;
            bullets[index].count = 0;
            bullets[index].value[1] = 0.0;
        }
        return;
        break;
    case 0:
        bullets[index].value[1] = bullets[index].value[1]*0.95;
        if (bullets[index].count == 60)
        {
            bullets[index].counter[2] = 1;
            bullets[index].count = 0;
            bullets[index].value[1] = 0.0;
            if (difficulty >= 2)
                bullets[index].value[3] = bullets[index].value[3]*-1.0;
        }
        break;
    case 1:
        bullets[index].y = bullets[index].value[2];
        bullets[index].value[2] = bullets[index].value[2]+1.0;
        bullets[index].value[1] = bullets[index].value[1]+scratchValues[3];
        if (bullets[index].value[2] >= 404.0)
        {
            bullets[index].counter[2] = 2;
            bullets[index].count = 0;
        }
        break;
    case 2:
        bullets[index].value[1] = bullets[index].value[1]*0.95;
        if (bullets[index].count == 60)
        {
            bullets[index].counter[2] = 3;
            bullets[index].count = 0;
            bullets[index].value[1] = 0.0;
        }
        break;
    case 3:
        bullets[index].y = bullets[index].value[2];
        bullets[index].value[2] = bullets[index].value[2]-1.0;
        bullets[index].value[1] = bullets[index].value[1]+scratchValues[3];
        if (bullets[index].value[2] <= 44.0)
        {
            bullets[index].counter[2] = 0;
            bullets[index].count = 0;
        }
        break;
    }
    bullets[index].value[0] = bullets[index].value[0]+bullets[index].value[3];
    if (bullets[index].count % scratchCounters[3] == 0)
    {
        int child;
        if (difficulty <= 1)
        {
            child = allocateProjectile(21,2,scratchCounters[10+bullets[index].counter[1]*10],scratchCounters[10+bullets[index].counter[1]*10+1],scratchCounters[10+bullets[index].counter[1]*10+2],0,255,1,41);
            if (child != -1)
            {
                bullets[child].x = bullets[index].x + cos(bullets[index].value[0])*bullets[index].value[1];
                bullets[child].y = bullets[index].y + sin(bullets[index].value[0])*bullets[index].value[1]*0.2;
                bullets[child].update = 56;
                bullets[child].unknown60 = 1;
                bullets[child].counter[0] = bullets[index].counter[0];
                bullets[child].counter[1] = bullets[index].counter[1];
                bullets[child].value[0] = bullets[index].x;
                bullets[child].value[1] = bullets[index].y;
            }
        }
        else
        {
            child = allocateProjectile(21,2,scratchCounters[10+bullets[index].counter[1]*10],scratchCounters[10+bullets[index].counter[1]*10+1],scratchCounters[10+bullets[index].counter[1]*10+2],0,255,1,41);
            if (child != -1)
            {
                bullets[child].x = 192.0 + cos(bullets[index].value[0])*bullets[index].value[1];
                bullets[child].y = bullets[index].y + sin(bullets[index].value[0])*bullets[index].value[1]*0.3;
                bullets[child].update = 56;
                bullets[child].unknown60 = 1;
                bullets[child].counter[0] = bullets[index].counter[0];
                bullets[child].counter[1] = bullets[index].counter[1];
                bullets[child].value[0] = 192.0;
                bullets[child].value[1] = bullets[index].y;
            }
        }
    }
}

void moveDelayedTriggered(int index)
{
    if (bullets[index].count <= 179)
        return;
    if (bullets[index].count <= 239)
    {
        if (bullets[index].count == 180)
        {
            bullets[index].unknown60 = 0;
            double direction;
            switch (bullets[index].counter[0])
            {
            case 0:
                direction = atan2(player.y-bullets[index].value[1],player.x-bullets[index].value[0])+scratchValues[1];
                scratchValues[1] = scratchValues[1]+1.5707963267949;
                bullets[index].moveX = cos(direction)*scratchValues[2];
                bullets[index].moveY = sin(direction)*scratchValues[2];
                break;
            case 1:
                bullets[index].moveX = cos(scratchValues[0])*(scratchValues[2]+0.4);
                bullets[index].moveY = sin(scratchValues[0])*(scratchValues[2]+0.4);
                scratchValues[0] = scratchValues[0]-3.2415926535898003;
                break;
            case 2:
                direction = nextSequenceValue(6283.0)*0.001;
                bullets[index].moveX = cos(direction)*scratchValues[2];
                bullets[index].moveY = sin(direction)*scratchValues[2];
                break;
            }
        }
        bullets[index].x = bullets[index].x+bullets[index].moveX*(bullets[index].count-180)/60.0;
        bullets[index].y = bullets[index].y+bullets[index].moveY*(bullets[index].count-180)/60.0;
    }
    else
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
        if (bullets[index].y > 456.0 || bullets[index].x < -8.0 ||
            bullets[index].x > 392.0 || bullets[index].y < -8.0)
            bullets[index].active = 0;
    }
}

void moveReflectingTrailEmitter(int index)
{
    if (bullets[index].count % scratchCounters[3] == 0)
    {
        int child = allocateProjectile(21,3,scratchCounters[10+bullets[index].counter[1]*10],scratchCounters[10+bullets[index].counter[1]*10+1],scratchCounters[10+bullets[index].counter[1]*10+2],0,255,1,41);
        if (child != -1)
        {
            bullets[child].x = bullets[index].x;
            bullets[child].y = bullets[index].y;
            bullets[child].update = 58;
            bullets[child].unknown60 = 0;
            double dx = bullets[child].x - 192.0;
            double dy = bullets[child].y - 224.0;
            bullets[child].value[0] = atan2(dy,dx);
            bullets[child].value[1] = sqrt(dx*dx+dy*dy);
            bullets[child].counter[1] = bullets[index].counter[1];
        }
    }
    if (bullets[index].counter[0] == 0)
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        bullets[index].y = bullets[index].y + bullets[index].moveY;
        if (bullets[index].x < -115.0)
            bullets[index].x = bullets[index].x + 614.0;
        if (bullets[index].y < -85.0)
            bullets[index].y = bullets[index].y + 618.0;
    }
    else if (bullets[index].counter[0] == 1)
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        bullets[index].y = bullets[index].y + bullets[index].moveY;
        if (bullets[index].x < -115.0)
        {
            bullets[index].moveX = bullets[index].moveX * -1.0;
            bullets[index].x = bullets[index].x + 0.1;
        }
        else if (bullets[index].x > 499.0)
        {
            bullets[index].moveX = bullets[index].moveX * -1.0;
            bullets[index].x = bullets[index].x - 0.1;
        }
        if (bullets[index].y < -85.0)
        {
            bullets[index].moveY = bullets[index].moveY * -1.0;
            bullets[index].y = bullets[index].y + 0.1;
        }
        else if (bullets[index].y > 533.0)
        {
            bullets[index].moveY = bullets[index].moveY * -1.0;
            bullets[index].y = bullets[index].y - 0.1;
        }
    }
    else
    {
        bullets[index].x = bullets[index].x + bullets[index].moveX;
        if (bullets[index].x < -115.0)
        {
            bullets[index].moveX = bullets[index].moveX * -1.0;
            bullets[index].x = bullets[index].x + 0.1;
        }
        else if (bullets[index].x > 499.0)
        {
            bullets[index].moveX = bullets[index].moveX * -1.0;
            bullets[index].x = bullets[index].x - 0.1;
        }
    }
}

void moveRotatingTrail(int index)
{
    if (bullets[index].counter[1] >= 0)
    {
        bullets[index].x = 192.0+cos(bullets[index].value[0])*bullets[index].value[1];
        bullets[index].y = 224.0+sin(bullets[index].value[0])*bullets[index].value[1];
        bullets[index].value[0] = bullets[index].value[0]+scratchValues[bullets[index].counter[1]];
    }
    else
    {
        bullets[index].x = 192.0+cos(bullets[index].value[0])*(bullets[index].value[1]+cos(bullets[index].value[2])*32.0);
        bullets[index].y = 224.0+sin(bullets[index].value[0])*(bullets[index].value[1]+cos(bullets[index].value[2])*32.0);
        bullets[index].value[0] = bullets[index].value[0]+scratchValues[-bullets[index].counter[1]-1]*2.0;
        bullets[index].value[2] = bullets[index].value[2]+0.015;
    }
    if (bullets[index].count == 700)
        clearProjectile(index,100);
}

void moveApproachAndEmit(int index)
{
    approachValue(&bullets[index].x,bullets[index].value[0],60.0);
    approachValue(&bullets[index].y,bullets[index].value[1],20.0);
    if (sceneFrame >= 260)
    {
        if (bullets[index].count % 282 == 281)
        {
            bullets[index].value[0] = bullets[index].value[2] - 80.0 + nextSequenceValue(160.0);
            bullets[index].value[1] = nextSequenceValue(40.0)+80.0;
        }
        if (bullets[index].count % scratchCounters[3] == 0)
        {
            if (bullets[index].counter[0] == 0)
                createProjectileSpread(23,1,scratchCounters[10+bullets[index].counter[1]*10],scratchCounters[10+bullets[index].counter[1]*10+1],scratchCounters[10+bullets[index].counter[1]*10+2],0,255,bullets[index].x,bullets[index].y,2,nextSequenceValue(300.0)*0.01,scratchValues[1],0.0,0,60,0,41);
            else if (bullets[index].counter[0] == 1)
            {
                createProjectileSpread(23,1,scratchCounters[10+bullets[index].counter[1]*10],scratchCounters[10+bullets[index].counter[1]*10+1],scratchCounters[10+bullets[index].counter[1]*10+2],0,255,bullets[index].x,bullets[index].y,5,1.2566370614359201,scratchValues[1]+0.2,scratchValues[2],1,60,0,41);
                scratchValues[2] = scratchValues[2] + 0.111;
            }
            else
                createProjectileSpread(23,1,scratchCounters[10+bullets[index].counter[1]*10],scratchCounters[10+bullets[index].counter[1]*10+1],scratchCounters[10+bullets[index].counter[1]*10+2],0,255,bullets[index].x,bullets[index].y,4,1.5707963267949,scratchValues[1],nextSequenceValue(6283.0)*0.001,1,60,0,41);
        }
    }
}

void moveNearPlayerBand(int index)
{
    double dx = bullets[index].x-player.x;
    double dy = bullets[index].y-player.y;
    if (sqrt(dx*dx+dy*dy) <= 96.0)
    {
        bullets[index].unknown60 = 0;
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
    }
    else
    {
        bullets[index].unknown60 = 1;
        bullets[index].x = bullets[index].x+bullets[index].moveX*4.0;
        bullets[index].y = bullets[index].y+bullets[index].moveY*4.0;
    }
    if (bullets[index].y > 456.0 || bullets[index].x < -8.0 || bullets[index].x > 392.0 || bullets[index].y < -8.0)
        bullets[index].active = 0;
}

void moveApproachAndEmitWide(int index)
{
    approachValue(&bullets[index].x,bullets[index].value[0],60.0);
    approachValue(&bullets[index].y,bullets[index].value[1],20.0);
    if (sceneFrame >= 260)
    {
        if (bullets[index].count % 282 == 281)
        {
            bullets[index].value[0] = bullets[index].value[2]-80.0+nextSequenceValue(160.0);
            bullets[index].value[1] = nextSequenceValue(40.0)+80.0;
        }
        if (bullets[index].count % scratchCounters[3] == 0)
        {
            if (bullets[index].counter[0] == 0)
                createProjectileSpread(24,1,scratchCounters[10+bullets[index].counter[1]*10],scratchCounters[10+bullets[index].counter[1]*10+1],scratchCounters[10+bullets[index].counter[1]*10+2],0,255,bullets[index].x,bullets[index].y,3,nextSequenceValue(300.0)*0.01,scratchValues[1],nextSequenceValue(240.0)*0.01 + -1.2,0,62,0,41);
            else if (bullets[index].counter[0] == 1)
            {
                createProjectileSpread(24,1,scratchCounters[10+bullets[index].counter[1]*10],scratchCounters[10+bullets[index].counter[1]*10+1],scratchCounters[10+bullets[index].counter[1]*10+2],0,255,bullets[index].x,bullets[index].y,6,1.0471975511966,scratchValues[1],scratchValues[2],1,62,0,41);
                scratchValues[2] = scratchValues[2] + 0.111;
            }
            else
                createProjectileSpread(24,1,scratchCounters[10+bullets[index].counter[1]*10],scratchCounters[10+bullets[index].counter[1]*10+1],scratchCounters[10+bullets[index].counter[1]*10+2],0,255,bullets[index].x,bullets[index].y,5,1.2566370614359201,scratchValues[1],nextSequenceValue(6283.0)*0.001,1,62,0,41);
        }
    }
}

void moveNearPlayerWideBand(int index)
{
    double dx = bullets[index].x-player.x;
    double dy = bullets[index].y-player.y;
    if (sqrt(dx*dx+dy*dy) <= 96.0)
    {
        bullets[index].unknown60 = 0;
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
    }
    else
    {
        bullets[index].unknown60 = 1;
        bullets[index].x = bullets[index].x+bullets[index].moveX*4.0;
        bullets[index].y = bullets[index].y+bullets[index].moveY*4.0;
    }
    if (bullets[index].y > 508.0 || bullets[index].x < -60.0 || bullets[index].x > 444.0 || bullets[index].y < -60.0)
        bullets[index].active = 0;
}

void moveGradualHoming(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX;
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    bullets[index].value[0] = bullets[index].value[0]+0.015;
    if (bullets[index].count >= 60 && bullets[index].count <= 280)
    {
        if (bullets[index].count == 60)
            bullets[index].blendMode = 0;
        double direction = atan2(player.y-bullets[index].y,player.x-bullets[index].x);
        bullets[index].moveX = bullets[index].moveX+cos(direction)*0.01;
        bullets[index].moveY = bullets[index].moveY+sin(direction)*0.01;
        bullets[index].moveX = bullets[index].moveX*0.999;
        bullets[index].moveY = bullets[index].moveY*0.999;
    }
    else if (bullets[index].count >= 281 && bullets[index].count <= 300)
    {
        bullets[index].moveX = bullets[index].moveX*0.995;
        bullets[index].moveY = bullets[index].moveY*0.995;
    }
    else if (bullets[index].count >= 301)
    {
        if (bullets[index].y > 464.0 || bullets[index].x < -16.0 || bullets[index].x > 400.0 || bullets[index].y < -16.0)
            bullets[index].active = 0;
    }
}

void moveEmitRadialPoints(int index)
{
    if (bullets[index].count == 40)
    {
        bullets[index].y = bullets[index].value[0];
        bullets[index].value[1] = nextSequenceValue(160.0)*0.1;
        bullets[index].value[3] = 0.0;
    }
    else if (bullets[index].count >= 80)
    {
        if (bullets[index].count % 20 == 0)
        {
            bullets[index].value[2] = bullets[index].value[2]*-1.0;
            double baseAngle = nextSequenceValue(6283.0)*0.001;
            double angle;
            for (int i = 0; i < scratchCounters[5]; i++)
            {
                angle = baseAngle + 6.2831853071796 / scratchCounters[5] * i;
                createProjectileSpread(9,2,0,255,200,2,255,
                    bullets[index].x+cos(angle)*bullets[index].value[1],
                    bullets[index].y+sin(angle)*bullets[index].value[1],
                    1,0.0,scratchValues[0]+bullets[index].value[3],angle+bullets[index].value[2],
                    1,53,1,41);
            }
            bullets[index].value[1] = bullets[index].value[1]+24.0;
            bullets[index].value[3] = bullets[index].value[3]+0.2;
        }
        if (bullets[index].count == 200)
            bullets[index].count = scratchCounters[6];
    }
}

void moveTimedReflection(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].value[0];
    bullets[index].y = bullets[index].y+bullets[index].value[1];
    if (bullets[index].x < -8.0 || bullets[index].x > 392.0)
    {
        if (bullets[index].count >= 400)
            bullets[index].active = 0;
        else
            bullets[index].value[0] = bullets[index].value[0]*-1.0;
    }
    if (bullets[index].y < -8.0 || bullets[index].y > 456.0)
    {
        if (bullets[index].count >= 400)
            bullets[index].active = 0;
        else
            bullets[index].value[1] = bullets[index].value[1]*-1.0;
    }
}

void moveDampedTurning(int index)
{
    if (bullets[index].count >= 0)
    {
        bullets[index].angle = bullets[index].angle+bullets[index].value[0];
        bullets[index].value[0] = bullets[index].value[0]*0.995;
        bullets[index].x = bullets[index].x+cos(bullets[index].angle)*bullets[index].speed;
        bullets[index].y = bullets[index].y+sin(bullets[index].angle)*bullets[index].speed;
        if (bullets[index].x < -50.0 || bullets[index].y < -50.0 || bullets[index].x > 434.0 || bullets[index].y > 498.0)
            bullets[index].active = 0;
    }
}

void moveSpiralRelease(int index)
{
    if (bullets[index].count >= 0)
    {
        if (bullets[index].count <= 84)
        {
            bullets[index].x = bullets[index].x+cos(bullets[index].value[0])*4.5;
            bullets[index].y = bullets[index].y+sin(bullets[index].value[0])*4.5;
        }
        else
        {
            if (bullets[index].count == 85)
            {
                double dx = bullets[index].x - bullets[index].value[4];
                double dy = bullets[index].y - bullets[index].value[5];
                bullets[index].value[0] = atan2(dy,dx);
                bullets[index].value[1] = sqrt(dx*dx+dy*dy);
            }
            bullets[index].x = bullets[index].value[4]+cos(bullets[index].value[0])*bullets[index].value[1];
            bullets[index].y = bullets[index].value[5]+sin(bullets[index].value[0])*bullets[index].value[1];
            bullets[index].value[0] = bullets[index].value[0]+bullets[index].value[3];
            if (bullets[index].count <= 180)
                bullets[index].value[3] = bullets[index].value[3]+0.001;
            else
                bullets[index].value[3] = bullets[index].value[3]*0.95;
            bullets[index].value[1] = bullets[index].value[1]+bullets[index].value[2];
            bullets[index].value[2] = bullets[index].value[2]+bullets[index].value[6];
            if (bullets[index].value[2] > 0.0)
                bullets[index].value[6] = bullets[index].value[6]+0.02;
            double y, x;
            x = bullets[index].value[4]+cos(bullets[index].value[0])*bullets[index].value[1];
            y = bullets[index].value[5]+sin(bullets[index].value[0])*bullets[index].value[1];
            bullets[index].angle = atan2(y-bullets[index].y,x-bullets[index].x);
            if (bullets[index].count >= 250)
            {
                if (bullets[index].x < -40.0 || bullets[index].y < -40.0 || bullets[index].x > 424.0 || bullets[index].y > 488.0)
                    bullets[index].active = 0;
            }
        }
    }
}

void moveThenTrackPoint(int index)
{
    if (bullets[index].count < bullets[index].counter[0])
    {
        bullets[index].x = bullets[index].x+bullets[index].value[0];
        bullets[index].y = bullets[index].y+bullets[index].value[1];
        if (bullets[index].count == bullets[index].counter[0]-1)
        {
            bullets[index].value[0] = bullets[index].x-backgroundValues[5];
            bullets[index].value[1] = bullets[index].y-backgroundValues[6];
        }
    }
    else
    {
        bullets[index].x = backgroundValues[5]+bullets[index].value[0];
        bullets[index].y = backgroundValues[6]+bullets[index].value[1];
    }
    if (sceneFrame == bullets[index].counter[1])
        clearProjectile(index,100);
}

void moveTrackPoint(int index)
{
    if (bullets[index].count == 0)
    {
        bullets[index].value[0] = bullets[index].x-backgroundValues[5];
        bullets[index].value[1] = bullets[index].y-backgroundValues[6];
    }
    else
    {
        bullets[index].x = backgroundValues[5]+bullets[index].value[0];
        bullets[index].y = backgroundValues[6]+bullets[index].value[1];
    }
    if (sceneFrame == bullets[index].counter[1])
        clearProjectile(index,100);
}

void moveOscillatingTurnWide(int index)
{
    if (bullets[index].count >= 0)
    {
        bullets[index].angle = bullets[index].value[1] + sin(bullets[index].value[0])*0.5*bullets[index].speed/4.0;
        bullets[index].value[0] = bullets[index].value[0]+0.09*bullets[index].speed/4.0;
        bullets[index].x = bullets[index].x+cos(bullets[index].angle)*bullets[index].speed;
        bullets[index].y = bullets[index].y+sin(bullets[index].angle)*bullets[index].speed;
        if (bullets[index].x < -40.0 || bullets[index].y < -40.0 || bullets[index].x > 424.0 || bullets[index].y > 488.0)
            bullets[index].active = 0;
    }
}

void moveFromTrackedPoint(int index)
{
    bullets[index].x = backgroundValues[5]+bullets[index].value[0]*bullets[index].count+(192.0-backgroundValues[5])*0.01;
    bullets[index].y = backgroundValues[6]+bullets[index].value[1]*bullets[index].count+(224.0-backgroundValues[6])*0.01;
    if (bullets[index].x < -80.0 || bullets[index].y < -80.0 || bullets[index].x > 464.0 || bullets[index].y > 528.0)
        bullets[index].active = 0;
}

void moveContractAndEmit(int index)
{
    if (bullets[index].value[3] > 0.0)
    {
        bullets[index].x = bullets[index].value[0]+cos(bullets[index].value[2])*bullets[index].value[3];
        bullets[index].y = bullets[index].value[1]+sin(bullets[index].value[2])*bullets[index].value[3];
        bullets[index].value[2] = bullets[index].value[2]+bullets[index].value[4];
        bullets[index].value[3] = bullets[index].value[3]-scratchValues[0];
        if (bullets[index].value[3] < 0.0)
            bullets[index].value[3] = 0.0;
    }
    else if (difficulty >= 2)
    {
        if (bullets[index].count % 900 == bullets[index].counter[0])
            createProjectileSpread(12,2,bullets[index].counter[1],bullets[index].counter[2],bullets[index].counter[3],0,255,
                bullets[index].value[0],bullets[index].value[1],scratchCounters[0],scratchValues[1],1.4,bullets[index].value[5],1,0,1,41);
    }
    else if (difficulty == 0)
    {
        if (bullets[index].count == 800)
            clearProjectile(index,100);
    }
}

void moveAttachedOrbit(int index)
{
    bullets[index].angle = scratchValues[0];
    bullets[index].x = enemies[bossState.specialIndex].x+cos(scratchValues[0]+bullets[index].value[1])*bullets[index].value[0];
    bullets[index].y = enemies[bossState.specialIndex].y+sin(scratchValues[0]+bullets[index].value[1])*bullets[index].value[0];
}

void moveFixedDirection(int index)
{
    bullets[index].x = bullets[index].x+cos(scratchValues[0])*scratchValues[1];
    bullets[index].y = bullets[index].y+sin(scratchValues[0])*scratchValues[1];
    if (bullets[index].count == 420)
        bullets[index].active = 0;
}

void updateBubbleRadius(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
        double dx = player.x-bubbles[index].x;
        double dy = player.y-bubbles[index].y;
        double angle = atan2(dy,dx);
        double speed = sqrt(dx*dx+dy*dy)*0.01;
        bubbles[index].x = bubbles[index].x+cos(angle)*speed;
        bubbles[index].y = bubbles[index].y+sin(angle)*speed;
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void moveTopEmitter(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].value[0];
    if (sceneFrame % 8 == 0)
    {
        double speed = 1.1+sin(scratchValues[2])*0.6+sin(scratchValues[3])*0.4;
        createProjectileSpread(1,1,0,255,255,0,255,bullets[index].x,0.0,1,0.0,speed,1.5707963267949,1,1,1,41);
        scratchValues[2] = scratchValues[2]+0.28;
        scratchValues[3] = scratchValues[3]+0.45;
    }
    if (difficulty == 1 && sceneFrame % 10 == 0)
    {
        createProjectileSpread(4,3,255,190,64,0,255,bullets[index].x,0.0,1,0.0,bullets[index].value[1],1.5707963267949,1,1,1,41);
        bullets[index].value[1] = bullets[index].value[1]+0.037;
    }
    if (bullets[index].x <= -25.0 || bullets[index].x >= 409.0)
        bullets[index].active = 0;
}

void moveAlternatingTopEmitter(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].value[0];
    if (sceneFrame % bullets[index].counter[0] == 0)
    {
        double speed = 1.18+sin(scratchValues[2])*0.7+sin(scratchValues[3])*0.45;
        if (bullets[index].counter[1]++ % 2 == 0)
            createProjectileSpread(1,1,0,255,255,0,255,bullets[index].x,0.0,1,0.0,speed,1.5707963267949,1,1,1,41);
        else
            createProjectileSpread(0,2,0,230,230,0,255,bullets[index].x,0.0,1,0.0,speed,1.5707963267949,1,1,1,41);
        scratchValues[2] = scratchValues[2]+0.28;
        scratchValues[3] = scratchValues[3]+0.57;
    }
    if (sceneFrame % bullets[index].counter[2] == 0)
    {
        createProjectileSpread(4,3,255,190,64,0,255,bullets[index].x,0.0,1,0.0,bullets[index].value[1],1.5707963267949,1,1,1,41);
        bullets[index].value[1] = bullets[index].value[1]+0.037;
    }
    if (bullets[index].x <= -25.0 || bullets[index].x >= 409.0)
        bullets[index].active = 0;
}

void moveFourEdgeEmitter(int index)
{
    if (bullets[index].counter[3] == 0)
    {
        bullets[index].x = bullets[index].x+2.2;
        if (sceneFrame % 6 == 0)
        {
            double speed = 1.02+sin(scratchValues[2])*0.55+sin(scratchValues[3])*0.45;
            if (bullets[index].counter[1]++ % 2 == 0)
                createProjectileSpread(1,1,0,255,255,0,255,bullets[index].x,0.0,1,0.0,speed,1.5707963267949,1,1,1,41);
            else
                createProjectileSpread(0,2,0,230,230,0,255,bullets[index].x,0.0,1,0.0,speed,1.5707963267949,1,1,1,41);
            scratchValues[2] = scratchValues[2]+0.21;
            scratchValues[3] = scratchValues[3]+0.52;
        }
        if (sceneFrame % 8 == 0)
        {
            createProjectileSpread(4,3,255,190,64,0,255,bullets[index].x,0.0,1,0.0,bullets[index].value[1],1.5707963267949,1,1,1,41);
            bullets[index].value[1] = bullets[index].value[1]+0.037;
        }
        if (bullets[index].x >= 409.0)
            bullets[index].active = 0;
    }
    else if (bullets[index].counter[3] == 1)
    {
        bullets[index].y = bullets[index].y+2.7;
        if (sceneFrame % 5 == 0)
        {
            double speed = 1.02+sin(scratchValues[2])*0.55+sin(scratchValues[3])*0.45;
            if (bullets[index].counter[1]++ % 2 == 0)
                createProjectileSpread(1,1,0,255,255,0,255,384.0,bullets[index].y,1,0.0,speed,3.1415926535898,1,1,1,41);
            else
                createProjectileSpread(0,2,0,230,230,0,255,384.0,bullets[index].y,1,0.0,speed,3.1415926535898,1,1,1,41);
            scratchValues[2] = scratchValues[2]+0.21;
            scratchValues[3] = scratchValues[3]+0.52;
        }
        if (sceneFrame % 7 == 0)
        {
            createProjectileSpread(4,3,255,190,64,0,255,384.0,bullets[index].y,1,0.0,bullets[index].value[1],3.1415926535898,1,1,1,41);
            bullets[index].value[1] = bullets[index].value[1]+0.037;
        }
        if (bullets[index].y >= 473.0)
            bullets[index].active = 0;
    }
    else if (bullets[index].counter[3] == 2)
    {
        bullets[index].x = bullets[index].x-2.2;
        if (sceneFrame % 6 == 0)
        {
            double speed = 1.02+sin(scratchValues[2])*0.55+sin(scratchValues[3])*0.45;
            if (bullets[index].counter[1]++ % 2 == 0)
                createProjectileSpread(1,1,0,255,255,0,255,bullets[index].x,448.0,1,0.0,speed,-1.5707963267949,1,1,1,41);
            else
                createProjectileSpread(0,2,0,230,230,0,255,bullets[index].x,448.0,1,0.0,speed,-1.5707963267949,1,1,1,41);
            scratchValues[2] = scratchValues[2]+0.21;
            scratchValues[3] = scratchValues[3]+0.52;
        }
        if (sceneFrame % 8 == 0)
        {
            createProjectileSpread(4,3,255,190,64,0,255,bullets[index].x,448.0,1,0.0,bullets[index].value[1],-1.5707963267949,1,1,1,41);
            bullets[index].value[1] = bullets[index].value[1]+0.037;
        }
        if (bullets[index].x <= -25.0)
            bullets[index].active = 0;
    }
    else
    {
        bullets[index].y = bullets[index].y-2.7;
        if (sceneFrame % 5 == 0)
        {
            double speed = 1.02+sin(scratchValues[2])*0.55+sin(scratchValues[3])*0.45;
            if (bullets[index].counter[1]++ % 2 == 0)
                createProjectileSpread(1,1,0,255,255,0,255,0.0,bullets[index].y,1,0.0,speed,0.0,1,1,1,41);
            else
                createProjectileSpread(0,2,0,230,230,0,255,0.0,bullets[index].y,1,0.0,speed,0.0,1,1,1,41);
            scratchValues[2] = scratchValues[2]+0.21;
            scratchValues[3] = scratchValues[3]+0.52;
        }
        if (sceneFrame % 7 == 0)
        {
            createProjectileSpread(4,3,255,190,64,0,255,0.0,bullets[index].y,1,0.0,bullets[index].value[1],0.0,1,1,1,41);
            bullets[index].value[1] = bullets[index].value[1]+0.037;
        }
        if (bullets[index].y <= -25.0)
            bullets[index].active = 0;
    }
}

void moveWaveDown(int index)
{
    bullets[index].x = bullets[index].value[1]+sin(bullets[index].value[0])*64.0;
    bullets[index].y = bullets[index].y+1.0;
    bullets[index].value[0] = bullets[index].value[0]+0.0195;
    if (bullets[index].y >= 456.0)
        bullets[index].active = 0;
}

void updateBubbleStatic(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void moveRampAndCull(int index)
{
    if (bullets[index].count >= bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
        if (bullets[index].x < -8.0 || bullets[index].x > 392.0 || bullets[index].y < -8.0 || bullets[index].y > 456.0)
            bullets[index].active = 0;
    }
    else if (bullets[index].count >= bullets[index].counter[0])
    {
        double ratio = (double)(bullets[index].count-bullets[index].counter[0])/(double)(bullets[index].counter[1]-bullets[index].counter[0]);
        bullets[index].x = bullets[index].x+bullets[index].moveX*ratio;
        bullets[index].y = bullets[index].y+bullets[index].moveY*ratio;
    }
}

void updateBubbleAttached(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
        bubbles[index].x = enemies[bossState.specialIndex].x;
        bubbles[index].y = enemies[bossState.specialIndex].y+208.0;
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void updateBubbleCycleEmit(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
        approachValue(&bubbles[index].y,bubbles[index].value[0],80.0);
    else if (bubbles[index].counter[0] == 2)
    {
        approachValue(&bubbles[index].y,bubbles[index].value[0],80.0);
        bubbles[index].radius = bubbles[index].radius*0.9;
        if (bubbles[index].radius <= 0.8)
        {
            int count = selectDifficulty(2,3,3,4,0,0);
            double speed = 0.6;
            for (int i = 0; i <= count; i++)
            {
                if (difficulty == 0)
                    createProjectileSpread(0,0,(int)(bubbles[index].red*255.0),(int)(bubbles[index].green*255.0),(int)(bubbles[index].blue*255.0),0,255,bubbles[index].x,bubbles[index].y,9,0.6981317007977333,speed,0.0,0,0,0,41);
                else if (difficulty == 1)
                    createProjectileSpread(0,0,(int)(bubbles[index].red*255.0),(int)(bubbles[index].green*255.0),(int)(bubbles[index].blue*255.0),0,255,bubbles[index].x,bubbles[index].y,11,0.5711986642890546,speed,0.0,0,0,0,41);
                else if (difficulty == 2)
                    createProjectileSpread(0,0,(int)(bubbles[index].red*255.0),(int)(bubbles[index].green*255.0),(int)(bubbles[index].blue*255.0),0,255,bubbles[index].x,bubbles[index].y,15,0.41887902047864,speed,0.0,0,0,0,41);
                else
                    createProjectileSpread(0,0,(int)(bubbles[index].red*255.0),(int)(bubbles[index].green*255.0),(int)(bubbles[index].blue*255.0),0,255,bubbles[index].x,bubbles[index].y,19,0.33069396353576846,speed,0.0,0,0,0,41);
                speed = speed+0.25;
            }
            bubbles[index].y = 698.0;
            bubbles[index].counter[0] = 1;
            bubbles[index].value[0] = 392.0;
            bubbles[index].radius = bubbles[index].targetRadius;
        }
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void updateBubbleBurst(int index)
{
    if (bubbles[index].counter[0] == 0)
    {
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
        if (bubbles[index].radius >= 47.0)
        {
            bubbles[index].counter[0] = 1;
            enemies[bossState.specialIndex].unknown44 = 3;
            enemies[bossState.specialIndex].unknown48 = 0;
            enemies[bossState.specialIndex].unknown52 = 0;
        }
    }
    else if (bubbles[index].counter[0] == 1)
    {
        bubbles[index].radius = bubbles[index].radius*0.91;
        if (bubbles[index].radius <= 0.8)
        {
            double speed = 0.6;
            for (int i = 0; i <= 2; i++)
            {
                createProjectileSpread(0,0,255,255,255,0,255,bubbles[index].x,bubbles[index].y,21,0.29919930034188574,speed,0.0,0,0,0,41);
                speed = speed+0.25;
            }
            bubbles[index].active = 0;
        }
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void movePeriodicOrbit(int index)
{
    if (bullets[index].count % bullets[index].counter[0] <= bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].value[0]+cos(bullets[index].value[2])*bullets[index].value[3];
        bullets[index].y = bullets[index].value[1]+sin(bullets[index].value[2])*bullets[index].value[3];
        bullets[index].value[3] = bullets[index].value[3]+bullets[index].value[4];
        if (bullets[index].count % bullets[index].counter[0] == bullets[index].counter[1])
            bullets[index].value[3] = bullets[index].value[3]+bullets[index].value[5];
    }
    if (bullets[index].x < -24.0 || bullets[index].y < -24.0 || bullets[index].x > 408.0 || bullets[index].y > 472.0)
        bullets[index].active = 0;
}

void moveDampedHorizontal(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX;
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    bullets[index].moveX = bullets[index].moveX*0.99;
    if (bullets[index].y < -8.0 || bullets[index].y > 456.0)
        bullets[index].active = 0;
}

void updateBubbleTimedShrink(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
        if (sceneFrame >= 200)
        {
            bubbles[index].radius = bubbles[index].radius*0.99;
            if (bubbles[index].radius <= 1.0)
                bubbles[index].active = 0;
        }
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void updateBubbleRingBurst(int index)
{
    if (bubbles[index].counter[0] == 0)
    {
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
        if (bubbles[index].radius >= bubbles[index].targetRadius-0.1)
            bubbles[index].counter[0] = 1;
    }
    else if (bubbles[index].counter[0] == 1)
    {
        bubbles[index].radius = bubbles[index].radius*0.95;
        if (bubbles[index].radius <= 1.2)
        {
            createProjectileSpread(4,0,(int)(bubbles[index].red*255.0),(int)(bubbles[index].green*255.0),(int)(bubbles[index].blue*255.0),0,255,bubbles[index].x,bubbles[index].y,scratchCounters[0],6.2831853071796/scratchCounters[0],0.5,0.0,0,0,0,40);
            bubbles[index].active = 0;
        }
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void updateBubbleDoubleBurst(int index)
{
    if (bubbles[index].counter[0] == 0)
    {
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,10.0);
        if (bubbles[index].radius >= bubbles[index].targetRadius-0.1)
            bubbles[index].counter[0] = 1;
    }
    else if (bubbles[index].counter[0] == 1)
    {
        bubbles[index].radius = bubbles[index].radius*0.91;
        if (bubbles[index].radius <= 1.2)
        {
            createProjectileSpread(selectDifficulty(1,1,2,2,0,0),0,(int)(bubbles[index].red*255.0),(int)(bubbles[index].green*255.0),(int)(bubbles[index].blue*255.0),2,255,bubbles[index].x,bubbles[index].y,selectDifficulty(14,16,16,18,0,0),6.2831853071796/selectDifficulty(14,16,16,18,0,0),2.0,0.0,0,0,0,41);
            createProjectileSpread(selectDifficulty(1,1,2,2,0,0),0,(int)(bubbles[index].red*255.0),(int)(bubbles[index].green*255.0),(int)(bubbles[index].blue*255.0),2,255,bubbles[index].x,bubbles[index].y,selectDifficulty(15,17,17,19,0,0),6.2831853071796/selectDifficulty(15,17,17,19,0,0),2.6,0.0,0,0,0,41);
            bubbles[index].active = 0;
        }
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void moveVerticalAndMark(int index)
{
    bullets[index].y = bullets[index].y+bullets[index].value[0];
    if (bullets[index].y > 456.0)
        bullets[index].active = 0;
    bullets[index].unknown60 = scratchCounters[3] != bullets[index].counter[0];
}

void moveOffsetColumn(int index)
{
    bullets[index].x = bullets[index].value[2]+bullets[index].counter[1]*scratchValues[1];
    bullets[index].value[1] = bullets[index].value[1]+bullets[index].value[0];
    bullets[index].y = bullets[index].value[1]+bullets[index].counter[1]*scratchValues[0];
    if (bullets[index].value[1] > 506.0)
        bullets[index].active = 0;
    bullets[index].unknown60 = scratchCounters[3] != bullets[index].counter[0];
}

void moveExpandingOrbit(int index)
{
    bullets[index].x = cos(scratchValues[0]+bullets[index].value[0])*bullets[index].value[1]+192.0;
    bullets[index].y = sin(scratchValues[0]+bullets[index].value[0])*bullets[index].value[1]+224.0;
    bullets[index].value[1] = bullets[index].value[1]+bullets[index].value[2];
    if (bullets[index].value[1] > 310.0)
        bullets[index].active = 0;
}

void moveSpiralEmit(int index)
{
    bullets[index].x = bullets[index].x+cos(bullets[index].value[0])*bullets[index].value[1];
    bullets[index].y = bullets[index].y+sin(bullets[index].value[0])*bullets[index].value[1];
    bullets[index].value[0] = bullets[index].value[0]+bullets[index].value[2];
    if (bullets[index].count <= 60)
    {
        bullets[index].value[1] = bullets[index].value[1]*0.97;
        bullets[index].value[2] = bullets[index].value[2]*0.99;
    }
    else
    {
        approachValue(&bullets[index].value[1],4.0,40.0);
        bullets[index].value[2] = bullets[index].value[2]*0.99;
    }
    if (bullets[index].count%scratchCounters[2] == 0)
    {
        double shotAngle, angle, radius;
        angle = nextSequenceValue(6283.0)*0.001;
        shotAngle = nextSequenceValue(6283.0)*0.001;
        radius = nextSequenceValue(4000.0)*0.01;
        if (bullets[index].counter[0] == 1)
            createProjectileSpread(9,0,32,32,255,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
        else
            createProjectileSpread(9,0,255,32,32,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
    }
    if (bullets[index].count%scratchCounters[4] == 0)
    {
        double shotAngle, angle, radius;
        angle = nextSequenceValue(6283.0)*0.001;
        shotAngle = nextSequenceValue(6283.0)*0.001;
        radius = nextSequenceValue(4000.0)*0.01;
        if (bullets[index].counter[0] == 1)
            createProjectileSpread(9,0,32,32,255,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
        else
            createProjectileSpread(9,0,255,32,32,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
    }
    if (bullets[index].x < -80.0 || bullets[index].x > 464.0 || bullets[index].y < -80.0 || bullets[index].y > 528.0)
        bullets[index].active = 0;
}

void moveOrbitEmit(int index)
{
    if (bullets[index].count <= 60)
    {
        bullets[index].x = cos(bullets[index].value[4])*bullets[index].value[0]+192.0;
        bullets[index].y = sin(bullets[index].value[4])*bullets[index].value[0]+224.0;
        approachValue(&bullets[index].value[0],bullets[index].value[1],20.0);
    }
    else
    {
        bullets[index].x = cos(bullets[index].value[4])*bullets[index].value[1]+192.0;
        bullets[index].y = sin(bullets[index].value[4])*bullets[index].value[1]+224.0;
        bullets[index].value[4] = bullets[index].value[4]+bullets[index].value[2];
        approachValue(&bullets[index].value[2],bullets[index].value[3],40.0);
    }
    if (bullets[index].count%scratchCounters[2] == 0)
    {
        double shotAngle, angle, radius;
        angle = nextSequenceValue(6283.0)*0.001;
        shotAngle = nextSequenceValue(6283.0)*0.001;
        radius = nextSequenceValue(4000.0)*0.01;
        if (bullets[index].counter[0] == 1)
            createProjectileSpread(9,0,32,32,255,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
        else
            createProjectileSpread(9,0,255,32,32,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
    }
    if (bullets[index].count%scratchCounters[3] == 0)
    {
        double shotAngle, angle, radius;
        angle = nextSequenceValue(6283.0)*0.001;
        shotAngle = nextSequenceValue(6283.0)*0.001;
        radius = nextSequenceValue(4000.0)*0.01;
        if (bullets[index].counter[0] == 1)
            createProjectileSpread(9,0,32,32,255,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
        else
            createProjectileSpread(9,0,255,32,32,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
    }
}

void approachThenBurst(int index)
{
    if (bullets[index].count <= 59)
    {
        approachValue(&bullets[index].x,bullets[index].value[0],20.0);
        approachValue(&bullets[index].y,bullets[index].value[1],20.0);
    }
    else
    {
        if (bullets[index].count%scratchCounters[2] == 0 || bullets[index].count%scratchCounters[3] == 0)
        {
            if (bullets[index].counter[0] == 0)
                createProjectileSpread(9,0,32,32,255,2,255,bullets[index].x,bullets[index].y,1,0.0,bullets[index].value[4],bullets[index].value[2],1,96,1,41);
            else
                createProjectileSpread(9,0,255,32,32,2,255,bullets[index].x,bullets[index].y,1,0.0,bullets[index].value[4],bullets[index].value[2],1,96,1,41);
        }
        bullets[index].value[2] = bullets[index].value[2]+bullets[index].value[3];
        if (bullets[index].count == 200)
        {
            double offset = nextSequenceValue(1) ? 0.9 : -0.9;
            for (int i=0; i<=scratchCounters[5]; i++)
            {
                double angle = nextSequenceValue(6283.0)*0.001;
                double radius = 40.0;
                if (bullets[index].counter[0] == 0)
                    createProjectileSpread(9,0,32,32,255,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,selectDifficulty(0.7,0.8,0.9,1.0,0.0,0.0)*scratchValues[0],angle+offset,1,2,1,41);
                else
                    createProjectileSpread(9,0,255,32,32,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,selectDifficulty(0.7,0.8,0.9,1.0,0.0,0.0)*scratchValues[0],angle+offset,1,2,1,41);
            }
            if (difficulty == 2)
            {
                if (bullets[index].counter[0] == 0)
                    createProjectileSpread(1,0,0,0,255,2,255,bullets[index].x,bullets[index].y,5,0.6981317007977333,1.0,0.0,0,2,1,41);
                else
                    createProjectileSpread(1,0,255,0,0,2,255,bullets[index].x,bullets[index].y,5,0.6981317007977333,1.0,0.0,0,2,1,41);
            }
            else if (difficulty == 3)
            {
                if (bullets[index].counter[0] == 0)
                    createProjectileSpread(1,0,0,0,255,2,255,bullets[index].x,bullets[index].y,13,0.4833219467061231,1.0,0.0,0,2,1,41);
                else
                    createProjectileSpread(1,0,255,0,0,2,255,bullets[index].x,bullets[index].y,13,0.4833219467061231,1.0,0.0,0,2,1,41);
            }
            clearProjectile(index,100);
        }
    }
}

void moveEaseTransition(int index)
{
    if (bullets[index].count >= bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
    }
    else if (bullets[index].count >= bullets[index].counter[0])
    {
        if (bullets[index].count == bullets[index].counter[0])
        {
            bullets[index].moveX = bullets[index].moveX*selectDifficulty(0.7,0.8,0.9,1.0,0.0,0.0);
            bullets[index].moveY = bullets[index].moveY*selectDifficulty(0.7,0.8,0.9,1.0,0.0,0.0);
        }
        double ratio = (double)(bullets[index].count-bullets[index].counter[0])/(double)(bullets[index].counter[1]-bullets[index].counter[0]);
        bullets[index].x = bullets[index].x+bullets[index].moveX*ratio;
        bullets[index].y = bullets[index].y+bullets[index].moveY*ratio;
    }
    else
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX*bullets[index].value[0];
        bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].value[0];
        bullets[index].value[0] = bullets[index].value[0]*scratchValues[1];
    }
    if (bullets[index].x < -8.0 || bullets[index].y < -8.0 || bullets[index].x > 392.0 || bullets[index].y > 456.0)
        bullets[index].active = 0;
}

void moveFigureEightEmit(int index)
{
    bullets[index].x = cos(scratchValues[1]+bullets[index].value[1])*140.0+192.0;
    bullets[index].y = sin((scratchValues[1]+bullets[index].value[1])*2.0)*80.0+130.0;
    if (bullets[index].count%scratchCounters[2] == 0)
    {
        double shotAngle, angle, radius;
        angle = nextSequenceValue(6283.0)*0.001;
        shotAngle = nextSequenceValue(6283.0)*0.001;
        radius = nextSequenceValue(4000.0)*0.01;
        if (bullets[index].counter[0] == 1)
            createProjectileSpread(9,0,32,32,255,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
        else
            createProjectileSpread(9,0,255,32,32,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
    }
    if (bullets[index].count%scratchCounters[3] == 0)
    {
        double shotAngle, angle, radius;
        angle = nextSequenceValue(6283.0)*0.001;
        shotAngle = nextSequenceValue(6283.0)*0.001;
        radius = nextSequenceValue(4000.0)*0.01;
        if (bullets[index].counter[0] == 1)
            createProjectileSpread(9,0,32,32,255,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
        else
            createProjectileSpread(9,0,255,32,32,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],shotAngle,1,2,1,41);
    }
}

void moveTowardPlayerEmit(int index)
{
    double dx = player.x-bullets[index].x;
    double dy = player.y-bullets[index].y;
    double aim = atan2(dy,dx);
    double speed = sqrt(dx*dx+dy*dy)*0.007;
    bullets[index].x = bullets[index].x+cos(aim)*speed;
    bullets[index].y = bullets[index].y+sin(aim)*speed;
    if (difficulty != 0)
    {
        if (bullets[index].count%scratchCounters[2] == 0)
        {
            double angle = nextSequenceValue(6283.0)*0.001;
            double theta = nextSequenceValue(6283.0)*0.001;
            double radius = nextSequenceValue(4000.0)*0.01;
            createProjectileSpread(9,0,32,255,32,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],theta,1,2,1,41);
        }
        if (bullets[index].count%scratchCounters[3] == 0)
        {
            double angle = nextSequenceValue(6283.0)*0.001;
            double theta = nextSequenceValue(6283.0)*0.001;
            double radius = nextSequenceValue(4000.0)*0.01;
            createProjectileSpread(9,0,32,255,32,2,255,bullets[index].x+cos(angle)*radius,bullets[index].y+sin(angle)*radius,1,0.0,scratchValues[0],theta,1,2,1,41);
        }
    }
}

void approachHorizontalAndColor(int index)
{
    approachValue(&bullets[index].x,bullets[index].value[0],bullets[index].value[1]);
    if ((double)bullets[index].count == bullets[index].value[2])
        clearProjectile(index,100);
    if (abs(bullets[index].x-bullets[index].value[0]) <= 30.0)
        setBulletColor(index,255,0,0);
}

void approachVerticalAndColor(int index)
{
    approachValue(&bullets[index].y,bullets[index].value[0],bullets[index].value[1]);
    if ((double)bullets[index].count == bullets[index].value[2])
        clearProjectile(index,100);
    if (abs(bullets[index].y-bullets[index].value[0]) <= 30.0)
        setBulletColor(index,255,0,0);
}

void expireAtFrame80(int index)
{
    if (bullets[index].count == 80)
        clearProjectile(index,100);
}

void emitRotatingShot(int index)
{
    if (bullets[index].count%bullets[index].counter[0] == 0)
    {
        createProjectileSpread(9,0,255,0,0,2,255,bullets[index].x,bullets[index].y,1,0.0,bullets[index].value[0],bullets[index].value[1],1,2,1,41);
        bullets[index].value[1] = bullets[index].value[1]+0.111;
    }
}

void interpolateProjectile(int index)
{
    int start = bullets[index].counter[0];
    int end = bullets[index].counter[1];
    bullets[index].x = bullets[start].x+(bullets[end].x-bullets[start].x)*bullets[index].value[0];
    bullets[index].y = bullets[start].y+(bullets[end].y-bullets[start].y)*bullets[index].value[0];
    bullets[index].blendParam = bullets[start].blendParam+(int)((bullets[end].blendParam-bullets[start].blendParam)*bullets[index].value[0]);
}

void moveHorizontalAndCull(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX;
    if (bullets[index].x > 414.0 || bullets[index].x < -30.0)
        bullets[index].active = 0;
}

void moveAndConvertAtContact(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX;
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    for (int i=0; i<3000; i++)
    {
        if (bullets[i].active == 1 && bullets[i].kind == 11)
        {
            if (fabs(bullets[index].x-bullets[i].x) <= 8.0 && fabs(bullets[index].y-bullets[i].y) <= 8.0)
            {
                createProjectileSpread(9,2,0,255,0,2,255,bullets[index].x,bullets[index].y,1,0.0,scratchValues[0]+0.1,0.0,0,0,1,41);
                clearProjectile(index,100);
            }
        }
    }
    if (bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void updateBubbleFollowPlayer(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
        double dx = player.x-bubbles[index].x;
        double dy = player.y-bubbles[index].y;
        double angle = atan2(dy,dx);
        double speed = sqrt(dx*dx+dy*dy)*0.01;
        bubbles[index].x = bubbles[index].x+cos(angle)*speed;
        bubbles[index].y = bubbles[index].y+sin(angle)*speed;
        approachValue(&bubbles[index].radius,bubbles[0].targetRadius,50.0);
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void moveWaveringAngle(int index)
{
    if (bullets[index].count >= 0)
    {
        bullets[index].angle = bullets[index].value[1]+sin(bullets[index].value[0])*0.4*bullets[index].speed/3.0;
        bullets[index].value[0] = bullets[index].value[0]+0.13*bullets[index].speed/3.0;
        bullets[index].x = bullets[index].x+cos(bullets[index].angle)*bullets[index].speed;
        bullets[index].y = bullets[index].y+sin(bullets[index].angle)*bullets[index].speed;
    }
    if (bullets[index].x < -32.0 || bullets[index].y < -32.0 || bullets[index].x > 416.0 || bullets[index].y > 480.0)
        bullets[index].active = 0;
}

void moveApproachSpeed(int index)
{
    bullets[index].x = bullets[index].x+cos(bullets[index].angle)*bullets[index].speed;
    bullets[index].y = bullets[index].y+sin(bullets[index].angle)*bullets[index].speed;
    approachValue(&bullets[index].speed,bullets[index].value[0],30.0);
    if (bullets[index].x < -8.0 || bullets[index].y < -8.0 || bullets[index].x > 392.0 || bullets[index].y > 456.0)
        bullets[index].active = 0;
}

void moveAcrossAndScatter(int index)
{
    if (bullets[index].counter[0] != 0)
    {
        if (bullets[index].x <= 20.0)
        {
            bullets[index].x = 20.0;
            bullets[index].counter[0] = 0;
            bullets[index].value[0] = atan2(nextSequenceValue(1200.0)*0.1+(-20.0)-bullets[index].y,364.0-bullets[index].x);
            bullets[index].speed = 0.0;
            bullets[index].value[1] = bullets[index].value[1]+0.016;
            int shade, child;
            double angle, radius, theta, moveSpeed;
            for (int i=0; i<=25; i++)
            {
                shade = nextSequenceValue(100);
                child = allocateProjectile(0,0,shade,shade+nextSequenceValue(90)+30,shade+nextSequenceValue(35)+120,0,255,0,41);
                if (child != -1)
                {
                    angle = nextSequenceValue(6283.0)*0.001;
                    radius = nextSequenceValue(4000.0)*0.01;
                    theta = nextSequenceValue(6283.0)*0.001;
                    moveSpeed = 1.0+nextSequenceValue(150.0)*0.01;
                    bullets[child].x = bullets[index].x+cos(angle)*radius;
                    bullets[child].y = bullets[index].y+sin(angle)*radius;
                    bullets[child].update = 110;
                    bullets[child].speed = 0.0;
                    bullets[child].value[0] = cos(theta)*moveSpeed;
                    bullets[child].value[1] = sin(theta)*moveSpeed-2.2;
                    bullets[child].value[2] = nextSequenceValue(100.0)*0.001+0.1;
                    bullets[child].value[3] = 0.98;
                    bullets[child].value[4] = nextSequenceValue(100.0)*0.001+0.95;
                }
            }
            if (shakeState.shakeActive == 0)
                startScreenShake(6,12);
        }
        else
        {
            bullets[index].x = bullets[index].x+cos(bullets[index].value[0])*bullets[index].speed;
            bullets[index].y = bullets[index].y+sin(bullets[index].value[0])*bullets[index].speed;
            bullets[index].speed = bullets[index].speed+bullets[index].value[1];
        }
    }
    else
    {
        if (bullets[index].x >= 364.0)
        {
            bullets[index].x = 364.0;
            bullets[index].counter[0] = 1;
            bullets[index].value[0] = atan2(nextSequenceValue(1200.0)*0.1+(-20.0)-bullets[index].y,20.0-bullets[index].x);
            bullets[index].speed = 0.0;
            bullets[index].value[1] = bullets[index].value[1]+0.016;
            int shade, child;
            double angle, radius, theta, moveSpeed;
            for (int i=0; i<=25; i++)
            {
                shade = nextSequenceValue(100);
                child = allocateProjectile(0,0,shade,shade+nextSequenceValue(90)+30,shade+nextSequenceValue(35)+120,0,255,0,41);
                if (child != -1)
                {
                    angle = nextSequenceValue(6283.0)*0.001;
                    radius = nextSequenceValue(4000.0)*0.01;
                    theta = nextSequenceValue(6283.0)*0.001;
                    moveSpeed = 1.0+nextSequenceValue(150.0)*0.01;
                    bullets[child].x = bullets[index].x+cos(angle)*radius;
                    bullets[child].y = bullets[index].y+sin(angle)*radius;
                    bullets[child].update = 110;
                    bullets[child].speed = 0.0;
                    bullets[child].value[0] = cos(theta)*moveSpeed;
                    bullets[child].value[1] = sin(theta)*moveSpeed-2.2;
                    bullets[child].value[2] = nextSequenceValue(100.0)*0.001+0.1;
                    bullets[child].value[3] = 0.98;
                    bullets[child].value[4] = nextSequenceValue(100.0)*0.001+0.95;
                }
            }
            if (shakeState.shakeActive == 0)
                startScreenShake(6,12);
        }
        else
        {
            bullets[index].x = bullets[index].x+cos(bullets[index].value[0])*bullets[index].speed;
            bullets[index].y = bullets[index].y+sin(bullets[index].value[0])*bullets[index].speed;
            bullets[index].speed = bullets[index].speed+bullets[index].value[1];
        }
    }
}

void moveFallingScatter(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].value[0];
    bullets[index].y = bullets[index].y+bullets[index].value[1];
    bullets[index].value[1] = bullets[index].value[1]+bullets[index].value[2];
    bullets[index].value[2] = bullets[index].value[2]*bullets[index].value[3];
    if (bullets[index].y > scratchValues[0] && bullets[index].value[1] > bullets[index].value[4])
    {
        bullets[index].value[0] = bullets[index].value[0]*0.92;
        bullets[index].value[1] = bullets[index].value[1]*0.92;
    }
    if (bullets[index].x < -8.0 || bullets[index].x > 392.0 || bullets[index].y > 456.0)
        bullets[index].active = 0;
}

void moveAcrossAndScatterDense(int index)
{
    if (bullets[index].counter[0] != 0)
    {
        if (bullets[index].x <= 20.0)
        {
            bullets[index].x = 20.0;
            bullets[index].counter[0] = 0;
            bullets[index].value[0] = atan2(nextSequenceValue(1400.0)*0.1+(-20.0)-bullets[index].y,364.0-bullets[index].x);
            bullets[index].speed = 0.0;
            if (bullets[index].value[1] < 2.3)
                bullets[index].value[1] = bullets[index].value[1]+0.2;
            int shade, child;
            double angle, radius, theta, moveSpeed;
            for (int i=0; i<=31; i++)
            {
                shade = nextSequenceValue(100);
                child = allocateProjectile(0,0,shade,shade+nextSequenceValue(90)+30,shade+nextSequenceValue(35)+120,0,255,0,41);
                if (child != -1)
                {
                    angle = nextSequenceValue(6283.0)*0.001;
                    radius = nextSequenceValue(4000.0)*0.01;
                    theta = nextSequenceValue(6283.0)*0.001;
                    moveSpeed = 1.0+nextSequenceValue(150.0)*0.01;
                    bullets[child].x = bullets[index].x+cos(angle)*radius;
                    bullets[child].y = bullets[index].y+sin(angle)*radius;
                    bullets[child].update = 110;
                    bullets[child].speed = 0.0;
                    bullets[child].value[0] = cos(theta)*moveSpeed;
                    bullets[child].value[1] = sin(theta)*moveSpeed-2.2;
                    bullets[child].value[2] = nextSequenceValue(100.0)*0.001+0.1;
                    bullets[child].value[3] = 0.98;
                    bullets[child].value[4] = nextSequenceValue(100.0)*0.001+0.95;
                }
            }
            if (shakeState.shakeActive == 0)
                startScreenShake(6,12);
        }
        else
        {
            bullets[index].x = bullets[index].x+cos(bullets[index].value[0])*bullets[index].speed;
            bullets[index].y = bullets[index].y+sin(bullets[index].value[0])*bullets[index].speed;
            bullets[index].speed = bullets[index].speed+bullets[index].value[1];
        }
    }
    else
    {
        if (bullets[index].x >= 364.0)
        {
            bullets[index].x = 364.0;
            bullets[index].counter[0] = 1;
            bullets[index].value[0] = atan2(nextSequenceValue(1400.0)*0.1+(-20.0)-bullets[index].y,20.0-bullets[index].x);
            bullets[index].speed = 0.0;
            if (bullets[index].value[1] < 2.3)
                bullets[index].value[1] = bullets[index].value[1]+0.2;
            int shade, child;
            double angle, radius, theta, moveSpeed;
            for (int i=0; i<=31; i++)
            {
                shade = nextSequenceValue(100);
                child = allocateProjectile(0,0,shade,shade+nextSequenceValue(90)+30,shade+nextSequenceValue(35)+120,0,255,0,41);
                if (child != -1)
                {
                    angle = nextSequenceValue(6283.0)*0.001;
                    radius = nextSequenceValue(4000.0)*0.01;
                    theta = nextSequenceValue(6283.0)*0.001;
                    moveSpeed = 1.0+nextSequenceValue(150.0)*0.01;
                    bullets[child].x = bullets[index].x+cos(angle)*radius;
                    bullets[child].y = bullets[index].y+sin(angle)*radius;
                    bullets[child].update = 110;
                    bullets[child].speed = 0.0;
                    bullets[child].value[0] = cos(theta)*moveSpeed;
                    bullets[child].value[1] = sin(theta)*moveSpeed-2.2;
                    bullets[child].value[2] = nextSequenceValue(100.0)*0.001+0.1;
                    bullets[child].value[3] = 0.98;
                    bullets[child].value[4] = nextSequenceValue(100.0)*0.001+0.95;
                }
            }
            if (shakeState.shakeActive == 0)
                startScreenShake(6,12);
        }
        else
        {
            bullets[index].x = bullets[index].x+cos(bullets[index].value[0])*bullets[index].speed;
            bullets[index].y = bullets[index].y+sin(bullets[index].value[0])*bullets[index].speed;
            bullets[index].speed = bullets[index].speed+bullets[index].value[1];
        }
    }
}

void moveTowardPlayerAndClear(int index)
{
    double dx = player.x-bullets[index].x;
    double dy = player.y-bullets[index].y;
    double angle = atan2(dy,dx);
    double speed = sqrt(dx*dx+dy*dy)*bullets[index].value[0];
    bullets[index].x = bullets[index].x+cos(angle)*speed;
    bullets[index].y = bullets[index].y+sin(angle)*speed;
    if (bullets[index].value[0] < 0.035)
        bullets[index].value[0] = bullets[index].value[0]+0.0001;
    for (int i=0; i<3000; i++)
    {
        if (bullets[i].active == 1 && bullets[i].kind == 0)
        {
            dx = bullets[i].x-bullets[index].x;
            dy = bullets[i].y-bullets[index].y;
            if (sqrt(dx*dx+dy*dy) <= 96.0)
                clearProjectile(i,100);
        }
    }
}

void moveDampedThenFall(int index)
{
    if (bullets[index].count <= 60)
    {
        bullets[index].x = bullets[index].x+bullets[index].value[0];
        bullets[index].y = bullets[index].y+bullets[index].value[1];
        bullets[index].value[0] = bullets[index].value[0]*0.95;
        bullets[index].value[1] = bullets[index].value[1]*0.95;
    }
    else
    {
        bullets[index].y = bullets[index].y+2.5;
        if (bullets[index].y > 456.0)
            bullets[index].active = 0;
    }
}

void moveDelayedLinear(int index)
{
    if (bullets[index].count >= 120)
    {
        bullets[index].x = bullets[index].x+bullets[index].value[0];
        bullets[index].y = bullets[index].y+bullets[index].value[1];
        if (bullets[index].x < -20.0 || bullets[index].x > 404.0 || bullets[index].y > 468.0 || bullets[index].y < -20.0)
            bullets[index].active = 0;
    }
}

void moveDampedThenAim(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX*(1.0-bullets[index].value[0]);
    bullets[index].y = bullets[index].y+bullets[index].moveY*(1.0-bullets[index].value[0]);
    bullets[index].value[0] = bullets[index].value[0]*0.95;
    if (bullets[index].count == 50)
    {
        double direction = atan2(player.y-enemies[scratchCounters[0]].y,player.x-enemies[scratchCounters[0]].x);
        bullets[index].moveX = cos(direction)*5.0;
        bullets[index].moveY = sin(direction)*5.0;
        bullets[index].angle = direction;
        bullets[index].value[0] = 1.0;
        setBulletColor(index,255,0,0);
    }
    if (bullets[index].x < -20.0 || bullets[index].x > 404.0 || bullets[index].y > 468.0 || bullets[index].y < -20.0)
        bullets[index].active = 0;
}

void moveOrbitAndSpawnEnemy(int index)
{
    if (enemies[scratchCounters[0]].active == 0)
        clearProjectile(index,100);
    else if (bullets[index].count <= 59)
    {
        bullets[index].x = cos(bullets[index].value[4])*(200.0-bullets[index].value[2])+192.0;
        bullets[index].y = bullets[index].value[3]+sin(bullets[index].value[4])*(200.0-bullets[index].value[2]);
        bullets[index].value[2] = bullets[index].value[2]*0.93;
    }
    else
    {
        bullets[index].x = cos(bullets[index].value[4])*200.0+192.0;
        bullets[index].y = bullets[index].value[3]+sin(bullets[index].value[4])*200.0;
        bullets[index].value[4] = bullets[index].value[4]+bullets[index].value[5];
        bullets[index].value[5] = bullets[index].value[5]-bullets[index].value[6];
        bullets[index].value[6] = bullets[index].value[6]*0.9;
        if (bullets[index].count >= 180 && bullets[index].count%20 == 0)
        {
            double theta = atan2(player.y-bullets[index].y,player.x-bullets[index].x);
            int slot = allocateBasicEnemy();
            if (slot != -1)
            {
                enemies[slot].kind = bullets[index].counter[0];
                enemies[slot].maxHealth = sceneMultiplier*100;
                enemies[slot].health = enemies[slot].maxHealth;
                enemies[slot].unknown28 = 1;
                enemies[slot].update = 135;
                enemies[slot].x = bullets[index].x;
                enemies[slot].y = bullets[index].y;
                enemies[slot].value[0] = cos(theta)*3.5;
                enemies[slot].value[1] = sin(theta)*3.5;
                enemies[slot].value[2] = 1.0;
            }
            createProjectileSpread(12,0,bullets[index].counter[1],bullets[index].counter[2],bullets[index].counter[3],0,255,bullets[index].x,bullets[index].y,2,3.1415926535898,2.8,0.0,1,0,1,41);
        }
    }
}

void moveTwoStageApproach(int index)
{
    bullets[index].angle = bullets[index].angle+bullets[index].value[1];
    if (bullets[index].count <= 60)
        approachValue(&bullets[index].y,20.0,15.0);
    else if (bullets[index].count <= 120)
        approachValue(&bullets[index].x,bullets[index].value[0],15.0);
    else
    {
        bullets[index].y = bullets[index].y+bullets[index].moveY;
        if (bullets[index].y > bullets[index].value[9])
            bullets[index].active = 0;
    }
}

void followProjectileOrbit(int index)
{
    int parent = bullets[index].counter[0];
    if (bullets[index].count >= 50 && bullets[parent].active == 0)
        bullets[index].active = 0;
    else
    {
        bullets[index].angle = bullets[parent].angle+bullets[index].value[0];
        bullets[index].x = bullets[parent].x+cos(bullets[index].angle)*bullets[index].value[1];
        bullets[index].y = bullets[parent].y+sin(bullets[index].angle)*bullets[index].value[1];
    }
}

void followProjectileSegment(int index)
{
    int first = bullets[index].counter[0];
    int last = bullets[index].counter[1];
    if (bullets[index].count >= 50 && bullets[first].active == 0 && bullets[last].active == 0)
        bullets[index].active = 0;
    else
    {
        bullets[index].x = bullets[first].x+(bullets[last].x-bullets[first].x)*bullets[index].value[0];
        bullets[index].y = bullets[first].y+(bullets[last].y-bullets[first].y)*bullets[index].value[0];
    }
}

void moveVerticalFixedAngle(int index)
{
    bullets[index].angle = scratchValues[0];
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    if (bullets[index].y > bullets[index].value[9])
        bullets[index].active = 0;
}

void moveVerticalIndexedAngle(int index)
{
    bullets[index].angle = bullets[index].counter[0]*scratchValues[0]+0.1963495408493625;
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    if (bullets[index].y > bullets[index].value[9])
        bullets[index].active = 0;
}

void accelerateSpinAndFollowX(int index)
{
    bullets[index].angle = bullets[index].angle+bullets[index].value[0]*bullets[index].value[2];
    if (bullets[index].value[2] < 1.0)
        bullets[index].value[2] = bullets[index].value[2]+0.01;
    approachValue(&bullets[index].x,player.x+bullets[index].value[1],30.0);
}

void spinAfterFrame331(int index)
{
    if (sceneFrame >= 331)
        bullets[index].angle = bullets[index].angle+scratchValues[0]*scratchValues[4];
}

void orbitAfterFrame331(int index)
{
    if (sceneFrame >= 331)
    {
        bullets[index].angle = bullets[index].angle+scratchValues[1]*scratchValues[4];
        bullets[index].x = cos(bullets[index].value[0])*scratchValues[10]+192.0;
        bullets[index].y = sin(bullets[index].value[0])*scratchValues[10]+224.0;
        bullets[index].value[0] = bullets[index].value[0]+scratchValues[3]*scratchValues[4];
    }
}

void spinReverseScaledAfterFrame331(int index)
{
    if (sceneFrame >= 331)
        bullets[index].angle = bullets[index].angle+(-scratchValues[1])*0.636*scratchValues[4];
}

void spinForwardScaledAfterFrame331(int index)
{
    if (sceneFrame >= 331)
        bullets[index].angle = bullets[index].angle+scratchValues[1]*0.636*scratchValues[4];
}

void followDiagonalOffset(int index)
{
    bullets[index].x = bullets[bullets[index].counter[0]].x+bullets[index].value[0]*25.0;
    bullets[index].y = bullets[bullets[index].counter[0]].y-bullets[index].value[0]*12.0;
}

void moveApproachScaleAndExpire(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX*bullets[index].value[0];
    bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].value[0];
    approachValue(&bullets[index].value[0],0.2,30.0);
    if (bullets[index].count == 350)
        clearProjectile(index,0);
}

void convergeAndScatter(int index)
{
    approachValue(&bullets[index].x,192.0,15.0);
    approachValue(&bullets[index].y,224.0,15.0);
    if (bullets[index].count == 60)
        createEffect(10,DxLib::GetColor(255-scratchCounters[2],255-scratchCounters[3],255-scratchCounters[4]),192.0,224.0);
    else if (bullets[index].count == 100)
    {
        createEffect(14,DxLib::GetColor(255-scratchCounters[2],255-scratchCounters[3],255-scratchCounters[4]),192.0,224.0);
        for (int i=0; i<=29; i++)
        {
            createProjectileSpread(11,1,255-scratchCounters[2],255-scratchCounters[3],255-scratchCounters[4],2,255,192.0,224.0,1,0.0,nextSequenceValue(100.0)*0.01+2.0,nextSequenceValue(6283.0)*0.001,1,0,0,41);
            createProjectileSpread(11,1,255-scratchCounters[2],255-scratchCounters[3],255-scratchCounters[4],2,255,192.0,224.0,1,0.0,1.0+nextSequenceValue(100.0)*0.01,nextSequenceValue(6283.0)*0.001,1,0,0,41);
        }
    }
    else if (bullets[index].count == 101)
        clearProjectile(index,100);
}

void moveSharedCenterOrbit(int index)
{
    bullets[index].x = cos(scratchValues[2]+bullets[index].value[0])*bullets[index].value[1]+scratchValues[0];
    bullets[index].y = sin(scratchValues[2]+bullets[index].value[0])*bullets[index].value[1]+scratchValues[1];
}

void interpolateSharedEndpoints(int index)
{
    bullets[index].x = bullets[scratchCounters[bullets[index].counter[0]]].x+
        (bullets[scratchCounters[bullets[index].counter[1]]].x-bullets[scratchCounters[bullets[index].counter[0]]].x)/5.0*bullets[index].counter[2];
    bullets[index].y = bullets[scratchCounters[bullets[index].counter[0]]].y+
        (bullets[scratchCounters[bullets[index].counter[1]]].y-bullets[scratchCounters[bullets[index].counter[0]]].y)/5.0*bullets[index].counter[2];
}

void moveLimitedBounce(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].value[0];
    bullets[index].y = bullets[index].y+bullets[index].value[1];
    if (bullets[index].counter[0] >= 0)
    {
        if (bullets[index].x < 8.0 || bullets[index].x > 376.0)
        {
            bullets[index].value[0] = bullets[index].value[0]*(-1.0);
            bullets[index].counter[0]--;
        }
        if (bullets[index].y < 8.0 || bullets[index].y > 440.0)
        {
            bullets[index].value[1] = bullets[index].value[1]*(-1.0);
            bullets[index].counter[0]--;
        }
    }
    else
    {
        if (bullets[index].y > 468.0 || bullets[index].x < -20.0 || bullets[index].x > 404.0 || bullets[index].y < -20.0)
            bullets[index].active = 0;
    }
}

void moveCompoundOrbit(int index)
{
    bullets[index].value[0] = bullets[index].value[0]-0.07;
    bullets[index].value[1] = bullets[index].value[1]+0.03;
    bullets[index].value[2] = bullets[index].value[2]+0.013;
    double radius = sin(bullets[index].value[1])*40.0+sin(bullets[index].value[2])*20.0;
    bullets[index].x = cos(bullets[index].value[0])*radius+scratchValues[0];
    bullets[index].y = sin(bullets[index].value[0])*radius+scratchValues[1];
}

void movePeriodicLinear(int index)
{
    if (bullets[index].count%bullets[index].counter[0] == bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
        if (bullets[index].x < -32.0 || bullets[index].y < -32.0 || bullets[index].x > 416.0 || bullets[index].y > 480.0)
            bullets[index].active = 0;
    }
}

void moveDampedAndTurn(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX;
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    bullets[index].moveX = bullets[index].moveX*0.96;
    bullets[index].moveY = bullets[index].moveY*0.96;
    if (bullets[index].count == 90)
    {
        if (bullets[index].counter[2] == 0)
            clearProjectile(index,100);
        else
        {
            if (bullets[index].value[0] >= 0.0)
            {
                if (bullets[index].value[1] >= 0.0)
                    bullets[index].update = 139;
                else
                    bullets[index].update = 138;
            }
            else
            {
                if (bullets[index].value[1] >= 0.0)
                    bullets[index].update = 137;
                else
                    bullets[index].update = 136;
            }
            bullets[index].red = 255;
            bullets[index].green = 255;
            bullets[index].blue = 0;
            bullets[index].angle = bullets[index].angle+3.1415926535898;
        }
    }
}

void movePeriodicUpperLeft(int index)
{
    if (bullets[index].count%bullets[index].counter[0] == bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x+bullets[index].value[0];
        bullets[index].y = bullets[index].y+bullets[index].value[1];
        if (bullets[index].x < -32.0 || bullets[index].y < -32.0)
            bullets[index].active = 0;
    }
}

void movePeriodicLowerLeft(int index)
{
    if (bullets[index].count%bullets[index].counter[0] == bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x+bullets[index].value[0];
        bullets[index].y = bullets[index].y+bullets[index].value[1];
        if (bullets[index].x < -32.0 || bullets[index].y > 480.0)
            bullets[index].active = 0;
    }
}

void movePeriodicUpperRight(int index)
{
    if (bullets[index].count%bullets[index].counter[0] == bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x+bullets[index].value[0];
        bullets[index].y = bullets[index].y+bullets[index].value[1];
        if (bullets[index].x > 416.0 || bullets[index].y < -32.0)
            bullets[index].active = 0;
    }
}

void movePeriodicLowerRight(int index)
{
    if (bullets[index].count%bullets[index].counter[0] == bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x+bullets[index].value[0];
        bullets[index].y = bullets[index].y+bullets[index].value[1];
        if (bullets[index].x > 416.0 || bullets[index].y > 480.0)
            bullets[index].active = 0;
    }
}

void approachEdgeAndEmitArcs(int index)
{
    if (bullets[index].count <= 120)
    {
        approachValue(&bullets[index].x,-20.0,40.0);
        approachValue(&bullets[index].y,50.0,40.0);
    }
    else if (bullets[index].count <= 200)
    {
        approachValue(&bullets[index].x,-20.0,20.0);
        approachValue(&bullets[index].y,224.0,20.0);
        if (bullets[index].count == 160)
            createEffect(12,DxLib::GetColor(255,255,255),enemies[bossState.specialIndex].x,enemies[bossState.specialIndex].y);
        else if (bullets[index].count == 200)
        {
            bullets[index].x = -20.0;
            bullets[index].y = 224.0;
        }
    }
    else
    {
        enemies[bossState.specialIndex].x = enemies[bossState.specialIndex].x-0.0578;
        enemies[bossState.specialIndex].y = enemies[bossState.specialIndex].y+0.0228;
        bullets[index].angle = bullets[index].angle+scratchValues[0];
        if (bullets[index].count%6 == 0)
        {
            int child;
            double radius = nextSequenceValue(380.0)+80.0;
            for (int i=0; i<=5; i++)
            {
                child = allocateProjectile(10,0,0,255,255,0,255,0,41);
                if (child != -1)
                {
                    bullets[child].update = 141;
                    bullets[child].value[0] = radius;
                    bullets[child].value[1] = -1.5707963267949-i*((211600.0-radius*radius)*0.0000003+0.01);
                    bullets[child].x = cos(bullets[child].value[1])*bullets[child].value[0]+(-20.0);
                    bullets[child].y = sin(bullets[child].value[1])*bullets[child].value[0]+224.0;
                    bullets[child].angle = bullets[child].value[1]+1.5707963267949;
                }
            }
        }
        if (bullets[index].count%36 == 0)
        {
            int child;
            double radius = sqrt((player.x-(-20.0))*(player.x-(-20.0))+(player.y-224.0)*(player.y-224.0));
            if (radius < 80.0)
                radius = nextSequenceValue(380.0)+80.0;
            for (int i=0; i<=5; i++)
            {
                child = allocateProjectile(10,0,255,0,0,0,255,0,41);
                if (child != -1)
                {
                    bullets[child].update = 141;
                    bullets[child].value[0] = radius;
                    bullets[child].value[1] = -1.5707963267949-i*((211600.0-radius*radius)*0.0000003+0.01);
                    bullets[child].x = cos(bullets[child].value[1])*bullets[child].value[0]+(-20.0);
                    bullets[child].y = sin(bullets[child].value[1])*bullets[child].value[0]+224.0;
                    bullets[child].angle = bullets[child].value[1]+1.5707963267949;
                }
            }
        }
    }
}

void moveEdgeArc(int index)
{
    bullets[index].x = cos(bullets[index].value[1])*bullets[index].value[0]+(-20.0);
    bullets[index].y = sin(bullets[index].value[1])*bullets[index].value[0]+224.0;
    bullets[index].angle = bullets[index].value[1]+1.5707963267949;
    bullets[index].value[1] = bullets[index].value[1]+scratchValues[0];
    if (bullets[index].value[1] > 1.5707963267949)
        bullets[index].active = 0;
}

void moveRotatedEllipseEmit(int index)
{
    if (bullets[index].count <= 200)
    {
        bullets[index].x = cos(bullets[index].value[0])*scratchValues[0]*cos(scratchValues[2])-sin(bullets[index].value[0])*scratchValues[1]*sin(scratchValues[2])+scratchValues[3];
        bullets[index].y = cos(bullets[index].value[0])*scratchValues[0]*sin(scratchValues[2])+sin(bullets[index].value[0])*scratchValues[1]*cos(scratchValues[2])+scratchValues[4];
        bullets[index].value[0] = bullets[index].value[0]+bullets[index].value[1];
        double direction = atan2(bullets[index].y-enemies[bossState.specialIndex].y,bullets[index].x-enemies[bossState.specialIndex].x);
        if (bullets[index].count%4 == 0)
        {
            createProjectileSpread(11,0,0,0,255,0,255,bullets[index].x,bullets[index].y,1,0.0,2.4,direction,1,0,1,41);
            createProjectileSpread(11,0,32,32,255,0,255,bullets[index].x,bullets[index].y,1,0.0,3.0,direction,1,0,1,41);
            createProjectileSpread(11,0,64,64,255,0,255,bullets[index].x,bullets[index].y,1,0.0,3.6,direction,1,0,1,41);
            createProjectileSpread(11,0,96,96,255,0,255,bullets[index].x,bullets[index].y,1,0.0,4.2,direction,1,0,1,41);
            createProjectileSpread(11,0,128,128,255,0,255,bullets[index].x,bullets[index].y,1,0.0,4.8,direction,1,0,1,41);
        }
        else if (bullets[index].count%4 == 2)
        {
            createProjectileSpread(11,0,0,0,255,0,255,bullets[index].x,bullets[index].y,1,0.0,3.4,direction,1,0,1,41);
            createProjectileSpread(11,0,32,32,255,0,255,bullets[index].x,bullets[index].y,1,0.0,4.1,direction,1,0,1,41);
            createProjectileSpread(11,0,64,64,255,0,255,bullets[index].x,bullets[index].y,1,0.0,4.8,direction,1,0,1,41);
            createProjectileSpread(11,0,96,96,255,0,255,bullets[index].x,bullets[index].y,1,0.0,5.5,direction,1,0,1,41);
            createProjectileSpread(11,0,128,128,255,0,255,bullets[index].x,bullets[index].y,1,0.0,6.2,direction,1,0,1,41);
        }
        if (bullets[index].count%3 == 0)
            createProjectileSpread(4,0,0,255,0,0,255,bullets[index].x,bullets[index].y,1,0.0,2.0,direction+3.1415926535898,1,0,1,41);
        if (bullets[index].count == 200)
        {
            bullets[index].value[2] = bullets[index].x;
            bullets[index].value[3] = bullets[index].y;
        }
    }
    else
    {
        if (bullets[index].count == 201)
        {
            bullets[index].x = cos(bullets[index].value[0])*scratchValues[0]*cos(scratchValues[2])-sin(bullets[index].value[0])*scratchValues[1]*sin(scratchValues[2])+scratchValues[3];
            bullets[index].y = cos(bullets[index].value[0])*scratchValues[0]*sin(scratchValues[2])+sin(bullets[index].value[0])*scratchValues[1]*cos(scratchValues[2])+scratchValues[4];
            double direction = atan2(bullets[index].y-bullets[index].value[3],bullets[index].x-bullets[index].value[2]);
            bullets[index].value[4] = cos(direction)*7.0;
            bullets[index].value[5] = sin(direction)*7.0;
        }
        bullets[index].x = bullets[index].x+bullets[index].value[4];
        bullets[index].y = bullets[index].y+bullets[index].value[5];
        if (bullets[index].x < -100.0 || bullets[index].y < -100.0 || bullets[index].x > 484.0 || bullets[index].y > 548.0)
            bullets[index].active = 0;
    }
}

void moveRampThenShake(int index)
{
    if (bullets[index].count >= bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
        if (bullets[index].y >= 428.0)
        {
            bullets[index].update = 144;
            if (shakeState.shakeActive == 0)
                startScreenShake(4,8);
        }
    }
    else if (bullets[index].count >= bullets[index].counter[0])
    {
        double ratio = (double)(bullets[index].count-bullets[index].counter[0])/(double)(bullets[index].counter[1]-bullets[index].counter[0]);
        bullets[index].x = bullets[index].x+bullets[index].moveX*ratio;
        bullets[index].y = bullets[index].y+bullets[index].moveY*ratio;
    }
}

void fadeAndScatterOnContact(int index)
{
    if (bullets[index].red == 255)
    {
        for (int i=0; i<3000; i++)
        {
            if (bullets[i].active == 1 && bullets[i].kind == 9)
            {
                double dx = bullets[i].x-bullets[index].x;
                double dy = bullets[i].y-bullets[index].y;
                if (sqrt(dx*dx+dy*dy) <= 80.0)
                    bullets[index].red = 254;
            }
        }
        if ((bullets[index].x < -90.0 || 474.0 < bullets[index].x) && bullets[index].count >= 600)
            bullets[index].active = 0;
    }
    else
    {
        bullets[index].red -= 4;
        if (bullets[index].red <= 3)
        {
            for (int i=0; i<=4; i++)
            {
                int slot = allocateProjectile(11,0,0,255,0,0,255,1,41);
                if (slot != -1)
                {
                    bullets[slot].counter[0] = 0;
                    bullets[slot].counter[1] = 60;
                    double angle = nextSequenceValue(6283.0)*0.001;
                    double radius = nextSequenceValue(200.0)*0.1+40.0;
                    bullets[slot].x = bullets[index].x+cos(angle)*radius;
                    bullets[slot].y = bullets[index].y+sin(angle)*radius;
                    bullets[slot].moveX = -bullets[index].moveX*(nextSequenceValue(400.0)*0.0012+0.2);
                    bullets[slot].moveY = -bullets[index].moveY*(nextSequenceValue(400.0)*0.0012+0.2);
                    bullets[slot].angle = bullets[index].angle;
                    bullets[slot].update = 145;
                }
            }
            clearProjectile(index,100);
        }
    }
}

void moveRampThenCullTop(int index)
{
    if (bullets[index].count >= bullets[index].counter[1])
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
        if (bullets[index].y < -30.0)
            bullets[index].active = 0;
    }
    else if (bullets[index].count >= bullets[index].counter[0])
    {
        double ratio = (double)(bullets[index].count-bullets[index].counter[0])/(double)(bullets[index].counter[1]-bullets[index].counter[0]);
        bullets[index].x = bullets[index].x+bullets[index].moveX*ratio;
        bullets[index].y = bullets[index].y+bullets[index].moveY*ratio;
    }
}

void updateBubbleFastApproach(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,10.0);
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void updateBubbleAcceleratingFollow(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
        double dx = player.x-bubbles[index].x;
        double dy = player.y-bubbles[index].y;
        double angle = atan2(dy,dx);
        if (bubbles[index].value[0] < 0.01)
            bubbles[index].value[0] += 0.000001;
        double speed = sqrt(dx*dx+dy*dy)*bubbles[index].value[0];
        bubbles[index].x = bubbles[index].x+cos(angle)*speed;
        bubbles[index].y = bubbles[index].y+sin(angle)*speed;
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void moveBubbleOrbitBurst(int index)
{
    if (bullets[index].counter[0] == 0)
    {
        approachValue(&bullets[index].value[2],scratchValues[2],15.0);
        bullets[index].x = cos(scratchValues[0]+bullets[index].value[0])*bullets[index].value[2]+bubbles[0].x;
        bullets[index].y = sin(scratchValues[0]+bullets[index].value[0])*bullets[index].value[2]+bubbles[0].y;
    }
    else if (bullets[index].counter[0] == 1)
    {
        approachValue(&bullets[index].value[2],80.0,10.0);
        if (bullets[index].value[2] <= 150.0)
        {
            bullets[index].value[2] = 150.0;
            bullets[index].counter[0] = 0;
            if (bullets[index].counter[1] == 0)
            {
                for (int i=0; i<=5; i++)
                    createProjectileSpread(10,2,255,255,0,0,255,cos(scratchValues[0]+bullets[index].value[0])*120.0+bubbles[0].x,sin(scratchValues[0]+bullets[index].value[0])*120.0+bubbles[0].y,8,0.4,1.5,scratchValues[0]+bullets[index].value[0]+3.1415926535898,1,0,1,41);
            }
            else
            {
                for (int i=0; i<=5; i++)
                    createProjectileSpread(10,2,255,0,0,0,255,cos(scratchValues[0]+bullets[index].value[0])*120.0+bubbles[0].x,sin(scratchValues[0]+bullets[index].value[0])*120.0+bubbles[0].y,7,0.4,1.1,scratchValues[0]+bullets[index].value[0]+3.1415926535898,1,0,1,41);
                bullets[index].counter[1] = 0;
            }
        }
        bullets[index].x = cos(scratchValues[0]+bullets[index].value[0])*bullets[index].value[2]+bubbles[0].x;
        bullets[index].y = sin(scratchValues[0]+bullets[index].value[0])*bullets[index].value[2]+bubbles[0].y;
    }
}

void updateBubbleFollowSlow(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
        double dx = player.x-bubbles[index].x;
        double dy = player.y-bubbles[index].y;
        double angle = atan2(dy,dx);
        double speed = sqrt(dx*dx+dy*dy)*0.006;
        bubbles[index].x = bubbles[index].x+cos(angle)*speed;
        bubbles[index].y = bubbles[index].y+sin(angle)*speed;
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void moveTowardBubbleCenter(int index)
{
    double dx = bubbles[0].x-bullets[index].x;
    double dy = bubbles[0].y-bullets[index].y;
    double angle = atan2(dy,dx);
    double speed = sqrt(dx*dx+dy*dy)*0.01;
    bullets[index].x = bullets[index].x+cos(angle)*speed;
    bullets[index].y = bullets[index].y+sin(angle)*speed;
}

void updateBubbleSharedAcceleration(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
        double dx = player.x-bubbles[index].x;
        double dy = player.y-bubbles[index].y;
        double angle = atan2(dy,dx);
        double speed = sqrt(dx*dx+dy*dy)*scratchValues[1];
        bubbles[index].x = bubbles[index].x+cos(angle)*speed;
        bubbles[index].y = bubbles[index].y+sin(angle)*speed;
        if (scratchValues[1] < 0.015)
            scratchValues[1] += 0.00001;
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void moveWrapRightAndMark(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX;
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    if (bullets[index].x >= 392.0)
        bullets[index].x -= 400.0;
    if (bullets[index].y > 464.0)
        bullets[index].active = 0;
    bullets[index].unknown60 = scratchCounters[3] != bullets[index].counter[0];
}

void moveWrapLeftAndMark(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX;
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    if (bullets[index].x <= -8.0)
        bullets[index].x += 400.0;
    if (bullets[index].y > 464.0)
        bullets[index].active = 0;
    bullets[index].unknown60 = scratchCounters[3] != bullets[index].counter[0];
}

void positionGridMarker(int index)
{
    if (bullets[index].counter[9] == -1)
        bullets[index].x = bullets[index].counter[0]*48+24;
    else
        bullets[index].x = bullets[index].counter[0]*48-2976;
    bullets[index].y = bullets[1000].value[9]+24.0+(double)(bullets[index].counter[1]*48);
}

void positionPairedGridMarker(int index)
{
    if (bullets[index-200].counter[9] == 1)
        bullets[index].x = bullets[index].counter[0]*48+24;
    else
        bullets[index].x = bullets[index].counter[0]*48-2976;
    bullets[index].y = bullets[1000].value[9]+24.0+(double)(bullets[index].counter[1]*48);
}

void moveSpecialEnemyRotatingOrbit(int index)
{
    bullets[index].angle = scratchValues[0]+bullets[index].value[2];
    bullets[index].x = enemies[bossState.specialIndex].x+cos(scratchValues[0]+bullets[index].value[2]+bullets[index].value[1])*bullets[index].value[0];
    bullets[index].y = enemies[bossState.specialIndex].y+sin(scratchValues[0]+bullets[index].value[2]+bullets[index].value[1])*bullets[index].value[0];
}

void moveSharedDirectionTimed(int index)
{
    bullets[index].x = bullets[index].x+cos(scratchValues[0]+bullets[index].value[0])*scratchValues[1];
    bullets[index].y = bullets[index].y+sin(scratchValues[0]+bullets[index].value[0])*scratchValues[1];
    if (bullets[index].count == 420)
        bullets[index].active = 0;
}

void updateBubbleOrbitRamp(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
        bubbles[index].x = cos(bubbles[index].value[0])*bubbles[index].value[1]+192.0;
        bubbles[index].y = sin(bubbles[index].value[0])*bubbles[index].value[1]+90.0;
        bubbles[index].value[0] = bubbles[index].value[0]+bubbles[index].value[2]*bubbles[0].value[3];
        if (bubbles[0].value[3] < 1.0)
            bubbles[0].value[3] += 0.001;
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void moveSpecialEnemyExpandingOrbit(int index)
{
    bullets[index].x = enemies[bossState.specialIndex].x+cos(bullets[index].value[0])*bullets[index].value[1];
    bullets[index].y = enemies[bossState.specialIndex].y+sin(bullets[index].value[0])*bullets[index].value[1];
    bullets[index].value[0] += 0.0038;
    bullets[index].value[1] += 1.4;
    if (bullets[index].value[1] > 420.0)
        bullets[index].active = 0;
}

void oscillateHorizontal(int index)
{
    bullets[index].x = bullets[index].value[1]+cos(bullets[index].value[0])*76.0;
    bullets[index].value[0] += bullets[index].value[2];
}

void moveThenAimFromEnemy(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX*bullets[index].value[1];
    bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].value[1];
    if (bullets[index].count >= 180)
    {
        if (bullets[index].count == 180)
        {
            bullets[index].angle = atan2(player.y-enemies[bossState.specialIndex].y,player.x-enemies[bossState.specialIndex].x);
            bullets[index].moveX = cos(bullets[index].angle)*2.5;
            bullets[index].moveY = sin(bullets[index].angle)*2.5;
            bullets[index].kind = 11;
            bullets[index].value[1] = 0.0;
        }
        if (bullets[index].value[1] < 1.0)
            bullets[index].value[1] += 0.01;
        if (bullets[index].moveY >= 0.0)
        {
            if (bullets[index].y > 468.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].y < -20.0)
            bullets[index].active = 0;
        if (bullets[index].moveX >= 0.0)
        {
            if (bullets[index].x > 404.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].x < -20.0)
            bullets[index].active = 0;
    }
    else if (bullets[index].count >= 120)
        bullets[index].value[1] *= 0.96;
}

void moveThenAimTowardEnemy(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX*bullets[index].value[1];
    bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].value[1];
    if (bullets[index].count >= 180)
    {
        if (bullets[index].count == 180)
        {
            bullets[index].angle = atan2(enemies[bossState.specialIndex].y-player.y,enemies[bossState.specialIndex].x-player.x);
            bullets[index].moveX = cos(bullets[index].angle)*2.0;
            bullets[index].moveY = sin(bullets[index].angle)*2.0;
            bullets[index].kind = 11;
            bullets[index].value[1] = 0.0;
        }
        if (bullets[index].value[1] < 1.0)
            bullets[index].value[1] += 0.01;
        if (bullets[index].moveY >= 0.0)
        {
            if (bullets[index].y > 468.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].y < -20.0)
            bullets[index].active = 0;
        if (bullets[index].moveX >= 0.0)
        {
            if (bullets[index].x > 404.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].x < -20.0)
            bullets[index].active = 0;
    }
    else if (bullets[index].count >= 120)
        bullets[index].value[1] *= 0.96;
}

void updateBubbleCountdownRadius(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
        if (bubbles[index].counter[1] == 0)
            approachValue(&bubbles[index].radius,bubbles[index].targetRadius,30.0);
        else
        {
            bubbles[index].counter[1]--;
            if (bubbles[index].counter[1] == 0)
            {
                bubbles[index].red = 0.5;
                bubbles[index].green = 0.5;
                bubbles[index].blue = 0.5;
            }
            approachValue(&bubbles[index].radius,80.0,10.0);
        }
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void moveDampedThenDirectionalCull(int index)
{
    if (bullets[index].count <= 50)
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
        bullets[index].moveX *= 0.97;
        bullets[index].moveY *= 0.97;
    }
    else
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
        if (bullets[index].moveY >= 0.0)
        {
            if (bullets[index].y > 480.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].y < -32.0)
            bullets[index].active = 0;
        if (bullets[index].moveX >= 0.0)
        {
            if (bullets[index].x > 416.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].x < -32.0)
            bullets[index].active = 0;
    }
}

void moveSpecialEnemyReverseOrbit(int index)
{
    bullets[index].x = enemies[bossState.specialIndex].x+cos(bullets[index].value[0])*bullets[index].value[1];
    bullets[index].y = enemies[bossState.specialIndex].y+sin(bullets[index].value[0])*bullets[index].value[1];
    bullets[index].value[0] -= 0.006;
    bullets[index].value[1] += 0.75;
    if (bullets[index].value[1] > 300.0)
        bullets[index].active = 0;
}

void updateBubbleApproachOrbit(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
        bubbles[index].x = cos(bubbles[index].value[0])*bubbles[index].value[1]+192.0;
        bubbles[index].y = sin(bubbles[index].value[0])*bubbles[index].value[1]+224.0;
        approachValue(&bubbles[index].value[0],bubbles[index].value[2],bubbles[index].value[4]);
        approachValue(&bubbles[index].value[1],bubbles[index].value[3],bubbles[index].value[5]);
        approachValue(&bubbles[index].value[4],40.0,40.0);
        approachValue(&bubbles[index].value[5],40.0,40.0);
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void moveAndRestoreCapturedVertical(int index)
{
    if (bullets[index].counter[0] == 0)
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
        if (bullets[index].y > 456.0)
            bullets[index].active = 0;
    }
    else if (bullets[index].counter[0] == 1)
    {
        bullets[index].blendParam -= 25;
        if (bullets[index].count == 10)
        {
            bullets[index].counter[0] = 2;
            bullets[index].x = 9000.0;
            bullets[index].y = 9000.0;
            bullets[index].blendParam = 0;
        }
    }
    else if (bullets[index].counter[0] == 2)
    {
        int parent = bullets[index].counter[1];
        if (bullets[parent].counter[0] == 2 && bullets[parent].count == bullets[index].counter[2])
        {
            bullets[index].counter[0] = 3;
            bullets[index].x = bullets[parent].x+bullets[index].value[0];
            bullets[index].y = bullets[parent].y+bullets[index].value[1];
            bullets[index].count = 0;
        }
    }
    else if (bullets[index].counter[0] == 3)
    {
        bullets[index].blendParam += 25;
        if (bullets[index].count == 10)
        {
            bullets[index].counter[0] = 0;
            bullets[index].unknown60 = 0;
            bullets[index].clearProtection = 0;
            bullets[index].blendMode = 0;
            bullets[index].blendParam = 255;
        }
    }
}

void captureAndRelocateProjectiles(int index)
{
    if (bullets[index].counter[0] == 0)
    {
        if (bullets[index].count >= 30)
        {
            double radius = bullets[index].value[0]*(60-bullets[index].count)/30.0;
            double distanceX, distanceY;
            for (int i=0; i<3000; i++)
            {
                if (bullets[i].active == 1 && bullets[i].kind != 29 && bullets[i].counter[0] == 0)
                {
                    distanceX = bullets[index].x-bullets[i].x;
                    distanceY = bullets[index].y-bullets[i].y;
                    if (distanceX*distanceX+distanceY*distanceY <= radius*radius)
                    {
                        bullets[i].counter[0] = 1;
                        bullets[i].counter[1] = index;
                        bullets[i].counter[2] = bullets[index].count;
                        bullets[i].value[0] = bullets[i].x-bullets[index].x;
                        bullets[i].value[1] = bullets[i].y-bullets[index].y;
                        bullets[i].unknown60 = 1;
                        bullets[i].clearProtection = 1;
                        bullets[i].count = 0;
                        bullets[i].blendMode = 1;
                    }
                }
            }
            if (bullets[index].count == 59)
            {
                bullets[index].counter[0] = 1;
                bullets[index].count = 0;
            }
        }
    }
    else if (bullets[index].counter[0] == 2)
    {
        if (bullets[index].count == 59)
            bullets[index].active = 0;
    }
    else if (bullets[index].count == 39)
    {
        bullets[index].counter[0] = 2;
        bullets[index].count = 0;
        if (bullets[index].counter[1] == 0)
            bullets[index].active = 0;
        else if (bullets[index].counter[1] == 1)
            bullets[index].x = scratchValues[0];
        else if (bullets[index].counter[1] == 2)
        {
            bullets[index].x = scratchValues[0];
            bullets[index].y = scratchValues[1];
        }
    }
}

void moveAndRestoreCapturedDirectional(int index)
{
    if (bullets[index].counter[0] == 0)
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
        if (bullets[index].moveY >= 0.0)
        {
            if (bullets[index].y > 464.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].y < -16.0)
            bullets[index].active = 0;
        if (bullets[index].moveX >= 0.0)
        {
            if (bullets[index].x > 400.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].x < -16.0)
            bullets[index].active = 0;
    }
    else if (bullets[index].counter[0] == 1)
    {
        bullets[index].blendParam -= 25;
        if (bullets[index].count == 10)
        {
            bullets[index].counter[0] = 2;
            bullets[index].x = 9000.0;
            bullets[index].y = 9000.0;
            bullets[index].blendParam = 0;
        }
    }
    else if (bullets[index].counter[0] == 2)
    {
        int parent = bullets[index].counter[1];
        if (bullets[parent].counter[0] == 2 && bullets[parent].count == bullets[index].counter[2])
        {
            bullets[index].counter[0] = 3;
            bullets[index].x = bullets[parent].x+bullets[index].value[0];
            bullets[index].y = bullets[parent].y+bullets[index].value[1];
            bullets[index].count = 0;
        }
    }
    else if (bullets[index].counter[0] == 3)
    {
        bullets[index].blendParam += 25;
        if (bullets[index].count == 10)
        {
            bullets[index].counter[0] = 0;
            bullets[index].unknown60 = 0;
            bullets[index].clearProtection = 0;
            bullets[index].blendMode = 0;
            bullets[index].blendParam = 255;
        }
    }
}

void updateConcentricTrack(int unused)
{
    double r1, r2, angle;
    for (int i=0; i<=5; i++)
    {
        if (bullets[0].counter[i] == 1)
        {
            if (bullets[0].value[i] < i*40+80)
            {
                bullets[0].value[i] += 1.0;
                DxLib::DrawCircle((int)bullets[0].x+32,(int)bullets[0].y+16,(int)bullets[0].value[i],0xff00ff,0);
                DxLib::DrawCircle((int)bullets[0].x+32,(int)bullets[0].y+16,(int)(bullets[0].value[i]+1.0),0xff00ff,0);
            }
            else
            {
                DxLib::DrawCircle((int)bullets[0].x+32,(int)bullets[0].y+16,(int)bullets[0].value[i],0x00ffff,0);
                DxLib::DrawCircle((int)bullets[0].x+32,(int)bullets[0].y+16,(int)(bullets[0].value[i]+1.0),0x00ffff,0);
            }
        }
        else if (bullets[0].counter[i] == 2)
        {
            DxLib::DrawCircle((int)bullets[0].x+32,(int)bullets[0].y+16,(int)bullets[0].value[i],0xff00ff,0);
            DxLib::DrawCircle((int)bullets[0].x+32,(int)bullets[0].y+16,(int)(bullets[0].value[i]+1.0),0xff00ff,0);
            DxLib::DrawCircle((int)bullets[0].x+32,(int)bullets[0].y+16,(int)(bullets[0].value[i]-1.0),0xff00ff,0);
        }
        if (bullets[1].counter[i] == 1)
        {
            r1 = i*40+40;
            r2 = i*40+80;
            angle = degreesToRadians(bullets[1].value[i]);
            DxLib::DrawLine((int)(cos(angle)*r1+bullets[0].x)+32,(int)(sin(angle)*r1+bullets[0].y)+16,
                            (int)(cos(angle)*r2+bullets[0].x)+32,(int)(sin(angle)*r2+bullets[0].y)+16,0x00ffff,1);
            switch (i)
            {
            case 0: bullets[1].value[i] += 0.0; break;
            case 1: bullets[1].value[i] -= 0.5; break;
            case 2: bullets[1].value[i] += 0.46; break;
            case 3: bullets[1].value[i] -= 0.42; break;
            case 4: bullets[1].value[i] += 0.38; break;
            case 5: bullets[1].value[i] -= 0.55; break;
            }
            if (bullets[1].value[i] >= 360.0)
                bullets[1].value[i] -= 360.0;
            else if (bullets[1].value[i] < 0.0)
                bullets[1].value[i] += 360.0;
            angle = degreesToRadians(bullets[1].value[i]);
            DxLib::DrawLine((int)(cos(angle)*r1+bullets[0].x)+32,(int)(sin(angle)*r1+bullets[0].y)+16,
                            (int)(cos(angle)*r2+bullets[0].x)+32,(int)(sin(angle)*r2+bullets[0].y)+16,0x00ffff,1);
        }
    }
    if (scratchCounters[0] >= 100)
    {
        for (int i=100; i<=scratchCounters[0]; i++)
        {
            if (bullets[i].kind == 1 && bullets[i].counter[0] == -1)
            {
                bullets[i].x = bullets[i].x+bullets[i].moveX;
                bullets[i].y = bullets[i].y+bullets[i].moveY;
                if (sqrt((scratchValues[0]-bullets[i].x)*(scratchValues[0]-bullets[i].x)+(scratchValues[1]-bullets[i].y)*(scratchValues[1]-bullets[i].y)) >= bullets[i].counter[1]*40+80)
                {
                    bullets[i].counter[0] = bullets[i].counter[1];
                    setBulletColor(i,255,0,255);
                    for (int j=0; j<=5; j++)
                        bullets[0].counter[j] = 1;
                }
            }
            else if (bullets[i].counter[2] >= 1)
            {
                if (bullets[i].counter[1] > bullets[i].counter[0])
                {
                    bullets[i].value[0] = bullets[1].value[bullets[i].counter[1]];
                    r1 = (double)(bullets[i].counter[0]*40+80)+bullets[i].counter[2]*1.5;
                }
                else
                {
                    bullets[i].value[0] = bullets[1].value[bullets[i].counter[0]];
                    r1 = (double)(bullets[i].counter[0]*40+80)-bullets[i].counter[2]*1.5;
                }
                angle = degreesToRadians(bullets[i].value[0]);
                bullets[i].x = cos(angle)*r1+scratchValues[0];
                bullets[i].y = sin(angle)*r1+scratchValues[1];
                bullets[i].counter[2]++;
                if (bullets[i].counter[2] == 30)
                {
                    bullets[i].counter[3] = bullets[i].counter[1]-bullets[i].counter[0];
                    bullets[i].counter[0] = bullets[i].counter[1];
                    bullets[i].counter[2] = 0;
                    bullets[i].counter[4] = 30;
                }
            }
            else
            {
                bullets[i].value[0] = bullets[i].value[0]+bullets[i].value[1]/100.0;
                if (bullets[i].value[0] >= 360.0)
                    bullets[i].value[0] -= 360.0;
                else if (bullets[i].value[0] < 0.0)
                    bullets[i].value[0] += 360.0;
                angle = degreesToRadians(bullets[i].value[0]);
                r1 = bullets[i].counter[0]*40+80;
                bullets[i].x = cos(angle)*r1+scratchValues[0];
                bullets[i].y = sin(angle)*r1+scratchValues[1];
                if (bullets[i].counter[0] <= 4 && (bullets[i].counter[3] == 1 || bullets[i].counter[4] == 0) &&
                    abs(bullets[i].value[0]-bullets[1].value[bullets[i].counter[0]+1]) <= 2.0)
                {
                    bullets[i].counter[2] = 1;
                    bullets[i].counter[1] = bullets[i].counter[0]+1;
                }
                if (bullets[i].counter[0] >= 1 && (bullets[i].counter[3] == -1 || bullets[i].counter[4] == 0) &&
                    abs(bullets[i].value[0]-bullets[1].value[bullets[i].counter[0]]) <= 2.0)
                {
                    bullets[i].counter[2] = 1;
                    bullets[i].counter[1] = bullets[i].counter[0]-1;
                }
                if (bullets[i].counter[4] > 0)
                    bullets[i].counter[4]--;
            }
        }
    }
}

void updateGridPattern(int index)
{
    if (bullets[index].counter[0] == 1)
    {
        DxLib::DrawLine(bullets[index].counter[9]+32,16,bullets[index].counter[9]+32,bullets[index].counter[8]+16,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),1);
        if (bullets[index].counter[8] < 448)
            bullets[index].counter[8] += 12;
        if (bullets[index].count == 0)
            createEffect(10,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),bullets[index].x,bullets[index].y);
        else if (bullets[index].count >= 40 && bullets[index].count <= bullets[index].counter[5]+40)
        {
            switch (bullets[index].counter[3])
            {
            case 0:
                bullets[index].y += 4.8;
                break;
            case 1:
                bullets[index].y += 4.8;
                if (200.0 <= bullets[index].y && bullets[index].y <= 280.0)
                    bullets[index].value[0] += 5.2;
                break;
            case -1:
                bullets[index].y += 4.8;
                bullets[index].value[0] -= 1.1;
                break;
            case 2:
                bullets[index].y += 4.8;
                bullets[index].value[0] = cos(bullets[index].count*0.098)*90.0;
                break;
            case -2:
                bullets[index].y += 4.8;
                bullets[index].value[0] = sin(bullets[index].count*0.14+0.1)*80.0;
                break;
            case 3:
                bullets[index].y += 4.8;
                bullets[index].value[0] = cos(bullets[index].count*0.2)*30.0;
                break;
            case -3:
                bullets[index].y += 4.8;
                bullets[index].value[0] = -cos(bullets[index].count*0.2)*30.0;
                break;
            case 4:
                bullets[index].y += 4.8;
                bullets[index].value[0] = -fabs(sin(bullets[index].count*0.1))*40.0;
                break;
            case -4:
                bullets[index].y += 4.8;
                bullets[index].value[0] = fabs(cos(bullets[index].count*0.1))*40.0;
                break;
            case 5:
                bullets[index].y += 7.2;
                bullets[index].value[0] = nextSequenceValue(1600.0)*0.1-80.0;
                break;
            case -5:
                bullets[index].y += 7.2;
                bullets[index].value[0] = nextSequenceValue(1600.0)*0.1-80.0;
                break;
            default:
                bullets[index].y += 4.8;
                break;
            }
            int slot = bullets[index].count-40+bullets[index].counter[1];
            bullets[slot].active = 1;
            bullets[slot].count = 0;
            bullets[slot].lifecycleCount = 0;
            bullets[slot].unknown20 = 0;
            bullets[slot].kind = 21;
            bullets[slot].blendMode = 0;
            bullets[slot].blendParam = 255;
            bullets[slot].clearProtection = 1;
            bullets[slot].unknown60 = 1;
            bullets[slot].unknown112 = 1.0;
            bullets[slot].unknown56 = slot;
            setBulletColor(slot,bullets[index].red,bullets[index].green,bullets[index].blue);
            soundRequests[41] = 1;
            bullets[slot].counter[0] = bullets[index].counter[2];
            bullets[slot].counter[1] = 0;
            bullets[slot].value[0] = bullets[index].value[0];
            bullets[slot].x = bullets[index].x+bullets[index].value[0];
            bullets[slot].y = bullets[index].y;
            bullets[slot].moveX = 0.0;
            bullets[slot].update = 172;
        }
        if (bullets[index].count == bullets[index].counter[5]+190)
            bullets[index].counter[0] = 0;
    }
    else if (bullets[index].counter[0] == 2)
    {
        DxLib::DrawLine(bullets[index].counter[9]+32,16,bullets[index].counter[9]+32,bullets[index].counter[8]+16,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),1);
        if (bullets[index].counter[8] < 448)
            bullets[index].counter[8] += 12;
        if (bullets[index].count == 150)
            createEffect(10,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),bullets[index].x,bullets[index].y);
        else if (bullets[index].count >= 190)
        {
            int slot = bullets[index].count-190+bullets[index].counter[1];
            bullets[slot].active = 1;
            bullets[slot].count = bullets[index].count-290;
            bullets[slot].lifecycleCount = 0;
            bullets[slot].unknown20 = 0;
            bullets[slot].kind = 9;
            bullets[slot].blendMode = 2;
            bullets[slot].blendParam = 255;
            bullets[slot].clearProtection = 1;
            bullets[slot].unknown112 = 1.0;
            bullets[slot].unknown56 = slot;
            setBulletColor(slot,bullets[index].red,bullets[index].green,bullets[index].blue);
            soundRequests[41] = 1;
            bullets[slot].counter[1] = slot-bullets[index].counter[1]+bullets[index].counter[3];
            bullets[slot].counter[2] = slot-bullets[index].counter[1]+bullets[index].counter[4];
            bullets[slot].x = bullets[index].x+(bullets[bullets[slot].counter[1]].value[0]+bullets[bullets[slot].counter[2]].value[0]);
            bullets[slot].y = bullets[bullets[slot].counter[1]].y;
            bullets[slot].moveY = 0.0;
            bullets[slot].update = 173;
            if (bullets[index].count == bullets[index].counter[5]+190)
                bullets[index].counter[0] = 0;
            bullets[bullets[slot].counter[1]].unknown60 = 0;
            bullets[bullets[slot].counter[2]].unknown60 = 0;
        }
    }
    else if (bullets[index].counter[0] == 3)
    {
        if (bullets[index].counter[3] > 0)
        {
            DxLib::DrawLine(32,bullets[index].counter[9]+16,bullets[index].counter[8]+32,bullets[index].counter[9]+16,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),1);
            if (bullets[index].counter[8] < 384)
                bullets[index].counter[8] += 12;
        }
        else
        {
            DxLib::DrawLine(416,bullets[index].counter[9]+16,416-bullets[index].counter[8],bullets[index].counter[9]+16,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),1);
            if (bullets[index].counter[8] < 384)
                bullets[index].counter[8] += 12;
        }
        if (bullets[index].count == 0)
            createEffect(10,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),bullets[index].x,bullets[index].y);
        else if (bullets[index].count >= 40 && bullets[index].count <= bullets[index].counter[5]+40)
        {
            switch (bullets[index].counter[3])
            {
            case 6:
                bullets[index].x += 5.0;
                bullets[index].value[0] = 0.0;
                break;
            case -6:
                bullets[index].x -= 5.0;
                bullets[index].value[0] = (double)((bullets[index].count%11-5)*3);
                break;
            case 7:
                bullets[index].x += 5.0;
                bullets[index].value[0] = sin(bullets[index].count*0.18-scratchCounters[3])*95.0;
                break;
            case -7:
                bullets[index].x -= 5.0;
                bullets[index].value[0] = sin(bullets[index].count*0.242+scratchCounters[4])*70.0;
                break;
            case 8:
                bullets[index].x += 5.0;
                bullets[index].value[0] = nextSequenceValue(1000.0)*0.1-50.0;
                break;
            case -8:
                bullets[index].x -= 5.0;
                bullets[index].value[0] = nextSequenceValue(1200.0)*0.1-60.0;
                break;
            default:
                bullets[index].y += 4.8;
                break;
            }
            int slot;
            if (bullets[index].counter[3] > 0)
                slot = bullets[index].count-40+bullets[index].counter[1];
            else
                slot = 83-(bullets[index].count-40)+bullets[index].counter[1];
            bullets[slot].active = 1;
            bullets[slot].count = 0;
            bullets[slot].lifecycleCount = 0;
            bullets[slot].unknown20 = 0;
            bullets[slot].kind = 21;
            bullets[slot].blendMode = 0;
            bullets[slot].blendParam = 255;
            bullets[slot].clearProtection = 1;
            bullets[slot].unknown60 = 1;
            bullets[slot].unknown112 = 1.0;
            bullets[slot].unknown56 = slot;
            setBulletColor(slot,bullets[index].red,bullets[index].green,bullets[index].blue);
            soundRequests[41] = 1;
            bullets[slot].counter[0] = bullets[index].counter[2];
            bullets[slot].counter[1] = 0;
            bullets[slot].value[0] = bullets[index].value[0];
            bullets[slot].x = bullets[index].x;
            bullets[slot].y = bullets[index].y+bullets[index].value[0];
            bullets[slot].moveY = 0.0;
            bullets[slot].update = 174;
        }
        if (bullets[index].count == bullets[index].counter[5]+40)
            bullets[index].counter[0] = 0;
    }
    else if (bullets[index].counter[0] == 4)
    {
        if (bullets[index].counter[3] > 0)
        {
            DxLib::DrawLine(32,bullets[index].counter[9]+16,bullets[index].counter[8]+32,bullets[index].counter[9]+16,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),1);
            if (bullets[index].counter[8] < 384)
                bullets[index].counter[8] += 12;
        }
        else
        {
            DxLib::DrawLine(416,bullets[index].counter[9]+16,416-bullets[index].counter[8],bullets[index].counter[9]+16,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),1);
            if (bullets[index].counter[8] < 384)
                bullets[index].counter[8] += 12;
        }
        if (bullets[index].count == 0)
            createEffect(10,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),bullets[index].x,bullets[index].y);
        else if (bullets[index].count >= 40)
        {
            int slot;
            if (bullets[index].counter[6] > 0)
                slot = bullets[index].count-40+bullets[index].counter[1];
            else
                slot = 83-(bullets[index].count-40)+bullets[index].counter[1];
            bullets[slot].active = 1;
            bullets[slot].count = bullets[index].count-140;
            bullets[slot].lifecycleCount = 0;
            bullets[slot].unknown20 = 0;
            bullets[slot].kind = 9;
            bullets[slot].blendMode = 2;
            bullets[slot].blendParam = 255;
            bullets[slot].clearProtection = 1;
            bullets[slot].unknown112 = 1.0;
            bullets[slot].unknown56 = slot;
            setBulletColor(slot,bullets[index].red,bullets[index].green,bullets[index].blue);
            soundRequests[41] = 1;
            bullets[slot].counter[0] = bullets[index].counter[7]++%8 <= 3 ? 1 : -1;
            bullets[slot].counter[1] = slot-bullets[index].counter[1]+bullets[index].counter[3];
            bullets[slot].counter[2] = slot-bullets[index].counter[1]+bullets[index].counter[4];
            bullets[slot].x = bullets[bullets[slot].counter[1]].x;
            bullets[slot].y = bullets[index].y+(bullets[bullets[slot].counter[1]].value[0]+bullets[bullets[slot].counter[2]].value[0]);
            bullets[slot].moveY = 0.0;
            bullets[slot].update = 175;
            if (bullets[index].count == bullets[index].counter[5]+40)
                bullets[index].counter[0] = 0;
            bullets[bullets[slot].counter[1]].unknown60 = 0;
        }
    }
    else if (bullets[index].counter[0] == 5)
    {
        DxLib::DrawLine(bullets[index].counter[9]+32,16,bullets[index].counter[9]+32,bullets[index].counter[8]+16,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),1);
        if (bullets[index].counter[8] < 448)
            bullets[index].counter[8] += 12;
        if (bullets[index].count == 0)
            createEffect(10,DxLib::GetColor(bullets[index].red,bullets[index].green,bullets[index].blue),bullets[index].x,bullets[index].y);
        else if (bullets[index].count >= 40 && bullets[index].count <= bullets[index].counter[5]+40)
        {
            bullets[index].y += 4.8;
            int slot = bullets[index].count-40+bullets[index].counter[1];
            bullets[slot].active = 1;
            bullets[slot].count = 0;
            bullets[slot].lifecycleCount = 0;
            bullets[slot].unknown20 = 0;
            bullets[slot].kind = 0;
            bullets[slot].blendMode = 0;
            bullets[slot].blendParam = 255;
            bullets[slot].clearProtection = 1;
            bullets[slot].unknown60 = 0;
            bullets[slot].unknown112 = 1.0;
            bullets[slot].unknown56 = slot;
            setBulletColor(slot,bullets[index].red,bullets[index].green,bullets[index].blue);
            soundRequests[41] = 1;
            bullets[slot].value[0] = bullets[index].value[0];
            bullets[slot].value[1] = 0.0;
            bullets[slot].value[2] = bullets[index].x;
            bullets[slot].value[3] = 300.0;
            bullets[slot].value[4] = bullets[index].counter[2] == 1 ? 0.008 : (bullets[index].counter[2] == 0 ? -0.0098 : 0.0085);
            bullets[slot].x = bullets[slot].value[2]+cos(bullets[slot].value[0])*bullets[slot].value[1];
            bullets[slot].y = bullets[index].y;
            bullets[slot].update = 176;
            bullets[index].value[0] += 0.3;
        }
    }
}

void moveEnabledHorizontal(int index)
{
    if (bullets[index].counter[1] == 1)
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX*bullets[index].counter[0];
        approachValue(&bullets[index].moveX,3.0,100.0);
        if (bullets[index].x < -16.0 || bullets[index].x > 400.0)
            bullets[index].active = 0;
    }
}

void moveVerticalAndEnablePair(int index)
{
    if (bullets[index].count >= 0)
    {
        if (bullets[index].count == 0)
        {
            if (bullets[index].y <= player.y)
                bullets[index].counter[0] = 1;
            else
                bullets[index].counter[0] = -1;
            bullets[bullets[index].counter[1]].counter[1] = 1;
            bullets[bullets[index].counter[2]].counter[1] = 1;
        }
        bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].counter[0];
        approachValue(&bullets[index].moveY,3.0,100.0);
        if (bullets[index].y < -16.0 || bullets[index].y > 464.0)
            bullets[index].active = 0;
    }
}

void moveEnabledVertical(int index)
{
    if (bullets[index].counter[1] == 1)
    {
        bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].counter[0];
        approachValue(&bullets[index].moveY,1.5,100.0);
        if (bullets[index].y < -16.0 || bullets[index].y > 464.0)
            bullets[index].active = 0;
    }
}

void moveVerticalAndEnableParent(int index)
{
    if (bullets[index].count >= 0)
    {
        if (bullets[index].count == 0)
            bullets[bullets[index].counter[1]].counter[1] = 1;
        bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].counter[0];
        approachValue(&bullets[index].moveY,6.0,200.0);
        if (bullets[index].y < -16.0 || bullets[index].y > 464.0)
            bullets[index].active = 0;
    }
}

void moveHorizontalOscillationRamp(int index)
{
    bullets[index].x = bullets[index].value[2]+cos(bullets[index].value[0])*bullets[index].value[1];
    bullets[index].value[0] += bullets[index].value[4];
    approachValue(&bullets[index].value[1],210.0,bullets[index].value[3]);
    approachValue(&bullets[index].value[3],200.0,200.0);
}

void moveWideWavering(int index)
{
    if (bullets[index].count >= 0)
    {
        bullets[index].angle = bullets[index].value[0]+sin(bullets[index].value[1])*2.0;
        bullets[index].x = bullets[index].x+cos(bullets[index].angle)*bullets[index].value[3];
        bullets[index].y = bullets[index].y+sin(bullets[index].angle)*bullets[index].value[3];
        bullets[index].value[1] += bullets[index].value[2];
        bullets[index].value[2] += 0.999;
        if (bullets[index].count >= 100 && bullets[index].count <= 200)
            bullets[index].value[3] += 0.05;
        if (bullets[index].x < -32.0 || bullets[index].x > 416.0 || bullets[index].y < -32.0 || bullets[index].y > 480.0)
            bullets[index].active = 0;
    }
}

void moveOscillatingScale(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX*(1.0-sin(bullets[index].value[0])*0.2);
    bullets[index].y = bullets[index].y+bullets[index].moveY*(1.0-sin(bullets[index].value[0])*0.2);
    bullets[index].value[0] += 0.008;
    bullets[index].angle += bullets[index].value[1];
    if (bullets[index].x < -64.0 || bullets[index].x > 448.0 || bullets[index].y < -64.0 || bullets[index].y > 512.0)
        bullets[index].active = 0;
}

void moveApproachingScaleDirectional(int index)
{
    if (bullets[index].count >= 0)
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX*bullets[index].value[0];
        bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].value[0];
        approachValue(&bullets[index].value[0],1.0,200.0);
        if (bullets[index].moveY >= 0.0)
        {
            if (bullets[index].y > 480.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].y < -32.0)
            bullets[index].active = 0;
        if (bullets[index].moveX >= 0.0)
        {
            if (bullets[index].x > 416.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].x < -32.0)
            bullets[index].active = 0;
    }
}

void moveWideScaleAndSpin(int index)
{
    bullets[index].angle += bullets[index].value[1];
    if (bullets[index].count >= 0)
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX*bullets[index].value[0];
        bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].value[0];
        approachValue(&bullets[index].value[0],1.0,200.0);
        if (bullets[index].moveY >= 0.0)
        {
            if (bullets[index].y > 512.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].y < -64.0)
            bullets[index].active = 0;
        if (bullets[index].moveX >= 0.0)
        {
            if (bullets[index].x > 448.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].x < -64.0)
            bullets[index].active = 0;
    }
}

void moveScaleAndSpinUp(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX*bullets[index].value[0];
    bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].value[0];
    approachValue(&bullets[index].value[0],1.0,60.0);
    bullets[index].angle += bullets[index].value[1];
    if (bullets[index].y < -64.0)
        bullets[index].active = 0;
}

void moveOrbitAndEmitSegment(int index)
{
    bullets[index].x = cos(bullets[index].value[0])*bullets[index].value[1]+scratchValues[0];
    bullets[index].y = sin(bullets[index].value[0])*bullets[index].value[1]+scratchValues[1];
    if (enemies[bossState.specialIndex].health > 18000)
    {
        bullets[index].value[0] += 0.009;
        if ((scratchCounters[2]+bullets[index].counter[2])%120 <= 39 && scratchCounters[2]%2 == 0)
        {
            int slot = allocateProjectile(9,0,255,0,0,2,255,1,41);
            if (slot != -1)
            {
                bullets[slot].counter[0] = index;
                bullets[slot].counter[1] = bullets[index].counter[0];
                double ratio = (double)bullets[slot].count/scratchCounters[0];
                bullets[slot].x = bullets[bullets[slot].counter[0]].x+(bullets[bullets[slot].counter[1]].x-bullets[bullets[slot].counter[0]].x)*ratio;
                bullets[slot].y = bullets[bullets[slot].counter[0]].y+(bullets[bullets[slot].counter[1]].y-bullets[bullets[slot].counter[0]].y)*ratio;
                bullets[slot].update = 184;
            }
        }
    }
    else if (enemies[bossState.specialIndex].health > 9000)
    {
        bullets[index].value[0] += 0.012;
        if ((scratchCounters[2]+bullets[index].counter[2])%45 <= 9 && scratchCounters[2]%2 == 0)
        {
            int slot = allocateProjectile(9,0,255,0,0,2,255,1,41);
            if (slot != -1)
            {
                bullets[slot].counter[0] = index;
                bullets[slot].counter[1] = bullets[index].counter[0];
                double ratio = (double)bullets[slot].count/scratchCounters[0];
                bullets[slot].x = bullets[bullets[slot].counter[0]].x+(bullets[bullets[slot].counter[1]].x-bullets[bullets[slot].counter[0]].x)*ratio;
                bullets[slot].y = bullets[bullets[slot].counter[0]].y+(bullets[bullets[slot].counter[1]].y-bullets[bullets[slot].counter[0]].y)*ratio;
                bullets[slot].update = 184;
            }
        }
    }
    else
    {
        bullets[index].value[0] += 0.015;
        if (scratchCounters[2]%80 <= 44 && scratchCounters[2]%2 == 0)
        {
            int slot = allocateProjectile(9,0,255,0,0,2,255,1,41);
            if (slot != -1)
            {
                bullets[slot].counter[0] = index;
                bullets[slot].counter[1] = bullets[index].counter[0];
                double ratio = (double)bullets[slot].count/scratchCounters[0];
                bullets[slot].x = bullets[bullets[slot].counter[0]].x+(bullets[bullets[slot].counter[1]].x-bullets[bullets[slot].counter[0]].x)*ratio;
                bullets[slot].y = bullets[bullets[slot].counter[0]].y+(bullets[bullets[slot].counter[1]].y-bullets[bullets[slot].counter[0]].y)*ratio;
                bullets[slot].update = 184;
            }
        }
    }
}

void moveSecondSharedCenterOrbit(int index)
{
    bullets[index].x = cos(bullets[index].value[0])*bullets[index].value[1]+scratchValues[2];
    bullets[index].y = sin(bullets[index].value[0])*bullets[index].value[1]+scratchValues[3];
    bullets[index].value[0] -= 0.006;
}

void moveAlongGrowingSegment(int index)
{
    double ratio = (double)bullets[index].count/scratchCounters[0];
    bullets[index].x = bullets[bullets[index].counter[0]].x+(bullets[bullets[index].counter[1]].x-bullets[bullets[index].counter[0]].x)*ratio;
    bullets[index].y = bullets[bullets[index].counter[0]].y+(bullets[bullets[index].counter[1]].y-bullets[bullets[index].counter[0]].y)*ratio;
    if (bullets[index].y > 480.0 || bullets[index].y < -32.0 || bullets[index].x > 416.0 || bullets[index].x < -32.0 || bullets[index].count == scratchCounters[0])
        bullets[index].active = 0;
}

void moveThenReverseTrail(int index)
{
    if (bullets[index].counter[0] == 0)
    {
        bullets[index].x = bullets[index].x+cos(bullets[index].value[0])*3.5;
        bullets[index].y = bullets[index].y+sin(bullets[index].value[0])*3.5;
        bullets[index].value[0] += bullets[index].value[1];
        if (bullets[index].y < 0.0 || bullets[index].y > 448.0 || bullets[index].x < 0.0 || bullets[index].x > 384.0)
        {
            bullets[index].counter[0] = 1;
            bullets[index].count = -1;
        }
    }
    else if (bullets[index].counter[0] == 1)
    {
        if (bullets[index].count%2 == 0)
        {
            int slot = allocateProjectile(9,0,0,0,255,2,255,1,41);
            if (slot != -1)
            {
                bullets[slot].x = bullets[index].x;
                bullets[slot].y = bullets[index].y;
                bullets[slot].value[0] = bullets[index].value[0]+3.1415926535898;
                bullets[slot].value[1] = -bullets[index].value[1];
                bullets[slot].update = 186;
            }
            if (bullets[index].count == 38)
            {
                if (bullets[index].counter[1] == 2)
                    createProjectileSpread(16,0,0,0,255,0,255,bullets[index].x,bullets[index].y,19,0.33069396353576846,1.8,0.0,0,0,1,41);
                else if (bullets[index].counter[1] == 1)
                {
                    createProjectileSpread(16,0,0,0,255,0,255,bullets[index].x,bullets[index].y,11,0.5711986642890546,1.7,0.5235987755983,0,0,1,41);
                    createProjectileSpread(16,0,0,0,255,0,255,bullets[index].x,bullets[index].y,9,0.6981317007977333,1.3,nextSequenceValue(6283.0)*0.001,1,0,1,41);
                }
                else
                {
                    createProjectileSpread(16,0,0,0,255,0,255,bullets[index].x,bullets[index].y,11,0.5711986642890546,2.5,0.0,0,0,1,41);
                    createProjectileSpread(16,0,0,0,255,0,255,bullets[index].x,bullets[index].y,8,0.78539816339745,2.0,nextSequenceValue(6283.0)*0.001,1,0,1,41);
                    createProjectileSpread(16,0,0,0,255,0,255,bullets[index].x,bullets[index].y,7,0.8975979010256572,1.5,nextSequenceValue(6283.0)*0.001,1,0,1,41);
                }
                bullets[index].active = 0;
            }
        }
    }
}

void moveReturnCurve(int index)
{
    bullets[index].x = bullets[index].x+cos(bullets[index].value[0])*2.9;
    bullets[index].y = bullets[index].y+sin(bullets[index].value[0])*2.9;
    bullets[index].value[0] += bullets[index].value[1];
    if (bullets[index].y > 480.0 || bullets[index].y < -32.0 || bullets[index].x > 416.0 || bullets[index].x < -32.0)
        bullets[index].active = 0;
}

void moveArcAndEmitDelayed(int index)
{
    double direction = -1.5707963267949+bullets[index].value[0];
    bullets[index].x = cos(direction)*bullets[index].value[2]+192.0;
    bullets[index].y = sin(direction)*bullets[index].value[2]+140.0;
    if (bullets[index].count <= 19)
        approachValue(&bullets[index].value[2],bullets[index].value[3],8.0);
    else if (bullets[index].count >= 200)
    {
        approachValue(&bullets[index].value[2],0.0,10.0);
        if (bullets[index].value[2] < 16.0)
            clearProjectile(index,100);
    }
    else
    {
        if (bullets[index].counter[0] == 1 && bullets[index].count%8 == 0)
        {
            int slot = allocateProjectile(9,0,0,255,0,2,255,1,41);
            if (slot != -1)
            {
                bullets[slot].value[0] = direction;
                bullets[slot].value[1] = 0.0;
                bullets[slot].value[2] = bullets[index].value[1] >= 0.0 ? 0.02 : -0.02;
                bullets[slot].value[3] = bullets[index].value[2];
                bullets[slot].x = cos(bullets[slot].value[0])*bullets[slot].value[3]+192.0;
                bullets[slot].y = sin(bullets[slot].value[0])*bullets[slot].value[3]+140.0;
                bullets[slot].update = 188;
                bullets[slot].count = bullets[index].count-200;
            }
        }
        approachValue(&bullets[index].value[0],bullets[index].value[1],bullets[index].value[4]);
    }
}

void moveDelayedOrbitSweep(int index)
{
    if (bullets[index].count >= 0)
    {
        bullets[index].x = cos(bullets[index].value[0])*bullets[index].value[3]+192.0;
        bullets[index].y = sin(bullets[index].value[0])*bullets[index].value[3]+140.0;
        bullets[index].value[0] += bullets[index].value[1];
        approachValue(&bullets[index].value[1],bullets[index].value[2],60.0);
        if (bullets[index].value[0] < -7.8539816339745006 || bullets[index].value[0] > 4.7123889803847)
            clearProjectile(index,0);
    }
}

void moveSeekingConversionCircle(int index)
{
    if (bullets[index].counter[1] == 0)
    {
        approachValue(&bullets[index].x,bullets[index].value[0],20.0);
        approachValue(&bullets[index].y,bullets[index].value[1],20.0);
    }
    else
    {
        if (bullets[index].count%300 == bullets[index].counter[0]*100+90)
        {
            bullets[index].value[0] = player.x;
            bullets[index].value[1] = player.y;
        }
        approachValue(&bullets[index].x,bullets[index].value[0],80.0);
        approachValue(&bullets[index].y,bullets[index].value[1],80.0);
        DxLib::DrawCircle((int)bullets[index].x+32,(int)bullets[index].y+16,50,0xeeeeee,0);
        for (int i=0; i<3000; i++)
        {
            if (bullets[i].active == 1 && bullets[i].kind == 1)
            {
                double dx = bullets[i].x-bullets[index].x;
                double dy = bullets[i].y-bullets[index].y;
                if (sqrt(dx*dx+dy*dy) <= 50.0)
                {
                    bullets[i].kind = 4;
                    bullets[i].blendMode = 0;
                }
            }
        }
    }
}

void movePolarTurnInterval(int index)
{
    bullets[index].x = bullets[index].x+cos(bullets[index].value[0])*bullets[index].value[1];
    bullets[index].y = bullets[index].y+sin(bullets[index].value[0])*bullets[index].value[1];
    if (bullets[index].count >= 30 && bullets[index].count <= 59)
    {
        bullets[index].value[0] += bullets[index].value[2];
        bullets[index].value[1] *= 0.98;
    }
    if (bullets[index].y > 464.0 || bullets[index].y < -16.0 || bullets[index].x > 400.0 || bullets[index].x < -16.0)
        bullets[index].active = 0;
}

void moveRandomTargetAndEmit(int index)
{
    if (bullets[index].counter[0]++ == bullets[index].counter[1])
    {
        bullets[index].counter[0] = 0;
        bullets[index].counter[1] = nextSequenceValue(60)+180;
        bullets[index].value[4] = 100.0;
        double angle = nextSequenceValue(6283.0)*0.001;
        double radius = nextSequenceValue(500.0)*0.1;
        bullets[index].value[5] = cos(angle)*radius+player.x;
        bullets[index].value[6] = sin(angle)*radius+player.y;
    }
    approachValue(&bullets[index].x,bullets[index].value[5],bullets[index].value[4]);
    approachValue(&bullets[index].y,bullets[index].value[6],bullets[index].value[4]);
    approachValue(&bullets[index].value[4],40.0,200.0);
    if (bullets[index].count%180 == 0)
    {
        int child;
        double angle = nextSequenceValue(6283.0)*0.001;
        for (int i=0; i<=15; i++)
        {
            child = allocateProjectile(20,3,0,0,0,0,255,0,41);
            if (child != -1)
            {
                bullets[child].x = bullets[index].x;
                bullets[child].y = bullets[index].y;
                bullets[child].value[0] = angle;
                bullets[child].value[1] = 1.3;
                bullets[child].value[2] = bullets[index].counter[2]*0.024;
                bullets[child].update = 190;
            }
            angle += 0.392699081698725;
            bullets[index].counter[2] *= -1;
        }
    }
}

void moveSharedVertical(int index)
{
    bullets[index].y += scratchValues[10];
    if (bullets[index].y > 464.0)
        bullets[index].active = 0;
}

void moveSharedVerticalComposite(int index)
{
    bullets[index].y += scratchValues[10];
    if (scratchCounters[1] == 1)
        bullets[index].x = (bullets[bullets[index].counter[0]].x-scratchValues[8]+scratchValues[2])+(bullets[bullets[index].counter[1]].x-scratchValues[9]);
    else
        bullets[index].x = -999999.0;
    if (bullets[index].y > 464.0)
        bullets[index].active = 0;
}

void approachAndAimTrail(int index)
{
    if (bullets[index].count <= 49)
    {
        approachValue(&bullets[index].x,bullets[index].value[0],15.0);
        approachValue(&bullets[index].y,bullets[index].value[1],15.0);
    }
    else
    {
        if (bullets[index].count == 50)
        {
            setBulletColor(index,255,0,0);
            bullets[index].value[3] = atan2(player.y-bullets[index].y,player.x-bullets[index].x);
            bullets[index].value[4] = cos(bullets[index].value[3]);
            bullets[index].value[5] = sin(bullets[index].value[3]);
        }
        bullets[index].x = bullets[index].x+bullets[index].value[4]*bullets[index].value[2];
        bullets[index].y = bullets[index].y+bullets[index].value[5]*bullets[index].value[2];
        approachValue(&bullets[index].value[2],6.0,20.0);
        if (bullets[index].count%4 == bullets[index].counter[0])
        {
            int slot = allocateProjectile(9,0,0,0,255,2,255,1,41);
            if (slot != -1)
            {
                bullets[slot].x = bullets[index].x;
                bullets[slot].y = bullets[index].y;
                bullets[slot].update = 195;
                bullets[slot].value[0] = bullets[index].value[4];
                bullets[slot].value[1] = bullets[index].value[5];
                bullets[slot].count = bullets[index].count;
            }
        }
    }
    if (bullets[index].y > 480.0 || bullets[index].y < -32.0 || bullets[index].x > 416.0 || bullets[index].x < -32.0)
        bullets[index].active = 0;
}

void moveTrailReverse(int index)
{
    if (bullets[index].count >= 600-scratchCounters[0])
    {
        if (bullets[index].count == 600-scratchCounters[0])
            setBulletColor(index,255,0,255);
        bullets[index].x = bullets[index].x-bullets[index].value[0]*6.0;
        bullets[index].y = bullets[index].y-bullets[index].value[1]*6.0;
        if (bullets[index].value[1] >= 0.0)
        {
            if (bullets[index].y < -16.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].y > 464.0)
            bullets[index].active = 0;
        if (bullets[index].value[0] >= 0.0)
        {
            if (bullets[index].x < -16.0)
                bullets[index].active = 0;
        }
        else if (bullets[index].x > 400.0)
            bullets[index].active = 0;
    }
    else if (bullets[index].count >= 350)
    {
        if (bullets[index].count == 350)
            setBulletColor(index,0,255,255);
        bullets[index].x = bullets[index].x+bullets[index].value[0]*6.0;
        bullets[index].y = bullets[index].y+bullets[index].value[1]*6.0;
    }
}

void moveSineColumnTimed(int index)
{
    bullets[index].x = sin(bullets[index].value[0])*192.0+192.0;
    bullets[index].y = bullets[index].y+bullets[index].counter[0]*scratchValues[3];
    bullets[index].value[0] = bullets[index].value[0]+bullets[index].counter[0]*scratchValues[2];
    if (bullets[index].y > 480.0 || bullets[index].y < -32.0)
        bullets[index].active = 0;
    else if (bullets[index].value[1] != 0.0 && bullets[index].count >= bullets[index].value[1])
        bullets[index].active = 0;
}

void approachScatterThenDrift(int index)
{
    if (bullets[index].count <= 120)
    {
        approachValue(&bullets[index].x,bullets[index].value[0],25.0);
        approachValue(&bullets[index].y,bullets[index].value[1],25.0);
    }
    else if (bullets[index].count <= 220)
    {
        if (bullets[index].count%3 == 0)
        {
            double angle = nextSequenceValue(6283.0)*0.001;
            double radius = 1.0+nextSequenceValue(3000.0)*0.01;
            double theta = nextSequenceValue(600.0)*0.001+(-1.8707963267949002);
            double moveSpeed = bullets[index].value[2]+nextSequenceValue(149.0)*0.001;
            int child = allocateProjectile(10,0,bullets[index].red,bullets[index].green,bullets[index].blue,0,255,1,41);
            if (child != -1)
            {
                bullets[child].x = bullets[index].x+cos(angle)*radius;
                bullets[child].y = bullets[index].y+sin(angle)*radius;
                bullets[child].update = 198;
                bullets[child].angle = theta;
                bullets[child].moveX = cos(theta)*moveSpeed;
                bullets[child].moveY = sin(theta)*moveSpeed;
            }
        }
    }
    else if (bullets[index].count >= 250)
    {
        if (bullets[index].count == 250)
        {
            double direction = atan2(player.y-bullets[index].y,player.x-bullets[index].x);
            bullets[index].moveX = cos(direction);
            bullets[index].moveY = sin(direction);
        }
        bullets[index].x = bullets[index].x+bullets[index].moveX*bullets[index].value[3];
        bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].value[3];
        approachValue(&bullets[index].value[3],0.5,50.0);
        if (bullets[index].y > 480.0 || bullets[index].y < -32.0 || bullets[index].x > 416.0 || bullets[index].x < -32.0)
            bullets[index].active = 0;
    }
}

void moveReflectVertical(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX;
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    if (bullets[index].y < 0.0 || bullets[index].y > 448.0)
    {
        bullets[index].moveY *= -1.0;
        bullets[index].y += bullets[index].moveY;
        bullets[index].angle = atan2(bullets[index].moveY,bullets[index].moveX);
    }
    if (bullets[index].x < -24.0 || bullets[index].x > 408.0)
        bullets[index].active = 0;
}

void moveOrbitAndTrailOffset(int index)
{
    bullets[index].x = cos(bullets[index].value[0])*bullets[index].value[1]+192.0;
    bullets[index].y = sin(bullets[index].value[0])*bullets[index].value[1]+50.0;
    if (bullets[index].count >= 210)
    {
        bullets[index].angle = bullets[index].angle-bullets[index].value[2]*3.1*bullets[index].counter[0];
        bullets[index].value[0] = bullets[index].value[0]-bullets[index].value[2]*bullets[index].counter[0];
        approachValue(&bullets[index].value[2],bullets[index].value[4],100.0);
        int slot = allocateProjectile(9,0,0,255,0,2,255,1,41);
        if (slot != -1)
        {
            bullets[slot].x = bullets[index].x+cos(bullets[index].angle)*48.0;
            bullets[slot].y = bullets[index].y+sin(bullets[index].angle)*48.0;
            bullets[slot].update = 202;
            bullets[slot].counter[0] = bullets[index].count%21 == 0 ? 200 : 60;
        }
    }
    if (bullets[index].value[1] < bullets[index].value[3])
        bullets[index].value[1] += 2.0;
}

void moveNestedOrbitAndTrail(int index)
{
    bullets[index].x = cos(cos(bullets[index].value[0])*bullets[index].value[4]+1.5707963267949)*bullets[index].value[1]+192.0;
    bullets[index].y = sin(cos(bullets[index].value[0])*bullets[index].value[4]+1.5707963267949)*bullets[index].value[1]+50.0;
    if (bullets[index].count >= 210)
    {
        bullets[index].angle = bullets[index].angle+bullets[index].value[2]*2.5*bullets[index].counter[0];
        bullets[index].value[0] = bullets[index].value[0]+bullets[index].value[2]*bullets[index].counter[0];
        approachValue(&bullets[index].value[2],0.013,100.0);
        int slot = allocateProjectile(9,0,0,0,255,2,255,1,41);
        if (slot != -1)
        {
            bullets[slot].x = bullets[index].x+cos(bullets[index].angle)*48.0;
            bullets[slot].y = bullets[index].y+sin(bullets[index].angle)*48.0;
            bullets[slot].update = 202;
            bullets[slot].counter[0] = bullets[index].count%21 == 0 ? 200 : 40;
        }
    }
    if (bullets[index].value[1] < bullets[index].value[3])
        bullets[index].value[1] += 2.0;
}

void moveHorizontalOrbitAndTrail(int index)
{
    bullets[index].x = cos(bullets[index].value[0])*200.0+192.0;
    bullets[index].y = 50.0+bullets[index].value[1];
    if (bullets[index].count >= 210)
    {
        bullets[index].angle = bullets[index].angle+bullets[index].value[2]*2.85*bullets[index].counter[0];
        bullets[index].value[0] = bullets[index].value[0]+bullets[index].value[2]*bullets[index].counter[0];
        approachValue(&bullets[index].value[2],0.022,100.0);
        int slot = allocateProjectile(9,0,255,0,0,2,255,1,41);
        if (slot != -1)
        {
            bullets[slot].x = bullets[index].x+cos(bullets[index].angle)*48.0;
            bullets[slot].y = bullets[index].y+sin(bullets[index].angle)*48.0;
            bullets[slot].update = 202;
            bullets[slot].counter[0] = bullets[index].count%21 == 0 ? 200 : 40;
        }
    }
    if (bullets[index].value[1] < bullets[index].value[3])
        bullets[index].value[1] += 2.0;
}

void expireAtCounter(int index)
{
    if (bullets[index].count == bullets[index].counter[0])
        clearProjectile(index,100);
}

void moveLeftAndMarkSide(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX;
    if (bullets[index].x < -8.0)
        bullets[index].active = 0;
    bullets[index].unknown60 = scratchCounters[0] != 0;
}

void moveDownAndMarkSide(int index)
{
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    if (bullets[index].y > 456.0)
        bullets[index].active = 0;
    bullets[index].unknown60 = scratchCounters[0] != 1;
}

void moveRightAndMarkSide(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX;
    if (bullets[index].x > 392.0)
        bullets[index].active = 0;
    bullets[index].unknown60 = scratchCounters[0] != 2;
}

void moveUpAndMarkSide(int index)
{
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    if (bullets[index].y < -8.0)
        bullets[index].active = 0;
    bullets[index].unknown60 = scratchCounters[0] != 3;
}

void moveInwardOrbitThenRelease(int index)
{
    if (bullets[index].counter[0] == 0)
    {
        bullets[index].x = cos(bullets[index].value[0])*bullets[index].value[1]+192.0;
        bullets[index].y = sin(bullets[index].value[0])*bullets[index].value[1]+224.0;
        if (bullets[index].value[1] > 0.0)
        {
            bullets[index].value[1] -= bullets[index].value[4];
            approachValue(&bullets[index].value[4],1.0,100.0);
            if (bullets[index].value[1] <= 0.0)
            {
                if (bullets[index].counter[1] == 0)
                {
                    bullets[index].counter[0] = 1;
                    bullets[index].value[1] = 0.0;
                }
                else
                {
                    bullets[index].counter[0] = 2;
                    if (bullets[index].counter[1] == 1)
                    {
                        double direction = atan2(player.y-224.0,player.x-192.0)+scratchCounters[0]*3.1415926535898/5.0;
                        scratchCounters[0]++;
                        bullets[index].moveX = cos(direction)*1.5;
                        bullets[index].moveY = sin(direction)*1.5;
                        setBulletColor(index,255,255,0);
                    }
                    else
                    {
                        double direction = atan2(player.y-224.0,player.x-192.0);
                        bullets[index].moveX = cos(direction)*0.4;
                        bullets[index].moveY = sin(direction)*0.4;
                        setBulletColor(index,0,0,255);
                    }
                    bullets[index].x = 192.0;
                    bullets[index].y = 224.0;
                }
            }
        }
    }
    else if (bullets[index].counter[0] == 1)
    {
        bullets[index].x = cos(scratchValues[0]+bullets[index].value[2])*bullets[index].value[1]+192.0;
        bullets[index].y = sin(scratchValues[0]+bullets[index].value[2])*bullets[index].value[1]+224.0;
        bullets[index].value[1] += 0.044;
    }
    else
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX;
        bullets[index].y = bullets[index].y+bullets[index].moveY;
        if (bullets[index].y > 480.0 || bullets[index].y < -32.0 || bullets[index].x > 416.0 || bullets[index].x < -32.0)
            bullets[index].active = 0;
    }
}

void updateBubbleRise(int index)
{
    if (bubbles[index].counter[0] == 0)
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    else if (bubbles[index].counter[0] == 1)
    {
        bubbles[index].y -= 0.1;
        approachValue(&bubbles[index].radius,bubbles[index].targetRadius,20.0);
    }
    else if (bubbles[index].counter[0] == -1)
    {
        approachValue(&bubbles[index].radius,0.0,20.0);
        if (bubbles[index].radius <= 1.0)
            bubbles[index].active = 0;
    }
}

void moveWaveringWrapAndEmit(int index)
{
    bullets[index].value[7] = bullets[index].x;
    bullets[index].value[8] = bullets[index].y;
    bullets[index].value[9] = bullets[index].angle;
    
    bullets[index].angle = scratchValues[0]+bullets[index].value[1]+sin(bullets[index].value[0])*bullets[index].value[2]*bullets[index].speed/bullets[index].value[3];
    if (bullets[index].count >= 0)
    {
        bullets[index].value[0] = bullets[index].value[0]+0.2*bullets[index].speed/bullets[index].value[3];
        bullets[index].x = bullets[index].x+cos(bullets[index].angle)*bullets[index].speed;
        bullets[index].y = bullets[index].y+sin(bullets[index].angle)*bullets[index].speed;
    }
    if (bullets[index].x < -32.0)
        bullets[index].x += 448.0;
    else if (bullets[index].x > 416.0)
        bullets[index].x -= 448.0;
    if (bullets[index].y < -32.0)
        bullets[index].y += 512.0;
    else if (bullets[index].y > 480.0)
        bullets[index].y -= 512.0;
    if (sceneFrame%216 == bullets[index].counter[0])
    {
        double angle = atan2(player.y-bullets[index].y,player.x-bullets[index].x);
        int child = allocateProjectile(1,0,200,0,0,0,255,1,41);
        if (child != -1)
        {
            bullets[child].x = bullets[index].x;
            bullets[child].y = bullets[index].y;
            bullets[child].update = 211;
            bullets[child].moveX = cos(angle);
            bullets[child].moveY = sin(angle);
            bullets[child].speed = 0.0;
            bullets[child].value[0] = 150.0;
            bullets[child].value[1] = 2.0;
        }
    }
}

void followRecordedProjectile(int index)
{
    bullets[index].value[7] = bullets[index].x;
    bullets[index].value[8] = bullets[index].y;
    bullets[index].value[9] = bullets[index].angle;
    bullets[index].x = bullets[bullets[index].counter[0]].value[7];
    bullets[index].y = bullets[bullets[index].counter[0]].value[8];
    bullets[index].angle = bullets[bullets[index].counter[0]].value[9];
}

void moveApproachLinearSpeed(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX*bullets[index].speed;
    bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].speed;
    approachValue(&bullets[index].speed,bullets[index].value[1],bullets[index].value[0]);
    if (bullets[index].y > 480.0 || bullets[index].y < -32.0 || bullets[index].x > 416.0 || bullets[index].x < -32.0)
        bullets[index].active = 0;
}

void moveWaveringAndCull(int index)
{
    bullets[index].angle = bullets[index].value[1]+sin(bullets[index].value[0])*bullets[index].value[2]*bullets[index].speed/bullets[index].value[3];
    bullets[index].value[0] = bullets[index].value[0]+0.2*bullets[index].speed/bullets[index].value[3];
    bullets[index].x = bullets[index].x+cos(bullets[index].angle)*bullets[index].speed;
    bullets[index].y = bullets[index].y+sin(bullets[index].angle)*bullets[index].speed;
    if (bullets[index].y > 480.0 || bullets[index].y < -32.0 || bullets[index].x > 416.0 || bullets[index].x < -32.0)
        bullets[index].active = 0;
}

void moveThroughEnemiesAndStop(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].moveX;
    bullets[index].y = bullets[index].y+bullets[index].moveY;
    for (int i=1; i<80; i++)
    {
        if (enemies[i].active == 1)
        {
            if (circlesOverlap(bullets[index].x,bullets[index].y,enemies[i].x,enemies[i].y,32.0,16.0))
            {
                enemies[i].health = 0;
                enemies[i].unknown28 = 0;
                checkEnemyDeath(i);
            }
        }
    }
    if (bullets[index].y > 448.0 || bullets[index].y < 0.0 || bullets[index].x > 384.0 || bullets[index].x < 0.0)
    {
        bullets[index].moveX = 0.0;
        bullets[index].moveY = 0.0;
    }
}

void moveAcrossAndScatterRising(int index)
{
    if (bullets[index].counter[0] != 0)
    {
        if (bullets[index].x <= 20.0)
        {
            bullets[index].x = 20.0;
            bullets[index].counter[0] = 0;
            bullets[index].value[0] = atan2(468.0-nextSequenceValue(1200.0)*0.1-bullets[index].y,364.0-bullets[index].x);
            bullets[index].speed = scratchValues[2];
            bullets[index].value[1] = 0.0;
            int shade, child;
            double angle, radius, theta, moveSpeed;
            for (int i=0; i<=25; i++)
            {
                shade = nextSequenceValue(100);
                child = allocateProjectile(0,0,shade,shade+nextSequenceValue(90)+30,shade+nextSequenceValue(35)+120,0,255,0,41);
                if (child != -1)
                {
                    angle = nextSequenceValue(6283.0)*0.001;
                    radius = nextSequenceValue(4000.0)*0.01;
                    theta = nextSequenceValue(6283.0)*0.001;
                    moveSpeed = 1.0+nextSequenceValue(150.0)*0.01;
                    bullets[child].x = bullets[index].x+cos(angle)*radius;
                    bullets[child].y = bullets[index].y+sin(angle)*radius;
                    bullets[child].update = 215;
                    bullets[child].speed = 0.0;
                    bullets[child].value[0] = cos(theta)*moveSpeed;
                    bullets[child].value[1] = sin(theta)*moveSpeed+2.2;
                    bullets[child].value[2] = -0.1-nextSequenceValue(100.0)*0.001;
                    bullets[child].value[3] = 0.98;
                    bullets[child].value[4] = -0.95-nextSequenceValue(100.0)*0.001;
                }
            }
            if (shakeState.shakeActive == 0)
                startScreenShake(6,12);
        }
        else
        {
            bullets[index].x = bullets[index].x+cos(bullets[index].value[0])*bullets[index].speed;
            bullets[index].y = bullets[index].y+sin(bullets[index].value[0])*bullets[index].speed;
            bullets[index].speed = bullets[index].speed+bullets[index].value[1];
            bullets[index].value[1] += 0.02;
        }
    }
    else
    {
        if (bullets[index].x >= 364.0)
        {
            bullets[index].x = 364.0;
            bullets[index].counter[0] = 1;
            bullets[index].value[0] = atan2(468.0-nextSequenceValue(1200.0)*0.1-bullets[index].y,20.0-bullets[index].x);
            bullets[index].speed = scratchValues[2];
            bullets[index].value[1] = 0.0;
            int shade, child;
            double angle, radius, theta, moveSpeed;
            for (int i=0; i<=25; i++)
            {
                shade = nextSequenceValue(100);
                child = allocateProjectile(0,0,shade,shade+nextSequenceValue(90)+30,shade+nextSequenceValue(35)+120,0,255,0,41);
                if (child != -1)
                {
                    angle = nextSequenceValue(6283.0)*0.001;
                    radius = nextSequenceValue(4000.0)*0.01;
                    theta = nextSequenceValue(6283.0)*0.001;
                    moveSpeed = 1.0+nextSequenceValue(150.0)*0.01;
                    bullets[child].x = bullets[index].x+cos(angle)*radius;
                    bullets[child].y = bullets[index].y+sin(angle)*radius;
                    bullets[child].update = 215;
                    bullets[child].speed = 0.0;
                    bullets[child].value[0] = cos(theta)*moveSpeed;
                    bullets[child].value[1] = sin(theta)*moveSpeed+2.2;
                    bullets[child].value[2] = -0.1-nextSequenceValue(100.0)*0.001;
                    bullets[child].value[3] = 0.98;
                    bullets[child].value[4] = -0.95-nextSequenceValue(100.0)*0.001;
                }
            }
            if (shakeState.shakeActive == 0)
                startScreenShake(6,12);
        }
        else
        {
            bullets[index].x = bullets[index].x+cos(bullets[index].value[0])*bullets[index].speed;
            bullets[index].y = bullets[index].y+sin(bullets[index].value[0])*bullets[index].speed;
            bullets[index].speed = bullets[index].speed+bullets[index].value[1];
            bullets[index].value[1] += 0.02;
        }
    }
}

void moveRisingScatter(int index)
{
    bullets[index].x = bullets[index].x+bullets[index].value[0];
    bullets[index].y = bullets[index].y+bullets[index].value[1];
    bullets[index].value[1] = bullets[index].value[1]+bullets[index].value[2];
    bullets[index].value[2] = bullets[index].value[2]*bullets[index].value[3];
    if (bullets[index].y > scratchValues[0] && bullets[index].value[1] < bullets[index].value[4])
    {
        bullets[index].value[0] = bullets[index].value[0]*(0.98-scratchValues[1]);
        bullets[index].value[1] = bullets[index].value[1]*0.95;
    }
    if (bullets[index].x < -8.0 || bullets[index].x > 392.0 || bullets[index].y < -8.0)
        bullets[index].active = 0;
}

void approachAndEmitFan(int index)
{
    approachValue(&bullets[index].x,bullets[index].value[1],bullets[index].value[0]);
    approachValue(&bullets[index].y,bullets[index].value[2],bullets[index].value[0]);
    if (bullets[index].count == 0)
    {
        int child;
        double angle = atan2(player.y-bullets[index].y,player.x-bullets[index].x)-bullets[index].value[3]*3.0;
        for (int i=0; i<=6; i++)
        {
            for (int j=0; j<=7; j++)
            {
                child = allocateProjectile(9,0,255,nextSequenceValue(127),0,2,255,0,41);
                if (child != -1)
                {
                    bullets[child].x = bullets[index].x+cos(angle)*40.0;
                    bullets[child].y = bullets[index].y+sin(angle)*40.0;
                    bullets[child].update = 217;
                    bullets[child].moveX = cos(angle);
                    bullets[child].moveY = sin(angle);
                    bullets[child].speed = 3.0;
                    bullets[child].value[0] = 7-j;
                    bullets[child].count = -j*2;
                }
            }
            angle += bullets[index].value[3];
        }
        bullets[index].value[3] -= 0.002;
    }
    else if (bullets[index].count == 40)
    {
        bullets[index].value[0] *= 0.99;
        bullets[index].value[1] = player.x;
        bullets[index].value[2] = nextSequenceValue(600.0)*0.1+30.0;
    }
    else if (bullets[index].count == bullets[index].counter[0])
    {
        bullets[index].count = -1;
        bullets[index].counter[0]--;
    }
}

void moveDelayedFanShot(int index)
{
    if (bullets[index].count < 0)
        return;
    {
        bullets[index].x = bullets[index].x+bullets[index].moveX*bullets[index].speed;
        bullets[index].y = bullets[index].y+bullets[index].moveY*bullets[index].speed;
        if (bullets[index].count <= 59)
            bullets[index].speed *= 0.95;
        else if (bullets[index].count <= 109)
            bullets[index].speed = bullets[index].speed+(0.02*bullets[index].value[0]+0.08);
        if (bullets[index].y > 468.0 || bullets[index].x < -20.0 || bullets[index].x > 404.0 || bullets[index].y < -20.0)
            bullets[index].active = 0;
    }
}

void moveSlowlyTowardPlayer(int index)
{
    double angle = atan2(player.y-bullets[index].y,player.x-bullets[index].x);
    bullets[index].x = bullets[index].x+cos(angle)*0.5;
    bullets[index].y = bullets[index].y+sin(angle)*0.5;
}

void updateMultiPhaseRingEmitter(int index)
{
    if (bullets[index].counter[0] == 0)
    {
        if (bullets[index].count%40 <= 19)
        {
            int bulletIndex;
            double angle = bullets[index].value[0];
            double radius = 40.0-bullets[index].count%40*1.3;
            for (int i=0; i<=15; i++)
            {
                bulletIndex = allocateProjectile(0,0,240,240,240,0,255,0,41);
                if (bulletIndex != -1)
                {
                    bullets[bulletIndex].x = bullets[index].x+cos(angle)*radius;
                    bullets[bulletIndex].y = bullets[index].y+sin(angle)*radius;
                    bullets[bulletIndex].update = 220;
                    bullets[bulletIndex].moveX = cos(angle)*3.4;
                    bullets[bulletIndex].moveY = sin(angle)*3.4;
                    bullets[bulletIndex].speed = 1.0;
                }
                angle += 3.1415926535898/8.0;
            }
            if (bullets[index].count%40 == 19)
            {
                if (nextSequenceValue(1) != 0)
                    bullets[index].value[0] += 3.1415926535898/20.0;
                else if (nextSequenceValue(1) != 0)
                    bullets[index].value[0] += nextSequenceValue(157.0)*0.001;
                else
                    bullets[index].value[0] -= nextSequenceValue(157.0)*0.001;
                if (sceneFrame >= 800)
                {
                    bullets[index].count = -40;
                    bullets[index].counter[0] = 1;
                    bullets[index].counter[1] = 0;
                }
            }
        }
    }
    else if (bullets[index].counter[0] == 1)
    {
        if (bullets[index].count >= 0 && bullets[index].count%34 == 0)
        {
            int bulletIndex;
            double angle = nextSequenceValue(6283.0)*0.001;
            double radius = 24.0;
            for (int i=0; i<=13; i++)
            {
                bulletIndex = allocateProjectile(0,0,240,240,240,0,255,0,41);
                if (bulletIndex != -1)
                {
                    bullets[bulletIndex].x = bullets[index].x+cos(angle)*radius;
                    bullets[bulletIndex].y = bullets[index].y+sin(angle)*radius;
                    bullets[bulletIndex].update = 220;
                    bullets[bulletIndex].moveX = cos(angle)*0.8;
                    bullets[bulletIndex].moveY = sin(angle)*0.8;
                    bullets[bulletIndex].speed = 1.0;
                }
                angle += 3.1415926535898/7.0;
            }
        }
        if (bullets[index].count >= 120)
        {
            if (bullets[index].count%120 >= 0 && bullets[index].count%120 <= 19)
            {
                if (bullets[index].count%120 == 0)
                {
                    bullets[index].value[0] = 0.0+nextSequenceValue(100.0)*0.001;
                    bullets[index].value[1] = nextSequenceValue(100.0)*0.00001;
                }
                int bulletIndex = allocateProjectile(0,0,240,240,240,0,255,0,41);
                if (bulletIndex != -1)
                {
                    bullets[bulletIndex].value[0] = bullets[index].value[0];
                    bullets[bulletIndex].value[1] = bullets[index].value[1];
                    bullets[bulletIndex].value[2] = (19-(bullets[index].count%120))*0.0017+0.05;
                    bullets[bulletIndex].counter[0] = 1;
                    bullets[bulletIndex].x = bullets[index].x+cos(bullets[bulletIndex].value[0])*40.0;
                    bullets[bulletIndex].y = bullets[index].y+sin(bullets[bulletIndex].value[0])*40.0;
                    bullets[bulletIndex].update = 221;
                    bullets[bulletIndex].speed = 1.4;
                }
            }
            else if (bullets[index].count%120 >= 20 && bullets[index].count%120 <= 39)
            {
                if (bullets[index].count%120 == 30)
                {
                    bullets[index].value[0] = -0.2-nextSequenceValue(100.0)*0.001;
                    bullets[index].value[1] = nextSequenceValue(100.0)*0.00001;
                }
                int bulletIndex = allocateProjectile(0,0,240,240,240,0,255,0,41);
                if (bulletIndex != -1)
                {
                    bullets[bulletIndex].value[0] = bullets[index].value[0];
                    bullets[bulletIndex].value[1] = bullets[index].value[1];
                    bullets[bulletIndex].value[2] = (19-(bullets[index].count%120-30))*0.0017+0.05;
                    bullets[bulletIndex].counter[0] = 1;
                    bullets[bulletIndex].x = bullets[index].x+cos(bullets[bulletIndex].value[0])*40.0;
                    bullets[bulletIndex].y = bullets[index].y+sin(bullets[bulletIndex].value[0])*40.0;
                    bullets[bulletIndex].update = 221;
                    bullets[bulletIndex].speed = 1.4;
                }
            }
            else if (bullets[index].count%120 >= 60 && bullets[index].count%120 <= 79)
            {
                if (bullets[index].count%120 == 60)
                {
                    bullets[index].value[0] = 3.1415926535898-nextSequenceValue(100.0)*0.001;
                    bullets[index].value[1] = nextSequenceValue(100.0)*0.00001;
                }
                int bulletIndex = allocateProjectile(0,0,240,240,240,0,255,0,41);
                if (bulletIndex != -1)
                {
                    bullets[bulletIndex].value[0] = bullets[index].value[0];
                    bullets[bulletIndex].value[1] = bullets[index].value[1];
                    bullets[bulletIndex].value[2] = (19-(bullets[index].count%120-60))*0.0017+0.05;
                    bullets[bulletIndex].counter[0] = -1;
                    bullets[bulletIndex].x = bullets[index].x+cos(bullets[bulletIndex].value[0])*40.0;
                    bullets[bulletIndex].y = bullets[index].y+sin(bullets[bulletIndex].value[0])*40.0;
                    bullets[bulletIndex].update = 221;
                    bullets[bulletIndex].speed = 1.4;
                }
            }
            else if (bullets[index].count%120 >= 80 && bullets[index].count%120 <= 99)
            {
                if (bullets[index].count%120 == 90)
                {
                    bullets[index].value[0] = 3.1415926535898+0.2+nextSequenceValue(100.0)*0.001;
                    bullets[index].value[1] = nextSequenceValue(100.0)*0.00001;
                }
                int bulletIndex = allocateProjectile(0,0,240,240,240,0,255,0,41);
                if (bulletIndex != -1)
                {
                    bullets[bulletIndex].value[0] = bullets[index].value[0];
                    bullets[bulletIndex].value[1] = bullets[index].value[1];
                    bullets[bulletIndex].value[2] = (19-(bullets[index].count%120-90))*0.0017+0.05;
                    bullets[bulletIndex].counter[0] = -1;
                    bullets[bulletIndex].x = bullets[index].x+cos(bullets[bulletIndex].value[0])*40.0;
                    bullets[bulletIndex].y = bullets[index].y+sin(bullets[bulletIndex].value[0])*40.0;
                    bullets[bulletIndex].update = 221;
                    bullets[bulletIndex].speed = 1.4;
                }
                if (bullets[index].count%120 == 99 && bullets[index].count >= 1100)
                {
                    bullets[index].count = -1;
                    bullets[index].counter[0] = 2;
                }
            }
        }
    }
    else if (bullets[index].counter[0] == 2)
    {
        if (bullets[index].count == 60)
            createEffect(10,GetColor(255,255,255),bullets[index].x,bullets[index].y);
        else if (bullets[index].count == 103)
            createEffect(10,GetColor(127,127,127),bullets[index].x,bullets[index].y);
        else if (bullets[index].count == 147)
        {
            createEffect(10,GetColor(0,0,0),bullets[index].x,bullets[index].y);
            createEffect(10,GetColor(0,0,0),30.0,428.0);
            createEffect(10,GetColor(0,0,0),354.0,428.0);
            createEffect(10,GetColor(0,0,0),192.0,428.0);
        }
        if (bullets[index].count >= 60)
        {
            int color = 255-(bullets[index].count*2-120);
            backgroundValues[7] += 0.0011811023622047244;
            backgroundValues[8] += 0.00039370078740157496;
            backgroundValues[9] += 0.00039370078740157496;
            if (bullets[index].count == 187)
            {
                bullets[index].red = 0;
                bullets[index].green = 0;
                bullets[index].blue = 0;
                bullets[index].count = -1;
                bullets[index].counter[0] = 3;
            }
            else
            {
                bullets[index].red = color;
                bullets[index].green = color;
                bullets[index].blue = color;
            }
        }
    }
    else if (bullets[index].counter[0] == 3)
    {
        if (bullets[index].count%80 == 0)
        {
            int bulletIndex;
            double angle = nextSequenceValue(6283.0)*0.001;
            for (int i=0; i<=13; i++)
            {
                for (int j=0; j<=7; j++)
                {
                    bulletIndex = allocateProjectile(34,0,0,0,0,0,255,0,41);
                    if (bulletIndex != -1)
                    {
                        bullets[bulletIndex].value[0] = bullets[index].x;
                        bullets[bulletIndex].value[1] = bullets[index].y;
                        bullets[bulletIndex].value[2] = angle;
                        bullets[bulletIndex].value[3] = j*14.0+400.0;
                        bullets[bulletIndex].value[4] = 0.0;
                        bullets[bulletIndex].value[5] = 3.2;
                        bullets[bulletIndex].x = bullets[bulletIndex].value[0]+cos(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                        bullets[bulletIndex].y = bullets[bulletIndex].value[1]+sin(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                        bullets[bulletIndex].update = 222;
                        bullets[bulletIndex].counter[9] = 0;
                    }
                }
                angle += 3.1415926535898/7.0;
            }
            if (sceneFrame >= 2800)
            {
                bullets[index].count = -80;
                bullets[index].counter[0] = 4;
                bullets[index].counter[1] = nextSequenceValue(1)*2-1;
            }
        }
    }
    else if (bullets[index].counter[0] == 4)
    {
        if (bullets[index].count >= 0 && bullets[index].count%112 == 0)
        {
            int bulletIndex;
            double angle = nextSequenceValue(6283.0)*0.001;
            for (int i=0; i<=4; i++)
            {
                for (int j=0; j<=10; j++)
                {
                    bulletIndex = allocateProjectile(34,0,0,0,0,0,255,0,41);
                    if (bulletIndex != -1)
                    {
                        bullets[bulletIndex].value[0] = bullets[index].x;
                        bullets[bulletIndex].value[1] = bullets[index].y;
                        bullets[bulletIndex].value[2] = j*0.07+angle;
                        bullets[bulletIndex].value[3] = 400.0;
                        bullets[bulletIndex].value[4] = bullets[index].counter[1]*0.014;
                        bullets[bulletIndex].value[5] = 0.88;
                        bullets[bulletIndex].x = bullets[bulletIndex].value[0]+cos(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                        bullets[bulletIndex].y = bullets[bulletIndex].value[1]+sin(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                        bullets[bulletIndex].update = 222;
                        bullets[bulletIndex].counter[9] = 0;
                    }
                }
                angle += 3.1415926535898*2.0/5.0;
            }
            bullets[index].counter[1] = bullets[index].counter[1]*-1;
            if (sceneFrame >= 3800)
            {
                bullets[index].count = -120;
                bullets[index].counter[0] = 5;
                bullets[index].counter[1] = nextSequenceValue(1)*2-1;
            }
        }
    }
    else if (bullets[index].counter[0] == 5)
    {
        if (bullets[index].count >= 0)
        {
            if (bullets[index].count%140 == 0)
            {
                int bulletIndex;
                double angle = nextSequenceValue(6283.0)*0.001;
                for (int i=0; i<=10; i++)
                {
                    for (int j=0; j<=9; j++)
                    {
                        bulletIndex = allocateProjectile(34,0,0,0,0,0,255,0,41);
                        if (bulletIndex != -1)
                        {
                            bullets[bulletIndex].value[0] = bullets[index].x;
                            bullets[bulletIndex].value[1] = bullets[index].y;
                            bullets[bulletIndex].value[2] = angle;
                            bullets[bulletIndex].value[3] = j*14.0+400.0;
                            bullets[bulletIndex].value[4] = 0.0;
                            bullets[bulletIndex].value[5] = 1.85;
                            bullets[bulletIndex].x = bullets[bulletIndex].value[0]+cos(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                            bullets[bulletIndex].y = bullets[bulletIndex].value[1]+sin(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                            bullets[bulletIndex].update = 222;
                            bullets[bulletIndex].counter[9] = 0;
                        }
                    }
                    angle += 3.1415926535898*2.0/11.0;
                }
            }
            if (bullets[index].count%112 == 40)
            {
                int bulletIndex;
                double angle = nextSequenceValue(6283.0)*0.001;
                for (int i=0; i<=4; i++)
                {
                    for (int j=0; j<=10; j++)
                    {
                        bulletIndex = allocateProjectile(34,0,0,0,0,0,255,0,41);
                        if (bulletIndex != -1)
                        {
                            bullets[bulletIndex].value[0] = bullets[index].x;
                            bullets[bulletIndex].value[1] = bullets[index].y;
                            bullets[bulletIndex].value[2] = j*0.07+angle;
                            bullets[bulletIndex].value[3] = 400.0;
                            bullets[bulletIndex].value[4] = bullets[index].counter[1]*0.014;
                            bullets[bulletIndex].value[5] = 0.88;
                            bullets[bulletIndex].x = bullets[bulletIndex].value[0]+cos(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                            bullets[bulletIndex].y = bullets[bulletIndex].value[1]+sin(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                            bullets[bulletIndex].update = 222;
                            bullets[bulletIndex].counter[9] = 0;
                        }
                    }
                    angle += 3.1415926535898*2.0/5.0;
                }
                bullets[index].counter[1] = bullets[index].counter[1]*-1;
                if (sceneFrame >= 4800)
                {
                    bullets[index].count = -170;
                    bullets[index].counter[0] = 6;
                }
            }
        }
    }
    else if (bullets[index].counter[0] == 6)
    {
        if (bullets[index].count == -50)
        {
            createEffect(10,GetColor(0,0,0),bullets[index].x,bullets[index].y);
            createEffect(10,GetColor(0,0,0),30.0,428.0);
            createEffect(10,GetColor(0,0,0),354.0,428.0);
            createEffect(10,GetColor(0,0,0),192.0,428.0);
        }
        if (bullets[index].count >= 0 && bullets[index].count%8 == 0)
        {
            int bulletIndex;
            double angle = 3.1415926535898/2.0;
            for (int i=0; i<=35; i++)
            {
                bulletIndex = allocateProjectile(34,0,0,0,0,0,255,0,41);
                if (bulletIndex != -1)
                {
                    bullets[bulletIndex].value[0] = bullets[index].x;
                    bullets[bulletIndex].value[1] = bullets[index].y;
                    bullets[bulletIndex].value[2] = angle;
                    bullets[bulletIndex].value[3] = 400.0;
                    bullets[bulletIndex].value[4] = 0.0;
                    bullets[bulletIndex].value[5] = 2.1;
                    bullets[bulletIndex].x = bullets[bulletIndex].value[0]+cos(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                    bullets[bulletIndex].y = bullets[bulletIndex].value[1]+sin(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                    bullets[bulletIndex].update = 222;
                    bullets[bulletIndex].counter[9] = 0;
                }
                angle += 3.1415926535898/18.0;
            }
        }
    }
}

void moveAccelerating(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX * bullets[index].speed;
    bullets[index].y = bullets[index].y + bullets[index].moveY * bullets[index].speed;
    bullets[index].speed = bullets[index].speed + 0.03;
    if (bullets[index].y > 468.0 || bullets[index].x < -20.0 ||
        bullets[index].x > 404.0 || bullets[index].y < -20.0)
        bullets[index].active = 0;
}

void moveTurningPhases(int index)
{
    bullets[index].x = bullets[index].x + cos(bullets[index].value[0]) * bullets[index].speed;
    bullets[index].y = bullets[index].y + sin(bullets[index].value[0]) * bullets[index].speed;
    if (bullets[index].count <= 19)
        bullets[index].value[0] = bullets[index].value[0] + bullets[index].value[1] * bullets[index].counter[0];
    else if (bullets[index].count <= 49)
    {
        bullets[index].speed = bullets[index].speed * 0.985;
        bullets[index].value[0] = bullets[index].value[0] + bullets[index].counter[0] * 0.05;
    }
    else if (bullets[index].count <= 69)
    {
        bullets[index].speed = bullets[index].speed + bullets[index].value[2];
        bullets[index].value[0] = bullets[index].value[0] + bullets[index].counter[0] * 0.02;
    }
    else
        bullets[index].speed = bullets[index].speed + bullets[index].value[2] * 1.2;
    if (bullets[index].y > 468.0 || bullets[index].x < -20.0 ||
        bullets[index].x > 404.0 || bullets[index].y < -20.0)
        bullets[index].active = 0;
}

void moveContractingOrbit(int index)
{
    bullets[index].x = bullets[index].value[0] + cos(bullets[index].value[2]) * bullets[index].value[3];
    bullets[index].y = bullets[index].value[1] + sin(bullets[index].value[2]) * bullets[index].value[3];
    bullets[index].value[2] = bullets[index].value[2] + bullets[index].value[4];
    bullets[index].value[3] = bullets[index].value[3] - bullets[index].value[5];
    if (bullets[index].value[3] <= 2.0)
        bullets[index].active = 0;
}

void moveExpandingEllipse(int index)
{
    bullets[index].x = bullets[index].value[0] + cos(bullets[index].value[2]) * bullets[index].value[3];
    bullets[index].y = bullets[index].value[1] + sin(bullets[index].value[2]) * bullets[index].value[3] * 0.9;
    bullets[index].value[2] = bullets[index].value[2] + bullets[index].counter[0] * 0.004;
    bullets[index].value[3] = bullets[index].value[3] + 0.7;
    if (bullets[index].value[3] >= 420.0)
        bullets[index].active = 0;
}

void emitColoredEnemyRing(int index)
{
    if (sceneFrame >= 340 && sceneFrame%300 == 40)
    {
        int color = nextSequenceValue(4);
        int r, g, b;
        switch (color)
        {
        case 0: r=255; g=0; b=0; break;
        case 1: r=0; g=0; b=255; break;
        case 2: r=0; g=255; b=0; break;
        case 3: r=0; g=255; b=255; break;
        case 4: r=255; g=127; b=0; break;
        }
        int markerSlot = createEnemyMarker(14,color,100,145,192.0,140.0);
        double rotationAngle = nextSequenceValue(6283.0)*0.001;
        int bulletIndex, summonIndex;
        for (int i=0; i<=129; i++)
        {
            if (i%10 >= 3)
            {
                bulletIndex = allocateProjectile(1,1,r,g,b,2,255,0,41);
                if (bulletIndex != -1)
                {
                    bullets[bulletIndex].value[0] = bullets[index].x;
                    bullets[bulletIndex].value[1] = bullets[index].y;
                    bullets[bulletIndex].value[2] = rotationAngle;
                    bullets[bulletIndex].value[3] = 50.0;
                    bullets[bulletIndex].counter[0] = scratchCounters[3];
                    bullets[bulletIndex].x = bullets[bulletIndex].value[0]+cos(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                    bullets[bulletIndex].y = bullets[bulletIndex].value[1]+sin(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3]*0.9;
                    bullets[bulletIndex].update = 223;
                    bullets[bulletIndex].clearProtection = 1;
                }
            }
            else
            {
                summonIndex = allocateBasicEnemy();
                if (summonIndex != -1)
                {
                    enemies[summonIndex].kind = effects[markerSlot].enemyKind;
                    enemies[summonIndex].maxHealth = effects[markerSlot].enemyHealth;
                    enemies[summonIndex].health = enemies[summonIndex].maxHealth;
                    enemies[summonIndex].update = effects[markerSlot].enemyUpdate;
                    enemies[summonIndex].value[0] = bullets[index].x;
                    enemies[summonIndex].value[1] = bullets[index].y;
                    enemies[summonIndex].value[2] = rotationAngle;
                    enemies[summonIndex].value[3] = 50.0;
                    enemies[summonIndex].counter[0] = scratchCounters[3];
                    enemies[summonIndex].x = enemies[summonIndex].value[0]+cos(enemies[summonIndex].value[2])*enemies[summonIndex].value[3];
                    enemies[summonIndex].y = enemies[summonIndex].value[1]+sin(enemies[summonIndex].value[2])*enemies[summonIndex].value[3]*0.9;
                }
            }
            rotationAngle += 3.1415926535898*2.0/130.0;
        }
        scratchCounters[3] *= -1;
    }
}

void moveAroundPlayer(int index)
{
    double radius = bullets[index].value[4] + sin(bullets[index].value[6]) * 30.0;
    double aim = atan2(player.y + cos(bullets[index].value[3]) * radius - bullets[index].y,
                             player.x + sin(bullets[index].value[3]) * radius - bullets[index].x);
    double speed = 0.5 + sin(bullets[index].value[0]) * 0.23 + sin(bullets[index].value[1]) * 0.18 + bullets[index].value[8];
    bullets[index].x = bullets[index].x + cos(aim) * speed;
    bullets[index].y = bullets[index].y + sin(aim) * speed;
    bullets[index].value[0] = bullets[index].value[0] + bullets[index].value[2];
    bullets[index].value[1] = bullets[index].value[1] + 0.0081;
    bullets[index].value[3] = bullets[index].value[3] + bullets[index].value[5];
    bullets[index].value[6] = bullets[index].value[6] + bullets[index].value[7];
    bullets[index].value[8] = bullets[index].value[8] * 0.98;
    if (bullets[index].count == bullets[index].counter[0])
        bullets[index].active = 0;
}

void moveAndRotate(int index)
{
    bullets[index].x = bullets[index].x + bullets[index].moveX;
    bullets[index].y = bullets[index].y + bullets[index].moveY;
    bullets[index].angle = bullets[index].angle + bullets[index].value[0];
    if (bullets[index].x < -64.0 || bullets[index].x > 448.0 ||
        bullets[index].y < -64.0 || bullets[index].y > 512.0)
        bullets[index].active = 0;
}

void stayStill(int index)
{
}

UpdateHandler updateHandlers[250] = {
    moveUpperLeft,
    moveLowerLeft,
    moveUpperRight,
    moveLowerRight,
    moveScaledUpperLeft,
    moveScaledLowerLeft,
    moveScaledUpperRight,
    moveScaledLowerRight,
    moveRampUpperLeft,
    moveRampLowerLeft,
    moveRampUpperRight,
    moveRampLowerRight,
    moveBrakeChangeColor,
    moveBounceAndSignal,
    moveBounceAndChange,
    moveBriefTurn,
    moveOscillatingAngle,
    moveChangeDirectionAt40,
    moveDownOnly,
    moveAndSpawn,
    moveUntilBottom,
    movePairedOscillation,
    moveHorizontalFromEnemy,
    moveVerticalFromEnemy,
    moveTurningRatePhases,
    stayStillAlternate,
    moveBrakeRampTurn,
    moveRampThenTurn,
    moveDelayedTurn,
    moveTurnAndRelease,
    moveAlternatingTurn,
    moveOrbitWithRadiusChange,
    moveHorizontalWave,
    moveWaveThenFall,
    moveOrbitAndSpawn,
    moveShrinkingOrbit,
    moveTurnThenRelease,
    moveBounceThenBurst,
    moveBounceThenFan,
    moveDampedBounce,
    moveCircleThenDisperse,
    moveAimThenScale,
    moveScaledAndEmitPair,
    moveAndEmitPair,
    moveFallingAndEmitPair,
    moveThenEmit,
    moveAlongPath,
    moveAlongSplitPath,
    moveOrbitsCombined,
    moveSinePair,
    moveBandThenEmit,
    moveHomingPhase,
    moveVerticalBand,
    stayStillThird,
    moveExpandingOrbitalBand,
    moveOscillatingEmitter,
    moveDelayedTriggered,
    moveReflectingTrailEmitter,
    moveRotatingTrail,
    moveApproachAndEmit,
    moveNearPlayerBand,
    moveApproachAndEmitWide,
    moveNearPlayerWideBand,
    moveGradualHoming,
    moveEmitRadialPoints,
    moveTimedReflection,
    moveDampedTurning,
    moveSpiralRelease,
    moveThenTrackPoint,
    moveTrackPoint,
    moveOscillatingTurnWide,
    moveFromTrackedPoint,
    moveContractAndEmit,
    moveAttachedOrbit,
    moveFixedDirection,
    updateBubbleRadius,
    moveTopEmitter,
    moveAlternatingTopEmitter,
    moveFourEdgeEmitter,
    moveWaveDown,
    updateBubbleStatic,
    moveRampAndCull,
    updateBubbleAttached,
    updateBubbleCycleEmit,
    updateBubbleBurst,
    movePeriodicOrbit,
    moveDampedHorizontal,
    updateBubbleTimedShrink,
    updateBubbleRingBurst,
    updateBubbleDoubleBurst,
    moveVerticalAndMark,
    moveOffsetColumn,
    moveExpandingOrbit,
    moveSpiralEmit,
    moveOrbitEmit,
    approachThenBurst,
    moveEaseTransition,
    moveFigureEightEmit,
    moveTowardPlayerEmit,
    approachHorizontalAndColor,
    approachVerticalAndColor,
    expireAtFrame80,
    emitRotatingShot,
    interpolateProjectile,
    moveHorizontalAndCull,
    moveAndConvertAtContact,
    updateBubbleFollowPlayer,
    moveWaveringAngle,
    moveApproachSpeed,
    moveAcrossAndScatter,
    moveFallingScatter,
    moveAcrossAndScatterDense,
    moveTowardPlayerAndClear,
    moveDampedThenFall,
    moveDelayedLinear,
    moveDampedThenAim,
    moveOrbitAndSpawnEnemy,
    moveTwoStageApproach,
    followProjectileOrbit,
    followProjectileSegment,
    moveVerticalFixedAngle,
    moveVerticalIndexedAngle,
    accelerateSpinAndFollowX,
    spinAfterFrame331,
    orbitAfterFrame331,
    spinReverseScaledAfterFrame331,
    spinForwardScaledAfterFrame331,
    followDiagonalOffset,
    moveApproachScaleAndExpire,
    convergeAndScatter,
    moveSharedCenterOrbit,
    interpolateSharedEndpoints,
    moveLimitedBounce,
    moveCompoundOrbit,
    movePeriodicLinear,
    moveDampedAndTurn,
    movePeriodicUpperLeft,
    movePeriodicLowerLeft,
    movePeriodicUpperRight,
    movePeriodicLowerRight,
    approachEdgeAndEmitArcs,
    moveEdgeArc,
    moveRotatedEllipseEmit,
    moveRampThenShake,
    fadeAndScatterOnContact,
    moveRampThenCullTop,
    updateBubbleFastApproach,
    updateBubbleAcceleratingFollow,
    moveBubbleOrbitBurst,
    updateBubbleFollowSlow,
    moveTowardBubbleCenter,
    updateBubbleSharedAcceleration,
    moveWrapRightAndMark,
    moveWrapLeftAndMark,
    positionGridMarker,
    positionPairedGridMarker,
    moveSpecialEnemyRotatingOrbit,
    moveSharedDirectionTimed,
    updateBubbleOrbitRamp,
    moveSpecialEnemyExpandingOrbit,
    oscillateHorizontal,
    moveThenAimFromEnemy,
    moveThenAimTowardEnemy,
    updateBubbleCountdownRadius,
    moveDampedThenDirectionalCull,
    moveSpecialEnemyReverseOrbit,
    updateBubbleApproachOrbit,
    moveAndRestoreCapturedVertical,
    captureAndRelocateProjectiles,
    moveAndRestoreCapturedDirectional,
    updateConcentricTrack,
    updateGridPattern,
    moveEnabledHorizontal,
    moveVerticalAndEnablePair,
    moveEnabledVertical,
    moveVerticalAndEnableParent,
    moveHorizontalOscillationRamp,
    moveWideWavering,
    moveOscillatingScale,
    moveApproachingScaleDirectional,
    moveWideScaleAndSpin,
    moveScaleAndSpinUp,
    moveOrbitAndEmitSegment,
    moveSecondSharedCenterOrbit,
    moveAlongGrowingSegment,
    moveThenReverseTrail,
    moveReturnCurve,
    moveArcAndEmitDelayed,
    moveDelayedOrbitSweep,
    moveSeekingConversionCircle,
    movePolarTurnInterval,
    moveRandomTargetAndEmit,
    moveSharedVertical,
    moveSharedVerticalComposite,
    approachAndAimTrail,
    moveTrailReverse,
    moveSineColumnTimed,
    approachScatterThenDrift,
    moveReflectVertical,
    moveOrbitAndTrailOffset,
    moveNestedOrbitAndTrail,
    moveHorizontalOrbitAndTrail,
    expireAtCounter,
    moveLeftAndMarkSide,
    moveDownAndMarkSide,
    moveRightAndMarkSide,
    moveUpAndMarkSide,
    moveInwardOrbitThenRelease,
    updateBubbleRise,
    moveWaveringWrapAndEmit,
    followRecordedProjectile,
    moveApproachLinearSpeed,
    moveWaveringAndCull,
    moveThroughEnemiesAndStop,
    moveAcrossAndScatterRising,
    moveRisingScatter,
    approachAndEmitFan,
    moveDelayedFanShot,
    moveSlowlyTowardPlayer,
    updateMultiPhaseRingEmitter,
    moveAccelerating,
    moveTurningPhases,
    moveContractingOrbit,
    moveExpandingEllipse,
    emitColoredEnemyRing,
    moveAroundPlayer,
    moveAndRotate,
    stayStill,
};
