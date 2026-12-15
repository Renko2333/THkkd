#pragma once
#include <cstdint>
#include <vector>

namespace kaikeidou {
inline std::uint32_t read_u32(const std::uint8_t* data) noexcept {
    return std::uint32_t(data[0]) | (std::uint32_t(data[1]) << 8) | (std::uint32_t(data[2]) << 16) |
           (std::uint32_t(data[3]) << 24);
}
inline void put_u32(std::uint8_t* p, std::uint32_t value) noexcept {
    for (unsigned i = 0; i < 4; ++i)
        p[i] = static_cast<std::uint8_t>(value >> (i * 8));
}
inline void append_u32(std::vector<std::uint8_t>& bytes, std::uint32_t value) {
    const auto at = bytes.size();
    bytes.resize(at + 4);
    put_u32(bytes.data() + at, value);
}
}
