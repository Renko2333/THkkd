#pragma once
#include "simulation/math/FloorToInt32.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/FiniteDivide.hpp"
#include "simulation/ThrowGuard.hpp"
#include <cmath>
#include <stdexcept>

namespace kaikeidou {
struct PreciseMath {
    unsigned precision;
    using Number = binary_float::Number;
    Number constant(double value) const { return binary_float::binary64(crt_sse2::bits(value)); }
    Number load(std::uint64_t value) const { return binary_float::binary64(value); }
    Number integer(std::uint32_t value) const { return binary_float::integer(value); }
    Number add(Number a, Number b) const { return binary_float::add(a, b, precision); }
    Number sub(Number a, Number b) const { return binary_float::subtract(a, b, precision); }
    Number mul(Number a, Number b) const { return binary_float::multiply(a, b, precision); }
    Number div(Number a, Number b) const { return binary_float::divide(a, b, precision); }
    std::uint64_t store(Number value) const { return binary_float::to_binary64(value); }
    bool lessEqual(Number a, Number b) const { return binary_float::compare(a, b) <= 0; }
    std::uint32_t roundedInteger(Number value, bool upward) const {
        const auto stored = crt_sse2::real(store(value));
        const auto rounded = upward ? std::ceil(stored) : std::floor(stored);
        if (rounded < -2147483648. || rounded > 2147483647.)
            THKKD_THROW((std::out_of_range("Rounded integer out of range")));
        return static_cast<std::uint32_t>(static_cast<std::int64_t>(rounded));
    }
    std::uint64_t divideByInteger(Number numerator, std::uint32_t denominator) const {
        if (!denominator)
            return !numerator.mantissa ? 0xfff8000000000000ull
                                       : (numerator.negative ? 0xfff0000000000000ull : 0x7ff0000000000000ull);
        return store(div(numerator, integer(denominator)));
    }
};

inline std::uint64_t easeToward(std::uint64_t current, std::uint64_t target, std::uint64_t divisor,
                                unsigned precision) {
    const PreciseMath m{precision};
    return m.store(m.add(m.div(m.sub(m.load(target), m.load(current)), m.load(divisor)), m.load(current)));
}

inline std::uint64_t magnitudeBits(std::uint64_t bits) {
    return bits & 0x7fffffffffffffffull;
}
inline void easeInPlace(std::uint64_t& value, std::uint64_t target, std::uint64_t divisor, unsigned precision) {
    value = easeToward(value, target, divisor, precision);
}
inline std::uint64_t easeAllowZero(std::uint64_t value, std::uint64_t target, std::uint64_t divisor,
                                   unsigned precision) {
    if (!(divisor & 0x7fffffffffffffffull)) {
        const PreciseMath m{precision};
        const auto delta = m.sub(m.load(target), m.load(value));
        return delta.mantissa ? ((std::uint64_t(delta.negative) ^ (divisor >> 63)) << 63) | 0x7ff0000000000000ull
                              : 0xfff8000000000000ull;
    }
    return easeToward(value, target, divisor, precision);
}
inline std::uint64_t radians(std::uint64_t value, unsigned precision) {
    using namespace binary_float;
    return to_binary64(divide(multiply(binary64(value), binary64(crt_sse2::bits(angle::pi)), precision),
                              binary64(crt_sse2::bits(180.0)), precision));
}
inline std::uint32_t truncateAt53(binary_float::Number n) {
    return binary_float::truncate(binary_float::rounded(n, 0, 53));
}
inline std::uint32_t colorInteger(binary_float::Number value, bool sse = true) {
    if (sse) value = binary_float::rounded(value, 0, 53);
    if (!value.mantissa || value.exponent < 0) return 0;
    if (value.exponent >= 63) return sse ? 0x80000000u : 0u;
    const auto magnitude = value.mantissa >> (63 - value.exponent);
    if (sse && (magnitude > (value.negative ? 0x80000000ull : 0x7fffffffull))) return 0x80000000u;
    const auto low = static_cast<std::uint32_t>(magnitude);
    return value.negative ? 0u - low : low;
}
inline binary_float::Number radiansExtended(std::uint64_t value, unsigned bits) {
    using namespace binary_float;
    return divide(multiply(binary64(value), binary64(crt_sse2::bits(angle::pi)), bits),
                  binary64(crt_sse2::bits(180.0)), bits);
}
inline binary_float::Number degreesExtended(std::uint64_t value, unsigned bits) {
    using namespace binary_float;
    return divide(multiply(binary64(value), integer(180), bits), binary64(crt_sse2::bits(angle::pi)), bits);
}
inline std::uint32_t truncateMagnitude(std::uint64_t x) {
    return binary_float::truncate(binary_float::binary64(x & 0x7fffffffffffffffull));
}
inline std::uint32_t truncateBits(std::uint64_t value) {
    return binary_float::truncate(binary_float::binary64(value));
}
inline std::uint32_t truncateTowardZero(std::uint64_t v) {
    const auto magnitude = floor_to_int32(v & 0x7fffffffffffffffull);
    return v >> 63 ? 0u - magnitude : magnitude;
}
inline std::uint64_t magnitudePreservingNaN(std::uint64_t value) {
    return ((value >> 52) & 2047u) == 2047u && (value & 0xfffffffffffffull) ? value : value & 0x7fffffffffffffffull;
}
}
