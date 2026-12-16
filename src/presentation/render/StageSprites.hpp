#pragma once
#include "simulation/Rules.hpp"
#include "simulation/math/FloatBits.hpp"
#include "game/session/GameState.hpp"
#include "simulation/boss/BossSprite.hpp"
#include "presentation/render/RenderQueue.hpp"
#include <cmath>

namespace kaikeidou {
inline int pixel(double value) {
    return value >= -2147483648.0 && value < 2147483648.0 ? static_cast<int>(value) : INT32_MIN;
}

struct StageSprites {
    RenderQueue& queue;
    double horizontal, vertical;

    StageSprites(RenderQueue& q, const EffectShake& shake)
        : queue(q), horizontal(fp::real(shake.y)), vertical(fp::real(shake.x)) {}

    void draw(double x, double y, double scale, double angle, std::uint32_t image, int transparent = 1,
              int flip = 0) const {
        const auto sx = static_cast<float>(static_cast<float>(x) + 32.0f + horizontal);
        const auto sy = static_cast<float>(static_cast<float>(y) + 16.0f + vertical);
        queue.draw_rota_graph_f(sx, sy, scale, angle, image, transparent, flip);
    }
};

inline void drawBoss(const StageSprites& sprites, const GameState& world, const Enemy& enemy) {
    const auto id = enemy.bossId();
    if (id >= BossId::Count) return;
    double scale = 1.0;
    if (id == BossId::Kasumi && world.stage.index == 3 && world.stage.part == 3 &&
        world.stage.phase<Stage4Attack>() == Stage4Attack::Perspective)
        scale = fp::real(world.stage.reals[0]);
    unsigned bank = 0, frame = enemy.poseFrame;
    bool flip = false;
    if (id == BossId::Megumi && enemy.castingPose()) {
        bank = 3;
        flip = enemy.pose == BossPose::LoopMirrored;
    } else if (id != BossId::Miyo && enemy.pose == BossPose::Cast)
        bank = 3;
    else {
        if (id != BossId::Miyo) {
            bank = unsigned(bossDirection(enemy, battleBits));
            if ((bank && enemy.pose == BossPose::Idle) || (!bank && enemy.movingPose())) frame = 0;
        }
        if (!bank && id != BossId::Megumi && frame == blinkFrame) frame = 1;
    }
    const auto handle = world.assets.bosses[unsigned(id)][bank * 4 + frame];
    sprites.queue.set_blend(1, world.boss.actor.opacity);
    sprites.draw(fp::real(enemy.position.x), fp::real(enemy.position.y), scale, 0, handle, 1, flip);
    sprites.queue.set_blend(0, 255);
}

inline void drawEnemy(const StageSprites& sprites, const GameAssets& assets, const Enemy& enemy) {
    const auto kind = enemy.color();
    constexpr std::array<unsigned, 6> colors{0xff4040, 0x4040ff, 0x40ff40, 0x40ffff, 0xffff40, 0xff40ff};
    const auto x = fp::real(enemy.position.x), y = fp::real(enemy.position.y);
    sprites.draw(x, y, 1.0, 0, assets.enemies[kind][enemy.sprite], 1, enemy.facing == EnemyFacing::Left);
    const auto width =
        pixel((static_cast<float>(static_cast<int>(enemy.hp)) / static_cast<float>(static_cast<int>(enemy.maxHp))) *
              24.0f);
    const auto left = static_cast<unsigned>(pixel(x)) + 20u;
    const auto top = static_cast<unsigned>(pixel(y)) - 10u;
    sprites.queue.draw_line(left, top + 1u, left + width, top + 1u, 0x202020, 1);
    sprites.queue.draw_line(left, top, left + width, top, colors[kind], 1);
}
}
