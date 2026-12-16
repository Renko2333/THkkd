#pragma once
#include <cstdint>

namespace kaikeidou {
struct MusicBanner {
    std::uint64_t x = 0;
    std::uint32_t ticks = 0, track = 0;

    void announce(std::uint32_t number);
    void advance();
};

struct MusicState {
    MusicBanner banner;
    std::uint32_t current_track = UINT32_MAX;
};
std::uint32_t soundVolume(std::uint32_t percent);
}
