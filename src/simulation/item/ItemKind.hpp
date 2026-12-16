#pragma once
#include <cstdint>
namespace kaikeidou {
enum class ItemKind : std::uint32_t {
    Power,
    LargePower,
    FullPower,
    Point,
    Hydrogen,
    LargeHydrogen,
    Oxygen,
    LargeOxygen,
    Count
};
enum class ItemReward : std::uint32_t { Normal, Bubble, PowerAndBubble, Challenge };
enum class Attraction : std::uint32_t { Drifting, AutoCollect, Nearby };
}
