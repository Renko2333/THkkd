#pragma once
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteDivide.hpp"

namespace kaikeidou {
inline std::uint64_t turnStep(std::uint32_t denominator, unsigned precision) {
    if (!denominator) return 0x7ff0000000000000ull;
    using namespace binary_float;
    return to_binary64(divide(binary64(crt_sse2::bits(angle::twoPi)), integer(denominator), precision));
}
}
