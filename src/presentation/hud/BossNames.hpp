#pragma once
#include "simulation/boss/BossId.hpp"
#include <array>
#include <string_view>

namespace kaikeidou {
inline constexpr std::array<std::string_view, unsigned(BossId::Count)> bossNames{
    "Susanomori Konoha", "Uzushima Naruko", "Amazu Miyo",   "Minazuki Tubame",
    "Sindou Kasumi",     "Yaobi Megumi",    "Yaobi Mikoto", "Kanpukugu xxxx"};
constexpr std::string_view bossName(BossId boss) {
    return bossNames[unsigned(boss)];
}
}
