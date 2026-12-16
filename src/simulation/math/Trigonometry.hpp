#pragma once
#include "simulation/math/GameAtan2.hpp"
#include "simulation/math/CrtSse2Trig.hpp"

namespace kaikeidou::trig {
inline binary_float::Number atan2(std::uint64_t y, std::uint64_t x) {
    return game_atan::finite_atan2(y, x);
}
inline binary_float::Number cosine(std::uint64_t angle) {
    return (angle & 0x7fffffffffffffffull) >= 0x40f6000000000000ull
               ? original_fpu::trigonometric(angle, true)
               : binary_float::binary64(crt_sse2::cosine_bits(angle));
}
inline binary_float::Number sine(std::uint64_t angle) {
    return (angle & 0x7fffffffffffffffull) >= 0x40f6000000000000ull
               ? original_fpu::trigonometric(angle, false)
               : binary_float::binary64(crt_sse2::sine_bits(angle));
}
}
