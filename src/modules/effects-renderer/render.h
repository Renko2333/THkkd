#include "../../shared_state.h"
#include "../../fixtures/player_abi.h"
#ifndef EFFECTS_RENDERER_CANDIDATE_H
#define EFFECTS_RENDERER_CANDIDATE_H

#include "../effects-and-shake/abi_fixture.h"
#include "../../fixtures/enemy_abi.h"
#include "../../fixtures/bullet_abi.h"


extern int sceneFrame;
extern int sceneGraphs[8];

void drawEffectsLate();
void drawEffectsEarly();

#endif
