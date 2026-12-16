#pragma once
#include <cstdint>
namespace kaikeidou {
struct StageTitle {
    std::uint32_t active = 0, age = 0, opacity = 0;

    void start() {
        active = 1;
        age = 0;
    }
    void advance() {
        if (!active) return;
        if (age < 64) opacity += 4;
        if (age > 192) opacity -= 4;
        if (age > 256) {
            *this = {};
        } else {
            ++age;
        }
    }
    unsigned frame() const { return age ? ((age - 1) / 6) % 6 : 0; }
};
}
