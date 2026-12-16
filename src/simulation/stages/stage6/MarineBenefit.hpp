#pragma once
#include <cstdint>

namespace kaikeidou {
struct BattleActions;
struct BattleWorld;
struct Enemy;

namespace stages::stage6::marineBenefit {
void prepare(BattleActions& actions);
void attack(BattleActions& actions);
void orbit(BattleActions& actions, Enemy& enemy, std::uint32_t index);
void descend(BattleWorld& world, Enemy& enemy);
void retaliate(BattleWorld& world, const Enemy& enemy);
}
}
