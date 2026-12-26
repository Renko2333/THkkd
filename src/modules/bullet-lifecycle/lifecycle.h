#ifndef BULLET_LIFECYCLE_H
#define BULLET_LIFECYCLE_H
void updateProjectiles();
void setBulletColor(int index, int red, int green, int blue);
int markBubblesContainingPlayer();
void clearProjectile(int index, int command);
int bulletInsidePlayfield(int index);
#endif
