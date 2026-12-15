#pragma once
#include "runtime/replay/Replay.hpp"
#include <algorithm>
#include <cstring>

namespace kaikeidou {
namespace checkpoint {
struct Field { std::uint32_t address, size; };
inline constexpr Field fields[] = {
    {0xa74c08,4}, {0xb3e2e8,4}, {0xa77390,4}, {0xa733c0,4},
    {0xa8cd68,240}, {0xa87fe8,80*248}, {0xa7a234,4}, {0xa8e660,3000*240},
    {0xa8ce60,32*192}, {0xa78fe8,16}, {0xa758b0,6400}, {0xa735c0,5600},
    {0xa7e5f0,32}, {0xa74f70,2240}, {0xa87be0,480}, {0xa79090,4480},
    {0xa72248,3360}, {0xa73058,192}, {0xa7e7fc,4}, {0xa78e30,4},
    {0xa7e658,420}, {0xa79000,80}, {0xa78fd8,4}, {0xa78fe0,8},
    {0xa73400,160}, {0xa75830,40}, {0xa82f8c,4}, {0xa78558,160},
    {0xa87dc0,320}, {0xa7e5ec,1}, {0xa7ea40,440},
    {0xa73550,112}, {0xb3e350,144}, {0xb3e3e0,1200}, {0xa77540,24},
    {0xb43108,4}, {0xa87f48,4}, {0xa87f50,4}, {0xa87f4c,4}
};
inline constexpr std::size_t fieldBytes = [] {
    std::size_t bytes = 0;
    for (auto f : fields) bytes += f.size;
    return bytes;
}();

inline constexpr std::size_t meshRows = 11 * 0x9c;
inline constexpr std::size_t stateBytes = fieldBytes + meshRows * 10;

inline constexpr std::size_t offset(std::uint32_t address) {
    std::size_t base = 0;
    for (auto f : fields) {
        if (address >= f.address && address + 4 <= f.address + f.size) return base + (address - f.address);
        base += f.size;
    }
    return fieldBytes;
}

inline std::uint32_t value(const std::vector<std::uint8_t>& data, std::uint32_t address) {
    std::uint32_t v;
    std::memcpy(&v, data.data() + offset(address), 4);
    return v;
}

template<class Memory>
bool capture(Memory& memory, GameCheckpoint& point) {
    memory.reconcile();
    point.stage = memory.word(0xb3e2ec);
    point.cursor = memory.word(0xb43110);
    point.music = memory.word(0xa78e28);
    point.state.resize(stateBytes);
    auto* dst = point.state.data();
    for (auto f : fields) {
        if (!memory.read_into(f.address, dst, f.size)) return false;
        dst += f.size;
    }
    for (unsigned i = 0; i < 10; ++i) {
        if (!memory.read_into(0xa82f90 + i * 0x6f0 + 0x3c, dst, meshRows)) return false;
        dst += meshRows;
    }
    return true;
}

template<class Memory>
void restore(Memory& memory, const GameCheckpoint& point) {
    memory.word(0xb3e2ec, point.stage);
    memory.word(0xb43110, point.cursor);
    const auto* src = point.state.data();
    for (auto f : fields) {
        memory.write(f.address, src, f.size);
        src += f.size;
    }
    for (unsigned i = 0; i < 10; ++i) {
        memory.write(0xa82f90 + i * 0x6f0 + 0x3c, src, meshRows);
        src += meshRows;
    }
    memory.reconcile();
}
}
}
