#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"

namespace kaikeidou::stages::stage2::shots {

inline void midboss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto& enemies = world.enemies;
    const auto& phase = world.boss.attack;
    const auto& stage = world.stage;
    using namespace binary_float;
    const auto bits = battleBits;
    auto& bullet = projectiles.bullets[index];
    const auto c = [](double a) { return binary64(fp::bits(a)); };
    if (behavior == ProjectileBehavior::WhirlpoolVertical || behavior == ProjectileBehavior::WhirlpoolHorizontal) {
        const auto& boss = enemies.slot(phase.enemyIndex);
        const auto dx = to_binary64(subtract(binary64(boss.position.x), binary64(bullet.position.x), bits));
        const auto dy = to_binary64(subtract(binary64(boss.position.y), binary64(bullet.position.y), bits));
        const auto angle = to_binary64(trig::atan2(dy, dx));
        const auto square = to_binary64(
            add(multiply(binary64(dx), binary64(dx), bits), multiply(binary64(dy), binary64(dy), bits), bits));
        const auto distance = to_binary64(finite_square_root(square, bits));
        auto& forward = behavior == ProjectileBehavior::WhirlpoolVertical ? bullet.position.x : bullet.position.y;
        auto& transverse =
            behavior == ProjectileBehavior::WhirlpoolVertical ? bullet.position.y : bullet.position.x;
        forward = to_binary64(add(binary64(forward), binary64(stage.reals[1]), bits));
        const auto direction =
            behavior == ProjectileBehavior::WhirlpoolVertical ? trig::sine(angle) : trig::cosine(angle);
        const auto shift =
            multiply(multiply(direction, binary64(distance), bits), binary64(bullet.values[0]), bits);
        transverse = to_binary64(fp::real(behavior == ProjectileBehavior::WhirlpoolVertical ? dx : dy) >= 0.
                                     ? add(shift, binary64(transverse), bits)
                                     : subtract(binary64(transverse), shift, bits));
        if (fp::real(forward) >= (behavior == ProjectileBehavior::WhirlpoolVertical ? 393.0 : 457.0))
            bullet.phase = BulletPhase::Free;
        return;
    }
    const auto age = signedWord(bullet.age);
    if (age >= 0) {
        bullet.angle = to_binary64(
            add(divide(multiply(binary64(bullet.values[1]), binary64(bullet.speed), bits), c(3.5), bits),
                binary64(bullet.values[0]), bits));
        if (age <= 55) {
            bullet.values[1] = to_binary64(add(binary64(bullet.values[1]), binary64(bullet.values[2]), bits));
            bullet.values[2] = to_binary64(multiply(binary64(bullet.values[2]), c(0.97), bits));
        } else if (age <= 70) {
            bullet.values[1] = to_binary64(subtract(binary64(bullet.values[1]), binary64(bullet.values[2]), bits));
            bullet.values[2] = to_binary64(multiply(binary64(bullet.values[2]), binary64(bullet.values[3]), bits));
        } else {
            bullet.values[1] = to_binary64(subtract(binary64(bullet.values[1]), binary64(bullet.values[2]), bits));
            bullet.values[2] = to_binary64(add(binary64(bullet.values[2]), c(0.0001), bits));
        }
        const auto cosine = trig::cosine(bullet.angle);
        bullet.position.x =
            to_binary64(add(multiply(cosine, binary64(bullet.speed), bits), binary64(bullet.position.x), bits));
        const auto sine = trig::sine(bullet.angle);
        bullet.position.y =
            to_binary64(add(multiply(sine, binary64(bullet.speed), bits), binary64(bullet.position.y), bits));
    }
    const auto x = fp::real(bullet.position.x), y = fp::real(bullet.position.y);
    if (x < -32. || y < -32. || x > 416. || y > 480.) bullet.phase = BulletPhase::Free;
}

inline void secondHalf(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    using namespace binary_float;
    const auto bits = battleBits;
    auto& bullet = projectiles.bullets[index];
    const auto c = [](double a) { return binary64(fp::bits(a)); };
    const auto age = signedWord(bullet.age);
    const bool first = behavior == ProjectileBehavior::AimedTurn && age <= 30;
    const auto angle = bullet.values[behavior == ProjectileBehavior::AimedTurn && !first ? 2 : 0],
               speed = bullet.values[behavior == ProjectileBehavior::AimedTurn && !first ? 3 : 1];
    const bool scaled = (behavior == ProjectileBehavior::AimedTurn && !first && age <= 150) ||
                        (behavior == ProjectileBehavior::SpiralTurn && age <= 120);
    for (unsigned axis = 0; axis < 2; ++axis) {
        auto shift = multiply(axis ? trig::sine(angle) : trig::cosine(angle), binary64(speed), bits);
        if (scaled)
            shift = divide(
                multiply(shift, integer(behavior == ProjectileBehavior::AimedTurn ? bullet.age - 30u : bullet.age),
                         bits),
                c(120.0), bits);
        auto& coordinate = axis ? bullet.position.y : bullet.position.x;
        coordinate = to_binary64(add(shift, binary64(coordinate), bits));
    }
    if (first) {
        bullet.values[1] = to_binary64(multiply(binary64(bullet.values[1]), c(0.92), bits));
        return;
    }
    if (scaled || (behavior == ProjectileBehavior::WideTurn && age <= 40)) return;
    if (behavior == ProjectileBehavior::AimedTurn)
        bullet.values[2] = to_binary64(add(binary64(bullet.values[2]), c(0.003), bits));
    else if (behavior == ProjectileBehavior::SpiralTurn)
        bullet.values[0] = to_binary64(subtract(binary64(bullet.values[0]), c(0.003), bits));
    else
        bullet.values[0] = to_binary64(add(binary64(bullet.values[0]), binary64(bullet.values[2]), bits));
    const auto x = fp::real(bullet.position.x), y = fp::real(bullet.position.y);
    const auto lower = behavior == ProjectileBehavior::WideTurn ? -64. : -32.,
               right = behavior == ProjectileBehavior::WideTurn ? 448. : 416.,
               bottom = behavior == ProjectileBehavior::WideTurn ? 512. : 480.;
    if (x < lower || y < lower || x > right || y > bottom) bullet.phase = BulletPhase::Free;
}

namespace whirlpool {
inline void orbit_step(Projectile& p, unsigned bits) {
    using namespace binary_float;
    const auto c = [](double a) { return binary64(fp::bits(a)); };
    auto v = trig::cosine(p.values[0]);
    p.position.x = to_binary64(add(multiply(v, binary64(p.values[1]), bits), c(192.0), bits));
    v = trig::sine(p.values[0]);
    p.position.y = to_binary64(add(multiply(v, binary64(p.values[1]), bits), c(224.0), bits));
    p.values[0] = to_binary64(add(binary64(p.values[0]), binary64(p.values[2]), bits));
    p.values[2] = to_binary64(add(binary64(p.values[2]), binary64(p.values[3]), bits));
    p.values[3] = to_binary64(add(binary64(p.values[3]), c(1.7e-06), bits));
    p.values[1] = to_binary64(subtract(binary64(p.values[1]), c(1.46), bits));
    v = trig::cosine(p.values[0]);
    const auto x = to_binary64(add(multiply(v, binary64(p.values[1]), bits), c(192.0), bits));
    v = trig::sine(p.values[0]);
    const auto y = to_binary64(add(multiply(v, binary64(p.values[1]), bits), c(224.0), bits));
    const auto dx = to_binary64(subtract(binary64(x), binary64(p.position.x), bits)),
               dy = to_binary64(subtract(binary64(y), binary64(p.position.y), bits));
    p.angle = to_binary64(trig::atan2(dy, dx));
}
}
inline void boss(BattleWorld& world, std::uint32_t index, ProjectileBehavior behavior) {
    auto& projectiles = world.projectiles;
    const auto& stage = world.stage;
    using namespace binary_float;
    const auto bits = battleBits;
    auto& p = projectiles.bullets[index];
    const auto c = [](double a) { return binary64(fp::bits(a)); };
    const auto move = [&](double factor = 0.0, std::uint64_t speed = 0, bool local = false) {
        auto value = trig::cosine(p.angle);
        value = multiply(value, local ? binary64(speed) : binary64(p.speed), bits);
        if (factor) value = multiply(value, c(factor), bits);
        p.position.x = to_binary64(add(value, binary64(p.position.x), bits));
        value = trig::sine(p.angle);
        value = multiply(value, local ? binary64(speed) : binary64(p.speed), bits);
        if (factor) value = multiply(value, c(factor), bits);
        p.position.y = to_binary64(add(value, binary64(p.position.y), bits));
    };
    const auto bend = [&]() {
        p.angle = to_binary64(add(divide(multiply(binary64(p.values[1]), binary64(p.speed), bits), c(3.5), bits),
                                  binary64(p.values[0]), bits));
    };
    const auto cull = [&]() {
        const auto x = fp::real(p.position.x), y = fp::real(p.position.y);
        if (x < -64. || y < -64. || x > 448. || y > 512.) p.phase = BulletPhase::Free;
    };
    const auto age = signedWord(p.age);
    switch (behavior) {
    case ProjectileBehavior::Ammonite: {
        if (age < 0) return;
        if (age <= 50) {
            bend();
            p.values[1] = to_binary64(subtract(binary64(p.values[1]), binary64(p.values[2]), bits));
            move();
        } else if (age <= signedWord(80u - p.counters[0])) {
            bend();
            p.values[1] =
                to_binary64(add(multiply(binary64(p.values[2]), c(1.4), bits), binary64(p.values[1]), bits));
            move(0.8);
            if (p.age == 80u - p.counters[0]) {
                p.kind = BulletKind::Pearl;
                if (stage.difficulty < 4) {
                    constexpr double bases[]{2.3, 2.5, 2.8, 3.0};
                    p.speed = to_binary64(subtract(c(bases[stage.difficulty]),
                                                   multiply(integer(p.counters[0]), c(0.35), bits), bits));
                }
                p.values[1] = to_binary64(
                    subtract(binary64(p.values[1]), multiply(integer(p.counters[0]), c(0.1), bits), bits));
                p.angle = to_binary64(add(binary64(p.values[0]), binary64(p.values[1]), bits));
            }
        } else
            move();
        cull();
        return;
    }
    case ProjectileBehavior::SpiralPulse: {
        if (age < 0) return;
        const auto remainder = static_cast<std::uint32_t>(age % 100);
        const bool first = remainder <= 49;
        auto time = integer(remainder);
        if (!first) time = subtract(time, c(50.0), bits);
        const auto speed =
            to_binary64(add(divide(binary64(p.speed),
                                   subtract(c(10.0), multiply(time, binary64(stage.reals[2]), bits), bits), bits),
                            multiply(integer(p.age), c(0.03), bits), bits));
        bend();
        p.values[1] = to_binary64(first ? add(binary64(p.values[1]), binary64(p.values[2]), bits)
                                        : subtract(binary64(p.values[1]), binary64(p.values[2]), bits));
        move(0.0, speed, true);
        cull();
        return;
    }
    case ProjectileBehavior::WhirlpoolX: {
        if (age < 0) return;
        auto value = trig::cosine(p.values[0]);
        p.position.x = to_binary64(add(multiply(value, binary64(p.values[2]), bits), binary64(p.values[5]), bits));
        value = trig::sine(p.values[0]);
        p.position.y = to_binary64(add(multiply(value, binary64(p.values[2]), bits), binary64(p.values[6]), bits));
        p.values[0] =
            to_binary64(add(add(binary64(p.values[4]), binary64(p.values[1]), bits), binary64(p.values[0]), bits));
        if (signedWord(p.age) <= 120)
            p.values[2] = to_binary64(add(binary64(p.values[2]), binary64(p.values[3]), bits));
        else if (signedWord(p.age) <= 140) {
            p.values[2] = to_binary64(add(binary64(p.values[2]), binary64(p.values[3]), bits));
            p.values[1] = to_binary64(multiply(binary64(p.values[1]), c(0.9), bits));
            if (p.counters[1] == 1) p.values[3] = to_binary64(multiply(binary64(p.values[3]), c(0.968), bits));
        } else {
            p.values[1] = to_binary64(multiply(binary64(p.values[1]), c(0.96), bits));
            p.values[2] = to_binary64(add(binary64(p.values[2]), binary64(p.values[3]), bits));
        }
        if (fp::real(p.values[2]) < -400.) p.phase = BulletPhase::Free;
        return;
    }
    case ProjectileBehavior::WhirlpoolY: {
        if (age < 0) return;
        auto value = trig::sine(p.values[0]);
        const auto x = to_binary64(add(multiply(value, c(150.0), bits), binary64(p.values[2]), bits));
        if (fp::real(x) < -13.)
            p.position.x = to_binary64(add(add(binary64(x), c(384.0), bits), c(26.0), bits));
        else if (fp::real(x) > 397.)
            p.position.x = to_binary64(subtract(subtract(binary64(x), c(384.0), bits), c(26.0), bits));
        else
            p.position.x = x;
        p.values[0] = to_binary64(add(binary64(p.values[0]), binary64(p.values[1]), bits));
        if (fp::real(p.values[1]) <= 0.0132) p.values[1] = to_binary64(add(binary64(p.values[1]), c(0.005), bits));
        return;
    }
    case ProjectileBehavior::BubbleSeed: {
        if (p.counters[0] <= 1) {
            const auto first = p.counters[0] == 0;
            auto value = trig::sine(p.values[0]);
            p.position.x = to_binary64(add(multiply(value, c(190.0), bits), c(192.0), bits));
            p.values[0] = to_binary64(add(binary64(p.values[0]), binary64(p.values[4]), bits));
            p.position.y = to_binary64(add(binary64(p.position.y), binary64(p.values[1]), bits));
            if (first) {
                if (fp::real(p.position.y) < 16.) p.counters[0] = 1;
            } else if (fp::real(p.values[1]) <= fp::real(p.values[3])) {
                p.values[1] = to_binary64(add(binary64(p.values[1]), c(0.015), bits));
                p.values[4] = to_binary64(multiply(binary64(p.values[4]), c(0.95), bits));
            } else {
                p.counters[0] = 2;
                final_projectile_recolor(projectiles, index, 0, 255, 255);
            }
        } else {
            p.position.x = to_binary64(add(binary64(p.position.x), binary64(p.values[2]), bits));
            p.position.y = to_binary64(add(binary64(p.position.y), binary64(p.values[1]), bits));
            if (fp::real(p.position.y) > 456.) p.phase = BulletPhase::Free;
        }
        return;
    }
    case ProjectileBehavior::BubbleOrbit: {
        auto value = trig::cosine(p.values[0]);
        p.position.x = to_binary64(add(multiply(value, binary64(p.values[1]), bits), c(192.0), bits));
        value = trig::sine(p.values[0]);
        p.position.y = to_binary64(add(multiply(value, binary64(p.values[1]), bits), c(224.0), bits));
        p.values[0] = to_binary64(subtract(binary64(p.values[0]), binary64(stage.reals[0]), bits));
        if (fp::real(p.values[1]) <= 320.) p.values[1] = to_binary64(add(binary64(p.values[1]), c(1.0), bits));
        if (signedRemainder(p.age, stage.integers[0])) return;
        for (std::uint32_t i = 0; i <= 4; ++i) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Oval, 0, {{0, 96, 255}}, 2, 255, 1});
            if (slot == -1) continue;
            auto& child = projectiles.bullets[slot];
            child.behavior = ProjectileBehavior::BubbleBurst;
            child.age = 0u - i * 2u;
            child.values[0] = p.values[0];
            child.values[1] = p.values[1];
            child.values[2] = fp::bits(0.0026);
            child.values[3] = stage.reals[1];
            whirlpool::orbit_step(child, bits);
        }
        return;
    }
    case ProjectileBehavior::BubbleBurst: {
        if (age < 0) return;
        whirlpool::orbit_step(p, bits);
        if (fp::real(p.values[1]) <= 0.) projectiles.bullets[index].clear(BulletClear::RespectProtection);
        return;
    }
    case ProjectileBehavior::NarutoWhirlpool: {
        if (age < 0) return;
        if (age >= signedWord(p.counters[0] + 80u)) {
            if (p.age == p.counters[0] + 80u) {
                p.kind = BulletKind::Pearl;
                const auto dx = to_binary64(subtract(binary64(p.position.x), c(192.0), bits)),
                           dy = to_binary64(subtract(binary64(p.position.y), c(224.0), bits));
                p.angle = to_binary64(trig::atan2(dy, dx));
                p.speed = fp::bits(0.1);
                p.values[3] =
                    to_binary64(subtract(c(0.02), multiply(integer(p.counters[0]), c(0.001), bits), bits));
            }
            move();
            p.speed = to_binary64(add(binary64(p.speed), binary64(p.values[3]), bits));
        } else {
            bend();
            p.values[1] = to_binary64(add(binary64(p.values[1]), binary64(p.values[2]), bits));
            const auto now = signedWord(p.age);
            if (now >= 20 && now < 60) p.values[2] = to_binary64(multiply(binary64(p.values[2]), c(0.972), bits));
            move(now >= 20 ? 1.4 : 1.7);
        }
        cull();
        return;
    }
    }
}
}
