#pragma once
#include <cstdint>

namespace kaikeidou {
struct MusicBanner {
    std::uint64_t x = 0;
    std::uint32_t ticks = 0;
    std::uint32_t track = 0;
};
struct MusicPresentationContext {
    MusicBanner banner;
    std::uint32_t current_track = 0;
    std::uint32_t audio_handle = 0;
};
}
