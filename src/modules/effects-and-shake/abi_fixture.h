#include "../../shared_state.h"
#ifndef EFFECTS_ABI_FIXTURE_H
#define EFFECTS_ABI_FIXTURE_H
// Isolated verification binding, not an asserted original record declaration.
// Original reset is 5600 bytes, update/allocation bound50 and stride112.
struct Effect {
    int active;
    int frame;
    int color;
    int kind;
    int enemyKind, enemyHealth, enemyUpdate;
    unsigned char unresolved28[68];
    double x, y;
};
extern Effect effects[50];
extern int soundRequests[100];


void updateEffectLifetimes();
int createEffect(int kind, int color, double x, double y);
void updateVisualEffects();
void updateScreenShake();
void startScreenShake(int strength, int frames);
#endif

int createEnemyMarker(int,int,int,int,double,double);
