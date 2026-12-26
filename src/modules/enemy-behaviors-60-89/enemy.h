#include "../../shared_state.h"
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
extern int soundRequests[100];
extern double backgroundValues[20];

void enemyBehavior60(int);
void enemyBehavior61(int);
void enemyBehavior62(int);
void enemyBehavior63(int);
void enemyBehavior64(int);
void enemyBehavior65(int);
void enemyBehavior66(int);
void enemyBehavior67(int);
void enemyBehavior68(int);
void enemyBehavior69(int);
void enemyBehavior70(int);
void enemyBehavior71(int);
void enemyBehavior72(int);
void enemyBehavior73(int);
void enemyBehavior74(int);
void enemyBehavior75(int);
void enemyBehavior76(int);
void enemyBehavior77(int);
void enemyBehavior78(int);
void enemyBehavior79(int);
void enemyBehavior80(int);
void enemyBehavior81(int);
void enemyBehavior82(int);
void enemyBehavior83(int);
void enemyBehavior84(int);
void enemyBehavior85(int);
void enemyBehavior86(int);
void enemyBehavior87(int);
void enemyBehavior88(int);
void enemyBehavior89(int);
