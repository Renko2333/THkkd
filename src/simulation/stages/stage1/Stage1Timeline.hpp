// 一面首段 0x0067e2f0 的完整出敌时间轴，包含转入下一段的帧处理。
#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/math/BinaryFloat.hpp"
#include "simulation/math/CrtSse2Trig.hpp"

namespace kaikeidou {
inline void stage1_first_segment(StageState& timeline, EnemyPool& pool, BattleActions& actions,
                                 unsigned precision) {
    using crt_sse2::bits;
    const PreciseMath math{precision};
    const auto frame = timeline.frame;
    const auto signed_frame =
        frame >> 31 ? static_cast<std::int64_t>(frame) - 0x100000000ll : static_cast<std::int64_t>(frame);
    const auto spawn = [&](std::uint32_t kind, std::uint32_t hp, std::uint32_t behavior,
                           std::uint32_t field_1c = 1) -> Enemy* {
        const auto index = allocate_enemy(pool);
        if (index < 0) return nullptr;
        auto& enemy = pool.enemies[static_cast<std::size_t>(index)];
        enemy.kind = kind;
        enemy.maxHp = hp;
        enemy.hp = hp;
        enemy.behavior = behavior;
        enemy.drops = field_1c;
        return &enemy;
    };
    const auto curve = [](Enemy& enemy, std::uint64_t origin, double rate) {
        enemy.parameters.values[0] = origin;
        enemy.parameters.values[1] = 0;
        enemy.parameters.values[2] = bits(rate);
    };
    if (frame == 1) actions.output.playMusic(1);
    if (frame == 10 || frame == 30 || frame == 50 || frame == 70 || frame == 90 || frame == 110 || frame == 130) {
        const auto hp = frame == 130 ? 20u : 10u;
        const auto kind = frame == 130 ? 3u : (frame == 110 ? 2u : (frame == 90 ? 1u : 0u));
        for (unsigned side = 0; side < 2; ++side)
            if (auto* enemy = spawn(kind + (frame == 130 ? side : 0), hp, 1)) {
                enemy->facing = side ? 1u : 2u;
                const auto displacement = math.mul(math.integer(frame + 30u), math.constant(.75));
                enemy->position.x = math.store(side ? math.add(displacement, math.constant(404.))
                                                    : math.sub(math.constant(-20.), displacement));
                enemy->position.y = math.store(
                    math.sub(math.constant(-10.), math.mul(math.integer(frame + 30u), math.constant(.5))));
                enemy->velocity.x = 0;
                enemy->parameters.counters[0] = side;
            }
    } else if (frame == 260)
        actions.output.startTitle();
    else if (frame == 500 || frame == 560) {
        for (unsigned i = 0; i < 5; ++i)
            if (auto* enemy = spawn(i == 0 || i == 4 ? 1u : (i == 2 ? 2u : 0u), 40, 2)) {
                enemy->position.x = math.store(math.integer(frame == 500 ? i * 50u + 50u : 334u - i * 50u));
                enemy->parameters.counters[0] = frame == 500 ? i + 4u : 7u - i;
                enemy->parameters.values[0] = bits(frame == 500 ? -1.5 : 1.5);
                enemy->position.y = bits(-20.);
                enemy->velocity.x = 0;
                enemy->velocity.y = bits(5.);
            }
    } else if (signed_frame >= 630 && signed_frame <= 780) {
        const auto phase = signed_frame % 60;
        if (phase == 0 || phase == 30)
            if (auto* enemy = spawn(phase == 0 ? 0u : 1u, 60, 3, 2)) {
                enemy->position.x = bits(192.);
                enemy->position.y = bits(-20.);
                curve(*enemy, enemy->position.x, phase == 0 ? .03 : -.03);
            }
    } else if (signed_frame >= 870 && signed_frame <= 1020) {
        const auto phase = signed_frame % 60;
        if (phase == 0 || phase == 30)
            if (auto* enemy = spawn(2, 60, 4, 2)) {
                enemy->position.x = bits(phase == 0 ? 334. : 50.);
                enemy->position.y = bits(-20.);
                curve(*enemy, enemy->position.x, phase == 0 ? .03 : -.03);
            }
    } else if (frame == 1150) {
        for (unsigned side = 0; side < 2; ++side)
            if (auto* enemy = spawn(3u + side, 300, 5)) {
                enemy->position.x = bits(side ? 80. : 304.);
                enemy->position.y = bits(-20.);
                curve(*enemy, enemy->position.x, side ? -.03 : .03);
            }
    } else if (signed_frame >= 1200 && signed_frame <= 1380) {
        const auto phase = signed_frame % 40;
        if (phase == 0 || phase == 20)
            if (auto* enemy = spawn(phase == 0 ? 0u : 2u, 60, 6, 3)) {
                enemy->position.x = bits(phase == 0 ? 434. : -50.);
                enemy->position.y = bits(-20.);
                curve(*enemy, enemy->position.y, phase == 0 ? .03 : -.03);
            }
    } else if (signed_frame >= 1440 && signed_frame <= 1744) {
        if (signed_frame % 32 == 0)
            if (auto* enemy = spawn(0, 60, 7, 2)) {
                enemy->position.x = bits(192.);
                enemy->position.y = bits(-20.);
                enemy->velocity.x = math.store(
                    math.mul(math.sub(math.constant(796.), math.mul(math.integer(frame), math.constant(.5))),
                             math.constant(.015)));
            }
    } else if (frame == 1800 || frame == 1840 || frame == 1880) {
        if (auto* enemy = spawn(4, 100, 8)) {
            enemy->position.x = bits(-20.);
            enemy->position.y = bits(40.);
            enemy->velocity.y = bits(-1.);
        }
        if (auto* enemy = spawn(3, 100, 9)) {
            enemy->position.x = bits(404.);
            enemy->position.y = bits(40.);
            enemy->velocity.y = bits(-1.);
        }
    } else if (signed_frame >= 2250 && signed_frame <= 2700) {
        if (signed_frame % 19 == 12)
            if (auto* enemy = spawn(1, 50, 10)) {
                const auto argument = math.store(math.mul(math.integer(frame), math.constant(3.)));
                const auto cosine = trig::cosine(argument);
                enemy->position.x =
                    math.store(math.add(math.mul(cosine, math.constant(160.)), math.constant(192.)));
                enemy->position.y = bits(-20.);
            }
        if (signed_frame % 100 == 0) {
            for (unsigned side = 0; side < 2; ++side)
                if (auto* enemy = spawn(3u + side, 100, 11u + side)) {
                    enemy->position.x = bits(side ? 414. : -30.);
                    enemy->position.y = bits(30.);
                }
        }
    } else if (frame == 3000) {
        if (auto* enemy = spawn(5, 80, 13)) {
            enemy->position.x = bits(192.);
            enemy->position.y = math.store(math.integer(0u - 33u - (timeline.difficulty == 2 ? 10u : 0u)));
            const std::array<double, 6> speeds{{3.5, 4., 4.5, 5.05, 0., 0.}};
            enemy->velocity.y = bits(speeds[timeline.difficulty < 6 ? timeline.difficulty : 3]);
        }
    } else if (frame == 3300) {
        actions.clearProjectiles(100);
        ++timeline.part;
        timeline.subphase = 0;
        timeline.frame = 0;
    }
}
}
