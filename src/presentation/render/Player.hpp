#pragma once
#include "simulation/math/FloatBits.hpp"
#include "presentation/Pilots.hpp"
#include "presentation/render/StageSprites.hpp"

namespace kaikeidou {
inline void drawPlayer(const GameState& world, RenderQueue& queue) {
    const auto& player = world.player;
    if (player.invincibility) {
        queue.set_blend(1, 128);
        if (player.bombTicks) {
            const auto channel = player.bombTicks % 6 / 2;
            queue.set_bright(channel == 0 ? 255 : 96, channel == 1 ? 255 : 96, channel == 2 ? 255 : 96);
        }
    }
    StageSprites(queue, world.shake)
        .draw(fp::real(player.position.x), fp::real(player.position.y), 1, 0,
              world.assets.players[world.stage.loadout.character][player.sprite]);
    queue.set_bright(254, 254, 254);
    queue.set_blend(0, 255);
}

inline void drawBombName(const GameState& world, RenderQueue& queue) {
    const auto& player = world.player;
    if (!player.bombTicks) return;
    const auto x = pixel(fp::real(player.bombCaption.x)) + 32;
    const auto y = pixel(fp::real(player.bombCaption.y)) + 16;
    const auto name = pilots[world.stage.loadout.character].weapons[world.stage.loadout.weapon].bombName();
    const auto font = world.assets.fonts[11];
    queue.draw_string(x + 1, y + 1, name.data(), name.size(), 0, font, 0, 0);
    queue.draw_string(x, y, name.data(), name.size(), 0xf0f0f0, font, 0, 0);
}
}
