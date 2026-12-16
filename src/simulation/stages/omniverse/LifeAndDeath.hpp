#pragma once

namespace kaikeidou {
struct BattleActions;
struct BattleWorld;
struct Enemy;
struct Projectile;
struct Position;

namespace stages::omniverse::lifeAndDeath {
void defeat(BattleActions& actions, Enemy& enemy);
const Position& dropPosition(const BattleWorld& world);
void fire(BattleWorld& world, Enemy& enemy);
void emitRing(BattleWorld& world, const Projectile& center);
void moveEmitter(Enemy& enemy);
void moveShard(Projectile& shot);
void moveBurst(BattleWorld& world, Projectile& shot);
}
}
