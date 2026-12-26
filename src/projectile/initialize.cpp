#include "../all_bindings.h"

void initializeProjectileMotion(int index, int movement)
{
    switch (movement)
    {
    case 0:
        if (bullets[index].moveX >= 0.0)
        {
            if (bullets[index].moveY >= 0.0)
                bullets[index].update = 3;
            else
                bullets[index].update = 2;
        }
        else
        {
            if (bullets[index].moveY >= 0.0)
                bullets[index].update = 1;
            else
                bullets[index].update = 0;
        }
        break;
    case 1:
        bullets[index].value[0] = scratchValues[0];
        bullets[index].value[1] = scratchValues[1];
        if (bullets[index].moveX >= 0.0)
        {
            if (bullets[index].moveY >= 0.0)
                bullets[index].update = 7;
            else
                bullets[index].update = 6;
        }
        else
        {
            if (bullets[index].moveY >= 0.0)
                bullets[index].update = 5;
            else
                bullets[index].update = 4;
        }
        break;
    case 2:
        bullets[index].counter[0] = scratchCounters[0];
        bullets[index].counter[1] = scratchCounters[1];
        if (bullets[index].moveX >= 0.0)
        {
            if (bullets[index].moveY >= 0.0)
                bullets[index].update = 11;
            else
                bullets[index].update = 10;
        }
        else
        {
            if (bullets[index].moveY >= 0.0)
                bullets[index].update = 9;
            else
                bullets[index].update = 8;
        }
        break;
    case 15:
        bullets[index].value[0] = scratchValues[0];
        bullets[index].count = scratchCounters[0];
        bullets[index].update = 15;
        break;
    case 16:
        bullets[index].value[0] = scratchValues[0];
        bullets[index].value[1] = bullets[index].angle;
        bullets[index].count = scratchCounters[0];
        bullets[index].update = 16;
        break;
    case 19:
        bullets[index].counter[0] = scratchCounters[0];
        bullets[index].counter[1] = scratchCounters[1];
        bullets[index].counter[3] = scratchCounters[3];
        bullets[index].update = 19;
        bullets[index].clearProtection = 1;
        break;
    case 24:
        bullets[index].value[0] = bullets[index].angle;
        bullets[index].value[1] = 0.0;
        bullets[index].value[2] = 0.14;
        bullets[index].value[3] = selectDifficulty(0.91, 0.915, 0.93, 0.94, 0.0, 0.0);
        bullets[index].count = scratchCounters[0];
        bullets[index].update = 24;
        break;
    case 29:
        bullets[index].value[0] = bullets[index].angle;
        bullets[index].value[1] = 0.0;
        bullets[index].value[2] = 0.05;
        bullets[index].counter[0] = scratchCounters[0];
        bullets[index].count = -scratchCounters[0] * 2;
        bullets[index].update = 29;
        break;
    case 30:
        bullets[index].value[0] = bullets[index].angle;
        bullets[index].value[1] = 0.0;
        bullets[index].value[2] = scratchCounters[2] * 0.03;
        bullets[index].counter[0] = scratchCounters[0];
        bullets[index].count = -scratchCounters[0] * 3;
        bullets[index].update = 30;
        break;
    case 34:
        bullets[index].value[0] = bullets[index].angle;
        bullets[index].value[1] = 0.0;
        bullets[index].update = 34;
        bullets[index].clearProtection = 1;
        break;
    case 36:
        bullets[index].value[0] = bullets[index].angle;
        bullets[index].value[1] = 0.0;
        bullets[index].value[2] = 0.1;
        bullets[index].counter[0] = scratchCounters[1] * 2;
        bullets[index].count = -scratchCounters[1] * 3;
        bullets[index].update = 36;
        break;
    case 50:
        bullets[index].counter[0] = nextSequenceValue(2) * 30 - 30;
        bullets[index].update = 50;
        break;
    case 51:
        bullets[index].update = 51;
        break;
    case 53:
        bullets[index].counter[0] = scratchCounters[3];
        bullets[index].counter[1] = scratchCounters[4];
        if (bullets[index].moveX >= 0.0)
        {
            if (bullets[index].moveY >= 0.0)
                bullets[index].update = 11;
            else
                bullets[index].update = 10;
        }
        else
        {
            if (bullets[index].moveY >= 0.0)
                bullets[index].update = 9;
            else
                bullets[index].update = 8;
        }
        break;
    case 60:
        bullets[index].update = 60;
        break;
    case 62:
        bullets[index].update = 62;
        break;
    case 63:
        bullets[index].value[0] = sceneFrame == 121 ? 0.0 : nextSequenceValue(3141.0) * 0.001;
        bullets[index].update = 63;
        break;
    case 70:
        bullets[index].value[0] = scratchValues[0];
        bullets[index].value[1] = bullets[index].angle;
        bullets[index].count = scratchCounters[0];
        bullets[index].update = 70;
        break;
    case 96:
        bullets[index].counter[0] = scratchCounters[0];
        bullets[index].counter[1] = scratchCounters[1];
        bullets[index].value[0] = 2.0;
        bullets[index].update = 96;
        break;
    case 115:
        bullets[index].update = 115;
        bullets[index].value[0] = 0.0;
        break;
    }
}

