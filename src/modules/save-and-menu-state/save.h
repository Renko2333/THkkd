#ifndef SAVE_AND_MENU_STATE_H
#define SAVE_AND_MENU_STATE_H

// Names shared with independently reconstructed input/UI modules.
#include "../../pad-config.h"

#include "../../save-data.h"

#include "../../shared_state.h"
extern int scene;
extern double musicListX[17];
extern double extraTitleY, extraTitleScale, extraTitleAlpha;
extern double extraTitleTargetY, extraTitleTargetScale, extraTitleTargetAlpha;
extern double omniverseTitleY, omniverseTitleScale, omniverseTitleAlpha;
extern double omniverseTitleTargetY, omniverseTitleTargetScale, omniverseTitleTargetAlpha;

void setMusicVolume(int percent);
void setEffectVolume(int percent);
void loadSaveData();
void saveSpellRecords();
void saveSettingsAndScores();
void openOptions();
void openKeyConfig();
void openMusicRoom();
void openOmniverseStart();
void openExtraStart();
#endif
