#pragma once
#include "simulation/player/AnalogMotion.hpp"
#include <array>
#include <cstdint>

namespace kaikeidou {
struct DirectInputBuffer {
    std::array<std::uint8_t, 256> keys{};
    std::uint32_t pad_state = 0;
    bool touchEnabled = false;
    AnalogMotion motion;
};
}
