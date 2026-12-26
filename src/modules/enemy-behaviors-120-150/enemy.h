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
#include "../../fixtures/player_abi.h"
void checkEnemyDeath(int);


void enemyBehavior120(int);
void enemyBehavior121(int);
void enemyBehavior122(int);
void enemyBehavior123(int);
void enemyBehavior124(int);
void enemyBehavior125(int);
void enemyBehavior126(int);
void enemyBehavior127(int);
void enemyBehavior128(int);
void enemyBehavior129(int);
void enemyBehavior130(int);
void enemyBehavior131(int);
void enemyBehavior132(int);
void enemyBehavior133(int);
void enemyBehavior134(int);
void enemyBehavior135(int);
void enemyBehavior136(int);
void enemyBehavior137(int);
void enemyBehavior138(int);
void enemyBehavior139(int);
void enemyBehavior140(int);
void enemyBehavior141(int);
void enemyBehavior142(int);
void enemyBehavior143(int);
void enemyBehavior144(int);
void enemyBehavior145(int);
void enemyBehavior146(int);
void enemyBehavior147(int);
void enemyBehavior148(int);
void enemyBehavior149(int);
void enemyBehavior150(int);
