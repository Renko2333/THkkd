#pragma once
#ifndef ENTITY_PRIMITIVES_H
#define ENTITY_PRIMITIVES_H

// All nine fields have independently observed machine accesses. No filler.
// Actual source identifiers are unknown.
struct Item
{
    int active;
    int count;
    int kind;
    int moveState;
    int collectState;
    double x;
    double y;
    double moveX;
    double moveY;
    double fallSpeed;
};

extern Item items[100];

int findItemSlot();
int circlesOverlap(double x1, double y1, double x2, double y2, double radius1, double radius2);
int enemyCollisionExtent(int category);

#endif
