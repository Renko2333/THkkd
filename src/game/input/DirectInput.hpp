#pragma once
#include "simulation/player/AnalogMotion.hpp"
#include "game/input/Bindings.hpp"
#include <array>
#include <cstdint>

namespace kaikeidou {
struct DirectInputBuffer {
    std::array<std::uint8_t, 256> keys{};
    unsigned pad = 0;
    bool touchEnabled = false;
    AnalogMotion motion;

    bool down(Control c) const { return keys[scan(c)] || (pad & padBit(c)); }
    void release(Control c) {
        keys[scan(c)] = 0;
        pad &= ~padBit(c);
    }
    unsigned actions() const {
        unsigned result = 0;
        for (unsigned i = 0; i < unsigned(Control::Retry); ++i)
            result |= unsigned(down(Control(i))) << i;
        return result;
    }
};
}
