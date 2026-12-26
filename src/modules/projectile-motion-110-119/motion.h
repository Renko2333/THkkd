#include "../../shared_state.h"
extern double scratchValues[40];
extern int scratchCounters[40];



extern int sceneMultiplier;
void approachValue(double *,double,double);
int selectDifficulty(int,int,int,int,int,int);
void startScreenShake(int strength,int frames);
int allocateBasicEnemy();
void moveFallingScatter(int index);
void moveAcrossAndScatterDense(int index);
void moveTowardPlayerAndClear(int index);
void moveDampedThenFall(int index);
void moveDelayedLinear(int index);
void moveDampedThenAim(int index);
void moveOrbitAndSpawnEnemy(int index);
void moveTwoStageApproach(int index);
void followProjectileOrbit(int index);
void followProjectileSegment(int index);
