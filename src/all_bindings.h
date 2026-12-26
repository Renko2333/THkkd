#pragma once
#include <windows.h>
#include <DxLib.h>
#ifdef small
#undef small // RPC SDK macro conflicts with physical SmallPlayerAttack array name
#endif
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "modules/scalar-helpers/scalar.h"
#include "modules/geometry/geometry.h"
#include "modules/ui-mappings/ui.h"
#include "modules/input-state/input.h"
#include "modules/parameter-selection/selection.h"
#include "modules/pool-primitives/pool.h"
#include "modules/entity-primitives/entity.h"
#include "fixtures/bullet_abi.h"
#include "fixtures/enemy_abi.h"
#include "modules/bullet-lifecycle/lifecycle.h"
#include "modules/projectile-motion-basic/motion.h"
#include "modules/enemy-lifecycle/lifecycle.h"
#include "modules/projectile-motion-polar/motion.h"
#include "modules/projectile-motion-patterns/motion.h"
#include "modules/projectile-motion-next/motion.h"
#include "modules/projectile-allocation/allocation.h"
#include "modules/projectile-creation/creation.h"
#include "modules/effects-and-shake/abi_fixture.h"
#include "modules/graphics-wrappers/graphics.h"
#include "modules/effects-renderer/render.h"
#include "modules/save-and-menu-state/save.h"
#include "modules/save-and-menu-state/bootstrap/bootstrap.h"
#include "modules/boss-phase/fixture.h"
#include "modules/actor-renderer/actor.h"
#include "modules/projectile-motion-33-41/motion.h"
#include "modules/projectile-motion-42-49/motion.h"
#include "modules/audio-control/audio.h"
#include "modules/projectile-motion-50-59/motion.h"
#include "modules/projectile-motion-60-69/motion.h"
#include "modules/frame-input/frame.h"
#include "modules/menu-interaction/menu.h"
#include "modules/stage-transition/fixture.h"
#include "modules/enemy-renderer/render.h"
#include "modules/special-menu/special.h"
#include "modules/character-rank-menu/character.h"
#include "modules/title-rank-menu/title.h"
#include "modules/dialogue/dialogue.h"
#include "modules/resource-loading/resources.h"
#include "modules/ending/ending.h"
#include "modules/scene-loader/mesh.h"
#include "modules/player-life/fixture.h"
#include "modules/scene-background/scenery.h"
#include "modules/rendering-dispatch/dispatch.h"
#include "modules/boss-cycle/cycle.h"
#include "modules/stage-zero/stage.h"
#include "modules/stage-one/stage.h"
#include "modules/stage-two/stage.h"
#include "modules/stage-three/stage.h"
#include "modules/stage-four/stage.h"
#include "modules/stage-five/stage.h"
#include "modules/stage-six/stage.h"
#include "modules/stage-five/final-work/final-fixture.h"
#include "modules/stage-seven/stage.h"
#include "modules/enemy-behaviors-30-59/enemy.h"
#include "modules/enemy-behaviors-60-89/enemy.h"
#include "modules/enemy-behaviors-90-119/enemy.h"
#include "modules/enemy-behaviors-120-150/enemy.h"
#include "modules/enemy-behaviors-00-29/enemy.h"
#include "modules/player-hit-graze/player-hit.h"
#include "modules/actor-renderer/hud/hud.h"
#include "modules/bullet-rendering/render.h"
#include "modules/stage-banner-renderer/banner.h"
#include "modules/boss-hud-renderer/hud.h"
#include "modules/rendering-overlays/overlay.h"
#include "modules/projectile-motion-100-109/motion.h"
#include "modules/projectile-motion-110-119/motion.h"
#include "modules/projectile-motion-120-129/motion.h"
#include "modules/projectile-motion-140-149/motion.h"
#include "modules/projectile-motion-150-159/motion.h"
#include "modules/projectile-motion-160-169/motion.h"
#include "modules/projectile-motion-70-79/motion.h"
#include "modules/projectile-motion-80-89/motion.h"
#include "modules/projectile-motion-90-99/motion.h"

void updateRising();
void updateDrifting();
void updateAngled();
void updateVertical32();
void updateVertical40();
void updateVertical56();
void updateSmallVertical();
int findRisingSlot();
int findDriftingSlot();
int findAngledSlot();
int findVertical32Slot();
int findVertical40Slot();
int findVertical56Slot();
int findSmallSlot();
void updateWhiteFlash();
void updateStageTitle();
void startStageTitle();
void awardStageClearBonus();
void setMovementScale(double scale);
double degreesToRadians(double angle);
double radiansToDegrees(double angle);
double nextSequenceValue(double maximum);
int nextSequenceValue(int maximum);
int selectCharacter(int a, int b, int c);
double selectCharacter(double a, double b, double c);
int selectDifficulty(int a, int b, int c, int d, int e, int f);
double selectDifficulty(double a, double b, double c, double d, double e, double f);
void approachValue(double *value, double target, double divisor);
void drawFanworkNotice(int x, int y);
void drawProjectWebsite(int x, int y);
const char *bossName(int index);
const char *stageName(int index);
int keyAssignment(int index);
const char *keyName(int index);
const char *themeDescription(int index);
const char *musicTitle(int index);
void setEffectVolume(int percent);
void setMusicVolume(int percent);
void loadSaveData();
void saveSpellRecords();
void saveSettingsAndScores();
void openOptions();
void openKeyConfig();
void openMusicRoom();
void openOmniverseStart();
void openExtraStart();
const char *characterDescription(int character,int category,int line);
double characterScale(int character,double scale);
void setPortraitTarget(int character,double x,double y,double scale,double alpha);
void drawPortraits(int a,int b,int c);
void updatePortraits();
void openCharacterSelect();
void openRankSelect();
void drawTitleLetters();
int omniverseUnlocked();
int extraUnlocked(int character,int shot);
void drawMenuTitle(const char *hint, const char *title);
void updateMenuParticles();
void drawMenuBackground();
void updateCharacterSelect();
void drawCharacterSelectScene();
const char *titleMenuLabel(int index);
int updateTitleMenu();
int drawTitleScene();
void initializeTitle();
void returnToTitle();
void updateOptions();
void drawOptionsScene();
void updateKeyConfig();
void drawKeyConfigScene();
void updateMusicRoom();
void drawMusicRoomScene();
void updateOmniverseStart();
void drawOmniverseStartScene();
void updateExtraStart();
void drawExtraStartScene();
void updateRankSelect();
void drawRankSelectScene();
void initializeProjectileMotion(int index, int movement);
void stayStill(int index);
void moveAndRotate(int index);
void moveExpandingEllipse(int index);
void moveContractingOrbit(int index);
void moveTurningPhases(int index);
void moveAccelerating(int index);
void updateBubbleApproachOrbit(int index);
void updateBubbleCountdownRadius(int index);
void updateBubbleOrbitRamp(int index);
void updateBubbleFastApproach(int index);
void accelerateSpinAndFollowX(int index);
void moveTwoStageApproach(int index);
void moveApproachSpeed(int index);
void moveEaseTransition(int index);
void moveExpandingOrbit(int index);
void moveOffsetColumn(int index);
void moveVerticalAndMark(int index);
void updateBubbleTimedShrink(int index);
void moveDampedHorizontal(int index);
void movePeriodicOrbit(int index);
void updateBubbleAttached(int index);
void moveRampAndCull(int index);
void updateBubbleStatic(int index);
void moveWaveDown(int index);
void moveFixedDirection(int index);
void moveAttachedOrbit(int index);
void moveFromTrackedPoint(int index);
void moveOscillatingTurnWide(int index);
void moveDampedTurning(int index);
void moveTimedReflection(int index);
void moveGradualHoming(int index);
void moveNearPlayerWideBand(int index);
void moveNearPlayerBand(int index);
void moveDelayedTriggered(int index);
void moveExpandingOrbitalBand(int index);
void stayStillThird(int index);
void moveVerticalBand(int index);
void moveSinePair(int index);
void moveOrbitsCombined(int index);
void moveAlongSplitPath(int index);
void moveAlongPath(int index);
void moveAimThenScale(int index);
void moveDampedBounce(int index);
void moveTurnThenRelease(int index);
void moveHorizontalWave(int index);
void moveOrbitWithRadiusChange(int index);
void moveAlternatingTurn(int index);
void moveTurnAndRelease(int index);
void moveDelayedTurn(int index);
void moveRampThenTurn(int index);
void moveBrakeRampTurn(int index);
void stayStillAlternate(int index);
void moveTurningRatePhases(int index);
void movePairedOscillation(int index);
void moveUntilBottom(int index);
void moveDownOnly(int index);
void moveOscillatingAngle(int index);
void moveBriefTurn(int index);
void moveRampLowerRight(int index);
void moveRampUpperRight(int index);
void moveRampLowerLeft(int index);
void moveRampUpperLeft(int index);
void moveScaledLowerRight(int index);
void moveScaledUpperRight(int index);
void moveScaledLowerLeft(int index);
void moveScaledUpperLeft(int index);
void moveLowerRight(int index);
void moveUpperRight(int index);
void moveLowerLeft(int index);
void moveUpperLeft(int index);
void moveApproachScaleAndExpire(int index);
void approachVerticalAndColor(int index);
void approachHorizontalAndColor(int index);
void moveTrackPoint(int index);
void moveThenTrackPoint(int index);
void moveHomingPhase(int index);
void moveWaveThenFall(int index);
void moveChangeDirectionAt40(int index);
void moveBounceAndChange(int index);
void moveBounceAndSignal(int index);
void moveBrakeChangeColor(int index);
void moveReflectingTrailEmitter(int index);
void moveOscillatingEmitter(int index);
void moveAndSpawn(int index);
void updateProjectiles();
void setBulletColor(int index, int red, int green, int blue);
int markBubblesContainingPlayer();
void clearProjectile(int index, int command);
int bulletInsidePlayfield(int index);
int allocateProjectile(int kind, int pool, int red, int green, int blue,                        int blendMode, int blendParam, int animated, int effect);
void clearAllProjectiles(int command);
void createProjectileSpread(int kind, int pool, int red, int green, int blue,                             int blendMode, int blendParam, double x, double y,                             int count, double spacing, double speed, double angle,                             int useAbsoluteAngle, int movement, int animated, int effect);
void pauseSceneMovies();
void startSceneMovies(int rewind);
void updateBossEffects();
void loadSceneGraphics(int scene);
void updateScenery();
void drawBossBackground7Sub7();
void drawBossBackground6Variant();
void drawBossBackground7Sub6();
void drawBossBackground5Default();
void drawStageBackground3();
void drawBossBackground7Sub3();
void drawBossBackground2Default();
void drawBossBackground2Variant();
void drawStageBackground2();
void drawStageBackground1();
void drawStageBackground0();
void drawBackgroundOverlay();
void drawBossBackground6Default();
void drawBossBackground6Phase17();
void drawBossBackground5Later();
void drawBossBackground5First();
void drawBossBackground4();
void drawBossBackground3();
void drawBossBackground1();
void drawBossBackground0();
void drawStageBackground6();
void drawStageBackground5();
void drawStageBackground4();
void drawScenery();
void drawWhiteFlash();
void setScaledDrawBright(double r, double g, double b);
void drawRightText(double x, double y, const char *text, int color, int font);
void drawCenterFormat(double x, double y, int color, const char *text);
void drawCenterText(double x, double y, const char *text, int color, int font);
void drawFieldGraph(int x, int y, int graph, int trans);
void drawModiGraphDouble(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4, int graph, int trans);
void drawRotaGraphDouble(double x, double y, double scale, double angle, int graph, int trans, int turn);
int decimalDigit(int number, int place);
void drawFieldModiGraph(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4, int graph, int trans);
void drawFieldRotaGraph(double x, double y, double scale, double angle, int graph, int trans, int turn);
void drawEffectsLate();
void drawEffectsEarly();
void drawHud();
void drawStageBanners();
void drawBossHud();
void drawDisappearingBullet(int i);
void drawAppearingBullet(int i);
void drawLiveBullet(int i);
void drawPlayerAttacks();
void drawPlayerSprite();
void drawEnemies();
void drawItems();
void drawFieldFrame();
void updateBossPhaseTimer();
void drawBullets();
void drawScene();
void enemyBehavior145(int n);
void enemyBehavior140(int n);
void enemyBehavior135(int n);
void enemyBehavior131(int n);
void enemyBehavior130(int n);
void enemyBehavior129(int n);
void enemyBehavior111(int i);
void enemyBehavior98(int i);
void enemyBehavior92(int i);
void enemyBehavior91(int i);
void enemyBehavior90(int i);
void enemyBehavior78(int index);
void enemyBehavior77(int index);
void enemyBehavior73(int index);
void enemyBehavior55(int index);
void enemyBehavior22(int index);
void enemyBehavior17(int index);
void enemyBehavior14(int index);
void enemyBehavior05(int index);
void enemyBehavior00(int);
void enemyBehavior142(int n);
void enemyBehavior141(int n);
void enemyBehavior137(int n);
void enemyBehavior134(int n);
void enemyBehavior128(int n);
void enemyBehavior125(int n);
void enemyBehavior119(int i);
void enemyBehavior114(int i);
void enemyBehavior113(int i);
void enemyBehavior110(int i);
void enemyBehavior109(int i);
void enemyBehavior108(int i);
void enemyBehavior107(int i);
void enemyBehavior106(int i);
void enemyBehavior105(int i);
void enemyBehavior104(int i);
void enemyBehavior99(int i);
void enemyBehavior95(int i);
void enemyBehavior94(int i);
void enemyBehavior93(int i);
void enemyBehavior86(int index);
void enemyBehavior83(int index);
void enemyBehavior82(int index);
void enemyBehavior80(int index);
void enemyBehavior76(int index);
void enemyBehavior75(int index);
void enemyBehavior74(int index);
void enemyBehavior68(int index);
void enemyBehavior58(int index);
void enemyBehavior57(int index);
void enemyBehavior56(int index);
void enemyBehavior52(int index);
void enemyBehavior51(int index);
void enemyBehavior41(int index);
void enemyBehavior39(int index);
void enemyBehavior35(int index);
void enemyBehavior34(int index);
void enemyBehavior33(int index);
void enemyBehavior16(int index);
void enemyBehavior15(int index);
void enemyBehavior150(int n);
void enemyBehavior149(int n);
void enemyBehavior148(int n);
void enemyBehavior147(int n);
void enemyBehavior146(int n);
void enemyBehavior144(int n);
void enemyBehavior143(int n);
void enemyBehavior139(int n);
void enemyBehavior138(int n);
void enemyBehavior133(int n);
void enemyBehavior132(int n);
void enemyBehavior127(int n);
void enemyBehavior126(int n);
void enemyBehavior124(int n);
void enemyBehavior123(int n);
void enemyBehavior122(int n);
void enemyBehavior121(int n);
void enemyBehavior120(int n);
void enemyBehavior115(int i);
void enemyBehavior112(int i);
void enemyBehavior103(int i);
void enemyBehavior102(int i);
void enemyBehavior101(int i);
void enemyBehavior100(int i);
void enemyBehavior97(int i);
void enemyBehavior96(int i);
void enemyBehavior89(int index);
void enemyBehavior88(int index);
void enemyBehavior87(int index);
void enemyBehavior85(int index);
void enemyBehavior84(int index);
void enemyBehavior81(int index);
void enemyBehavior79(int index);
void enemyBehavior72(int index);
void enemyBehavior71(int index);
void enemyBehavior70(int index);
void enemyBehavior69(int index);
void enemyBehavior67(int index);
void enemyBehavior66(int index);
void enemyBehavior65(int index);
void enemyBehavior64(int index);
void enemyBehavior63(int index);
void enemyBehavior62(int index);
void enemyBehavior61(int index);
void enemyBehavior60(int index);
void enemyBehavior59(int index);
void enemyBehavior54(int index);
void enemyBehavior53(int index);
void enemyBehavior50(int index);
void enemyBehavior49(int index);
void enemyBehavior48(int index);
void enemyBehavior47(int index);
void enemyBehavior46(int index);
void enemyBehavior45(int index);
void enemyBehavior44(int index);
void enemyBehavior43(int index);
void enemyBehavior42(int index);
void enemyBehavior40(int index);
void enemyBehavior38(int index);
void enemyBehavior37(int index);
void enemyBehavior36(int index);
void enemyBehavior32(int index);
void enemyBehavior31(int index);
void enemyBehavior30(int index);
void enemyBehavior29(int index);
void enemyBehavior28(int index);
void enemyBehavior27(int index);
void enemyBehavior26(int index);
void enemyBehavior25(int index);
void enemyBehavior24(int index);
void enemyBehavior23(int index);
void enemyBehavior21(int index);
void enemyBehavior20(int index);
void enemyBehavior19(int index);
void enemyBehavior18(int index);
void enemyBehavior13(int index);
void enemyBehavior12(int index);
void enemyBehavior11(int index);
void enemyBehavior10(int index);
void enemyBehavior09(int index);
void enemyBehavior08(int index);
void enemyBehavior07(int index);
void enemyBehavior06(int index);
void enemyBehavior04(int index);
void enemyBehavior03(int index);
void enemyBehavior02(int index);
void enemyBehavior01(int index);
void enemyBehavior136(int n);
void enemyBehavior118(int i);
void enemyBehavior117(int i);
void enemyBehavior116(int i);
void beginBossPhase(int spell,int duration,int hp,int record);
void beginBossIntro();
int allocateSpecialEnemy(int kind);
int allocateBasicEnemy();
int enemyInsidePlayfield(int index);
void removeBoss(int mode);
int countEnemiesInsidePlayfield();
void finishBossPhase(int outcome);
void initializeDialogue(int event);
void drawSpecialSceneVisuals();
void playMusic(int index, int fromStart);
void stopMusic();
void playRequestedEffects();
void clearSoundRequests();
int prepareFrame();
void initializeSequenceTable();
void loadResources(int loadSound);
int CheckStatePadOrKey(unsigned int key);
void mergeInputTime(int *current, int value);
int checkKeyboardTime(unsigned char key);
int updateKeyboardTime();
void updatePadOrKeyTime();
void setBulletRadius(double *radius, double hit);
void initializeMenuAndSaveState();
double pointWithinRadius(Point a, Point b, double radius);
double pointSegmentDistance(double x, double y, double x1, double y1, double x2, double y2);
double crossProduct(Point *a, Point *b);
double dotProduct(Point *a, Point *b);
void subtractPoints(Point *result, Point *a, Point *b);
void setOptionParameters(Option *option, double rate, double secondRate, double distance, double secondDistance);
int findItemSlot();
int circlesOverlap(double x1, double y1, double x2, double y2, double radius1, double radius2);
int enemyCollisionExtent(int category);
void initializeOptions(int first, int count);
void processPlayerHits();
void scatterPlayerPowerItems();
void createEnemyDrops(int index);
void checkEnemyDeath(int index);
void damageEnemy(int index,int damage);
void drawFPS(int x, int y);
void waitFrame();
void updateEffectLifetimes();
int createEffect(int kind, int color, double x, double y);
void updateVisualEffects();
void updateScreenShake();
void startScreenShake(int strength, int frames);
void drawBombCaption();
void drawBombEffect();
void setFieldViewport(double offsetX,double offsetY);
void swapBackgroundSlices(BackgroundSlice *a, BackgroundSlice *b);
void updateBackgroundPanels();
void addBackgroundPanel(int graph,int textureSize,int left,int top,int right,int bottom,float halfWidth,float halfHeight,int mode,float front,float frontLimit,float backLimit,float back,float x,float y,int slices);
void sortBackgroundSlices();
void drawBackgroundPanels();
void movePlayer();
void updatePlayerLife();
int createEnemyMarker(int kind,int colorIndex,int health,int update,double x,double y);
void stageFiveFinalEncounter();
void drawEndingStory();
void drawStaffRoll();
void stageSixLaterWaves();
void stageFiveMiddleEncounter();
void stageFiveOpening();
void stageFourFinalEncounter();
void stageFourLaterWaves();
void stageFourMiddleEncounter();
void stageFourOpening();
void stageThreeLaterWaves();
void stageThreeMiddleEncounter();
void stageThreeOpening();
void stageTwoLaterWaves();
void stageTwoMiddleEncounter();
void stageTwoOpening();
void stageOneFinalEncounter();
void stageOneLaterWaves();
void stageOneMiddleEncounter();
void stageOneOpening();
void stageZeroLaterWaves();
void stageZeroMiddleEncounter();
void stageZeroOpening();
void updateSpecialChallenge();
void stageSixMiddleEncounter();
void stageSixOpening();
void stageThreeFinalEncounter();
void stageTwoFinalEncounter();
void stageZeroFinalEncounter();
void updateHomingShots();
void updateOptionPositions();
void fireRisingShots();
void fireDriftingShots();
void fireAngledShots();
void fireVertical32Shots();
void fireVertical40Shots();
void fireVertical56Shots();
void fireSmallShots();
void updatePlayerShots();
void fireHomingShots();
void firePlayerShots();
void updatePlayerAttacks();
void turnAdjacentBoardCells(int x, int y);
void updateSpecialStageScript();
void updateItems();
int pauseGate();
void moveAroundPlayer(int index);
void moveSlowlyTowardPlayer(int index);
void moveDelayedFanShot(int index);
void moveRisingScatter(int index);
void moveWaveringAndCull(int index);
void moveApproachLinearSpeed(int index);
void followRecordedProjectile(int index);
void updateBubbleRise(int index);
void moveUpAndMarkSide(int index);
void moveRightAndMarkSide(int index);
void moveDownAndMarkSide(int index);
void moveLeftAndMarkSide(int index);
void moveReflectVertical(int index);
void moveSineColumnTimed(int index);
void moveSharedVerticalComposite(int index);
void moveSharedVertical(int index);
void movePolarTurnInterval(int index);
void moveSeekingConversionCircle(int index);
void moveReturnCurve(int index);
void moveAlongGrowingSegment(int index);
void moveSecondSharedCenterOrbit(int index);
void moveScaleAndSpinUp(int index);
void moveWideScaleAndSpin(int index);
void moveApproachingScaleDirectional(int index);
void moveOscillatingScale(int index);
void moveWideWavering(int index);
void moveHorizontalOscillationRamp(int index);
void moveVerticalAndEnableParent(int index);
void moveEnabledVertical(int index);
void moveVerticalAndEnablePair(int index);
void moveEnabledHorizontal(int index);
void moveAndRestoreCapturedDirectional(int index);
void captureAndRelocateProjectiles(int index);
void moveAndRestoreCapturedVertical(int index);
void moveSpecialEnemyReverseOrbit(int index);
void moveDampedThenDirectionalCull(int index);
void moveThenAimTowardEnemy(int index);
void moveThenAimFromEnemy(int index);
void oscillateHorizontal(int index);
void moveSpecialEnemyExpandingOrbit(int index);
void moveSharedDirectionTimed(int index);
void moveSpecialEnemyRotatingOrbit(int index);
void positionPairedGridMarker(int index);
void positionGridMarker(int index);
void moveWrapLeftAndMark(int index);
void moveWrapRightAndMark(int index);
void updateBubbleSharedAcceleration(int index);
void moveTowardBubbleCenter(int index);
void updateBubbleFollowSlow(int index);
void updateBubbleAcceleratingFollow(int index);
void moveRampThenCullTop(int index);
void moveEdgeArc(int index);
void movePeriodicLowerRight(int index);
void movePeriodicUpperRight(int index);
void movePeriodicLowerLeft(int index);
void movePeriodicUpperLeft(int index);
void movePeriodicLinear(int index);
void moveCompoundOrbit(int index);
void moveLimitedBounce(int index);
void interpolateSharedEndpoints(int index);
void moveSharedCenterOrbit(int index);
void followDiagonalOffset(int index);
void spinForwardScaledAfterFrame331(int index);
void spinReverseScaledAfterFrame331(int index);
void orbitAfterFrame331(int index);
void spinAfterFrame331(int index);
void moveVerticalIndexedAngle(int index);
void moveVerticalFixedAngle(int index);
void followProjectileSegment(int index);
void followProjectileOrbit(int index);
void moveDelayedLinear(int index);
void moveDampedThenFall(int index);
void moveFallingScatter(int index);
void moveWaveringAngle(int index);
void updateBubbleFollowPlayer(int index);
void moveHorizontalAndCull(int index);
void interpolateProjectile(int index);
void updateBubbleRadius(int index);
void moveSpiralRelease(int index);
void moveVerticalFromEnemy(int index);
void moveHorizontalFromEnemy(int index);
void moveInwardOrbitThenRelease(int index);
void expireAtCounter(int index);
void moveTrailReverse(int index);
void moveDelayedOrbitSweep(int index);
void updateGridPattern(int index);
void updateConcentricTrack(int unused);
void moveRampThenShake(int index);
void moveDampedAndTurn(int index);
void moveDampedThenAim(int index);
void moveTowardPlayerAndClear(int index);
void expireAtFrame80(int index);
void moveRotatingTrail(int index);
void moveCircleThenDisperse(int index);
void moveShrinkingOrbit(int index);
void emitColoredEnemyRing(int index);
void updateMultiPhaseRingEmitter(int index);
void approachAndEmitFan(int index);
void moveAcrossAndScatterRising(int index);
void moveWaveringWrapAndEmit(int index);
void moveHorizontalOrbitAndTrail(int index);
void moveNestedOrbitAndTrail(int index);
void moveOrbitAndTrailOffset(int index);
void approachScatterThenDrift(int index);
void approachAndAimTrail(int index);
void moveRandomTargetAndEmit(int index);
void moveArcAndEmitDelayed(int index);
void moveOrbitAndEmitSegment(int index);
void fadeAndScatterOnContact(int index);
void approachEdgeAndEmitArcs(int index);
void moveAcrossAndScatterDense(int index);
void moveAcrossAndScatter(int index);
void moveBounceThenFan(int index);
void moveBounceThenBurst(int index);
void moveOrbitAndSpawn(int index);
void moveThroughEnemiesAndStop(int index);
void moveThenReverseTrail(int index);
void moveBubbleOrbitBurst(int index);
void moveRotatedEllipseEmit(int index);
void convergeAndScatter(int index);
void moveOrbitAndSpawnEnemy(int index);
void moveAndConvertAtContact(int index);
void emitRotatingShot(int index);
void moveTowardPlayerEmit(int index);
void moveFigureEightEmit(int index);
void approachThenBurst(int index);
void moveOrbitEmit(int index);
void moveSpiralEmit(int index);
void updateBubbleDoubleBurst(int index);
void updateBubbleRingBurst(int index);
void updateBubbleBurst(int index);
void updateBubbleCycleEmit(int index);
void moveFourEdgeEmitter(int index);
void moveAlternatingTopEmitter(int index);
void moveTopEmitter(int index);
void moveContractAndEmit(int index);
void moveEmitRadialPoints(int index);
void moveApproachAndEmitWide(int index);
void moveApproachAndEmit(int index);
void moveBandThenEmit(int index);
void moveThenEmit(int index);
void moveFallingAndEmitPair(int index);
void moveAndEmitPair(int index);
void moveScaledAndEmitPair(int index);
void updateEnemies();
void applyDisplayConfig();
int WINAPI WinMain(HINSTANCE instance, HINSTANCE previousInstance,                    LPSTR commandLine, int showCommand);
void resetStage(int keepStage);
double directedAngle(Point originPoint, Point firstPoint, Point secondPoint);
int circleIntersectsQuad(Point *corners, Point center, double radius);
int attackOverlapsEnemy(int attack,int enemy,int left,int right,int top,int bottom);
void collectItems();
void checkPlayerAttackHits();
void processCollisions();
void activateBomb();
void updateBomb();
void updateBombState();
void processBombHits();

#include "shared_state.h"
extern int sequenceIndex;
extern int playerCharacter, difficulty;
#include "pad-config.h"
extern int soundEffects[100];
extern int musicHandle;
extern Effect effects[50];
extern int soundRequests[100], nextBulletSlot[4], sceneFrame;
extern int scratchCounters[40];
extern double scratchValues[40];
#include "save-data.h"
#include "shared_state.h"
extern int scene;
extern double musicListX[17];
extern RankTitle rankTitle[6];
extern CharacterPortrait characterPortrait[3];
extern ShotChoice shotChoice[3];
extern double shotPanelAlpha,shotPanelTargetAlpha;
extern int portraitGraphs[3][8], rankGraphs[6], nameFont, descriptionFont, stageFont, alternateSubMode;
extern double bulletRadius[40][2];
extern int initialValues[6], playerShot, practiceMode, currentMusic;
extern int sceneGraphs[8];
extern Option options[4];
extern Player player;
extern VECTOR stageVectors[12];
extern int sceneMultiplier;
extern BombEffect bombEffects[30];
extern int bombDuration[9];
extern int smallAttackGraphs[3],playerGraphs[3][12],itemGraphs[8];
#include "graphics-data.h"
extern int focusGraphs[10];
extern int bulletGraphs[30][4];
extern int bossColorGraphs[2];
extern int endingGraphs[3][5];
extern EndingScene ending;
extern int scoreFont;
extern int decimalFont;
extern int difficultyFont;
extern int timerIntegerFont;
extern int timerFractionFont;
extern int bombNameFont;
extern int historyFont;
extern int storyFont;
extern int pauseFont;
extern int extraFont;
extern MusicBanner musicBanner;
extern int suppressMusicBanner;
extern double backgroundValues[20];
extern int backgroundCounters[10],backgroundPanelCount;
extern BackgroundPanel backgroundPanels[11];
extern float quad[6][4];
extern MenuLight menuLights[5];
extern MenuParticle menuParticles[50];
extern int titleFont,hintFont;
extern TitleLetter titleLetters[5];
extern int titleLetterGraphs[5],titleMenuFont;
extern int whiteFlashActive,whiteFlashFrame,whiteFlashMode,whiteFlashDuration;
extern double whiteFlashAlpha;
extern int fairyGraphs[6][4],bossGraphs[9][16];
extern Item items[100];
extern Bullet bullets[3000];
extern Bubble bubbles[32];
extern Enemy enemies[80];
extern int bossPortraitGraphs[8][5];
extern DialogueState dialogue;
extern int dialogueTitleTimer, dialogueTitleAlpha, dialogueFont, stageNameGraphs[7];
extern int sceneMode,subMode,sceneProgress,enemySerial;
extern ScreenShakeState shakeState;
extern BossPhaseState bossState;
extern StageTitleState stageTitle;
extern int totalFrames;
extern int smallShotX[2];
extern double itemRadiusOffset[8];
extern VECTOR spherePoints[100];
typedef void (*EnemyUpdateHandler)(int);
extern EnemyUpdateHandler enemyUpdateHandlers[170];
