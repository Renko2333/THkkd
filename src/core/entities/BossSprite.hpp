#pragma once
#include "core/entities/EnemyPool.hpp"
#include "core/math/Random.hpp"
#include "core/player/PlayerOptions.hpp"
namespace kaikeidou {
namespace boss_sprite_detail {
inline bool less(binary_float::Number a, binary_float::Number b) {
    if (!a.mantissa) a.negative = false;
    if (!b.mantissa) b.negative = false;
    if (a.negative != b.negative) return a.negative;
    const int cmp = !a.mantissa                ? (!b.mantissa ? 0 : -1)
                    : !b.mantissa              ? 1
                    : a.exponent != b.exponent ? (a.exponent < b.exponent ? -1 : 1)
                    : a.mantissa == b.mantissa ? 0
                                               : (a.mantissa < b.mantissa ? -1 : 1);
    return a.negative ? cmp > 0 : cmp < 0;
}
}
inline unsigned bossDirection(const Enemy& e, unsigned precision) {
    using namespace binary_float;
    const auto old = binary64(e.bossPreviousX), now = binary64(e.position.x);
    if (boss_sprite_detail::less(add(old, binary64(0x3fb999999999999aull), precision), now)) return 1;
    if (boss_sprite_detail::less(now, add(old, binary64(0xbfb999999999999aull), precision))) return 2;
    return 0;
}
inline void advanceBossAnimations(EnemyPool& pool, Random& random, unsigned precision) {
    using namespace binary_float;
    for (auto& e : pool.enemies) {
        if (e.active != 1 || options_detail::signed_word(e.kind) < 10 || options_detail::signed_word(e.kind) >= 100)
            continue;
        const auto kind = e.kind - 10u;
        if (kind < 8) {
            const auto tick = [&](std::uint32_t limit) {
                e.animationTicks = e.animationTicks + 1u;
                return e.animationTicks == limit;
            };
            const auto advance = [&]() { e.animationFrame = e.animationFrame + 1u; };
            const auto saturating = [&]() {
                if (tick(5)) {
                    if (options_detail::signed_word(e.animationFrame) < 3) advance();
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
            if (kind == 2)
                idle(10, true);
            else if (kind == 5 && (e.animation == 3 || e.animation == 4 || e.animation == 5)) {
                const auto pose = e.animation;
                if (options_detail::signed_word(e.animationFrame) < 3) {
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
                if (kind == 0)
                    saturating();
                else if (kind == 6) {
                    if (options_detail::signed_word(e.animationFrame) < 2) {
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
                } else if (tick(kind == 1 ? 8u : 10u)) {
                    advance();
                    if (e.animationFrame == 4) {
                        if (kind != 1) e.animation = 0;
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
                    idle(kind == 1 || kind == 5 ? 8u : 10u, kind != 5);
                }
            }
        }
        e.bossPreviousX = options_detail::stored_bits(e.position.x);
    }
}
}
