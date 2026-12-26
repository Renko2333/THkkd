extern double scratchValues[40];
extern int scratchCounters[40];



extern double backgroundValues[20];
void approachValue(double *value,double target,double divisor);
void moveNearPlayerBand(int index);
void moveApproachAndEmitWide(int index);
void moveNearPlayerWideBand(int index);
void moveGradualHoming(int index);
void moveEmitRadialPoints(int index);
void moveTimedReflection(int index);
void moveDampedTurning(int index);
void moveSpiralRelease(int index);
void moveThenTrackPoint(int index);
void moveTrackPoint(int index);
