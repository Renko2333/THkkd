#ifndef UI_MAPPINGS_H
#define UI_MAPPINGS_H

#include "../../pad-config.h"
extern int soundEffects[100];
extern int musicHandle;

void drawFanworkNotice(int x, int y);
void drawProjectWebsite(int x, int y);
const char *bossName(int index);
const char *stageName(int index);
int keyAssignment(int index);
const char *keyName(int index);
const char *themeDescription(int index);
const char *musicTitle(int index);
void setEffectVolume(int percent);
void setMusicVolume(int percent);

#endif
