#include "../../shared_state.h"
extern double scratchValues[40];
extern int scratchCounters[40];



extern int sceneMultiplier;
void approachValue(double *,double,double);
int selectDifficulty(int,int,int,int,int,int);
void startScreenShake(int strength,int frames);
int allocateBasicEnemy();
void approachEdgeAndEmitArcs(int index);
void moveEdgeArc(int index);
void moveRotatedEllipseEmit(int index);
void moveRampThenShake(int index);
void fadeAndScatterOnContact(int index);
void moveRampThenCullTop(int index);
void updateBubbleFastApproach(int index);
void updateBubbleAcceleratingFollow(int index);
void moveBubbleOrbitBurst(int index);
void updateBubbleFollowSlow(int index);
