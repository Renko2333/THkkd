#pragma once
#include "simulation/player/AnalogMotion.hpp"
#include "game/input/Bindings.hpp"
#include <array>
#include <cstdint>

namespace kaikeidou {
struct DirectInputBuffer {
    std::array<std::uint8_t, 256> keys{};
    bool touchEnabled = false;
    AnalogMotion motion;

    void configure(const KeyBindings& keyboard, const KeyBindings& pad) {
        for (unsigned i = 0; i < bindings.size(); ++i)
            bindings[i] = {keyboard[i], 1u << pad[i]};
    }
    bool padDown(Control action, unsigned pad) const { return pad & bindings[unsigned(action)].pad; }
    void sample(unsigned pad, bool replay, bool paused) {
        if (replay) {
            held = read(Control::Pause, pad) | read(Control::Advance, pad);
            return;
        }
        held = read(Control::Retry, paused ? pad : 0);
        for (unsigned i = 0; i < unsigned(Control::Retry); ++i)
            held |= read(Control(i), pad);
    }
    void clear() { held = 0; }
    bool down(Control action) const { return held & controlBit(action); }
    void press(Control action) { held |= controlBit(action); }
    void release(Control action) { held &= ~controlBit(action); }
    void set(Control action, bool pressed) {
        if (pressed)
            press(action);
        else
            release(action);
    }
    unsigned actions() const { return held; }

private:
    struct Binding {
        unsigned key, pad;
    };
    std::array<Binding, unsigned(Control::Count)> bindings{};
    unsigned held = 0;

    unsigned read(Control action, unsigned pad) const {
        const auto& binding = bindings[unsigned(action)];
        return (keys[binding.key] || (pad & binding.pad)) ? controlBit(action) : 0;
    }
};
}
