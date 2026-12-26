extern double scratchValues[40];
extern int scratchCounters[40];


void approachValue(double *value,double target,double divisor);
int selectDifficulty(int,int,int,int,int,int);
void updateBubbleStatic(int index);
void moveRampAndCull(int index);
void updateBubbleAttached(int index);
void updateBubbleCycleEmit(int index);
void updateBubbleBurst(int index);
void movePeriodicOrbit(int index);
void moveDampedHorizontal(int index);
void updateBubbleTimedShrink(int index);
void updateBubbleRingBurst(int index);
void updateBubbleDoubleBurst(int index);
