extern int scratchCounters[40];
extern int nextBulletSlot[4];
extern int soundRequests[100];
extern int difficulty, sequenceIndex, sequenceTable[1024];

void setBulletColor(int index, int red, int green, int blue);
int allocateProjectile(int kind, int pool, int red, int green, int blue,
                       int blendMode, int blendParam, int animated, int effect);
double nextSequenceValue(double maximum);
void moveAndSpawn(int index);
