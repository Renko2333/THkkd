#pragma once
#include <array>
#include <cstdint>

namespace kaikeidou {
struct StageState {
    std::uint32_t index = 0, part = 0, subphase = 0, frame = 0;
    std::uint32_t difficulty = 0, character = 0, practice = 0, boss_state = 0;
    std::uint32_t hit_flag = 0, scene = 0, scene_phase = 0, scene_selection = 0;
    std::uint8_t flash = 0;
    std::uint64_t playerBubbleRadius = 0;
    std::uint32_t bossHpMultiplier = 0;
    std::array<std::uint32_t, 40> integers{};
    std::array<std::uint64_t, 30> reals{};
};
}
