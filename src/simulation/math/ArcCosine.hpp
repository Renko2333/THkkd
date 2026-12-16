#pragma once
#include "simulation/math/ArcTable.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include <cerrno>

namespace kaikeidou::arc {
using crt_sse2::bits;
using crt_sse2::real;
inline constexpr std::uint64_t signBit = 0x8000000000000000ull;
inline constexpr double halfPi = 0x1.921fb54442d18p+0;
inline constexpr double halfPiTail = 0x1.1a62633145c07p-54;
inline constexpr double pi = 0x1.921fb54442d18p+1;
inline constexpr double piTail = 0x1.1a62633145c07p-53;

inline double squareRoot(double value) {
    return real(binary_float::to_binary64(finite_square_root(bits(value), 53)));
}

inline double quotient(double numerator, double denominator) {
    volatile double result = numerator / denominator;
    return result;
}

inline const Reduction& reduction(std::uint64_t magnitude) {
    constexpr auto first = 0x3fb0000000000000ull;
    return reductions[(magnitude - first) >> 46];
}

inline double midpoint(std::uint64_t value) {
    return real((value & 0xffffc00000000000ull) | 0x0000200000000000ull);
}

inline double correction(double delta, double tail) {
    constexpr double cubic = -0x1.5555555555555p-3;
    constexpr double fifth = -0x1.3333333333333p-4;
    constexpr double seventh = -0x1.6db6db6db6db7p-5;
    const double square = delta * delta;
    const double cube = delta * square;
    const double fifthPower = cube * square;
    return (seventh * square + fifth) * fifthPower + (cubic * cube + tail);
}

inline std::uint64_t middle(double value, std::uint64_t sign, std::uint64_t magnitude) {
    const double root = squareRoot(1.0 - value * value);
    const auto& sample = reduction(magnitude);
    const double center = midpoint(bits(value));
    const double numerator = (value + center) * (value - center);
    const double scaled = value * sample.cosine;
    const double cross = root * center;
    const double change = quotient(numerator, scaled + cross);
    const double delta = scaled - cross;
    const double tail = real(bits(sample.residual) ^ sign) - halfPiTail;
    const double high = real(bits(sample.high) ^ sign) - halfPi;
    return bits((correction(delta, -tail) - change) - high);
}

inline std::uint64_t steep(double value, std::uint64_t sign) {
    const double high = real(bits(value) & 0xffffffc000000000ull);
    const double low = value - high;
    const double remainder = 1.0 - high * high;
    const double product = (value + high) * low;
    const double root = squareRoot(remainder - product);
    const auto& sample = reduction(bits(root));
    const double center = midpoint(bits(root) | sign);
    const double scaled = root * sample.cosine;
    const double delta = (high * center - scaled) + low * center;
    const double change = quotient((remainder - center * center) - product, (scaled + scaled) + delta);
    const double tail = (sign ? -piTail : 0.0) + sample.residual;
    const double angle = (sign ? -pi : 0.0) + sample.high;
    const double corrected = correction(delta, tail);
    const double sum = change + angle;
    const double error = change + (angle - sum);
    return bits((corrected + error) + sum) ^ sign;
}

struct Coefficients {
    double low, high;
};

inline Coefficients smallAngleSeries(double square, double fourth) {
    const double low = (0x1.6e8ba2e8ba2e9p-6 * square + 0x1.f1c71c71c71c7p-6) + 0x1.1c4ec4ec4ec4fp-6 * fourth;
    const double high = (0x1.3333333333333p-4 * square + 0x1.5555555555555p-3) + 0x1.6db6db6db6db7p-5 * fourth;
    return {low, high};
}

inline std::uint64_t small(double value) {
    const double square = value * value;
    const double cube = value * square;
    const auto coefficients = smallAngleSeries(square, square * square);
    const double ninth = (cube * cube) * cube;
    const double high = halfPi - value;
    const double error = value - (halfPi - high);
    const double tail = ((halfPiTail - ninth * coefficients.low) - cube * coefficients.high) - error;
    return bits(high + tail);
}

inline std::uint64_t endpoint(std::uint64_t magnitude, std::uint64_t sign) {
    const double square = 0.5 - real(magnitude) * 0.5;
    const double root = squareRoot(square);
    const double fourth = square * square;
    const auto coefficients = smallAngleSeries(square, fourth);
    const double halfWidth = real(bits(root) & 0xfffffffff8000000ull);
    const double low = root - halfWidth;
    const double width = root + root;
    const double error = quotient((square - halfWidth * halfWidth) - low * (width - low), root);
    const double leading = (coefficients.low * (fourth * square)) * square;
    const double trailing = coefficients.high * square;
    const double correction = (leading * width + (sign ? -piTail : 0.0)) + trailing * width;
    return bits((sign ? -pi : 0.0) + ((correction + error) + width)) ^ sign;
}
}

namespace kaikeidou {
inline std::uint64_t arcCosine(std::uint64_t argument) {
    using namespace arc;
    const std::uint64_t sign = argument & signBit;
    const std::uint64_t magnitude = argument & ~signBit;
    if (magnitude < 0x3c30000000000000ull) return bits(halfPi + halfPiTail);
    if (magnitude < 0x3fb0000000000000ull) return small(real(argument));
    if (magnitude < 0x3febb00000000000ull) return middle(real(argument), sign, magnitude);
    if (magnitude < 0x3fefc00000000000ull) return steep(real(argument), sign);
    if (magnitude < 0x3ff0000000000000ull) return endpoint(magnitude, sign);
    if (magnitude == 0x3ff0000000000000ull) return sign ? bits(pi + piTail) : 0;
    errno = EDOM;
    return magnitude > 0x7ff0000000000000ull ? argument | 0x0008000000000000ull : 0xfff8000000000000ull;
}
}
