#include "../../shared_state.h"
extern double scratchValues[40];
extern int scratchCounters[40];




extern int sceneMultiplier;
void approachValue(double *,double,double);
int selectDifficulty(int,int,int,int,int,int);
void startScreenShake(int strength,int frames);
int allocateBasicEnemy();
void moveTowardBubbleCenter(int index);
void updateBubbleSharedAcceleration(int index);
void moveWrapRightAndMark(int index);
void moveWrapLeftAndMark(int index);
void positionGridMarker(int index);
void positionPairedGridMarker(int index);
void moveSpecialEnemyRotatingOrbit(int index);
void moveSharedDirectionTimed(int index);
void updateBubbleOrbitRamp(int index);
void moveSpecialEnemyExpandingOrbit(int index);
