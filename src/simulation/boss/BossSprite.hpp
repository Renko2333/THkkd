#pragma once
#include "simulation/math/BinaryFloat.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/math/Random.hpp"
namespace kaikeidou {
inline BossPose bossDirection(const Enemy& e, unsigned precision) {
    using namespace binary_float;
    const auto old = binary64(e.bossPreviousX), now = binary64(e.position.x);
    if (binary_float::less(add(old, binary64(fp::bits(0.1)), precision), now)) return BossPose::MoveRight;
    if (binary_float::less(now, add(old, binary64(fp::bits(-0.1)), precision))) return BossPose::MoveLeft;
    return BossPose::Idle;
}
inline void advanceBossAnimations(EnemyPool& pool, Random& random, unsigned precision) {
    using namespace binary_float;
    for (auto& e : pool.enemies) {
        if (e.active != 1 || !e.isBoss()) continue;
        const auto id = e.bossId();
        if (id < BossId::Count) {
            const auto tick = [&](std::uint32_t limit) {
                e.poseTicks = e.poseTicks + 1u;
                return e.poseTicks == limit;
            };
            const auto advance = [&]() { e.poseFrame = e.poseFrame + 1u; };
            const auto saturating = [&]() {
                if (tick(5)) {
                    if (signedWord(e.poseFrame) < 3) advance();
                    e.poseTicks = 0;
                }
            };
            const auto idle = [&](std::uint32_t period, bool blink_enabled) {
                if (blink_enabled && e.poseFrame == blinkFrame) {
                    if (tick(period)) {
                        e.poseFrame = 0;
                        e.poseTicks = 0;
                    }
                } else {
                    if (tick(period)) {
                        advance();
                        if (e.poseFrame == 4)
                            e.poseFrame = 0;
                        else if (blink_enabled && e.poseFrame == 3 &&
                                 random.integer_bits(5, static_cast<RandomPrecision>(precision), true) != 0)
                            e.poseFrame = blinkFrame;
                        e.poseTicks = 0;
                    }
                }
            };
            if (id == BossId::Miyo)
                idle(10, true);
            else if (id == BossId::Megumi && e.castingPose()) {
                const auto pose = e.pose;
                if (signedWord(e.poseFrame) < 3) {
                    if (tick(pose == BossPose::Cast ? 8u : 10u)) {
                        advance();
                        e.poseTicks = 0;
                    }
                } else if (tick(pose == BossPose::Cast ? 16u : 40u)) {
                    e.pose = pose == BossPose::Cast   ? BossPose::Idle
                             : pose == BossPose::Loop ? BossPose::LoopMirrored
                                                      : BossPose::Loop;
                    e.poseFrame = 0;
                    e.poseTicks = 0;
                }
            } else if (e.pose == BossPose::Cast) {
                if (id == BossId::Konoha)
                    saturating();
                else if (id == BossId::Mikoto) {
                    if (signedWord(e.poseFrame) < 2) {
                        if (tick(10)) {
                            advance();
                            e.poseTicks = 0;
                        }
                    } else if (e.poseFrame == 2) {
                        if (tick(3)) {
                            e.poseFrame = 3;
                            e.poseTicks = 0;
                        }
                    } else if (tick(3)) {
                        e.poseFrame = 2;
                        e.poseTicks = 0;
                    }
                } else if (tick(id == BossId::Naruko ? 8u : 10u)) {
                    advance();
                    if (e.poseFrame == 4) {
                        if (id != BossId::Naruko) e.pose = BossPose::Idle;
                        e.poseFrame = 0;
                    }
                    e.poseTicks = 0;
                }
            } else {
                const auto direction = bossDirection(e, precision);
                if (direction != BossPose::Idle) {
                    if (e.pose == BossPose::Idle) {
                        e.poseTicks = 0;
                        e.poseFrame = 0;
                    }
                    e.pose = direction;
                    saturating();
                } else {
                    if (e.movingPose()) {
                        e.poseTicks = 0;
                        e.poseFrame = 0;
                    }
                    e.pose = BossPose::Idle;
                    idle(id == BossId::Naruko || id == BossId::Megumi ? 8u : 10u, id != BossId::Megumi);
                }
            }
        }
        e.bossPreviousX = fp::stored(e.position.x);
    }
}
}
