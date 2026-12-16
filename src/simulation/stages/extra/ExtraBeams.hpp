#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/PatternTools.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"

namespace kaikeidou::stages::extra::shots {
using Number = binary_float::Number;
struct Beam {
    BattleActions& actions;
    std::uint32_t index;
    BattleWorld& world = actions.world;
    static constexpr PreciseMath math{battleBits};
    ProjectileLinks links{world.projectiles};
    Projectile& shot = world.projectiles.bullets[index];
    std::int64_t age() { return signedWord(shot.age); }
    void effect() {
        const auto y = shot.position.y, x = shot.position.x;
        const auto color = packedColor(shot.color[0], shot.color[1], shot.color[2]);
        allocate_effect(world.effects, world.projectiles.sounds, {EffectKind::Charge, color, x, y});
    }
    void initialize(std::uint32_t slot, BulletKind kind, std::uint32_t delayed_age = 0) {
        auto& c = links[slot];
        c.phase = BulletPhase::Flying;
        c.age = delayed_age;
        c.transitionTicks = 0;
        c.grazeCooldown = 0;
        c.kind = kind;
        c.blend = kind == BulletKind::Pearl ? 2u : 0u;
        c.opacity = 255;
        c.clearProtected = 1;
        if (kind != BulletKind::Pearl) c.contactDisabled = kind == BulletKind::Pellet ? 0u : 1u;
        c.scale = fp::bits(1.0);
        c.slot = slot;
        final_projectile_recolor(world.projectiles, slot, shot.color[0], shot.color[1], shot.color[2]);
        world.projectiles.sounds.raise(SoundCue::Volley);
    }
    void verticalLine() {
        const auto color = packedColor(shot.color[0], shot.color[1], shot.color[2]);
        const auto y2 = shot.beamLength() + 16u, x2 = shot.beamOrigin() + 32u, x1 = shot.beamOrigin() + 32u;
        actions.output.drawLine(x1, 16, x2, y2, color, 1);
        if (signedWord(shot.beamLength()) < 448) shot.beamLength() = shot.beamLength() + 12u;
    }
    void horizontalLine() {
        const bool positive = signedWord(shot.counters[3]) > 0;
        const auto color = packedColor(shot.color[0], shot.color[1], shot.color[2]);
        const auto y2 = shot.beamOrigin() + 16u, x2 = positive ? shot.beamLength() + 32u : 416u - shot.beamLength(),
                   y1 = shot.beamOrigin() + 16u;
        actions.output.drawLine(positive ? 32u : 416u, y1, x2, y2, color, 1);
        if (signedWord(shot.beamLength()) < 384) shot.beamLength() = shot.beamLength() + 12u;
    }
    void maelstrom();
    void spaceTimeWeapon();
    void verticalEmitter();
    void delayedVerticalEmitter();
    void horizontalEmitter();
    void delayedHorizontalEmitter();
    void spiralEmitter();
    void verticalLineChild();
    void verticalLineBurst();
    void horizontalLineChild();
    void horizontalLineBurst();
    void spaceTimeSpiral();
};

inline void Beam::maelstrom() {
    const auto circle = [&](Number radius, std::uint32_t color) {
        const auto r = colorInteger(radius);
        const auto y = colorInteger(math.load(links[0].position.y)) + 16u;
        const auto x = colorInteger(math.load(links[0].position.x)) + 32u;
        actions.output.drawCircle(x, y, r, color, 0);
    };
    const auto line = [&](std::uint64_t angle, Number inner, Number outer) {
        auto value = trig::sine(angle);
        const auto y2 = colorInteger(math.add(math.mul(value, outer), math.load(links[0].position.y))) + 16u;
        value = trig::cosine(angle);
        const auto x2 = colorInteger(math.add(math.mul(value, outer), math.load(links[0].position.x))) + 32u;
        value = trig::sine(angle);
        const auto y1 = colorInteger(math.add(math.mul(value, inner), math.load(links[0].position.y))) + 16u;
        value = trig::cosine(angle);
        const auto x1 = colorInteger(math.add(math.mul(value, inner), math.load(links[0].position.x))) + 32u;
        actions.output.drawLine(x1, y1, x2, y2, 0xffff, 1);
    };
    for (std::uint32_t i = 0; i < 6; ++i) {

        if (links[0].counters[i] == 1) {
            const bool growing = compare(math.integer(i * 40u + 80u), math.load(links[0].values[i])) > 0;
            if (growing)
                links[0].values[i] = math.store(math.add(math.load(links[0].values[i]), math.constant(1.0)));
            circle(math.load(links[0].values[i]), growing ? 0xff00ffu : 0xffffu);
            circle(math.add(math.load(links[0].values[i]), math.constant(1.0)), growing ? 0xff00ffu : 0xffffu);
        } else if (links[0].counters[i] == 2) {
            circle(math.load(links[0].values[i]), 0xff00ff);
            circle(math.add(math.load(links[0].values[i]), math.constant(1.0)), 0xff00ff);
            circle(math.sub(math.load(links[0].values[i]), math.constant(1.0)), 0xff00ff);
        }
        if (links[1].counters[i] != 1) continue;
        const auto inner = math.integer(i * 40u + 40u), outer = math.integer(i * 40u + 80u);
        auto angle = math.store(radiansExtended(links[1].values[i], math.precision));
        line(angle, inner, outer);
        constexpr std::array<double, 6> rates{{0.0, 0.5, 0.46, 0.42, 0.38, 0.55}};
        links[1].values[i] = math.store(i & 1u ? math.sub(math.load(links[1].values[i]), math.constant(rates[i]))
                                               : math.add(math.load(links[1].values[i]), math.constant(rates[i])));
        if (compare(math.constant(360.0), math.load(links[1].values[i])) <= 0)
            links[1].values[i] = math.store(math.sub(math.load(links[1].values[i]), math.constant(360.0)));
        else if (compare(math.integer(0), math.load(links[1].values[i])) > 0)
            links[1].values[i] = math.store(math.add(math.load(links[1].values[i]), math.constant(360.0)));
        angle = math.store(radiansExtended(links[1].values[i], math.precision));
        line(angle, inner, outer);
    }
    for (std::uint32_t i = 100; signedWord(i) <= signedWord(world.stage.integers[0]); ++i) {
        auto& c = links[i];
        if (c.kind == BulletKind::Round && c.counters[0] == 0xffffffffu) {
            c.position.x = math.store(math.add(math.load(c.position.x), math.load(c.velocity.x)));
            c.position.y = math.store(math.add(math.load(c.position.y), math.load(c.velocity.y)));
            const auto dx = math.sub(math.load(world.stage.reals[0]), math.load(c.position.x)),
                       dy = math.sub(math.load(world.stage.reals[1]), math.load(c.position.y));
            const auto square = math.store(math.add(math.mul(dx, dx), math.mul(dy, dy)));
            const auto distance = finite_square_root(square, math.precision);
            if (compare(math.integer(c.counters[1] * 40u + 80u), distance) <= 0) {
                c.counters[0] = c.counters[1];
                final_projectile_recolor(world.projectiles, i, 255, 0, 255);
                for (unsigned j = 0; j < 6; ++j)
                    links[0].counters[j] = 1;
            }
            continue;
        }
        if (signedWord(c.counters[2]) >= 1) {
            Number radius;
            if (signedWord(c.counters[1]) > signedWord(c.counters[0])) {
                c.values[0] = links[1].values[c.counters[1]];
                radius = math.add(math.integer(c.counters[0] * 40u + 80u),
                                  math.mul(math.integer(c.counters[2]), math.constant(1.5)));
            } else {
                c.values[0] = links[1].values[c.counters[0]];
                radius = math.sub(math.integer(c.counters[0] * 40u + 80u),
                                  math.mul(math.integer(c.counters[2]), math.constant(1.5)));
            }
            radius = math.load(math.store(radius));
            const auto angle = math.store(radiansExtended(c.values[0], math.precision));
            auto value = trig::cosine(angle);
            c.position.x = math.store(math.add(math.mul(value, radius), math.load(world.stage.reals[0])));
            value = trig::sine(angle);
            c.position.y = math.store(math.add(math.mul(value, radius), math.load(world.stage.reals[1])));
            c.counters[2] = c.counters[2] + 1u;
            if (c.counters[2] == 30) {
                c.counters[3] = c.counters[1] - c.counters[0];
                c.counters[0] = c.counters[1];
                c.counters[2] = 0;
                c.counters[4] = 30;
            }
            continue;
        }
        c.values[0] =
            math.store(math.add(math.div(math.load(c.values[1]), math.constant(100.0)), math.load(c.values[0])));
        if (compare(math.constant(360.0), math.load(c.values[0])) <= 0)
            c.values[0] = math.store(math.sub(math.load(c.values[0]), math.constant(360.0)));
        else if (compare(math.integer(0), math.load(c.values[0])) > 0)
            c.values[0] = math.store(math.add(math.load(c.values[0]), math.constant(360.0)));
        const auto angle = math.store(radiansExtended(c.values[0], math.precision)),
                   radius = math.store(math.integer(c.counters[0] * 40u + 80u));
        auto value = trig::cosine(angle);
        c.position.x = math.store(math.add(math.mul(value, math.load(radius)), math.load(world.stage.reals[0])));
        value = trig::sine(angle);
        c.position.y = math.store(math.add(math.mul(value, math.load(radius)), math.load(world.stage.reals[1])));
        if (signedWord(c.counters[0]) <= 4 && (c.counters[3] == 1 || c.counters[4] == 0)) {
            const auto delta =
                math.store(math.sub(math.load(c.values[0]), math.load(links[1].values[c.counters[0] + 1])));
            if (compare(math.load(magnitudeBits(delta)), math.constant(2.0)) <= 0) {
                c.counters[2] = 1;
                c.counters[1] = c.counters[0] + 1u;
            }
        }
        if (signedWord(c.counters[0]) >= 1 && (c.counters[3] == 0xffffffffu || c.counters[4] == 0)) {
            const auto delta =
                math.store(math.sub(math.load(c.values[0]), math.load(links[1].values[c.counters[0]])));
            if (compare(math.load(magnitudeBits(delta)), math.constant(2.0)) <= 0) {
                c.counters[2] = 1;
                c.counters[1] = c.counters[0] - 1u;
            }
        }
        if (signedWord(c.counters[4]) > 0) c.counters[4] = c.counters[4] - 1u;
    }
}

inline void Beam::spaceTimeWeapon() {
    switch (shot.counters[0]) {
    case 1: verticalEmitter(); break;
    case 2: delayedVerticalEmitter(); break;
    case 3: horizontalEmitter(); break;
    case 4: delayedHorizontalEmitter(); break;
    case 5: spiralEmitter(); break;
    default: break;
    }
}
inline void Beam::verticalEmitter() {
    verticalLine();
    if (shot.age == 0)
        effect();
    else if (age() >= 40 && age() <= signedWord(shot.counters[5] + 40u)) {
        const auto variant = signedWord(shot.counters[3]);
        shot.position.y = math.store(
            math.add(math.load(shot.position.y), math.constant(variant == 5 || variant == -5 ? 7.2 : 4.8)));
        if (variant == 1) {
            if (compare(math.load(shot.position.y), math.constant(200.0)) >= 0 &&
                compare(math.constant(280.0), math.load(shot.position.y)) >= 0)
                shot.values[0] = math.store(math.add(math.load(shot.values[0]), math.constant(5.2)));
        } else if (variant == -1)
            shot.values[0] = math.store(math.sub(math.load(shot.values[0]), math.constant(1.1)));
        else if (variant == 2) {
            const auto value = trig::cosine(math.store(math.mul(math.integer(shot.age), math.constant(0.098))));
            shot.values[0] = math.store(math.mul(value, math.constant(90.0)));
        } else if (variant == -2) {
            const auto value = trig::sine(
                math.store(math.add(math.mul(math.integer(shot.age), math.constant(0.14)), math.constant(0.1))));
            shot.values[0] = math.store(math.mul(value, math.constant(80.0)));
        } else if (variant == 3 || variant == -3) {
            auto value = trig::cosine(math.store(math.mul(math.integer(shot.age), math.constant(0.2))));
            if (variant < 0) value.negative = !value.negative;
            shot.values[0] = math.store(math.mul(value, math.constant(30.0)));
        } else if (variant == 4 || variant == -4) {
            const auto angle = math.store(math.mul(math.integer(shot.age), math.constant(0.1)));
            auto value = variant == 4 ? trig::sine(angle) : trig::cosine(angle);
            value = math.load(magnitudeBits(math.store(value)));
            if (variant == 4) value.negative = !value.negative;
            shot.values[0] = math.store(math.mul(value, math.constant(40.0)));
        } else if (variant == 5 || variant == -5) {
            const auto value = world.random.real_number(fp::bits(1600.0), battlePrecision);
            shot.values[0] = math.store(math.sub(math.mul(value, math.constant(0.1)), math.constant(80.0)));
        }
        const auto slot = shot.age + shot.counters[1] - 40u;
        initialize(slot, BulletKind::Core);
        auto& c = links[slot];
        c.counters[0] = shot.counters[2];
        c.counters[1] = 0;
        c.values[0] = shot.values[0];
        c.position.x = math.store(math.add(math.load(shot.position.x), math.load(shot.values[0])));
        c.position.y = shot.position.y;
        c.velocity.x = 0;
        c.behavior = ProjectileBehavior::VerticalLineChild;
    }
    if (shot.age == shot.counters[5] + 190u) shot.counters[0] = 0;
}
inline void Beam::delayedVerticalEmitter() {
    verticalLine();
    if (shot.age == 150) {
        effect();
        return;
    }
    if (age() < 190) return;
    const auto slot = shot.age + shot.counters[1] - 190u;
    initialize(slot, BulletKind::Pearl, shot.age - 290u);
    auto& c = links[slot];
    c.counters[1] = slot - shot.counters[1] + shot.counters[3];
    c.counters[2] = slot - shot.counters[1] + shot.counters[4];
    c.position.x = math.store(
        math.add(math.add(math.load(links[c.counters[1]].values[0]), math.load(links[c.counters[2]].values[0])),
                 math.load(shot.position.x)));
    c.position.y = links[c.counters[1]].position.y;
    c.velocity.y = 0;
    c.behavior = ProjectileBehavior::VerticalLineBurst;
    if (shot.age == shot.counters[5] + 190u) shot.counters[0] = 0;
    links[c.counters[1]].contactDisabled = 0;
    links[c.counters[2]].contactDisabled = 0;
}
inline void Beam::horizontalEmitter() {
    horizontalLine();
    if (shot.age == 0)
        effect();
    else if (age() >= 40 && age() <= signedWord(shot.counters[5] + 40u)) {
        const auto variant = signedWord(shot.counters[3]);
        if (variant == 6) {
            shot.position.x = math.store(math.add(math.load(shot.position.x), math.constant(5.0)));
            shot.values[0] = 0;
        } else if (variant == -6) {
            shot.position.x = math.store(math.sub(math.load(shot.position.x), math.constant(5.0)));
            shot.values[0] =
                math.store(math.integer((static_cast<std::uint32_t>(signedRemainder(shot.age, 11)) - 5u) * 3u));
        } else if (variant == 7) {
            shot.position.x = math.store(math.add(math.load(shot.position.x), math.constant(5.0)));
            const auto angle = math.store(math.sub(math.mul(math.integer(shot.age), math.constant(0.18)),
                                                   math.integer(world.stage.integers[3])));
            const auto value = trig::sine(angle);
            shot.values[0] = math.store(math.mul(value, math.constant(95.0)));
        } else if (variant == -7) {
            shot.position.x = math.store(math.sub(math.load(shot.position.x), math.constant(5.0)));
            const auto angle = math.store(math.add(math.mul(math.integer(shot.age), math.constant(0.242)),
                                                   math.integer(world.stage.integers[4])));
            const auto value = trig::sine(angle);
            shot.values[0] = math.store(math.mul(value, math.constant(70.0)));
        } else if (variant == 8 || variant == -8) {
            shot.position.x = math.store(variant == 8 ? math.add(math.load(shot.position.x), math.constant(5.0))
                                                      : math.sub(math.load(shot.position.x), math.constant(5.0)));
            const auto value = world.random.real_number(fp::bits(variant == 8 ? 1000.0 : 1200.0), battlePrecision);
            shot.values[0] = math.store(
                math.sub(math.mul(value, math.constant(0.1)), math.constant(variant == 8 ? 50.0 : 60.0)));
        } else
            shot.position.y = math.store(math.add(math.load(shot.position.y), math.constant(4.8)));
        const auto slot = signedWord(shot.counters[3]) > 0 ? shot.age + shot.counters[1] - 40u
                                                           : 83u - (shot.age - 40u) + shot.counters[1];
        initialize(slot, BulletKind::Core);
        auto& c = links[slot];
        c.counters[0] = shot.counters[2];
        c.counters[1] = 0;
        c.values[0] = shot.values[0];
        c.position.x = shot.position.x;
        c.position.y = math.store(math.add(math.load(shot.position.y), math.load(shot.values[0])));
        c.velocity.y = 0;
        c.behavior = ProjectileBehavior::HorizontalLineChild;
    }
    if (shot.age == shot.counters[5] + 40u) shot.counters[0] = 0;
}
inline void Beam::delayedHorizontalEmitter() {
    horizontalLine();
    if (shot.age == 0) {
        effect();
        return;
    }
    if (age() < 40) return;
    const auto slot = signedWord(shot.counters[6]) > 0 ? shot.age + shot.counters[1] - 40u
                                                       : 83u - (shot.age - 40u) + shot.counters[1];
    initialize(slot, BulletKind::Pearl, shot.age - 140u);
    auto& c = links[slot];
    const auto prior = signedRemainder(shot.counters[7], 8);
    shot.counters[7] = shot.counters[7] + 1u;
    c.counters[0] = prior <= 3 ? 1u : 0xffffffffu;
    c.counters[1] = slot - shot.counters[1] + shot.counters[3];
    c.counters[2] = slot - shot.counters[1] + shot.counters[4];
    c.position.x = links[c.counters[1]].position.x;
    c.position.y = math.store(
        math.add(math.add(math.load(links[c.counters[1]].values[0]), math.load(links[c.counters[2]].values[0])),
                 math.load(shot.position.y)));
    c.velocity.y = 0;
    c.behavior = ProjectileBehavior::HorizontalLineBurst;
    if (shot.age == shot.counters[5] + 40u) shot.counters[0] = 0;
    links[c.counters[1]].contactDisabled = 0;
}
inline void Beam::spiralEmitter() {
    verticalLine();
    if (shot.age == 0) {
        effect();
        return;
    }
    if (age() < 40 || age() > signedWord(shot.counters[5] + 40u)) return;
    shot.position.y = math.store(math.add(math.load(shot.position.y), math.constant(4.8)));
    const auto slot = shot.age + shot.counters[1] - 40u;
    initialize(slot, BulletKind::Pellet);
    auto& c = links[slot];
    c.values[0] = shot.values[0];
    c.values[1] = 0;
    c.values[2] = shot.position.x;
    c.values[3] = fp::bits(300.0);
    c.values[4] = fp::bits(shot.counters[2] == 1 ? 0.008 : shot.counters[2] == 0 ? -0.0098 : 0.0085);
    const auto value = trig::cosine(c.values[0]);
    c.position.x = math.store(math.add(math.mul(value, math.load(c.values[1])), math.load(c.values[2])));
    c.position.y = shot.position.y;
    c.behavior = ProjectileBehavior::SpaceTimeSpiral;
    shot.values[0] = math.store(math.add(math.load(shot.values[0]), math.constant(0.3)));
}

inline void Beam::verticalLineChild() {
    if (shot.counters[1] != 1) return;
    shot.position.x = math.store(
        math.add(math.mul(math.integer(shot.counters[0]), math.load(shot.velocity.x)), math.load(shot.position.x)));
    shot.velocity.x = easeToward(shot.velocity.x, fp::bits(3.0), fp::bits(100.0), math.precision);
    if (compare(math.constant(-16.0), math.load(shot.position.x)) > 0 ||
        compare(math.constant(400.0), math.load(shot.position.x)) < 0)
        shot.phase = BulletPhase::Free;
}
inline void Beam::horizontalLineChild() {
    if (shot.counters[1] != 1) return;
    shot.position.y = math.store(
        math.add(math.mul(math.integer(shot.counters[0]), math.load(shot.velocity.y)), math.load(shot.position.y)));
    shot.velocity.y = easeToward(shot.velocity.y, fp::bits(1.5), fp::bits(100.0), math.precision);
    if (compare(math.constant(-16.0), math.load(shot.position.y)) > 0 ||
        compare(math.constant(464.0), math.load(shot.position.y)) < 0)
        shot.phase = BulletPhase::Free;
}
inline void Beam::verticalLineBurst() {
    if (age() < 0) return;
    if (shot.age == 0) {
        shot.counters[0] =
            compare(math.load(world.player.position.y), math.load(shot.position.y)) >= 0 ? 1u : 0xffffffffu;
        links[shot.counters[1]].counters[1] = 1;
        links[shot.counters[2]].counters[1] = 1;
    }
    shot.position.y = math.store(
        math.add(math.mul(math.integer(shot.counters[0]), math.load(shot.velocity.y)), math.load(shot.position.y)));
    shot.velocity.y = easeToward(shot.velocity.y, fp::bits(3.0), fp::bits(100.0), math.precision);
    if (compare(math.constant(-16.0), math.load(shot.position.y)) > 0 ||
        compare(math.constant(464.0), math.load(shot.position.y)) < 0)
        shot.phase = BulletPhase::Free;
}
inline void Beam::horizontalLineBurst() {
    if (age() < 0) return;
    if (shot.age == 0) links[shot.counters[1]].counters[1] = 1;
    shot.position.y = math.store(
        math.add(math.mul(math.integer(shot.counters[0]), math.load(shot.velocity.y)), math.load(shot.position.y)));
    shot.velocity.y = easeToward(shot.velocity.y, fp::bits(6.0), fp::bits(200.0), math.precision);
    if (compare(math.constant(-16.0), math.load(shot.position.y)) > 0 ||
        compare(math.constant(464.0), math.load(shot.position.y)) < 0)
        shot.phase = BulletPhase::Free;
}
inline void Beam::spaceTimeSpiral() {
    const auto value = trig::cosine(shot.values[0]);
    shot.position.x = math.store(math.add(math.mul(value, math.load(shot.values[1])), math.load(shot.values[2])));
    shot.values[0] = math.store(math.add(math.load(shot.values[0]), math.load(shot.values[4])));
    shot.values[1] = easeToward(shot.values[1], fp::bits(210.0), shot.values[3], math.precision);
    shot.values[3] = easeToward(shot.values[3], fp::bits(200.0), fp::bits(200.0), math.precision);
}
}
