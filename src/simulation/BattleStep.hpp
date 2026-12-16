#pragma once
#include "simulation/Rules.hpp"

namespace kaikeidou {
struct BattleWorld;
struct BattleEvents;
struct AnalogMotion;
std::uint32_t stepBattle(BattleWorld& world, BattleEvents& events, BattleRules rules,
                         AnalogMotion* motion = nullptr);
}
