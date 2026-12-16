#pragma once
#include <array>
#include <cstdint>

namespace kaikeidou {
enum class MovieSlot : unsigned { Stage, Approach, OceanA, OceanB };
inline constexpr std::array<unsigned, 4> movieLayers{0, 2, 3, 4};
constexpr unsigned movieLayer(MovieSlot slot) {
    return movieLayers[static_cast<unsigned>(slot)];
}

template <class Player> void resumeScenery(Player& player, unsigned stage, unsigned phase, bool restart) {
    if (stage == 0 || stage == 2) {
        player.playMovie(MovieSlot::Stage, restart);
    } else if (stage == 1) {
        if (phase <= 1) player.playMovie(MovieSlot::Approach, restart);
        if (phase == 1 || phase == 2 || phase == 3 || phase == 5) player.playMovie(MovieSlot::OceanA, false);
        if (phase >= 3) player.playMovie(MovieSlot::OceanB, false);
    }
}

template <class Player> void pauseScenery(Player& player, unsigned stage) {
    if (stage == 0 || stage == 2) {
        player.pauseMovie(MovieSlot::Stage);
    } else if (stage == 1) {
        player.pauseMovie(MovieSlot::Approach);
        player.pauseMovie(MovieSlot::OceanA);
        player.pauseMovie(MovieSlot::OceanB);
    }
}
}
