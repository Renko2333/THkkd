extern double scratchValues[40];
extern int scratchCounters[40];
 // verified 320-byte zeroed region, fixture array shape hypothesis
 // observed 40-byte stride, RGB first three words, 120 bytes within reset span
void approachValue(double *value,double target,double divisor);
void moveBandThenEmit(int index);
void moveHomingPhase(int index);
void moveVerticalBand(int index);
void stayStillThird(int index);
void moveExpandingOrbitalBand(int index);
void moveOscillatingEmitter(int index);
void moveDelayedTriggered(int index);
void moveReflectingTrailEmitter(int index);
void moveRotatingTrail(int index);
void moveApproachAndEmit(int index);
