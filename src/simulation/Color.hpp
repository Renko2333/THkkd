#pragma once
#include <cstdint>

namespace kaikeidou {
constexpr std::uint32_t packedColor(std::uint32_t red, std::uint32_t green, std::uint32_t blue) {
    return 0xff000000u | ((red & 255u) << 16) | ((green & 255u) << 8) | (blue & 255u);
}
}
