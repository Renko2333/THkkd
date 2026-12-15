#pragma once
#include "core/math/CrtSse2Trig.hpp"
#include "core/math/FiniteDivide.hpp"
#include "core/shared/ThrowGuard.hpp"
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
    Number sub(Number a, Number b) const {
        b.negative = !b.negative;
        return add(a, b);
    }
    Number mul(Number a, Number b) const { return binary_float::multiply(a, b, precision); }
    Number div(Number a, Number b) const { return binary_float::divide(a, b, precision); }
    std::uint64_t store(Number value) const { return binary_float::to_binary64(value); }
    bool lessEqual(Number a, Number b) const {
        const bool negative_a = a.negative && a.mantissa, negative_b = b.negative && b.mantissa;
        if (negative_a != negative_b) return negative_a;
        const auto magnitude = [](Number x, Number y) {
            if (!x.mantissa || !y.mantissa) return x.mantissa ? 1 : (y.mantissa ? -1 : 0);
            if (x.exponent != y.exponent) return x.exponent < y.exponent ? -1 : 1;
            return x.mantissa == y.mantissa ? 0 : (x.mantissa < y.mantissa ? -1 : 1);
        };
        const auto compared = magnitude(a, b);
        return negative_a ? compared >= 0 : compared <= 0;
    }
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
}
