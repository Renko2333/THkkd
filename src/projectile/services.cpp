#include "../all_bindings.h"

int bulletInsidePlayfield(int index)
{
    if (0.0 < bullets[index].x && bullets[index].x < 384.0 &&
        0.0 < bullets[index].y && bullets[index].y < 448.0)
        return 1;
    return 0;
}

void clearProjectile(int index, int command)
{
    if (command < 100 && bullets[index].clearProtection != 0)
        return;
    switch (command % 100)
    {
    case 0:
        if (bullets[index].active == 1 || bullets[index].active == 2)
        {
            bullets[index].active = 3;
            bullets[index].lifecycleCount = 0;
            bullets[index].update = 0;
            if (bullets[index].blendMode == 0)
                bullets[index].blendMode = 1;
        }
        break;
    case 1:
        bubbles[index].counter[0] = -1;
        break;
    }
}

int markBubblesContainingPlayer()
{
    int count = 0;
    double dx, dy, distance;
    for (int i = 0; i < 32; i++)
    {
        if (bubbles[i].active == 1)
        {
            dx = player.x - bubbles[i].x;
            dy = player.y - bubbles[i].y;
            distance = sqrt(dx * dx + dy * dy);
            if (distance < bubbles[i].radius)
            {
                bubbles[i].rangeMarker = 1;
                count++;
            }
        }
    }
    return count;
}

void setBulletColor(int index, int red, int green, int blue)
{
    bullets[index].red = red;
    bullets[index].green = green;
    bullets[index].blue = blue;
}

void updateProjectiles()
{
    int i;
    for (i = 0; i < 3000; i++)
    {
        if (bullets[i].active == 1)
        {
            updateHandlers[bullets[i].update](i);
            bullets[i].count++;
        }
        else if (bullets[i].active == 2)
        {
            if (bullets[i].kind == 22)
            {
                bullets[i].lifecycleCount++;
                if (bullets[i].lifecycleCount == 89)
                    bullets[i].active = 1;
            }
            else if (bullets[i].kind == 18 || bullets[i].kind == 26 || bullets[i].kind == 30)
            {
                bullets[i].lifecycleCount++;
                if (bullets[i].lifecycleCount == 29)
                    bullets[i].active = 1;
            }
            else
            {
                bullets[i].lifecycleCount++;
                if (bullets[i].lifecycleCount == 9)
                    bullets[i].active = 1;
            }
        }
        else if (bullets[i].active == 3)
        {
            if (bullets[i].kind == 22)
            {
                bullets[i].lifecycleCount++;
                if (bullets[i].lifecycleCount == 90)
                    bullets[i].active = 0;
            }
            else
            {
                bullets[i].lifecycleCount++;
                if (bullets[i].lifecycleCount == 10)
                    bullets[i].active = 0;
            }
        }
    }
    for (i = 0; i < 32; i++)
    {
        if (bubbles[i].active == 1)
        {
            updateHandlers[bubbles[i].update](i);
            bubbles[i].count++;
        }
    }
}

void clearAllProjectiles(int command)
{
    switch (command % 100)
    {
    case 0:
        for (int i = 0; i < 3000; i++)
        {
            if (bullets[i].active == 1 || bullets[i].active == 2)
                clearProjectile(i, command);
        }
        break;
    case 1:
        for (int i = 0; i < 32; i++)
            clearProjectile(i, command);
        break;
    }
}

int allocateProjectile(int kind, int pool, int red, int green, int blue,
                       int blendMode, int blendParam, int animated, int effect)
{
    int i;
    if (pool >= 1)
    {
        int end = pool * 1000;
        for (i = nextBulletSlot[pool]; i < end; i++)
        {
            if (bullets[i].active == 0)
            {
                bullets[i].active = 1 + (animated != 0);
                bullets[i].count = 0;
                bullets[i].lifecycleCount = 0;
                bullets[i].unknown20 = 0;
                bullets[i].kind = kind;
                bullets[i].blendMode = blendMode;
                bullets[i].blendParam = blendParam;
                bullets[i].clearProtection = 0;
                bullets[i].unknown60 = 0;
                bullets[i].unknown112 = 1.0;
                bullets[i].unknown56 = i;
                nextBulletSlot[pool] = i + 1;
                if (nextBulletSlot[pool] == end)
                    nextBulletSlot[0] = end - 1000;
                setBulletColor(i, red, green, blue);
                soundRequests[effect] = 1;
                return i;
            }
        }
        for (i = end - 1000; i < nextBulletSlot[pool]; i++)
        {
            if (bullets[i].active == 0)
            {
                bullets[i].active = 1 + (animated != 0);
                bullets[i].count = 0;
                bullets[i].lifecycleCount = 0;
                bullets[i].unknown20 = 0;
                bullets[i].kind = kind;
                bullets[i].blendMode = blendMode;
                bullets[i].blendParam = blendParam;
                bullets[i].clearProtection = 0;
                bullets[i].unknown60 = 0;
                bullets[i].unknown112 = 1.0;
                bullets[i].unknown56 = i;
                nextBulletSlot[pool] = i + 1;
                if (nextBulletSlot[pool] == end)
                    nextBulletSlot[0] = end - 1000;
                setBulletColor(i, red, green, blue);
                soundRequests[effect] = 1;
                return i;
            }
        }
    }
    else
    {
        for (i = nextBulletSlot[0]; i < 3000; i++)
        {
            if (bullets[i].active == 0)
            {
                bullets[i].active = 1 + (animated != 0);
                bullets[i].count = 0;
                bullets[i].lifecycleCount = 0;
                bullets[i].unknown20 = 0;
                bullets[i].kind = kind;
                bullets[i].blendMode = blendMode;
                bullets[i].blendParam = blendParam;
                bullets[i].clearProtection = 0;
                bullets[i].unknown60 = 0;
                bullets[i].unknown112 = 1.0;
                bullets[i].unknown56 = i;
                nextBulletSlot[0] = i + 1;
                if (nextBulletSlot[0] == 3000)
                    nextBulletSlot[0] = 0;
                setBulletColor(i, red, green, blue);
                soundRequests[effect] = 1;
                return i;
            }
        }
        for (i = 0; i < nextBulletSlot[0]; i++)
        {
            if (bullets[i].active == 0)
            {
                bullets[i].active = 1 + (animated != 0);
                bullets[i].count = 0;
                bullets[i].lifecycleCount = 0;
                bullets[i].unknown20 = 0;
                bullets[i].kind = kind;
                bullets[i].blendMode = blendMode;
                bullets[i].blendParam = blendParam;
                bullets[i].clearProtection = 0;
                bullets[i].unknown60 = 0;
                bullets[i].unknown112 = 1.0;
                bullets[i].unknown56 = i;
                nextBulletSlot[0] = i + 1;
                if (nextBulletSlot[0] == 3000)
                    nextBulletSlot[0] = 0;
                setBulletColor(i, red, green, blue);
                soundRequests[effect] = 1;
                return i;
            }
        }
    }
    return -1;
}

void createProjectileSpread(int kind, int pool, int red, int green, int blue,
                            int blendMode, int blendParam, double x, double y,
                            int count, double spacing, double speed, double angle,
                            int useAbsoluteAngle, int movement, int animated, int effect)
{
    double centerAngle;
    if (useAbsoluteAngle != 0)
        centerAngle = angle;
    else
        centerAngle = atan2(player.y - y, player.x - x) + angle;
    int halfCount = count / 2;
    int i, index;
    double shotAngle;
    if (count % 2 != 0)
    {
        for (i = -halfCount; i <= halfCount; i++)
        {
            index = allocateProjectile(kind, pool, red, green, blue, blendMode, blendParam, animated, effect);
            if (index != -1)
            {
                bullets[index].x = x;
                bullets[index].y = y;
                shotAngle = centerAngle + i * spacing;
                bullets[index].angle = shotAngle;
                bullets[index].speed = speed;
                bullets[index].moveX = cos(shotAngle) * speed;
                bullets[index].moveY = sin(shotAngle) * speed;
                initializeProjectileMotion(index, movement);
            }
        }
    }
    else
    {
        for (i = -halfCount + 1; i <= halfCount; i++)
        {
            index = allocateProjectile(kind, pool, red, green, blue, blendMode, blendParam, animated, effect);
            if (index != -1)
            {
                bullets[index].x = x;
                bullets[index].y = y;
                shotAngle = centerAngle + (i - 0.5) * spacing;
                bullets[index].angle = shotAngle;
                bullets[index].speed = speed;
                bullets[index].moveX = cos(shotAngle) * speed;
                bullets[index].moveY = sin(shotAngle) * speed;
                initializeProjectileMotion(index, movement);
            }
        }
    }
}

