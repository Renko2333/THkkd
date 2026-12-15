#pragma once
#include <array>
#include <cstdint>

namespace kaikeidou {
struct Float3 {
    std::uint32_t x = 0, y = 0, z = 0;
};
static_assert(sizeof(Float3) == 12);
using OrbitalPoints = std::array<Float3, 12>;
using ExtraPoints = std::array<Float3, 100>;
}
