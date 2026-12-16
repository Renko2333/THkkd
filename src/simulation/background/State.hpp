#pragma once
#include <array>
#include <cstdint>

namespace kaikeidou {
struct BackgroundState {
    std::array<std::uint64_t, 13> reals{};
    std::array<std::uint32_t, 4> integers{};
};
}
