extern double scratchValues[40];
extern int scratchCounters[40];
extern double backgroundValues[20];

void approachValue(double *value,double target,double divisor);
void moveOscillatingTurnWide(int index);
void moveFromTrackedPoint(int index);
void moveContractAndEmit(int index);
void moveAttachedOrbit(int index);
void moveFixedDirection(int index);
void updateBubbleRadius(int index);
void moveTopEmitter(int index);
void moveAlternatingTopEmitter(int index);
void moveFourEdgeEmitter(int index);
void moveWaveDown(int index);
