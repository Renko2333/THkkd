// 原67C153..67C165：FIDIV有符号整数、FADD原常量，最后一次落binary64。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/FiniteDivide.hpp"
namespace kaikeidou {
inline std::uint64_t stage2_boss_turn_rate(std::uint64_t numerator,std::uint32_t denominator,unsigned precision) {
    using namespace binary_float;
    constexpr auto exponent=fp::infinity;
    constexpr auto fraction=fp::fractionMask;
    if((numerator&exponent)==exponent) {
        if(numerator&fraction)return numerator|fp::quietNaNBit;
        return numerator^(denominator>>31?fp::signMask:0ull);
    }
    if(denominator==0) {
        if((numerator&fp::magnitudeMask)==0)return fp::indefinite;
        return (numerator&fp::signMask)|exponent;
    }
    const auto quotient=divide(binary64(numerator),integer(denominator),precision);
    return to_binary64(add(quotient,binary64(fp::bits(1.0471975511966)),precision));
}
}
