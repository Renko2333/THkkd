#include "../../fixtures/player_abi.h"
extern double scratchValues[40];
extern int scratchCounters[40];
#include "allocation.h"

extern int sceneFrame;
void clearProjectile(int index, int command);
void clearAllProjectiles(int command);
void initializeProjectileMotion(int index, int movement);
int nextSequenceValue(int maximum);
double selectDifficulty(double,double,double,double,double,double);
void createProjectileSpread(int kind, int pool, int red, int green, int blue,
                            int blendMode, int blendParam, double x, double y,
                            int count, double spacing, double speed, double angle,
                            int useAbsoluteAngle, int movement, int animated, int effect);
