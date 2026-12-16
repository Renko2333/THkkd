#pragma once
#include "simulation/Position.hpp"
#include "simulation/item/ItemKind.hpp"
#include <array>

namespace kaikeidou {
struct Item {
    std::uint32_t active = 0, age = 0;
    ItemKind kind = ItemKind::Power;
    Attraction homing = Attraction::Drifting;
    ItemReward reward = ItemReward::Normal;
    Position position, drift;
    std::uint64_t fallSpeed = 0;

    void launch(std::uint64_t angle, std::uint64_t speed);
};
struct ItemPool {
    std::array<Item, 100> items{};

    Item* spawn(ItemKind kind, ItemReward reward = ItemReward::Normal, unsigned age = 0) {
        for (auto& item : items) {
            if (item.active) continue;
            item.active = 1;
            item.reward = reward;
            item.kind = kind;
            item.age = age;
            item.homing = Attraction::Drifting;
            return &item;
        }
        return nullptr;
    }
};
}
