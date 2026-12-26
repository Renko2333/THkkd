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
#include "../../pad-config.h"
int CheckStatePadOrKey(unsigned int);
int circlesOverlap(double,double,double,double,double,double);
void checkEnemyDeath(int);

void enemyBehavior90(int);
void enemyBehavior91(int);
void enemyBehavior92(int);
void enemyBehavior93(int);
void enemyBehavior94(int);
void enemyBehavior95(int);
void enemyBehavior96(int);
void enemyBehavior97(int);
void enemyBehavior98(int);
void enemyBehavior99(int);
void enemyBehavior100(int);
void enemyBehavior101(int);
void enemyBehavior102(int);
void enemyBehavior103(int);
void enemyBehavior104(int);
void enemyBehavior105(int);
void enemyBehavior106(int);
void enemyBehavior107(int);
void enemyBehavior108(int);
void enemyBehavior109(int);
void enemyBehavior110(int);
void enemyBehavior111(int);
void enemyBehavior112(int);
void enemyBehavior113(int);
void enemyBehavior114(int);
void enemyBehavior115(int);
void enemyBehavior116(int);
void enemyBehavior117(int);
void enemyBehavior118(int);
void enemyBehavior119(int);
