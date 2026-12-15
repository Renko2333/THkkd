#pragma once
#include "presentation/render/StageSprites.hpp"
#include "simulation/player/Loadout.hpp"
#include "game/session/GameHost.hpp"

namespace kaikeidou {
class ShotPainter {
    const GameState& world;
    const StageSprites sprites;
    RenderQueue& queue;
    const unsigned count;
    const int ticks;
    const unsigned character, weapon;

    void draw(const Position& position, double scale, double angle, unsigned image) const {
        sprites.draw(crt_sse2::real(position.x), crt_sse2::real(position.y), scale, angle, image);
    }

    void weaponShots(unsigned capacity, double scale, bool rotated) const {
        const auto image = world.assets.weaponShots[character][weapon];
        for (unsigned i = 0; i < capacity; ++i) {
            const auto& shot = world.shots.weapon[i];
            if (static_cast<int>(shot.active) > 0)
                draw(shot.position, scale, rotated ? crt_sse2::real(shot.angle) : 0, image);
        }
    }

    void lasers() const {
        queue.set_blend(2, 255);
        const auto image = world.assets.weaponShots[character][weapon];
        for (unsigned i = 0; i < count; ++i) {
            const auto& option = world.options.options[i];
            const auto x = crt_sse2::real(option.position.x);
            const auto top = static_cast<float>(crt_sse2::real(option.position.y) - 8.0);
            for (int segment = 0;; ++segment) {
                const auto y = top - static_cast<float>(segment * 16);
                if (!(y >= -8.0f)) break;
                const auto level = (ticks - segment) % 32 * 8;
                queue.set_bright(level, level, level);
                sprites.draw(x, y, 1, 0, image);
            }
        }
        queue.set_bright(254, 254, 254);
        queue.set_blend(0, 255);
    }

    void threeColors(bool fill) const {
        constexpr unsigned colors[]{0x801010, 0x108010, 0x101080};
        queue.set_blend(2, 255);
        for (unsigned i = 0; i < 3; ++i) {
            const auto& position = world.options.options[i].position;
            queue.draw_circle(pixel(crt_sse2::real(position.x)), pixel(crt_sse2::real(position.y)), 64, colors[i],
                              fill);
        }
        queue.set_blend(0, 255);
        const auto& images = world.assets.projectiles[16];
        for (const auto& shot : world.shots.weapon) {
            if (static_cast<int>(shot.active) < 1) continue;
            switch (shot.phase) {
            case 0: queue.set_bright(255, 0, 0); break;
            case 1: queue.set_bright(0, 223, 0); break;
            case 2: queue.set_bright(32, 32, 255); break;
            }
            draw(shot.position, 1, -1.5707963267949, images[0]);
            queue.set_bright(254, 254, 254);
            draw(shot.position, 1, -1.5707963267949, images[1]);
        }
        queue.set_bright(254, 254, 254);
    }

    void rings(bool firing) const {
        queue.set_blend(2, 255);
        const auto x = pixel(crt_sse2::real(world.player.position.x)) + 32;
        const auto y = pixel(crt_sse2::real(world.player.position.y)) + 16;
        for (unsigned i = 0; i < count; ++i) {
            const auto radius = crt_sse2::real(world.options.options[i].offset.y);
            if (firing) {
                const auto inner = pixel(static_cast<float>(radius - 7.5));
                for (int step = 0; step < 16; ++step)
                    queue.draw_circle(x, y, inner + step, 0x606060, 0);
            } else
                queue.draw_circle(x, y, pixel(radius), 0x606060, 0);
        }
        queue.set_blend(0, 255);
    }

    void spinningShots() const {
        const auto angle = static_cast<float>(ticks * 0.1);
        for (unsigned layer = 0; layer < 2; ++layer) {
            const auto image = world.assets.weaponShots[character][layer + 1];
            for (unsigned i = 0; i < 16; ++i) {
                const auto& shot = world.shots.weapon[i];
                if (static_cast<int>(shot.active) < 1) continue;
                queue.set_blend(layer + 1, 255);
                draw(shot.position, crt_sse2::real(shot.scale), angle, image);
            }
        }
        queue.set_blend(0, 255);
    }

    void options() const {
        if (!count) return;
        double scale = 1, angle = 0;
        if (character == 0)
            angle = static_cast<float>(ticks * 0.1);
        else {
            const auto phase = crt_sse2::bits(static_cast<float>(ticks * 0.05));
            const auto pulse = std::abs(crt_sse2::real(crt_sse2::sine_bits(phase)));
            scale = static_cast<float>(static_cast<float>(pulse * 0.4) + 0.8);
        }
        const auto image = world.assets.options[character][weapon];
        for (unsigned i = 0; i < count; ++i)
            draw(world.options.options[i].position, scale, angle, image);
    }

public:
    ShotPainter(const GameState& state, RenderQueue& output)
        : world(state), sprites(output, world.shake), queue(output), count(world.player.power / 100),
          ticks(world.player.animationTicks), character(world.stage.character),
          weapon(world.options_context.weapon) {}

    void paint(const GameHost& host) const {
        for (const auto& shot : world.shots.common)
            if (static_cast<int>(shot.active) > 0) draw(shot.position, 1, 0, world.assets.primaryShots[character]);
        const auto firing = [&] { return !world.dialogue.fields.line && host.input_count(world.fire.fire_binding); };
        switch (loadout(character, weapon)) {
        case Loadout::ReimuA:
        case Loadout::MarisaA: weaponShots(40, 1, false); break;
        case Loadout::ReimuB:
            queue.set_blend(2, 255);
            weaponShots(80, 0.8, true);
            queue.set_blend(0, 255);
            break;
        case Loadout::ReimuC:
        case Loadout::MarisaC: weaponShots(40, 1, true); break;
        case Loadout::MarisaB:
            if (firing()) lasers();
            break;
        case Loadout::SanaeA:
            return threeColors(firing() && !host.input_count(world.fire.slow_binding) && world.player.power >= 100);
        case Loadout::SanaeB: return rings(firing());
        case Loadout::SanaeC: spinningShots(); break;
        }
        options();
    }
};
}
