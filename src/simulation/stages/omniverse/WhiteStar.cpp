#include "simulation/stages/omniverse/Challenges.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/ArcCosine.hpp"

namespace kaikeidou::stages {
using namespace extended;
namespace {
enum class ShapeKind : std::uint32_t { Horizontal, Vertical, Circle };

struct Shape {
    explicit Shape(Enemy& holder)
        : active(holder.parameters.counters[0]), type(holder.parameters.counters[1]),
          x(holder.parameters.values[0]), y(holder.parameters.values[1]), extent(holder.parameters.values[2]),
          dx(holder.parameters.values[3]), dy(holder.parameters.values[4]), maxRadius(holder.parameters.values[5]) {
    }
    std::uint32_t& active;
    std::uint32_t& type;
    std::uint64_t &x, &y, &extent, &dx, &dy, &maxRadius;
    ShapeKind kind() const { return static_cast<ShapeKind>(type); }
    void start(ShapeKind shape, std::uint64_t px, std::uint64_t py, double size, double vx = 0, double vy = 0) {
        active = 1;
        type = static_cast<std::uint32_t>(shape);
        x = px;
        y = py;
        extent = fp::bits(size);
        dx = fp::bits(vx);
        dy = fp::bits(vy);
    }
};
}

void Challenges::openingGeometry() {
    switch (stage.frame) {
    case 160:
        Shape(world.enemies.enemies[1]).start(ShapeKind::Horizontal, fp::bits(0.0), fp::bits(0.0), 384.0, 0.0, 1.3);
        break;
    case 260:
        Shape(world.enemies.enemies[2]).start(ShapeKind::Vertical, fp::bits(0.0), fp::bits(0.0), 448.0, 1.2, 0.0);
        break;
    case 360:
        Shape(world.enemies.enemies[3]).start(ShapeKind::Horizontal, fp::bits(0.0), fp::bits(0.0), 384.0, 0.0, 1.0);
        break;
    case 460:
        Shape(world.enemies.enemies[4])
            .start(ShapeKind::Vertical, fp::bits(384.0), fp::bits(0.0), 448.0, -0.8, 0.0);
        break;
    case 560:
        Shape(world.enemies.enemies[5])
            .start(ShapeKind::Horizontal, fp::bits(0.0), fp::bits(448.0), 384.0, 0.0, -0.43);
        break;
    case 660:
        Shape(world.enemies.enemies[6])
            .start(ShapeKind::Vertical, fp::bits(384.0), fp::bits(0.0), 448.0, -0.33, 0.0);
        break;
    case 750:
        Shape(world.enemies.enemies[7]).start(ShapeKind::Horizontal, fp::bits(0.0), fp::bits(0.0), 384.0, 0.0, 1.3);
        break;
    case 840:
        Shape(world.enemies.enemies[8]).start(ShapeKind::Vertical, fp::bits(0.0), fp::bits(0.0), 448.0, 1.1, 0.0);
        break;
    case 930:
        Shape(world.enemies.enemies[9]).start(ShapeKind::Horizontal, fp::bits(0.0), fp::bits(0.0), 384.0, 0.0, 1.6);
        break;
    case 1020:
        Shape(world.enemies.enemies[10])
            .start(ShapeKind::Horizontal, fp::bits(0.0), fp::bits(0.0), 384.0, 0.0, 1.0);
        break;
    case 1150:
        Shape(world.enemies.enemies[11])
            .start(ShapeKind::Vertical, fp::bits(384.0), fp::bits(0.0), 448.0, -0.48, 0.0);
        break;
    case 1170:
        Shape(world.enemies.enemies[12]).start(ShapeKind::Vertical, fp::bits(0.0), fp::bits(0.0), 448.0, 1.2, 0.0);
        break;
    case 1600:
        Shape(world.enemies.enemies[13])
            .start(ShapeKind::Circle, fp::bits(302.0), fp::bits(-96.0), 96.0, 0.0, 0.87);
        Shape(world.enemies.enemies[14])
            .start(ShapeKind::Circle, fp::bits(62.0), fp::bits(578.0), 130.0, 0.0, -0.95);
        break;
    case 1630:
        Shape(world.enemies.enemies[15]).start(ShapeKind::Vertical, fp::bits(0.0), fp::bits(0.0), 448.0, 1.85, 0.0);
        break;
    case 1700:
        Shape(world.enemies.enemies[1]).start(ShapeKind::Horizontal, fp::bits(0.0), fp::bits(0.0), 384.0, 0.0, 2.0);
        break;
    case 1770:
        Shape(world.enemies.enemies[2]).start(ShapeKind::Vertical, fp::bits(0.0), fp::bits(0.0), 448.0, 2.1, 0.0);
        break;
    case 1850:
        Shape(world.enemies.enemies[3]).start(ShapeKind::Horizontal, fp::bits(0.0), fp::bits(0.0), 384.0, 0.0, 1.4);
        break;
    }
}

void Challenges::whiteStar() {
    auto& shapeCount = stage.integers[0];

    if (stage.frame == 0) {
        actions.beginAttack(90, 0, spells::WhiteStar);
        shapeCount = 15;
        for (std::uint32_t i = 1; signedWord(i) <= signedWord(shapeCount); ++i)
            Shape(world.enemies.enemies[i]).active = 0;
        return;
    }
    if (stage.frame == 60) {
        effect(EffectKind::BossCharge, {{255, 255, 255}});
        return;
    }
    if (stage.frame == 110) {
        enemy().parameters.values[1] = fp::bits(-200.0);
        return;
    }
    if (signedFrame() < 160) return;
    if (stage.frame == 200) {
        enemy().position.x = fp::bits(-200.0);
        enemy().parameters.values[0] = enemy().position.x;
    }
    if (signedFrame() < 2400)
        openingGeometry();
    else
        lateGeometry();
    moveGeometry();
    intersectGeometry();
}

void Challenges::lateGeometry() {
    auto& shapeCount = stage.integers[0];
    auto& burstInterval = stage.integers[1];
    auto& burstTimer = stage.integers[2];

    if (stage.frame == 2400) {
        enemy().position.x = fp::bits(-100.0);
        enemy().position.y = fp::bits(-100.0);
        enemy().parameters.values[0] = fp::bits(192.0);
        enemy().parameters.values[1] = fp::bits(192.0);
        for (std::uint32_t i = 1; signedWord(i) <= signedWord(shapeCount); ++i)
            Shape(world.enemies.enemies[i]).active = 0;
        Shape(world.enemies.enemies[1]).start(ShapeKind::Horizontal, 0, enemy().position.y, 384.0);
        Shape(world.enemies.enemies[2]).start(ShapeKind::Vertical, enemy().position.x, 0, 448.0);
        return;
    }
    if (stage.frame == 2500) {
        effect(EffectKind::BossCharge, {{255, 255, 255}});
        burstInterval = 120;
        burstTimer = 1;
        return;
    }
    switch (stage.frame) {
    case 2600:
    case 3200:
    case 3800:
    case 4200: {
        const auto y = world.player.position.y, x = world.player.position.x;
        effectAt(EffectKind::PlayerCharge, {{255, 255, 255}}, x, y);
        return;
    }
    case 2800:
    case 3100:
    case 3400:
    case 3700:
    case 4000:
    case 4300: effect(EffectKind::BossCharge, {{255, 255, 255}}); return;
    case 2840:
    case 3140:
    case 3440:
    case 3740:
    case 4040:
        enemy().parameters.values[0] = world.player.position.x;
        enemy().parameters.values[1] = world.player.position.y;
        return;
    case 4340:
        enemy().parameters.values[0] = fp::bits(192.0);
        enemy().parameters.values[1] = fp::bits(224.0);
        return;
    default: break;
    }
    const auto circle = [&](std::uint32_t index, double maximum) {
        Shape shape(world.enemies.enemies[index]);
        shape.start(ShapeKind::Circle, world.player.position.x, world.player.position.y, 0);
        shape.maxRadius = fp::bits(maximum);
    };
    if (stage.frame == 2640)
        circle(3, 300.0);
    else if (stage.frame == 3240)
        circle(4, 250.0);
    else if (stage.frame == 3840)
        circle(5, 200.0);
    else if (stage.frame == 4240) {
        circle(6, 150.0);
        circle(7, 100.0);
    }
}

void Challenges::moveGeometry() {
    auto& shapeCount = stage.integers[0];
    auto& burstInterval = stage.integers[1];
    auto& burstTimer = stage.integers[2];

    const bool early = signedFrame() < 2400;
    if (!early && signedFrame() >= 2540) {
        --burstTimer;
        if (burstTimer == 0) {
            burstInterval -= 2;
            burstTimer = burstInterval;
            const auto value = randomExtended(6283.0);
            const auto angle = arithmetic.store(arithmetic.mul(value, arithmetic.constant(0.001)));
            auto y = enemy().position.y, x = enemy().position.x;
            emit({{BulletKind::Orb, 0, {{255, 255, 255}}, 2, 255, 1},
                  x,
                  y,
                  10,
                  fp::bits(0.6283185307179601),
                  fp::bits(2.6),
                  angle,
                  0,
                  LaunchPattern::Straight});
            const auto next =
                arithmetic.store(arithmetic.add(arithmetic.load(angle), arithmetic.constant(0.31415926535898003)));
            y = enemy().position.y;
            x = enemy().position.x;
            emit({{BulletKind::Orb, 0, {{255, 255, 255}}, 2, 255, 1},
                  x,
                  y,
                  10,
                  fp::bits(0.6283185307179601),
                  fp::bits(1.7),
                  next,
                  0,
                  LaunchPattern::Straight});
        }
    }
    for (std::uint32_t i = 1; signedWord(i) <= signedWord(shapeCount); ++i) {
        Shape b(world.enemies.enemies[i]);
        if (b.active != 1) continue;
        if (early) {
            b.x = arithmetic.store(arithmetic.add(arithmetic.load(b.x), arithmetic.load(b.dx)));
            b.y = arithmetic.store(arithmetic.add(arithmetic.load(b.y), arithmetic.load(b.dy)));
        } else if (i == 1)
            b.y = enemy().position.y;
        else if (i == 2)
            b.x = enemy().position.x;
        else {
            b.x = world.player.position.x;
            b.y = world.player.position.y;
            if (gt(arithmetic.load(b.maxRadius), arithmetic.load(b.extent)))
                b.extent = arithmetic.store(arithmetic.add(arithmetic.load(b.extent), arithmetic.constant(1.0)));
        }
        if (b.kind() == ShapeKind::Horizontal) {
            const auto color = packedColor(255, 255, 255);
            const auto y2 = extended::convert(arithmetic.load(b.y)) + 16u;
            const auto x2 =
                extended::convert(arithmetic.add(arithmetic.load(b.x), arithmetic.load(b.extent))) + 32u;
            const auto y1 = extended::convert(arithmetic.load(b.y)) + 16u;
            const auto x1 = extended::convert(arithmetic.load(b.x)) + 32u;
            actions.output.drawLine(x1, y1, x2, y2, color, 1);
        } else if (b.kind() == ShapeKind::Vertical) {
            const auto color = packedColor(255, 255, 255);
            const auto y2 =
                extended::convert(arithmetic.add(arithmetic.load(b.y), arithmetic.load(b.extent))) + 16u;
            const auto x2 = extended::convert(arithmetic.load(b.x)) + 32u;
            const auto y1 = extended::convert(arithmetic.load(b.y)) + 16u;
            const auto x1 = extended::convert(arithmetic.load(b.x)) + 32u;
            actions.output.drawLine(x1, y1, x2, y2, color, 1);
        } else if (b.kind() == ShapeKind::Circle) {
            const auto color = packedColor(255, 255, 255);
            const auto radius = extended::convert(arithmetic.load(b.extent));
            const auto y = extended::convert(arithmetic.load(b.y)) + 16u;
            const auto x = extended::convert(arithmetic.load(b.x)) + 32u;
            actions.output.drawCircle(x, y, radius, color, 0);
        }
    }
}

void Challenges::intersectGeometry() {
    auto& shapeCount = stage.integers[0];

    for (std::uint32_t i = 1; signedWord(i) <= signedWord(shapeCount - 1u); ++i) {
        Shape a(world.enemies.enemies[i]);
        if (a.active != 1) continue;
        for (std::uint32_t j = i + 1; signedWord(j) <= signedWord(shapeCount); ++j) {
            Shape b(world.enemies.enemies[j]);
            if (b.active != 1) continue;
            std::uint64_t xs[2]{fp::bits(-99999.0), fp::bits(-99999.0)}, ys[2]{};
            const auto circleLine = [&](const Shape& circle, const Shape& line, bool horizontal) {
                const auto delta =
                    arithmetic.store(arithmetic.sub(arithmetic.load((horizontal ? line.y : line.x)),
                                                    arithmetic.load((horizontal ? circle.y : circle.x))));
                const auto absolute = extended::absolute(delta);
                if (!le(arithmetic.load(absolute), arithmetic.load(circle.extent))) return;
                const auto again = extended::absolute(delta);
                const auto angle = arcCosine(
                    arithmetic.store(arithmetic.div(arithmetic.load(again), arithmetic.load(circle.extent))));
                const auto zero = arithmetic.load(0);
                const auto base = horizontal ? (le(zero, arithmetic.load(delta)) ? fp::bits(angle::halfPi)
                                                                                 : fp::bits(-angle::halfPi))
                                             : (le(zero, arithmetic.load(delta)) ? 0 : fp::bits(angle::pi));
                for (unsigned k = 0; k < 2; ++k) {
                    auto theta =
                        arithmetic.store(k == 0 ? arithmetic.add(arithmetic.load(base), arithmetic.load(angle))
                                                : arithmetic.sub(arithmetic.load(base), arithmetic.load(angle)));
                    auto value = extended::cosine(theta);
                    xs[k] = arithmetic.store(arithmetic.add(arithmetic.mul(value, arithmetic.load(circle.extent)),
                                                            arithmetic.load(circle.x)));
                    theta =
                        arithmetic.store(k == 0 ? arithmetic.add(arithmetic.load(base), arithmetic.load(angle))
                                                : arithmetic.sub(arithmetic.load(base), arithmetic.load(angle)));
                    value = extended::sine(theta);
                    ys[k] = arithmetic.store(arithmetic.add(arithmetic.mul(value, arithmetic.load(circle.extent)),
                                                            arithmetic.load(circle.y)));
                }
            };
            if (a.kind() == ShapeKind::Horizontal) {
                if (b.kind() == ShapeKind::Vertical) {
                    xs[0] = b.x;
                    ys[0] = a.y;
                } else if (b.kind() == ShapeKind::Circle)
                    circleLine(b, a, true);
            } else if (a.kind() == ShapeKind::Vertical) {
                if (b.kind() == ShapeKind::Horizontal) {
                    xs[0] = a.x;
                    ys[0] = b.y;
                } else if (b.kind() == ShapeKind::Circle)
                    circleLine(b, a, false);
            } else if (a.kind() == ShapeKind::Circle) {
                if (b.kind() == ShapeKind::Horizontal)
                    circleLine(a, b, true);
                else if (b.kind() == ShapeKind::Vertical)
                    circleLine(a, b, false);
            }
            for (unsigned k = 0; k < 2; ++k)
                if (ge(arithmetic.load(xs[k]), arithmetic.constant(0.0)) &&
                    ge(arithmetic.constant(384.0), arithmetic.load(xs[k])) &&
                    ge(arithmetic.load(ys[k]), arithmetic.constant(0.0)) &&
                    ge(arithmetic.constant(448.0), arithmetic.load(ys[k])))
                    emit({{BulletKind::Bead, 0, {{255, 255, 255}}, 0, 255, 1},
                          xs[k],
                          ys[k],
                          1,
                          0,
                          fp::bits(1.5),
                          0,
                          0,
                          LaunchPattern::Straight});
        }
    }
}

}
