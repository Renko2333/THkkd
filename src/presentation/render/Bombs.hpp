#pragma once
#include "presentation/render/StageEffects.hpp"
#include "simulation/player/Loadout.hpp"

namespace kaikeidou {
inline void drawBombGrid(RenderQueue& queue, const PlayerBomb& origin, unsigned ticks) {
    const auto elapsed = player_bomb_durations[static_cast<unsigned>(Loadout::MarisaC)] - ticks;
    queue.set_blend(2, elapsed < 25 ? elapsed * 10 : ticks < 25 ? ticks * 10 : 255);
    const auto intensity = [ticks](int delta, unsigned phase) {
        const int base = std::max(0, 255 - 64 * std::abs(delta));
        return ticks % 6 == phase ? base * 1.5 : base;
    };
    const auto tint = [](double light, double red, double green) {
        const auto r = static_cast<unsigned>(pixel(static_cast<float>(light * red)));
        const auto g = static_cast<unsigned>(pixel(static_cast<float>(light * green)));
        return (r << 16) | (g << 8) | static_cast<unsigned>(pixel(light));
    };
    for (int i = 0; i < 7; ++i) {
        const int start = i * 64;
        queue.draw_box(start, 16, start + 64, 464, tint(intensity(int(origin.column()) - i, 0), 0.1, 0.3), 1);
        queue.draw_box(32, start + 16, 416, start + 80, tint(intensity(int(origin.row) - i, 3), 0.3, 0.1), 1);
    }
}

inline void drawBombs(const GameState& world, RenderQueue& queue) {
    const auto ticks = world.player.bombTicks;
    if (!ticks) return;
    const auto& bombs = world.bombs.bombs;
    const auto& first = bombs.front();
    const auto pilot = world.lifecycle.character, weapon = world.options_context.weapon;
    const StageSprites sprites(queue, world.shake);
    const auto image = world.assets.bombs[pilot][weapon];
    const auto draw = [&](const PlayerBomb& bomb, double scale, double angle) {
        sprites.draw(crt_sse2::real(bomb.position.x), crt_sse2::real(bomb.position.y), scale, angle, image);
    };
    switch (loadout(pilot, weapon)) {
    case Loadout::ReimuA:
        queue.set_blend(2, pixel(crt_sse2::real(first.intensity)));
        draw(first, crt_sse2::real(first.scale), crt_sse2::real(first.spin));
        break;
    case Loadout::ReimuB:
        queue.set_blend(2, 255);
        for (unsigned i = 0; i < 8; ++i)
            draw(bombs[i], crt_sse2::real(first.orbScale), 0);
        break;
    case Loadout::ReimuC:
        queue.set_blend(2, 255);
        draw(first, crt_sse2::real(first.radius), crt_sse2::real(first.scale));
        break;
    case Loadout::MarisaA: {
        const auto angle = static_cast<float>(-static_cast<int>(ticks) * 0.1);
        const auto flash = crt_sse2::real(first.phase);
        for (unsigned i = 0; i < 2; ++i) {
            const auto scale = crt_sse2::real(bombs[i].scale);
            queue.set_blend(2, pixel(static_cast<float>(flash * 0.3)));
            draw(bombs[i], static_cast<float>(scale * 1.4), angle);
            queue.set_blend(2, pixel(static_cast<float>(flash * 0.6)));
            draw(bombs[i], scale, angle);
        }
        break;
    }
    case Loadout::MarisaB:
        queue.set_blend(2, 255);
        for (const auto& bomb : bombs)
            if (bomb.active == 1) draw(bomb, crt_sse2::real(bomb.scale), 0);
        break;
    case Loadout::MarisaC: drawBombGrid(queue, first, ticks); break;
    case Loadout::SanaeA:
        queue.set_blend(2, 255);
        for (const auto& bomb : bombs)
            if (bomb.active == 1) {
                queue.set_bright(32, pixel(crt_sse2::real(bomb.rotation)), 32);
                draw(bomb, 1, crt_sse2::real(bomb.scale));
            }
        queue.set_bright(254, 254, 254);
        break;
    case Loadout::SanaeB:
        queue.set_blend(2, 255);
        for (const auto& bomb : bombs)
            if (bomb.active == 1) drawRipple(queue, bomb.position, pixel(crt_sse2::real(bomb.radius)), 0x30dd60);
        break;
    case Loadout::SanaeC:
        queue.set_blend(2, 255);
        draw(first, crt_sse2::real(first.scale),
             static_cast<float>(static_cast<int>(world.player.animationTicks) * 0.1));
        break;
    }
    queue.set_blend(0, 255);
}
}
