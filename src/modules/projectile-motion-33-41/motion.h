#include "../../fixtures/player_abi.h"
extern double scratchValues[40];
extern int scratchCounters[40];


void clearProjectile(int index,int command);
double degreesToRadians(double angle);
void moveWaveThenFall(int index);
void moveOrbitAndSpawn(int index);
void moveShrinkingOrbit(int index);
void moveTurnThenRelease(int index);
void moveBounceThenBurst(int index);
void moveBounceThenFan(int index);
void moveDampedBounce(int index);
void moveCircleThenDisperse(int index);
void moveAimThenScale(int index);
