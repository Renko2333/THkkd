#include "../../shared_state.h"
extern double scratchValues[40];
extern int scratchCounters[40];



extern int sceneMultiplier;
void approachValue(double *,double,double);
int selectDifficulty(int,int,int,int,int,int);
void startScreenShake(int strength,int frames);
int allocateBasicEnemy();
void moveVerticalFixedAngle(int index);
void moveVerticalIndexedAngle(int index);
void accelerateSpinAndFollowX(int index);
void spinAfterFrame331(int index);
void orbitAfterFrame331(int index);
void spinReverseScaledAfterFrame331(int index);
void spinForwardScaledAfterFrame331(int index);
void followDiagonalOffset(int index);
void moveApproachScaleAndExpire(int index);
void convergeAndScatter(int index);
