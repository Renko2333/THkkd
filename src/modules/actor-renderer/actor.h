#include "../../fixtures/player_abi.h"
#pragma once
#include "../pool-primitives/pool.h"
#include "../entity-primitives/entity.h"
#include "../enemy-lifecycle/abi_fixture.h"
#include "../dialogue/dialogue.h"
// Model of observed physical offsets; unresolved bytes are not source-level fields.


extern int playerCharacter, playerShot;


extern int smallAttackGraphs[3], playerGraphs[3][12], itemGraphs[8];
#include "../../graphics-data.h"
extern int bulletGraphs[30][4];
void drawPlayerAttacks();
void drawPlayerSprite();
void drawItems();
