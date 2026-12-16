#pragma once
#include <cstdint>
#include <limits>

namespace kaikeidou::fp {
static_assert(sizeof(double) == 8 && std::numeric_limits<double>::is_iec559);
static_assert(sizeof(float) == 4 && std::numeric_limits<float>::is_iec559);

constexpr std::uint64_t bits(double value) noexcept {
    return __builtin_bit_cast(std::uint64_t, value);
}
constexpr double real(std::uint64_t value) noexcept {
    return __builtin_bit_cast(double, value);
}
constexpr std::uint32_t bits32(float value) noexcept {
    return __builtin_bit_cast(std::uint32_t, value);
}
constexpr float real32(std::uint32_t value) noexcept {
    return __builtin_bit_cast(float, value);
}

inline constexpr auto infinity = bits(std::numeric_limits<double>::infinity());
inline constexpr auto negativeInfinity = bits(-std::numeric_limits<double>::infinity());
inline constexpr std::uint64_t exponentMask = 0x7ff0000000000000ull;
inline constexpr std::uint64_t magnitudeMask = 0x7fffffffffffffffull;
inline constexpr std::uint64_t signMask = 0x8000000000000000ull;
inline constexpr std::uint64_t quietNaNBit = 0x0008000000000000ull;
inline constexpr std::uint64_t fractionMask = 0x000fffffffffffffull;
inline constexpr auto indefinite = negativeInfinity | quietNaNBit;

constexpr std::uint64_t stored(std::uint64_t value) noexcept {
    return (value & magnitudeMask) > infinity ? value | quietNaNBit : value;
}
}
