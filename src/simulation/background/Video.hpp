#pragma once
#include "simulation/background/State.hpp"
#include <array>
#include <cstdint>

namespace kaikeidou {
enum class MovieSlot : unsigned { Stage, Approach, OceanA, OceanB };
inline constexpr std::array<unsigned, 4> movieLayers{0, 2, 3, 4};
constexpr unsigned movieLayer(MovieSlot slot) {
    return movieLayers[static_cast<unsigned>(slot)];
}

template <class Player> void resumeScenery(Player& player, unsigned stage, OceanLayer phase, bool restart) {
    if (stage == 0 || stage == 2) {
        player.playMovie(MovieSlot::Stage, restart);
    } else if (stage == 1) {
        if (phase == OceanLayer::Approach || phase == OceanLayer::FadeIn)
            player.playMovie(MovieSlot::Approach, restart);
        if (phase == OceanLayer::FadeIn || phase == OceanLayer::OceanA || phase == OceanLayer::FadeToB ||
            phase == OceanLayer::FadeToA)
            player.playMovie(MovieSlot::OceanA, false);
        if (phase == OceanLayer::FadeToB || phase == OceanLayer::OceanB || phase == OceanLayer::FadeToA)
            player.playMovie(MovieSlot::OceanB, false);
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
