#pragma once

namespace kaikeidou {
struct BattleWorld;
struct BattleActions;
struct AnalogMotion;
void updatePlayer(BattleActions& actions, AnalogMotion* motion);
void updateEnemies(BattleWorld& world, BattleActions& actions);
void updateProjectiles(BattleWorld& world, BattleActions& actions);
void updateBubbles(BattleWorld& world);

namespace stages {
void stepExtra(BattleActions& actions);
void stepOmniverse(BattleActions& actions);
void stepStage1(BattleActions& actions);
void stepStage2(BattleActions& actions);
void stepStage3(BattleActions& actions);
void stepStage4(BattleActions& actions);
void stepStage5(BattleActions& actions);
void stepStage6(BattleActions& actions);
}
}
