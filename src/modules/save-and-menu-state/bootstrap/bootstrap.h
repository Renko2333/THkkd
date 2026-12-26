#ifndef BOOTSTRAP_CANDIDATE_H
#define BOOTSTRAP_CANDIDATE_H
// Actual collision reads use record stride16; [0] graze, [1] hit.
extern double bulletRadius[40][2];
#include "../../../shared_state.h"
extern int initialValues[6], difficulty;
extern int playerCharacter, playerShot;
extern int sceneMode, practiceMode, currentMusic;
void setBulletRadius(double *radius, double hit);
void initializeMenuAndSaveState();
#endif
