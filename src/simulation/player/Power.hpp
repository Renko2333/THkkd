#pragma once
#include "simulation/math/BinaryFloat.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/FloorToInt32.hpp"

namespace kaikeidou {
inline std::uint32_t scaledPower(std::uint32_t power, double scale, unsigned precision) {
    using namespace binary_float;
    const auto value = to_binary64(multiply(integer(power), binary64(fp::bits(scale)), precision));
    return floor_to_int32(value);
}
inline std::uint32_t powerLevel(std::uint32_t power, unsigned precision) {
    return scaledPower(power, 0.01, precision);
}
}
