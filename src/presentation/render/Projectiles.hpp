#pragma once
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/FloatBits.hpp"
#include "presentation/render/StageSprites.hpp"
#include "presentation/render/MotionTracker.hpp"

namespace kaikeidou {
class ProjectilePainter {
    const GameState& world;
    const GameAssets& assets;
    RenderQueue& q;
    StageSprites sprites;
    float gridScroll;
    using Handle = std::uint32_t;

    static float gridMotion(const GameState& world, const MotionTracker& motion, bool continuous) {
        const auto& cell = world.projectiles.bullets.front();
        const auto& previous = motion.bullets.front();
        if (!continuous || cell.behavior != ProjectileBehavior::GridBlack || !previous.valid) return 0;
        constexpr double rowHeight = 48.0;
        const double dy = fp::real(cell.position.y) - previous.y;
        return static_cast<float>(dy < 0 ? dy + rowHeight : dy);
    }

    void tint(const Projectile& p) const { q.set_bright(p.color[0], p.color[1], p.color[2]); }
    void neutral() const { q.set_bright(254, 254, 254); }
    void black() const { q.set_bright(0, 0, 0); }
    void sprite(const Projectile& p, Handle image, double size, double angle) const {
        sprites.draw(fp::real(p.position.x), fp::real(p.position.y), size, angle, image);
    }
    void layers(const Projectile& p, Handle base, Handle highlight, double scale, double angle) const {
        tint(p);
        sprite(p, base, scale, angle);
        neutral();
        sprite(p, highlight, scale, angle);
    }
    void standard(const Projectile& p, double scale, double angle) const {
        if (unsigned(p.kind) < assets.projectiles.size()) {
            const auto& images = assets.projectiles[unsigned(p.kind)];
            layers(p, images[0], images[1], scale, angle);
        } else {
            switch (p.kind) {
            case BulletKind::HeavyOrb: layers(p, world.stage.part, assets.items[0], scale, angle); break;
            case BulletKind::Halo: layers(p, assets.items[3], assets.items[4], scale, angle); break;
            case BulletKind::PlayerImage: layers(p, assets.items[7], 0, scale, angle); break;
            default: neutral(); break;
            }
        }
    }
    void needle(const Projectile& p, double angle, bool inverted) const {
        const auto& frames = assets.projectiles[1];
        if (inverted)
            neutral();
        else
            black();
        sprite(p, frames[0], 1, angle);
        tint(p);
        sprite(p, frames[1], 1, angle);
        if (inverted)
            black();
        else
            neutral();
        sprite(p, frames[2], 1, angle);
    }
    void ball(const Projectile& p, double size, double angle, double halo) const {
        tint(p);
        sprite(p, assets.projectiles[1][0], halo, angle);
        sprite(p, assets.projectiles[2][0], size, angle);
        sprite(p, assets.projectiles[2][1], size, angle);
        neutral();
    }
    void orb(const Projectile& p, double size, double angle, bool inner) const {
        if (inner)
            q.set_bright(96, 96, 96);
        else
            neutral();
        sprite(p, assets.projectiles[2][1], static_cast<float>(0.9 * size), angle);
        if (inner) {
            tint(p);
            sprite(p, assets.projectiles[1][0], size, angle);
            sprite(p, assets.projectiles[2][0], size, angle);
            neutral();
        }
    }
    void colored(const Projectile& p, Handle image, double scale, double angle) const {
        tint(p);
        sprite(p, image, scale, angle);
        neutral();
    }
    void familiar(const Projectile& p, double size) const {
        sprite(p, assets.bosses[8][p.counters[0] * 4 + p.animationFrame], size, 0);
    }
    void star(const Projectile& p) const {
        using namespace crt_sse2;
        const auto x = static_cast<float>(real(p.position.x) + 32.0);
        const auto y = static_cast<float>(real(p.position.y) + 16.0);
        double angle = real(p.values[0]);
        const auto triangle = [&](double radius, unsigned color) {
            constexpr double offset[]{0, 2.0943951023932, 4.1887902047864};
            int vx[3], vy[3];
            for (unsigned i = 0; i < 3; ++i) {
                const auto theta = bits(i ? static_cast<float>(angle + offset[i]) : angle);
                const auto sin = real(sine_bits(theta)), cos = real(cosine_bits(theta));
                vx[i] = pixel(static_cast<float>(cos * radius) + x);
                vy[i] = pixel(static_cast<float>(sin * radius) + y);
            }
            q.draw_triangle(vx[0], vy[0], vx[1], vy[1], vx[2], vy[2], color, 1);
        };
        const auto color = (p.color[0] << 16) | (p.color[1] << 8) | p.color[2];
        triangle(16, color);
        angle = static_cast<float>(angle + 3.1415926535898);
        triangle(16, color);
        triangle(13, 0xffffff);
        angle = static_cast<float>(angle + 3.1415926535898);
        triangle(13, 0xffffff);
    }
    void ring(const Projectile& p) const {
        if (p.counters[0] != 0 && p.counters[0] != 2) return;
        const auto color = p.counters[0] ? 0xff00ff : 0xffff;
        const auto age = static_cast<int>(p.age);
        const auto t = age > 29 ? 60 - age : age;
        const auto radius = static_cast<float>(t * fp::real(p.values[0])) / 30.0f;
        const auto x = static_cast<unsigned>(pixel(fp::real(p.position.x))) + 32u;
        const auto y = static_cast<unsigned>(pixel(fp::real(p.position.y))) + 16u;
        for (int i = -7; i <= 7; ++i)
            q.draw_circle(x, y, pixel(radius + i), color, 0);
    }

public:
    ProjectilePainter(const GameState& w, RenderQueue& queue, const MotionTracker& motion, bool continuous)
        : world(w), assets(w.assets), q(queue), sprites(queue, w.shake),
          gridScroll(gridMotion(w, motion, continuous)) {}

    void flying(const Projectile& p) const {
        const auto angle = fp::real(p.angle);
        const auto& t = assets.projectiles;
        switch (p.kind) {
        case BulletKind::Round:
        case BulletKind::InvertedRound: needle(p, angle, p.kind == BulletKind::InvertedRound); break;
        case BulletKind::Disc: colored(p, t[5][0], 1, angle); break;
        case BulletKind::SolidRice:
        case BulletKind::SolidOval: colored(p, t[p.kind == BulletKind::SolidRice ? 10 : 11][0], 1, angle); break;
        case BulletKind::Panel: layers(p, t[17][0], t[17][1], fp::real(p.scale), angle); break;
        case BulletKind::LargeOrb: ball(p, 1.5, angle, 1.5); break;
        case BulletKind::ColossalOrb: ball(p, 4, 0, 4.3); break;
        case BulletKind::InsetPellet:
            neutral();
            sprite(p, t[0][0], 1, 0);
            colored(p, t[0][1], 0.8, 0);
            break;
        case BulletKind::Core:
        case BulletKind::SmallCore:
        case BulletKind::LargeCore: {
            const auto size = !p.contactDisabled                ? 1.0
                              : p.kind == BulletKind::SmallCore ? 0.5
                              : p.kind == BulletKind::LargeCore ? 4.0
                                                                : 1.0;
            if (p.kind != BulletKind::Core || !p.contactDisabled) {
                neutral();
                sprite(p, t[0][1], size, 0);
            }
            colored(p, t[2][1], size * 0.25, 0);
            break;
        }
        case BulletKind::Familiar: {
            const auto enlarged = world.stage.index == 3 && world.stage.part == 3 &&
                                  world.stage.phase<Stage4Attack>() == Stage4Attack::Perspective;
            familiar(p, enlarged ? static_cast<float>(fp::real(world.stage.reals[0])) : 1.0);
            break;
        }
        case BulletKind::Hexagram: star(p); break;
        case BulletKind::GiantOrb: ball(p, 3, angle, 3); break;
        case BulletKind::InnerOrb:
        case BulletKind::OuterOrb:
            q.set_motion(0, gridScroll);
            orb(p, 1, angle, p.kind == BulletKind::InnerOrb);
            break;
        case BulletKind::PulseRing: ring(p); break;
        case BulletKind::HeavyOrb: ball(p, 2, angle, 2); break;
        case BulletKind::Halo:
            tint(p);
            sprite(p, t[18][0], 1, angle);
            break;
        case BulletKind::PlayerImage: sprite(p, assets.players[p.counters[0]][0], 1, 0); break;
        case BulletKind::Oxygen:
            if (p.animationFrame) {
                neutral();
                sprite(p, assets.items[6], 1, 0);
                break;
            }
            q.set_bright(64, 64, 64);
            sprite(p, t[0][0], 1, angle);
            black();
            sprite(p, t[0][1], 1.1, angle);
            break;
        case BulletKind::DarkPellet:
            tint(p);
            sprite(p, t[0][0], 1, angle);
            black();
            sprite(p, t[0][1], 1.1, angle);
            break;
        case BulletKind::DarkBead:
            tint(p);
            sprite(p, t[4][0], 1, angle);
            black();
            sprite(p, t[4][1], 1, angle);
            break;
        case BulletKind::DarkHalo:
            black();
            sprite(p, t[18][0], 1, angle);
            break;
        default: standard(p, 1, angle); break;
        }
    }

    void appearing(const Projectile& p) const {
        const auto angle = fp::real(p.angle);
        const auto ticks = static_cast<int>(p.transitionTicks);
        const auto size = static_cast<float>(3.0 - static_cast<float>(ticks * 0.2));
        q.set_blend(p.blend, pixel(static_cast<int>(p.opacity) * (ticks / 10.0f)));
        const auto& t = assets.projectiles;
        switch (p.kind) {
        case BulletKind::Pellet:
        case BulletKind::Stud:
        case BulletKind::Rice:
        case BulletKind::Petal:
        case BulletKind::Tile:
        case BulletKind::Core:
        case BulletKind::SmallCore:
        case BulletKind::LargeCore: layers(p, t[0][0], t[0][1], size, angle); break;
        case BulletKind::Round:
        case BulletKind::Oval:
        case BulletKind::Hexagram: layers(p, t[1][1], t[1][2], size, angle); break;
        case BulletKind::Disc: colored(p, t[5][0], size, angle); break;
        case BulletKind::SolidRice:
        case BulletKind::SolidOval: colored(p, t[p.kind == BulletKind::SolidRice ? 0 : 1][0], size, angle); break;
        case BulletKind::Panel: layers(p, t[17][0], t[17][1], fp::real(p.scale), angle); break;
        case BulletKind::LargeOrb:
        case BulletKind::GiantOrb:
        case BulletKind::HeavyOrb: {
            const auto rate = p.kind == BulletKind::LargeOrb   ? 0.05
                              : p.kind == BulletKind::GiantOrb ? 0.1
                                                               : 0.06667;
            const auto growth = static_cast<float>(ticks * rate);
            ball(p, growth, angle, growth);
            break;
        }
        case BulletKind::Familiar:
            q.set_blend(1, pixel((ticks / 90.0f) * 255.0f));
            familiar(p, 1);
            break;
        case BulletKind::InnerOrb:
        case BulletKind::OuterOrb:
            orb(p, static_cast<float>(ticks * 0.05), angle, p.kind == BulletKind::InnerOrb);
            break;
        case BulletKind::PulseRing: break;
        case BulletKind::Halo: colored(p, t[18][0], static_cast<float>(ticks * 0.05), angle); break;
        default: standard(p, size, angle); break;
        }
    }
    void clearing(const Projectile& p) const {
        const auto angle = fp::real(p.angle);
        const auto ticks = static_cast<int>(p.transitionTicks);
        const auto size = 1.0f - static_cast<float>(ticks * 0.1);
        const auto fade = [&] {
            q.set_blend(p.blend, pixel(static_cast<int>(p.opacity) * (1.0f - ticks / 10.0f)));
        };
        const auto& t = assets.projectiles;
        switch (p.kind) {
        case BulletKind::Round:
        case BulletKind::InvertedRound:
            fade();
            needle(p, angle, p.kind == BulletKind::InvertedRound);
            break;
        case BulletKind::Orb:
            q.set_blend(p.blend, p.opacity);
            layers(p, t[2][0], t[2][1], size, angle);
            break;
        case BulletKind::SolidRice: colored(p, t[10][0], size, angle); break;
        case BulletKind::LargeOrb: ball(p, 1.5f * size, 0, 1.5f * size); break;
        case BulletKind::ColossalOrb: ball(p, 4 * size, 0, static_cast<float>(4.3 * size)); break;
        case BulletKind::InsetPellet:
            neutral();
            sprite(p, t[0][0], size, 0);
            colored(p, t[0][1], static_cast<float>(0.8 * size), 0);
            break;
        case BulletKind::Core:
        case BulletKind::SmallCore:
        case BulletKind::LargeCore:
            fade();
            colored(p, t[2][1], p.kind == BulletKind::SmallCore ? 0.125 : 0.25, 0);
            break;
        case BulletKind::Familiar:
            q.set_blend(1, pixel((1.0f - ticks / 90.0f) * 255.0f));
            familiar(p, 1);
            break;
        case BulletKind::Hexagram:
            fade();
            star(p);
            break;
        case BulletKind::InnerOrb:
        case BulletKind::OuterOrb: orb(p, size, 0, p.kind == BulletKind::InnerOrb); break;
        case BulletKind::PulseRing: break;
        default: standard(p, size, angle); break;
        }
    }
};
struct HotBulletMotionSlot {
    std::uint16_t index;
    float dx, dy;
};

inline void drawProjectiles(const GameState& world, RenderQueue& q, MotionTracker& motion, bool continuous) {
    ProjectilePainter painter(world, q, motion, continuous);
    HotBulletMotionSlot pass2[ProjectilePools::groupSize];
    HotBulletMotionSlot pass3[ProjectilePools::groupSize];
    for (std::uint32_t group = 0; group < ProjectilePools::groupCount; ++group) {
        const std::uint32_t base = group * ProjectilePools::groupSize;
        const std::uint32_t end = base + ProjectilePools::groupSize;
        std::uint32_t p2_count = 0, p3_count = 0;

        q.set_blend(0, 255);
        for (std::uint32_t i = base; i < end; ++i) {
            const auto& b = world.projectiles.bullets[i];
            if (!b.occupied()) {
                motion.bullets[i].valid = 0;
                continue;
            }
            const auto kind = static_cast<unsigned>(b.kind);
            const std::uint32_t id = b.slot;
            const double bx = fp::real(b.position.x);
            const double by = fp::real(b.position.y);
            const auto [dx, dy] = MotionTracker::step_coord(
                motion.bullets[i], bx, by, id, (static_cast<unsigned>(b.phase) << 16) | kind, continuous);
            switch (b.layer()) {
            case BulletLayer::Base:
                q.set_motion(dx, dy);
                painter.flying(b);
                break;
            case BulletLayer::Additive: pass2[p2_count++] = {static_cast<std::uint16_t>(i), dx, dy}; break;
            case BulletLayer::Overlay: pass3[p3_count++] = {static_cast<std::uint16_t>(i), dx, dy}; break;
            }
        }

        if (p2_count > 0u) {
            q.set_blend(2, 255);
            for (std::uint32_t k = 0; k < p2_count; ++k) {
                const auto& slot = pass2[k];
                q.set_motion(slot.dx, slot.dy);
                painter.flying(world.projectiles.bullets[slot.index]);
            }
        }

        if (p3_count > 0u) {
            for (std::uint32_t k = 0; k < p3_count; ++k) {
                const auto& slot = pass3[k];
                const auto& b = world.projectiles.bullets[slot.index];
                q.set_motion(slot.dx, slot.dy);
                if (b.flying()) {
                    q.set_blend(static_cast<int>(b.blend), static_cast<int>(b.opacity));
                    painter.flying(world.projectiles.bullets[slot.index]);
                } else if (b.phase == BulletPhase::Appearing) {
                    painter.appearing(b);
                } else {
                    painter.clearing(b);
                }
            }
        }
    }
    q.clear_motion();
    q.set_blend(0, 255);
}

}
