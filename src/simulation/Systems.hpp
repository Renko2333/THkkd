#pragma once

namespace kaikeidou {
struct BattleWorld;
struct BattleActions;
void updateEnemies(BattleWorld& world, BattleActions& actions);
void updateProjectiles(BattleWorld& world, BattleActions& actions);

namespace stages {
void stepExtra(BattleWorld& world, BattleActions& actions);
void stepOmniverse(BattleWorld& world, BattleActions& actions);
void stepStage1(BattleWorld& world, BattleActions& actions);
void stepStage2(BattleWorld& world, BattleActions& actions);
void stepStage3(BattleWorld& world, BattleActions& actions);
void stepStage4(BattleWorld& world, BattleActions& actions);
void stepStage5(BattleWorld& world, BattleActions& actions);
void stepStage6(BattleWorld& world, BattleActions& actions);
}
}
