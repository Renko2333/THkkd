#include "../../shared_state.h"
extern double scratchValues[40];
extern int scratchCounters[40];




extern int sceneMultiplier;
void approachValue(double *,double,double);
int selectDifficulty(int,int,int,int,int,int);
void startScreenShake(int strength,int frames);
int allocateBasicEnemy();
void oscillateHorizontal(int index);
void moveThenAimFromEnemy(int index);
void moveThenAimTowardEnemy(int index);
void updateBubbleCountdownRadius(int index);
void moveDampedThenDirectionalCull(int index);
void moveSpecialEnemyReverseOrbit(int index);
void updateBubbleApproachOrbit(int index);
void moveAndRestoreCapturedVertical(int index);
void captureAndRelocateProjectiles(int index);
void moveAndRestoreCapturedDirectional(int index);
