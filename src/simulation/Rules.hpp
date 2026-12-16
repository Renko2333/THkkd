#pragma once
#include "simulation/math/Random.hpp"
namespace kaikeidou {
inline constexpr auto battlePrecision = RandomPrecision::bits24;
inline constexpr auto battleBits = static_cast<unsigned>(battlePrecision);
struct BattleRules {
    bool matchless;
    bool backgrounds;
};
}
