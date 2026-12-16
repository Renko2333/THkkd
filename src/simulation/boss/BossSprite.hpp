#pragma once
#include "simulation/math/BinaryFloat.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/enemy/EnemyPool.hpp"
#include "simulation/math/Random.hpp"
namespace kaikeidou {
inline unsigned bossDirection(const Enemy& e, unsigned precision) {
    using namespace binary_float;
    const auto old = binary64(e.bossPreviousX), now = binary64(e.position.x);
    if (binary_float::less(add(old, binary64(fp::bits(0.1)), precision), now)) return 1;
    if (binary_float::less(now, add(old, binary64(fp::bits(-0.1)), precision))) return 2;
    return 0;
}
inline void advanceBossAnimations(EnemyPool& pool, Random& random, unsigned precision) {
    using namespace binary_float;
    for (auto& e : pool.enemies) {
        if (e.active != 1 || !e.isBoss()) continue;
        const auto id = e.bossId();
        if (id < BossId::Count) {
            const auto tick = [&](std::uint32_t limit) {
                e.animationTicks = e.animationTicks + 1u;
                return e.animationTicks == limit;
            };
            const auto advance = [&]() { e.animationFrame = e.animationFrame + 1u; };
            const auto saturating = [&]() {
                if (tick(5)) {
                    if (signedWord(e.animationFrame) < 3) advance();
                    e.animationTicks = 0;
                }
            };
            const auto idle = [&](std::uint32_t period, bool blink_enabled) {
                if (blink_enabled && e.animationFrame == 0xffffffffu) {
                    if (tick(period)) {
                        e.animationFrame = 0;
                        e.animationTicks = 0;
                    }
                } else {
                    if (tick(period)) {
                        advance();
                        if (e.animationFrame == 4)
                            e.animationFrame = 0;
                        else if (blink_enabled && e.animationFrame == 3 &&
                                 random.integer_bits(5, static_cast<RandomPrecision>(precision), true) != 0)
                            e.animationFrame = 0xffffffffu;
                        e.animationTicks = 0;
                    }
                }
            };
            if (id == BossId::Miyo)
                idle(10, true);
            else if (id == BossId::Megumi && (e.animation == 3 || e.animation == 4 || e.animation == 5)) {
                const auto pose = e.animation;
                if (signedWord(e.animationFrame) < 3) {
                    if (tick(pose == 3 ? 8u : 10u)) {
                        advance();
                        e.animationTicks = 0;
                    }
                } else if (tick(pose == 3 ? 16u : 40u)) {
                    e.animation = pose == 3 ? 0u : pose == 4 ? 5u : 4u;
                    e.animationFrame = 0;
                    e.animationTicks = 0;
                }
            } else if (e.animation == 3) {
                if (id == BossId::Konoha)
                    saturating();
                else if (id == BossId::Mikoto) {
                    if (signedWord(e.animationFrame) < 2) {
                        if (tick(10)) {
                            advance();
                            e.animationTicks = 0;
                        }
                    } else if (e.animationFrame == 2) {
                        if (tick(3)) {
                            e.animationFrame = 3;
                            e.animationTicks = 0;
                        }
                    } else if (tick(3)) {
                        e.animationFrame = 2;
                        e.animationTicks = 0;
                    }
                } else if (tick(id == BossId::Naruko ? 8u : 10u)) {
                    advance();
                    if (e.animationFrame == 4) {
                        if (id != BossId::Naruko) e.animation = 0;
                        e.animationFrame = 0;
                    }
                    e.animationTicks = 0;
                }
            } else {
                const auto direction = bossDirection(e, precision);
                if (direction) {
                    if (e.animation == 0) {
                        e.animationTicks = 0;
                        e.animationFrame = 0;
                    }
                    e.animation = direction;
                    saturating();
                } else {
                    if (e.animation == 1 || e.animation == 2) {
                        e.animationTicks = 0;
                        e.animationFrame = 0;
                    }
                    e.animation = 0;
                    idle(id == BossId::Naruko || id == BossId::Megumi ? 8u : 10u, id != BossId::Megumi);
                }
            }
        }
        e.bossPreviousX = fp::stored(e.position.x);
    }
}
}
