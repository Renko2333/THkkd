#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"

namespace kaikeidou::stages::extra::shots {
using Number = binary_float::Number;
struct InterpolationValue {
    binary_float::Number finite{};
    std::uint64_t special = 0;
    bool nan() const { return special && (special & fp::fractionMask) != 0; }
    bool negative() const { return special ? (special >> 63) != 0 : finite.negative; }
    static InterpolationValue bits(std::uint64_t v, const PreciseMath& m) {
        if ((v & fp::exponentMask) == fp::infinity) return {{}, (v & fp::fractionMask) ? v | fp::quietNaNBit : v};
        return {m.load(v), 0};
    }
    std::uint64_t store(const PreciseMath& m) const { return special ? special : m.store(finite); }
};
inline InterpolationValue interpolation_add(InterpolationValue a, InterpolationValue b, const PreciseMath& m) {
    if (a.nan()) return a;
    if (b.nan()) return b;
    if (a.special && b.special) return a.negative() == b.negative() ? a : InterpolationValue{{}, fp::indefinite};
    if (a.special) return a;
    if (b.special) return b;
    return {m.add(a.finite, b.finite), 0};
}
inline InterpolationValue interpolation_sub(InterpolationValue a, InterpolationValue b, const PreciseMath& m) {
    if (a.nan()) return a;
    if (b.nan()) return b;
    if (b.special)
        b.special ^= fp::signMask;
    else
        b.finite.negative = !b.finite.negative;
    return interpolation_add(a, b, m);
}
inline InterpolationValue interpolation_mul(InterpolationValue a, InterpolationValue b, const PreciseMath& m) {
    if (a.nan()) return a;
    if (b.nan()) return b;
    if (a.special || b.special) {
        if ((!a.special && !a.finite.mantissa) || (!b.special && !b.finite.mantissa)) return {{}, fp::indefinite};
        return {{}, a.negative() != b.negative() ? fp::negativeInfinity : fp::infinity};
    }
    return {m.mul(a.finite, b.finite), 0};
}
inline void interpolate(ProjectilePools& pool, Projectile& child, std::uint32_t denominator, const PreciseMath& m) {
    const auto age = child.age;
    InterpolationValue ratio;
    if (!denominator)
        ratio.special = !age ? fp::indefinite : signedWord(age) < 0 ? fp::negativeInfinity : fp::infinity;
    else
        ratio = InterpolationValue::bits(m.store(m.div(m.integer(age), m.integer(denominator))), m);
    ProjectileLinks links(pool);
    for (auto axis : {&Position::x, &Position::y}) {
        const auto& first = links[child.counters[0]];
        const auto& second = links[child.counters[1]];
        const auto delta = interpolation_sub(InterpolationValue::bits(second.position.*axis, m),
                                             InterpolationValue::bits(first.position.*axis, m), m);
        const auto product = interpolation_mul(delta, ratio, m);
        child.position.*axis =
            interpolation_add(product, InterpolationValue::bits(first.position.*axis, m), m).store(m);
    }
}
inline bool interpolation_outside(std::uint64_t value, double low, double high, const PreciseMath& m) {
    if ((value & fp::exponentMask) == fp::infinity) return (value & fp::fractionMask) == 0;
    return compare(m.constant(low), m.load(value)) > 0 || compare(m.constant(high), m.load(value)) < 0;
}

struct Satellite {
    BattleWorld& world;
    std::uint32_t index;
    static constexpr PreciseMath math{battleBits};
    ProjectileLinks links{world.projectiles};
    Projectile& shot = world.projectiles.bullets[index];
    std::int64_t age() { return signedWord(shot.age); }

    std::uint32_t bossHp() const {
        const auto index = world.boss.attack.enemyIndex;
        return index == world.enemies.enemies.size() ? world.player.lives : world.enemies.slot(index).hp;
    }
    void transport();
    void clipDirected(double low, double xhigh, double yhigh) {
        if (compare(math.integer(0), math.load(shot.velocity.y)) <= 0) {
            if (compare(math.constant(yhigh), math.load(shot.position.y)) < 0) shot.phase = BulletPhase::Free;
        } else if (compare(math.constant(low), math.load(shot.position.y)) > 0)
            shot.phase = BulletPhase::Free;
        if (compare(math.integer(0), math.load(shot.velocity.x)) <= 0) {
            if (compare(math.constant(xhigh), math.load(shot.position.x)) < 0) shot.phase = BulletPhase::Free;
        } else if (compare(math.constant(low), math.load(shot.position.x)) > 0)
            shot.phase = BulletPhase::Free;
    }

    void clip(double low, double xhigh, double yhigh) {
        if (compare(math.constant(low), math.load(shot.position.x)) > 0 ||
            compare(math.constant(xhigh), math.load(shot.position.x)) < 0 ||
            compare(math.constant(low), math.load(shot.position.y)) > 0 ||
            compare(math.constant(yhigh), math.load(shot.position.y)) < 0)
            shot.phase = BulletPhase::Free;
    }
    void satelliteAnchor();
    void satelliteRing();
    void satelliteSpoke();
    void satelliteLoop();
    void satelliteFollower();
    void skylarkAnchor();
    void skylarkWing();
    void skylarkTrail();
    void white();
    void whiteFragment();
    void black();
    void blackFragment();
    void rainbow();
    void future();
    void futureOrbit();
    void futureShard();
    void past();
    void pastShard();
    void present();
    void presentShard();
    void spaceTimeFinale();
    void spaceTimeFinalShard();
};

inline void Satellite::future() {
    auto value = trig::cosine(shot.values[0]);
    shot.position.x =
        math.store(math.add(math.mul(value, math.load(shot.values[1])), math.load(world.stage.reals[0])));
    value = trig::sine(shot.values[0]);
    shot.position.y =
        math.store(math.add(math.mul(value, math.load(shot.values[1])), math.load(world.stage.reals[1])));
    if (signedWord(bossHp()) > 18000) {
        shot.values[0] = math.store(math.add(math.load(shot.values[0]), math.constant(0.009)));
        if (signedRemainder(world.stage.integers[2] + shot.counters[2], 120) > 39 ||
            signedRemainder(world.stage.integers[2], 2) != 0)
            return;
    } else if (signedWord(bossHp()) > 9000) {
        shot.values[0] = math.store(math.add(math.load(shot.values[0]), math.constant(0.012)));
        if (signedRemainder(world.stage.integers[2] + shot.counters[2], 45) > 9 ||
            signedRemainder(world.stage.integers[2], 2) != 0)
            return;
    } else {
        shot.values[0] = math.store(math.add(math.load(shot.values[0]), math.constant(0.015)));
        if (signedRemainder(world.stage.integers[2], 80) > 44 || signedRemainder(world.stage.integers[2], 2) != 0)
            return;
    }
    const auto slot = allocate_projectile(world.projectiles, {BulletKind::Pearl, 0, {{255, 0, 0}}, 2, 255, 1});
    if (slot == -1) return;
    auto& c = links[static_cast<std::uint32_t>(slot)];
    c.counters[0] = index;
    c.counters[1] = shot.counters[0];
    interpolate(world.projectiles, c, world.stage.integers[0], math);
    c.behavior = ProjectileBehavior::FutureShard;
}

inline void Satellite::white() {
    if (age() < 0) return;
    auto value = trig::sine(shot.values[1]);
    shot.angle = math.store(math.add(math.add(value, value), math.load(shot.values[0])));
    value = trig::cosine(shot.angle);
    shot.position.x = math.store(math.add(math.mul(value, math.load(shot.values[3])), math.load(shot.position.x)));
    value = trig::sine(shot.angle);
    shot.position.y = math.store(math.add(math.mul(value, math.load(shot.values[3])), math.load(shot.position.y)));
    shot.values[1] = math.store(math.add(math.load(shot.values[1]), math.load(shot.values[2])));
    shot.values[2] = math.store(math.add(math.load(shot.values[2]), math.constant(0.999)));
    if (age() >= 100 && age() <= 200)
        shot.values[3] = math.store(math.add(math.load(shot.values[3]), math.constant(0.05)));
    clip(-32.0, 416.0, 480.0);
}
inline void Satellite::whiteFragment() {
    auto value = trig::sine(shot.values[0]);
    shot.position.x = math.store(math.add(
        math.mul(math.sub(math.integer(1), math.mul(value, math.constant(0.2))), math.load(shot.velocity.x)),
        math.load(shot.position.x)));
    value = trig::sine(shot.values[0]);
    shot.position.y = math.store(math.add(
        math.mul(math.sub(math.integer(1), math.mul(value, math.constant(0.2))), math.load(shot.velocity.y)),
        math.load(shot.position.y)));
    shot.values[0] = math.store(math.add(math.load(shot.values[0]), math.constant(0.008)));
    shot.angle = math.store(math.add(math.load(shot.angle), math.load(shot.values[1])));
    clip(-64.0, 448.0, 512.0);
}
inline void Satellite::black() {
    if (age() < 0) return;
    shot.position.x = math.store(
        math.add(math.mul(math.load(shot.velocity.x), math.load(shot.values[0])), math.load(shot.position.x)));
    shot.position.y = math.store(
        math.add(math.mul(math.load(shot.velocity.y), math.load(shot.values[0])), math.load(shot.position.y)));
    shot.values[0] = easeToward(shot.values[0], fp::bits(1.0), fp::bits(200.0), math.precision);
    clipDirected(-32.0, 416.0, 480.0);
}
inline void Satellite::blackFragment() {
    shot.angle = math.store(math.add(math.load(shot.angle), math.load(shot.values[1])));
    if (age() < 0) return;
    shot.position.x = math.store(
        math.add(math.mul(math.load(shot.velocity.x), math.load(shot.values[0])), math.load(shot.position.x)));
    shot.position.y = math.store(
        math.add(math.mul(math.load(shot.velocity.y), math.load(shot.values[0])), math.load(shot.position.y)));
    shot.values[0] = easeToward(shot.values[0], fp::bits(1.0), fp::bits(200.0), math.precision);
    clipDirected(-64.0, 448.0, 512.0);
}
inline void Satellite::rainbow() {
    shot.position.x = math.store(
        math.add(math.mul(math.load(shot.velocity.x), math.load(shot.values[0])), math.load(shot.position.x)));
    shot.position.y = math.store(
        math.add(math.mul(math.load(shot.velocity.y), math.load(shot.values[0])), math.load(shot.position.y)));
    shot.values[0] = easeToward(shot.values[0], fp::bits(1.0), fp::bits(60.0), math.precision);
    shot.angle = math.store(math.add(math.load(shot.angle), math.load(shot.values[1])));
    if (compare(math.constant(-64.0), math.load(shot.position.y)) > 0) shot.phase = BulletPhase::Free;
}
inline void Satellite::futureOrbit() {
    auto value = trig::cosine(shot.values[0]);
    shot.position.x =
        math.store(math.add(math.mul(value, math.load(shot.values[1])), math.load(world.stage.reals[2])));
    value = trig::sine(shot.values[0]);
    shot.position.y =
        math.store(math.add(math.mul(value, math.load(shot.values[1])), math.load(world.stage.reals[3])));
    shot.values[0] = math.store(math.sub(math.load(shot.values[0]), math.constant(0.006)));
}
inline void Satellite::futureShard() {
    interpolate(world.projectiles, shot, world.stage.integers[0], math);
    if (interpolation_outside(shot.position.y, -32.0, 480.0, math) ||
        interpolation_outside(shot.position.x, -32.0, 416.0, math) || shot.age == world.stage.integers[0])
        shot.phase = BulletPhase::Free;
}
inline void Satellite::pastShard() {
    auto value = trig::cosine(shot.values[0]);
    shot.position.x = math.store(math.add(math.mul(value, math.constant(2.9)), math.load(shot.position.x)));
    value = trig::sine(shot.values[0]);
    shot.position.y = math.store(math.add(math.mul(value, math.constant(2.9)), math.load(shot.position.y)));
    shot.values[0] = math.store(math.add(math.load(shot.values[0]), math.load(shot.values[1])));
    if (compare(math.constant(480.0), math.load(shot.position.y)) < 0 ||
        compare(math.constant(-32.0), math.load(shot.position.y)) > 0 ||
        compare(math.constant(416.0), math.load(shot.position.x)) < 0 ||
        compare(math.constant(-32.0), math.load(shot.position.x)) > 0)
        shot.phase = BulletPhase::Free;
}

inline void Satellite::satelliteAnchor() {
    if (signedWord(world.stage.frame) >= 331)
        shot.angle = math.store(math.add(math.mul(math.load(world.stage.reals[0]), math.load(world.stage.reals[4])),
                                         math.load(shot.angle)));
}
inline void Satellite::satelliteRing() {
    if (signedWord(world.stage.frame) < 331) return;
    shot.angle = math.store(math.add(math.mul(math.load(world.stage.reals[1]), math.load(world.stage.reals[4])),
                                     math.load(shot.angle)));
    auto value = trig::cosine(shot.values[0]);
    shot.position.x = math.store(math.add(math.mul(value, math.load(world.stage.reals[10])), math.constant(192.0)));
    value = trig::sine(shot.values[0]);
    shot.position.y = math.store(math.add(math.mul(value, math.load(world.stage.reals[10])), math.constant(224.0)));
    shot.values[0] = math.store(math.add(math.mul(math.load(world.stage.reals[3]), math.load(world.stage.reals[4])),
                                         math.load(shot.values[0])));
}
inline void Satellite::satelliteSpoke() {
    if (signedWord(world.stage.frame) < 331) return;
    auto value = math.load(world.stage.reals[1]);
    value.negative = !value.negative;
    shot.angle = math.store(math.add(
        math.mul(math.mul(value, math.constant(0.636)), math.load(world.stage.reals[4])), math.load(shot.angle)));
}
inline void Satellite::satelliteLoop() {
    if (signedWord(world.stage.frame) >= 331)
        shot.angle = math.store(math.add(math.mul(math.mul(math.load(world.stage.reals[1]), math.constant(0.636)),
                                                  math.load(world.stage.reals[4])),
                                         math.load(shot.angle)));
}
inline void Satellite::satelliteFollower() {
    shot.position.x = math.store(math.add(math.mul(math.load(shot.values[0]), math.constant(25.0)),
                                          math.load(links[shot.counters[0]].position.x)));
    shot.position.y = math.store(math.sub(math.load(links[shot.counters[0]].position.y),
                                          math.mul(math.load(shot.values[0]), math.constant(12.0))));
}
inline void Satellite::spaceTimeFinale() {
    shot.position.y = math.store(math.add(math.load(shot.position.y), math.load(world.stage.reals[10])));
    if (compare(math.constant(464.0), math.load(shot.position.y)) < 0) shot.phase = BulletPhase::Free;
}
inline void Satellite::spaceTimeFinalShard() {
    shot.position.y = math.store(math.add(math.load(shot.position.y), math.load(world.stage.reals[10])));
    if (world.stage.integers[1] == 1) {
        const auto first =
            math.add(math.sub(math.load(links[shot.counters[0]].position.x), math.load(world.stage.reals[8])),
                     math.load(world.stage.reals[2]));
        const auto second =
            math.sub(math.load(links[shot.counters[1]].position.x), math.load(world.stage.reals[9]));
        shot.position.x = math.store(math.add(first, second));
    } else
        shot.position.x = fp::bits(-999999.0);
    if (compare(math.constant(464.0), math.load(shot.position.y)) < 0) shot.phase = BulletPhase::Free;
}

inline void Satellite::past() {
    if (shot.counters[0] == 0) {
        auto value = trig::cosine(shot.values[0]);
        shot.position.x = math.store(math.add(math.mul(value, math.constant(3.5)), math.load(shot.position.x)));
        value = trig::sine(shot.values[0]);
        shot.position.y = math.store(math.add(math.mul(value, math.constant(3.5)), math.load(shot.position.y)));
        shot.values[0] = math.store(math.add(math.load(shot.values[0]), math.load(shot.values[1])));
        if (compare(math.integer(0), math.load(shot.position.y)) > 0 ||
            compare(math.constant(448.0), math.load(shot.position.y)) < 0 ||
            compare(math.integer(0), math.load(shot.position.x)) > 0 ||
            compare(math.constant(384.0), math.load(shot.position.x)) < 0) {
            shot.counters[0] = 1;
            shot.age = 0xffffffffu;
        }
        return;
    }
    if (shot.counters[0] != 1 || signedRemainder(shot.age, 2) != 0) return;
    const auto slot = allocate_projectile(world.projectiles, {BulletKind::Pearl, 0, {{0, 0, 255}}, 2, 255, 1});
    if (slot != -1) {
        auto& c = links[static_cast<std::uint32_t>(slot)];
        c.position.x = shot.position.x;
        c.position.y = shot.position.y;
        c.values[0] = math.store(math.add(math.load(shot.values[0]), math.constant(angle::pi)));
        auto v = math.load(shot.values[1]);
        v.negative = !v.negative;
        c.values[1] = math.store(v);
        c.behavior = ProjectileBehavior::PastShard;
    }
    if (shot.age != 38) return;
    const auto emit = [&](std::uint32_t count, double spacing, double speed, std::uint64_t angle,
                          std::uint32_t absolute) {
        emit_projectiles(world.projectiles,
                         {{BulletKind::Tile, 0, {{0, 0, 255}}, 0, 255, 1},
                          shot.position.x,
                          shot.position.y,
                          count,
                          fp::bits(spacing),
                          fp::bits(speed),
                          angle,
                          absolute,
                          LaunchPattern::Straight},
                         world.player, world.stage, world.random, battlePrecision);
    };
    if (shot.counters[1] == 2)
        emit(19, 0.33069396353576846, 1.8, 0, 0);
    else if (shot.counters[1] == 1) {
        emit(11, 0.5711986642890546, 1.7, fp::bits(0.5235987755983), 0);
        const auto angle =
            math.store(math.mul(world.random.real_number(fp::bits(6283.0), battlePrecision), math.constant(0.001)));
        emit(9, 0.6981317007977333, 1.3, angle, 1);
    } else {
        emit(11, 0.5711986642890546, 2.5, 0, 0);
        auto angle =
            math.store(math.mul(world.random.real_number(fp::bits(6283.0), battlePrecision), math.constant(0.001)));
        emit(8, angle::quarterPi, 2.0, angle, 1);
        angle =
            math.store(math.mul(world.random.real_number(fp::bits(6283.0), battlePrecision), math.constant(0.001)));
        emit(7, 0.8975979010256572, 1.5, angle, 1);
    }
    shot.phase = BulletPhase::Free;
}
inline void Satellite::present() {
    const auto angle = math.store(math.add(math.constant(-angle::halfPi), math.load(shot.values[0])));
    auto value = trig::cosine(angle);
    shot.position.x = math.store(math.add(math.mul(value, math.load(shot.values[2])), math.constant(192.0)));
    value = trig::sine(angle);
    shot.position.y = math.store(math.add(math.mul(value, math.load(shot.values[2])), math.constant(140.0)));
    if (age() <= 19) {
        shot.values[2] = easeToward(shot.values[2], shot.values[3], fp::bits(8.0), math.precision);
        return;
    }
    if (age() >= 200) {
        shot.values[2] = easeToward(shot.values[2], 0, fp::bits(10.0), math.precision);
        if (compare(math.constant(16.0), math.load(shot.values[2])) > 0)
            world.projectiles.bullets[index].clear(BulletClear::All);
        return;
    }
    if (shot.counters[0] == 1 && signedRemainder(shot.age, 8) == 0) {
        const auto slot = allocate_projectile(world.projectiles, {BulletKind::Pearl, 0, {{0, 255, 0}}, 2, 255, 1});
        if (slot != -1) {
            auto& c = links[static_cast<std::uint32_t>(slot)];
            c.values[0] = angle;
            c.values[1] = 0;
            c.values[2] = fp::bits(compare(math.integer(0), math.load(shot.values[1])) <= 0 ? 0.02 : -0.02);
            c.values[3] = shot.values[2];
            value = trig::cosine(c.values[0]);
            c.position.x = math.store(math.add(math.mul(value, math.load(c.values[3])), math.constant(192.0)));
            value = trig::sine(c.values[0]);
            c.position.y = math.store(math.add(math.mul(value, math.load(c.values[3])), math.constant(140.0)));
            c.behavior = ProjectileBehavior::PresentShard;
            c.age = shot.age - 200u;
        }
    }
    shot.values[0] = easeToward(shot.values[0], shot.values[1], shot.values[4], math.precision);
}
inline void Satellite::presentShard() {
    if (age() < 0) return;
    auto value = trig::cosine(shot.values[0]);
    shot.position.x = math.store(math.add(math.mul(value, math.load(shot.values[3])), math.constant(192.0)));
    value = trig::sine(shot.values[0]);
    shot.position.y = math.store(math.add(math.mul(value, math.load(shot.values[3])), math.constant(140.0)));
    shot.values[0] = math.store(math.add(math.load(shot.values[0]), math.load(shot.values[1])));
    shot.values[1] = easeToward(shot.values[1], shot.values[2], fp::bits(60.0), math.precision);
    if (compare(math.constant(-7.8539816339745006), math.load(shot.values[0])) > 0 ||
        compare(math.constant(4.7123889803847), math.load(shot.values[0])) < 0)
        world.projectiles.bullets[index].clear(BulletClear::RespectProtection);
}

inline void Satellite::transport() {
    if (shot.counters[0] == 1) {
        shot.opacity = shot.opacity - 25u;
        if (shot.age == 10) {
            shot.counters[0] = 2;
            shot.position.x = fp::bits(9000.0);
            shot.position.y = fp::bits(9000.0);
            shot.opacity = 0;
        }
    } else if (shot.counters[0] == 2) {
        const auto parent = shot.counters[1];
        if (links[parent].counters[0] == 2 && links[parent].age == shot.counters[2]) {
            shot.counters[0] = 3;
            shot.position.x = math.store(math.add(math.load(links[parent].position.x), math.load(shot.values[0])));
            shot.position.y = math.store(math.add(math.load(links[parent].position.y), math.load(shot.values[1])));
            shot.age = 0;
        }
    } else if (shot.counters[0] == 3) {
        shot.opacity = shot.opacity + 25u;
        if (shot.age == 10) {
            shot.counters[0] = 0;
            shot.contactDisabled = 0;
            shot.clearProtected = 0;
            shot.blend = 0;
            shot.opacity = 255;
        }
    }
}
inline void Satellite::skylarkAnchor() {
    if (shot.counters[0] != 0) {
        transport();
        return;
    }
    shot.position.x = math.store(math.add(math.load(shot.position.x), math.load(shot.velocity.x)));
    shot.position.y = math.store(math.add(math.load(shot.position.y), math.load(shot.velocity.y)));
    if (compare(math.constant(456.0), math.load(shot.position.y)) < 0) shot.phase = BulletPhase::Free;
}
inline void Satellite::skylarkTrail() {
    if (shot.counters[0] != 0) {
        transport();
        return;
    }
    shot.position.x = math.store(math.add(math.load(shot.position.x), math.load(shot.velocity.x)));
    shot.position.y = math.store(math.add(math.load(shot.position.y), math.load(shot.velocity.y)));
    if (compare(math.integer(0), math.load(shot.velocity.y)) <= 0) {
        if (compare(math.constant(464.0), math.load(shot.position.y)) < 0) shot.phase = BulletPhase::Free;
    } else if (compare(math.constant(-16.0), math.load(shot.position.y)) > 0)
        shot.phase = BulletPhase::Free;
    if (compare(math.integer(0), math.load(shot.velocity.x)) <= 0) {
        if (compare(math.constant(400.0), math.load(shot.position.x)) < 0) shot.phase = BulletPhase::Free;
    } else if (compare(math.constant(-16.0), math.load(shot.position.x)) > 0)
        shot.phase = BulletPhase::Free;
}
inline void Satellite::skylarkWing() {
    if (shot.counters[0] == 0) {
        if (age() < 30) return;
        const auto radius = math.load(math.store(
            math.div(math.mul(math.integer(60u - shot.age), math.load(shot.values[0])), math.constant(30.0))));
        for (std::uint32_t i = 0; i < 3000; ++i) {
            auto& c = links[i];
            if (!c.flying() || c.kind == BulletKind::PulseRing || c.counters[0] != 0) continue;
            const auto dx = math.store(math.sub(math.load(shot.position.x), math.load(c.position.x))),
                       dy = math.store(math.sub(math.load(shot.position.y), math.load(c.position.y)));
            if (compare(math.mul(radius, radius), math.add(math.mul(math.load(dx), math.load(dx)),
                                                           math.mul(math.load(dy), math.load(dy)))) < 0)
                continue;
            c.counters[0] = 1;
            c.counters[1] = index;
            c.counters[2] = shot.age;
            c.values[0] = math.store(math.sub(math.load(c.position.x), math.load(shot.position.x)));
            c.values[1] = math.store(math.sub(math.load(c.position.y), math.load(shot.position.y)));
            c.contactDisabled = 1;
            c.clearProtected = 1;
            c.age = 0;
            c.blend = 1;
        }
        if (shot.age == 59) {
            shot.counters[0] = 1;
            shot.age = 0;
        }
    } else if (shot.counters[0] == 2) {
        if (shot.age == 59) shot.phase = BulletPhase::Free;
    } else if (shot.age == 39) {
        shot.counters[0] = 2;
        shot.age = 0;
        if (shot.counters[1] == 0)
            shot.phase = BulletPhase::Free;
        else if (shot.counters[1] == 1)
            shot.position.x = world.stage.reals[0];
        else if (shot.counters[1] == 2) {
            shot.position.x = world.stage.reals[0];
            shot.position.y = world.stage.reals[1];
        }
    }
}
}
