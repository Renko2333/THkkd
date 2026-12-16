#pragma once
#include "simulation/math/FloatBits.hpp"
#include "presentation/render/StageEffects.hpp"
#include "simulation/player/Loadout.hpp"

namespace kaikeidou {
inline void drawBombGrid(RenderQueue& queue, const PlayerBomb& origin, unsigned ticks) {
    const auto elapsed = player_bomb_durations[static_cast<unsigned>(ShotType::MarisaC)] - ticks;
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
    const auto pilot = world.stage.loadout.character, weapon = world.stage.loadout.weapon;
    const StageSprites sprites(queue, world.shake);
    const auto image = world.assets.bombs[pilot][weapon];
    const auto draw = [&](const PlayerBomb& bomb, double scale, double angle) {
        sprites.draw(fp::real(bomb.position.x), fp::real(bomb.position.y), scale, angle, image);
    };
    switch (world.stage.loadout.type()) {
    case ShotType::ReimuA:
        queue.set_blend(2, pixel(fp::real(first.intensity)));
        draw(first, fp::real(first.scale), fp::real(first.spin));
        break;
    case ShotType::ReimuB:
        queue.set_blend(2, 255);
        for (unsigned i = 0; i < 8; ++i)
            draw(bombs[i], fp::real(first.orbScale), 0);
        break;
    case ShotType::ReimuC:
        queue.set_blend(2, 255);
        draw(first, fp::real(first.radius), fp::real(first.scale));
        break;
    case ShotType::MarisaA: {
        const auto angle = static_cast<float>(-static_cast<int>(ticks) * 0.1);
        const auto flash = fp::real(first.phase);
        for (unsigned i = 0; i < 2; ++i) {
            const auto scale = fp::real(bombs[i].scale);
            queue.set_blend(2, pixel(static_cast<float>(flash * 0.3)));
            draw(bombs[i], static_cast<float>(scale * 1.4), angle);
            queue.set_blend(2, pixel(static_cast<float>(flash * 0.6)));
            draw(bombs[i], scale, angle);
        }
        break;
    }
    case ShotType::MarisaB:
        queue.set_blend(2, 255);
        for (const auto& bomb : bombs)
            if (bomb.active == 1) draw(bomb, fp::real(bomb.scale), 0);
        break;
    case ShotType::MarisaC: drawBombGrid(queue, first, ticks); break;
    case ShotType::SanaeA:
        queue.set_blend(2, 255);
        for (const auto& bomb : bombs)
            if (bomb.active == 1) {
                queue.set_bright(32, pixel(fp::real(bomb.rotation)), 32);
                draw(bomb, 1, fp::real(bomb.scale));
            }
        queue.set_bright(254, 254, 254);
        break;
    case ShotType::SanaeB:
        queue.set_blend(2, 255);
        for (const auto& bomb : bombs)
            if (bomb.active == 1) drawRipple(queue, bomb.position, pixel(fp::real(bomb.radius)), 0x30dd60);
        break;
    case ShotType::SanaeC:
        queue.set_blend(2, 255);
        draw(first, fp::real(first.scale),
             static_cast<float>(static_cast<int>(world.player.animationTicks) * 0.1));
        break;
    }
    queue.set_blend(0, 255);
}
}
