#include "../../shared_state.h"
#pragma once
#include "../boss-phase/fixture.h"
#include "../../fixtures/bullet_abi.h"
#include "../entity-primitives/entity.h"
#include "../effects-and-shake/abi_fixture.h"
#include "../projectile-creation/creation.h"
#include "../save-and-menu-state/save.h"
#include "../parameter-selection/selection.h"
#include "../scalar-helpers/scalar.h"
#include "../../fixtures/player_abi.h"
extern int playerShot;

extern int scratchCounters[40];
extern double scratchValues[40];
extern int backgroundCounters[10];
void startSceneMovies(int rewind);
void createEnemyDrops(int index);
void checkEnemyDeath(int index);
void damageEnemy(int index,int damage);
