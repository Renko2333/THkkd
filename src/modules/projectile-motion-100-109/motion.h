#include "../../shared_state.h"
extern double scratchValues[40];
extern int scratchCounters[40];




void approachValue(double *,double,double);
int selectDifficulty(int,int,int,int,int,int);
void startScreenShake(int strength,int frames);
void approachVerticalAndColor(int index);
void expireAtFrame80(int index);
void emitRotatingShot(int index);
void interpolateProjectile(int index);
void moveHorizontalAndCull(int index);
void moveAndConvertAtContact(int index);
void updateBubbleFollowPlayer(int index);
void moveWaveringAngle(int index);
void moveApproachSpeed(int index);
void moveAcrossAndScatter(int index);
