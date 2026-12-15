#pragma once
#include <array>
#include <cstdint>

namespace kaikeidou {
struct EndingState {
    std::uint32_t frame = 0, page = 0, route = 0, picture = 0;
    std::array<std::uint32_t, 4> ink{};
    std::uint32_t fade = 0;
    std::array<std::array<char, 96>, 4> captions{};

    void begin(unsigned character, bool continued) {
        route = character * 2u + continued;
        picture = continued ? 3 : 0;
        fade = 300;
        frame = page = 0;
        for (auto& caption : captions)
            caption[0] = 0;
    }
};
}
