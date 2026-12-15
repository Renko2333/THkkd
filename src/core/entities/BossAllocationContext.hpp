#pragma once
#include <cstdint>

namespace kaikeidou {
struct BossAllocationContext {
    std::uint32_t kind = UINT32_MAX;
    std::uint32_t active = 0, showMarker = 0, opacity = 0;
};
}
