#pragma once

namespace kaikeidou {
struct BattleActions;
struct BattleWorld;
struct Enemy;
struct Projectile;

namespace stages::extra::spaceTime {
void spawnTrio(BattleActions& actions);
void spawnMarkers(BattleWorld& world);
void dropRewards(BattleActions& actions);
void fire(BattleWorld& world, Enemy& enemy);
void defeat(BattleActions& actions, Enemy& enemy);
void moveMarker(BattleActions& actions, Projectile& marker);
void moveFragment(BattleWorld& world, Projectile& fragment);
void moveLink(Projectile& link);
}
}
