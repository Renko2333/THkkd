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
    using Handle = std::uint32_t;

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
        if (p.kind < assets.projectiles.size()) {
            const auto& images = assets.projectiles[p.kind];
            layers(p, images[0], images[1], scale, angle);
        } else {
            switch (p.kind) {
            case 30: layers(p, world.stage.part, assets.items[0], scale, angle); break;
            case 31: layers(p, assets.items[3], assets.items[4], scale, angle); break;
            case 32: layers(p, assets.items[7], 0, scale, angle); break;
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
    ProjectilePainter(const GameState& w, RenderQueue& queue)
        : world(w), assets(w.assets), q(queue), sprites(queue, w.shake) {}

    void flying(const Projectile& p) const {
        const auto angle = fp::real(p.angle);
        const auto& t = assets.projectiles;
        switch (p.kind) {
        case 1:
        case 33: needle(p, angle, p.kind == 33); break;
        case 5: colored(p, t[5][0], 1, angle); break;
        case 14:
        case 15: colored(p, t[p.kind - 4][0], 1, angle); break;
        case 17: layers(p, t[17][0], t[17][1], fp::real(p.scale), angle); break;
        case 18: ball(p, 1.5, angle, 1.5); break;
        case 19: ball(p, 4, 0, 4.3); break;
        case 20:
            neutral();
            sprite(p, t[0][0], 1, 0);
            colored(p, t[0][1], 0.8, 0);
            break;
        case 21:
        case 23:
        case 24: {
            const auto size = !p.contactDisabled ? 1.0 : p.kind == 23 ? 0.5 : p.kind == 24 ? 4.0 : 1.0;
            if (p.kind != 21 || !p.contactDisabled) {
                neutral();
                sprite(p, t[0][1], size, 0);
            }
            colored(p, t[2][1], size * 0.25, 0);
            break;
        }
        case 22: {
            const auto enlarged = world.stage.index == 3 && world.stage.part == 3 &&
                                  world.stage.phase<Stage4Attack>() == Stage4Attack::Perspective;
            familiar(p, enlarged ? static_cast<float>(fp::real(world.stage.reals[0])) : 1.0);
            break;
        }
        case 25: star(p); break;
        case 26: ball(p, 3, angle, 3); break;
        case 27:
        case 28: orb(p, 1, angle, p.kind == 27); break;
        case 29: ring(p); break;
        case 30: ball(p, 2, angle, 2); break;
        case 31:
            tint(p);
            sprite(p, t[18][0], 1, angle);
            break;
        case 32: sprite(p, assets.players[p.counters[0]][0], 1, 0); break;
        case 34:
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
        case 35:
            tint(p);
            sprite(p, t[0][0], 1, angle);
            black();
            sprite(p, t[0][1], 1.1, angle);
            break;
        case 36:
            tint(p);
            sprite(p, t[4][0], 1, angle);
            black();
            sprite(p, t[4][1], 1, angle);
            break;
        case 37:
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
        case 0:
        case 3:
        case 10:
        case 12:
        case 16:
        case 21:
        case 23:
        case 24: layers(p, t[0][0], t[0][1], size, angle); break;
        case 1:
        case 11:
        case 25: layers(p, t[1][1], t[1][2], size, angle); break;
        case 5: colored(p, t[5][0], size, angle); break;
        case 14:
        case 15: colored(p, t[p.kind - 14][0], size, angle); break;
        case 17: layers(p, t[17][0], t[17][1], fp::real(p.scale), angle); break;
        case 18:
        case 26:
        case 30: {
            const auto rate = p.kind == 18 ? 0.05 : p.kind == 26 ? 0.1 : 0.06667;
            const auto growth = static_cast<float>(ticks * rate);
            ball(p, growth, angle, growth);
            break;
        }
        case 22:
            q.set_blend(1, pixel((ticks / 90.0f) * 255.0f));
            familiar(p, 1);
            break;
        case 27:
        case 28: orb(p, static_cast<float>(ticks * 0.05), angle, p.kind == 27); break;
        case 29: break;
        case 31: colored(p, t[18][0], static_cast<float>(ticks * 0.05), angle); break;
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
        case 1:
        case 33:
            fade();
            needle(p, angle, p.kind == 33);
            break;
        case 2:
            q.set_blend(p.blend, p.opacity);
            layers(p, t[2][0], t[2][1], size, angle);
            break;
        case 14: colored(p, t[10][0], size, angle); break;
        case 18: ball(p, 1.5f * size, 0, 1.5f * size); break;
        case 19: ball(p, 4 * size, 0, static_cast<float>(4.3 * size)); break;
        case 20:
            neutral();
            sprite(p, t[0][0], size, 0);
            colored(p, t[0][1], static_cast<float>(0.8 * size), 0);
            break;
        case 21:
        case 23:
        case 24:
            fade();
            colored(p, t[2][1], p.kind == 23 ? 0.125 : 0.25, 0);
            break;
        case 22:
            q.set_blend(1, pixel((1.0f - ticks / 90.0f) * 255.0f));
            familiar(p, 1);
            break;
        case 25:
            fade();
            star(p);
            break;
        case 27:
        case 28: orb(p, size, 0, p.kind == 27); break;
        case 29: break;
        default: standard(p, size, angle); break;
        }
    }
};
struct HotBulletMotionSlot {
    std::uint16_t index;
    float dx, dy;
};

inline void drawProjectiles(const GameState& world, RenderQueue& q, MotionTracker& motion, bool continuous) {
    ProjectilePainter painter(world, q);
    HotBulletMotionSlot pass2[1000];
    HotBulletMotionSlot pass3[1000];
    for (std::uint32_t group = 0; group < 3u; ++group) {
        const std::uint32_t base = group * 1000u;
        const std::uint32_t end = base + 1000u;
        std::uint32_t p2_count = 0, p3_count = 0;

        q.set_blend(0, 255);
        for (std::uint32_t i = base; i < end; ++i) {
            const auto& b = world.projectiles.bullets[i];
            const std::uint32_t state = b.state;
            if (state == 0u || state > 3u) {
                motion.bullets[i].valid = 0;
                continue;
            }
            const std::uint32_t kind = b.kind;
            const std::uint32_t id = b.slot;
            const double bx = fp::real(b.position.x);
            const double by = fp::real(b.position.y);
            const auto [dx, dy] =
                MotionTracker::step_coord(motion.bullets[i], bx, by, id, (state << 16) | kind, continuous);
            if (state == 1u) {
                const std::uint32_t blend = b.blend;
                const std::uint32_t alpha = b.opacity;
                if (blend == 0u) {
                    q.set_motion(dx, dy);
                    painter.flying(b);
                } else if (blend == 2u && alpha == 255u) {
                    pass2[p2_count++] = {static_cast<std::uint16_t>(i), dx, dy};
                } else {
                    pass3[p3_count++] = {static_cast<std::uint16_t>(i), dx, dy};
                }
            } else {
                pass3[p3_count++] = {static_cast<std::uint16_t>(i), dx, dy};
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
                const std::uint32_t state = b.state;
                q.set_motion(slot.dx, slot.dy);
                if (state == 1u) {
                    q.set_blend(static_cast<int>(b.blend), static_cast<int>(b.opacity));
                    painter.flying(world.projectiles.bullets[slot.index]);
                } else if (state == 2u) {
                    painter.appearing(b);
                } else if (state == 3u) {
                    painter.clearing(b);
                }
            }
        }
    }
    q.clear_motion();
    q.set_blend(0, 255);
}

}
