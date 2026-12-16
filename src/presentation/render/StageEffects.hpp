#pragma once
#include "simulation/math/FloatBits.hpp"
#include "presentation/render/StageSprites.hpp"

namespace kaikeidou {
inline void drawRipple(RenderQueue& queue, const Position& center, int radius, std::uint32_t color) {
    queue.draw_circle(static_cast<unsigned>(pixel(fp::real(center.x))) + 32u,
                      static_cast<unsigned>(pixel(fp::real(center.y))) + 16u, radius, color, 1);
}

inline void drawRearEffects(const GameState& world, RenderQueue& queue) {
    for (const auto& effect : world.effects.effects) {
        if (effect.active != 1 || effect.kind > EffectKind::AttackEnd) continue;
        constexpr int growth[]{3, 14, 12};
        queue.set_blend(1, 255 - effect.age * (effect.kind == EffectKind::EnemyBurst ? 10 : 8));
        drawRipple(queue, effect.position, effect.age * growth[unsigned(effect.kind)], effect.color);
    }
    const StageSprites sprites(queue, world.shake);
    for (const auto& bubble : world.projectiles.bubbles) {
        if (bubble.active != 1) continue;
        queue.set_blend(2, 255);
        sprites.draw(fp::real(bubble.position.x), fp::real(bubble.position.y),
                     static_cast<float>(fp::real(bubble.radius) * 0.0196), 1.0, world.layers[1], 0);
    }
    queue.set_blend(0, 255);
}

inline const Position& rippleCenter(const GameState& world, const Effect& effect) {
    switch (effect.kind) {
    case EffectKind::BossCharge: {
        const auto slot = world.boss.attack.enemyIndex;
        return world.enemies.slot(slot).position;
    }
    case EffectKind::PlayerCharge: return world.player.position;
    case EffectKind::BubbleCharge: return world.projectiles.bubbles.front().position;
    default: return effect.position;
    }
}

inline void drawFrontEffects(const GameState& world, RenderQueue& queue) {
    for (const auto& effect : world.effects.effects) {
        if (effect.active != 1 || effect.kind < EffectKind::Charge || effect.kind > EffectKind::BubbleCharge)
            continue;
        if (effect.kind == EffectKind::PlayerBurst) {
            queue.set_blend(1, 255 - effect.age * 10);
            drawRipple(queue, effect.position, effect.age * 12, effect.color);
        } else if (effect.kind == EffectKind::Flash) {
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
    const auto channel = [tint = static_cast<std::uint8_t>(world.stage.flash)](std::uint64_t color) {
        return pixel(static_cast<float>(fp::real(color) * tint));
    };
    for (const auto& bubble : world.projectiles.bubbles) {
        if (bubble.active != 1) continue;
        queue.set_bright(channel(bubble.color[0]), channel(bubble.color[1]), channel(bubble.color[2]));
        sprites.draw(fp::real(bubble.position.x), fp::real(bubble.position.y),
                     static_cast<float>(fp::real(bubble.radius) * 0.01), static_cast<int>(world.stage.frame),
                     world.layers[2]);
    }
    queue.set_bright(254, 254, 254);
}
}
