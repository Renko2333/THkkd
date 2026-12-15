#pragma once
#include "core/shared/ThrowGuard.hpp"
#include <cstdint>
#include <stdexcept>

namespace kaikeidou {
constexpr std::int64_t signedWord(std::uint32_t value) {
    return value >> 31 ? std::int64_t(value) - 0x100000000ll : value;
}
inline void checkDivision(std::uint32_t numerator, std::uint32_t denominator) {
    if (!denominator || (numerator == 0x80000000u && denominator == 0xffffffffu))
        THKKD_THROW((std::domain_error("Invalid signed division")));
}
inline std::int64_t signedRemainder(std::uint32_t numerator, std::uint32_t denominator) {
    checkDivision(numerator, denominator);
    return signedWord(numerator) % signedWord(denominator);
}
inline std::uint32_t signedQuotient(std::uint32_t numerator, std::uint32_t denominator) {
    checkDivision(numerator, denominator);
    return static_cast<std::uint32_t>(signedWord(numerator) / signedWord(denominator));
}
}
