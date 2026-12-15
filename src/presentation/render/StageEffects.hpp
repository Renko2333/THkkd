#pragma once
#include "presentation/render/StageSprites.hpp"

namespace kaikeidou {
inline void drawRipple(RenderQueue& queue, const Position& center, int radius, std::uint32_t color) {
    queue.draw_circle(static_cast<unsigned>(pixel(crt_sse2::real(center.x))) + 32u,
                      static_cast<unsigned>(pixel(crt_sse2::real(center.y))) + 16u, radius, color, 1);
}

inline void drawRearEffects(const GameState& world, RenderQueue& queue) {
    for (const auto& effect : world.effects.effects) {
        if (effect.active != 1 || effect.kind > 2) continue;
        constexpr int growth[]{3, 14, 12};
        queue.set_blend(1, 255 - effect.age * (effect.kind ? 8 : 10));
        drawRipple(queue, effect.position, effect.age * growth[effect.kind], effect.color);
    }
    const StageSprites sprites(queue, world.shake);
    for (const auto& bubble : world.projectiles.secondary) {
        if (bubble.active != 1) continue;
        queue.set_blend(2, 255);
        sprites.draw(crt_sse2::real(bubble.position.x), crt_sse2::real(bubble.position.y),
                     static_cast<float>(crt_sse2::real(bubble.radius) * 0.0196), 1.0, world.resources.handles[1],
                     0);
    }
    queue.set_blend(0, 255);
}

inline const Position& rippleCenter(const GameState& world, const Effect& effect) {
    switch (effect.kind) {
    case 12: {
        const auto slot = world.boss_phase.boss_index;
        return slot == UINT32_MAX ? world.boss_stage.enemy_prefix.position : world.enemies.enemies[slot].position;
    }
    case 13: return world.player.position;
    case 15: return world.projectiles.secondary.front().position;
    default: return effect.position;
    }
}

inline void drawFrontEffects(const GameState& world, RenderQueue& queue) {
    for (const auto& effect : world.effects.effects) {
        if (effect.active != 1 || effect.kind < 10 || effect.kind > 15) continue;
        if (effect.kind == 11) {
            queue.set_blend(1, 255 - effect.age * 10);
            drawRipple(queue, effect.position, effect.age * 12, effect.color);
        } else if (effect.kind == 14) {
            queue.set_blend(2, 255 - effect.age * 4);
            drawRipple(queue, effect.position, effect.age * 3, effect.color);
        } else {
            queue.set_blend(1, effect.age * 3);
            drawRipple(queue, rippleCenter(world, effect), 256 - pixel(static_cast<float>(effect.age * 6.4)),
                       effect.color);
        }
    }
    queue.set_blend(0, 255);
    const StageSprites sprites(queue, world.shake);
    const auto channel = [tint = static_cast<std::uint8_t>(world.lifecycle.flash)](std::uint64_t color) {
        return pixel(static_cast<float>(crt_sse2::real(color) * tint));
    };
    for (const auto& bubble : world.projectiles.secondary) {
        if (bubble.active != 1) continue;
        queue.set_bright(channel(bubble.color[0]), channel(bubble.color[1]), channel(bubble.color[2]));
        sprites.draw(crt_sse2::real(bubble.position.x), crt_sse2::real(bubble.position.y),
                     static_cast<float>(crt_sse2::real(bubble.radius) * 0.01),
                     static_cast<int>(world.patterns.game_frame), world.resources.handles[2]);
    }
    queue.set_bright(254, 254, 254);
}
}
