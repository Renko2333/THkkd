#include "../../shared_state.h"
#pragma once
#include "../audio-control/audio.h"
#include "../../fixtures/player_abi.h" // only MusicBanner physical text draw state, no audio calls

extern int titleFont,scoreFont;
void drawStageBanners();
void approachValue(double *value,double target,double divisor);
