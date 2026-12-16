#pragma once
#include "simulation/player/Loadout.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/player/OptionsPool.hpp"

namespace kaikeidou {
inline void reset_player_options(OptionsPool& pool, const PlayerState& player, const Loadout& loadout,
                                 std::uint32_t first, std::uint32_t last) {
    const auto type = loadout.type();
    const auto end = signedWord(last);
    const bool clearOffsets = type == ShotType::ReimuA || type == ShotType::ReimuB || type == ShotType::ReimuC ||
                              type == ShotType::MarisaB || type == ShotType::MarisaC;
    const bool resetPosition = type == ShotType::MarisaA;
    const bool clearVertical = type == ShotType::SanaeB;
    const bool clearHorizontalAndPosition = type == ShotType::SanaeC;
    if (clearOffsets || resetPosition || clearVertical || clearHorizontalAndPosition) {
        for (auto index = first; signedWord(index) < end; ++index) {
            auto& option = pool.options[static_cast<std::size_t>(index)];
            if (clearOffsets || clearHorizontalAndPosition) option.offset.x = 0;
            if (clearOffsets || clearVertical) option.offset.y = 0;
            if (clearOffsets || resetPosition || clearHorizontalAndPosition) {
                option.position.x = fp::stored(player.position.x);
                option.position.y = fp::stored(player.position.y);
            }
        }
    }
    const auto set = [&](unsigned index, double focusX, double focusY, double x, double y) {
        auto& option = pool.options[index];
        option.focused = {fp::bits(focusX), fp::bits(focusY)};
        option.normal = {fp::bits(x), fp::bits(y)};
    };
    if (type == ShotType::ReimuA || type == ShotType::ReimuB || type == ShotType::MarisaB) {
        const double top_y = type == ShotType::ReimuA ? -20. : (type == ShotType::ReimuB ? 20. : 0.);
        const double bottom_y = type == ShotType::ReimuB ? 32. : -32.;
        if (end >= 4) {
            set(0, -16., top_y, -32., 0.);
            set(1, 16., top_y, 32., 0.);
            set(2, -8., bottom_y, type == ShotType::MarisaB ? -8. : -16., bottom_y);
            set(3, 8., bottom_y, type == ShotType::MarisaB ? 8. : 16., bottom_y);
        } else if (end >= 3) {
            set(0, -16., top_y, -32., 0.);
            if (type == ShotType::ReimuB) {
                set(1, 0., bottom_y, 0., bottom_y);
                set(2, 16., top_y, 32., 0.);
            } else {
                set(1, 16., top_y, 32., 0.);
                set(2, 0., bottom_y, 0., bottom_y);
            }
        } else if (end >= 2) {
            set(0, -16., top_y, -32., 0.);
            set(1, 16., top_y, 32., 0.);
        } else
            set(0, 0., bottom_y, 0., bottom_y);
    } else if (type == ShotType::ReimuC) {
        if (end >= 4)
            pool.options[0].normal.x = fp::bits(0.5);
        else if (end >= 3)
            pool.options[0].normal.x = fp::bits(0.6666666666666666);
        else if (end >= 2)
            pool.options[0].normal.x = fp::bits(1.0);
    } else if (type == ShotType::MarisaC) {
        if (end >= 4) {
            set(0, -.08, 64., -.39, 64.);
            set(1, .08, 64., .39, 64.);
            set(2, -.24, 64., -1.17, 64.);
            set(3, .24, 64., 1.17, 64.);
        } else if (end >= 3) {
            set(0, 0., 64., 0., 64.);
            set(1, -.16, 64., -.78, 64.);
            set(2, .16, 64., .78, 64.);
        } else if (end >= 2) {
            set(0, -.08, 64., -.39, 64.);
            set(1, .08, 64., .39, 64.);
        } else
            set(0, 0., 64., 0., 64.);
    } else if (type == ShotType::SanaeA) {
        pool.options[0].trail.x[0] = fp::bits(end >= 4 ? 32. : (end >= 3 ? 24. : (end >= 2 ? 16. : 8.)));
    } else if (type == ShotType::SanaeB) {
        const unsigned count = end >= 4 ? 4u : (end >= 3 ? 3u : (end >= 2 ? 2u : 1u));
        for (unsigned index = 0; index < count; ++index)
            pool.options[index].trail.x[0] = fp::bits(index < 2 ? 2. : (index == 2 ? 3. : 4.));
        const std::array<double, 4> trailSpeeds{{4., 5., 6., 7.}};
        for (unsigned index = 0; index < count; ++index)
            pool.options[index].trail.x[1] = fp::bits(trailSpeeds[index]);
        if (count == 4) {
            set(0, 0., 112., 0., 208.);
            set(1, 0., 96., 0., 160.);
            set(2, 0., 80., 0., 112.);
            set(3, 0., 64., 0., 64.);
        } else if (count == 3) {
            set(0, 0., 96., 0., 160.);
            set(1, 0., 80., 0., 112.);
            set(2, 0., 64., 0., 64.);
        } else if (count == 2) {
            set(0, 0., 80., 0., 112.);
            set(1, 0., 64., 0., 64.);
        } else
            set(0, 0., 64., 0., 64.);
    }
}
}
