#pragma once
#include "simulation/Position.hpp"
#include <array>

namespace kaikeidou {
struct TitleStrip {
    std::uint64_t x = 0, y = 0;
    std::uint32_t red = 0, green = 0, blue = 0;
};
struct TitleBubble {
    Position position, velocity;
    std::uint64_t scale = 0;
};
struct TitleLetter {
    std::uint32_t settled = 0;
    Position position;
    std::uint64_t speed = 0, acceleration = 0, angle = 0, rotation = 0;
};
struct TitleAnimation {
    std::array<TitleStrip, 5> strips;
    std::array<TitleBubble, 50> particles;
    std::array<TitleLetter, 5> objects;
};

struct MenuState {
    TitleAnimation title;
    std::uint32_t selection = 0;
};
}
