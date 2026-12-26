#pragma once
#include "../enemy-lifecycle/abi_fixture.h"
#include "../parameter-selection/selection.h"
#include "../scalar-helpers/scalar.h"
#include "DxLib.h"
#include <math.h>
extern int scratchCounters[40];
extern double scratchValues[40];
#include "../../fixtures/player_abi.h"
extern int sceneFrame;
void createProjectileSpread(int,int,int,int,int,int,int,double,double,int,double,double,double,int,int,int,int);
int allocateProjectile(int,int,int,int,int,int,int,int,int);
int createEffect(int,int,double,double);
#include "../bullet-lifecycle/abi_fixture.h"
void setBulletColor(int,int,int,int);

void enemyBehavior30(int);
void enemyBehavior31(int);
void enemyBehavior32(int);
void enemyBehavior33(int);
void enemyBehavior34(int);
void enemyBehavior35(int);
void enemyBehavior36(int);
void enemyBehavior37(int);
void enemyBehavior38(int);
void enemyBehavior39(int);
void enemyBehavior40(int);
void enemyBehavior41(int);
void enemyBehavior42(int);
void enemyBehavior43(int);
void enemyBehavior44(int);
void enemyBehavior45(int);
void enemyBehavior46(int);
void enemyBehavior47(int);
void enemyBehavior48(int);
void enemyBehavior49(int);
void enemyBehavior50(int);
void enemyBehavior51(int);
void enemyBehavior52(int);
void enemyBehavior53(int);
void enemyBehavior54(int);
void enemyBehavior55(int);
void enemyBehavior56(int);
void enemyBehavior57(int);
void enemyBehavior58(int);
void enemyBehavior59(int);
