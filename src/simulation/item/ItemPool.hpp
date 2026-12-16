#pragma once
#include "simulation/Position.hpp"
#include <array>

namespace kaikeidou {
struct Item {
    std::uint32_t active = 0, age = 0, kind = 0, homing = 0, reward = 0;
    Position position, drift;
    std::uint64_t fallSpeed = 0;
};
struct ItemPool {
    std::array<Item, 100> items{};
};
inline std::int32_t find_free_item(const ItemPool& pool) noexcept {
    for (std::size_t index = 0; index < pool.items.size(); ++index)
        if (pool.items[index].active == 0) return static_cast<std::int32_t>(index);
    return -1;
}
}
