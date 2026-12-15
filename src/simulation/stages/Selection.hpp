#pragma once
#include <array>
#include <cstdint>
namespace kaikeidou {
template <class T> constexpr T selectRank(std::uint32_t rank, const std::array<T, 6>& values) {
    return values[rank];
}
template <class T> constexpr T selectPilot(std::uint32_t character, const std::array<T, 3>& values) {
    return values[character];
}
}
