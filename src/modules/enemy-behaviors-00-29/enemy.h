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

void enemyBehavior00(int);
void enemyBehavior01(int);
void enemyBehavior02(int);
void enemyBehavior03(int);
void enemyBehavior04(int);
void enemyBehavior05(int);
void enemyBehavior06(int);
void enemyBehavior07(int);
void enemyBehavior08(int);
void enemyBehavior09(int);
void enemyBehavior10(int);
void enemyBehavior11(int);
void enemyBehavior12(int);
void enemyBehavior13(int);
void enemyBehavior14(int);
void enemyBehavior15(int);
void enemyBehavior16(int);
void enemyBehavior17(int);
void enemyBehavior18(int);
void enemyBehavior19(int);
void enemyBehavior20(int);
void enemyBehavior21(int);
void enemyBehavior22(int);
void enemyBehavior23(int);
void enemyBehavior24(int);
void enemyBehavior25(int);
void enemyBehavior26(int);
void enemyBehavior27(int);
void enemyBehavior28(int);
void enemyBehavior29(int);
