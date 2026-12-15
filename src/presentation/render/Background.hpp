#pragma once
#include "presentation/render/Mesh.hpp"
#include "presentation/render/StageSprites.hpp"

namespace kaikeidou {
class StageBackground {
    const GameState& world;
    RenderQueue& queue;
    const StageSprites sprites;
    const StageResourceContext& images;
    const unsigned stage, part, phase;
    const int frame;
    const int brightness;
    const int left, top;

    double real(unsigned index) const { return crt_sse2::real(images.reals[index]); }
    void tile(unsigned index, int x = 0, int y = 0, bool transparent = false) const {
        queue.draw_graph(left + x, top + y, images.handles[index], transparent);
    }
    void sprite(unsigned index, double x, double y, double scale, double angle, bool transparent = false) const {
        sprites.draw(x, y, scale, angle, images.handles[index], transparent);
    }
    void restoreBrightness() const { queue.set_bright(brightness, brightness, brightness); }
    void tint(double red, double green, double blue) const {
        const auto intensity = [this](double channel) { return pixel(static_cast<float>(brightness * channel)); };
        queue.set_bright(intensity(red), intensity(green), intensity(blue));
    }
    void ocean() const {
        const auto layer = images.integers[0], opacity = images.integers[1];
        if (!layer) return tile(2);
        tint(0.1, 0.7, 1);
        if (layer == 3 || layer == 4)
            tile(4);
        else
            tile(3, 0, 0, true);
        if (layer == 1 || layer == 3 || layer == 5) {
            if (layer == 1) restoreBrightness();
            queue.set_blend(1, opacity);
            if (layer == 1)
                tile(2);
            else if (layer == 3)
                tile(3, 0, 0, true);
            else
                tile(4);
            queue.set_blend(0, 255);
        }
        restoreBrightness();
    }
    void extra() const {
        if (static_cast<int>(part) > 1 || static_cast<int>(phase) > 3)
            return drawBackgroundMeshes(world.meshes, queue);
        switch (images.integers[3]) {
        case 0: tint(1, 0.2, 0.2); break;
        case 1: tint(1, 1, 0); break;
        case 2: tint(0.2, 1, 0.2); break;
        case 3: tint(0, 1, 1); break;
        case 4: tint(0.2, 0.2, 1); break;
        case 5: tint(1, 0, 1); break;
        }
        tile(0, images.integers[0], pixel(real(0)));
        tile(5, images.integers[1], pixel(real(1)));
        restoreBrightness();
    }
    void scenery() const {
        switch (stage) {
        case 0: tile(0); break;
        case 1: ocean(); break;
        case 2:
            tint(0.8, 1, 1);
            tile(0);
            restoreBrightness();
            break;
        case 3: tile(0, 0, pixel(real(0))); break;
        case 4:
        case 5: drawBackgroundMeshes(world.meshes, queue); break;
        case 6: extra(); break;
        }
    }
    void scroll() const {
        tint(0.02, 0.1, 0);
        tile(1, 0, 0, true);
        for (unsigned i = 0; i < 2; ++i) {
            const auto y = real(i);
            const auto fraction = y > 0 ? static_cast<float>(y / 648.0) : 0.0f;
            tint(static_cast<float>(fraction * 0.55), 0.3,
                 static_cast<float>(0.1 - static_cast<float>(fraction * 0.1)));
            sprite(2 + i, 192, y, 1, 0, true);
        }
        restoreBrightness();
    }
    void wave(unsigned first, unsigned displacement) const {
        queue.set_blend(2, 64);
        sprite(first, 192 + real(displacement), 224, 1.024, 0);
        sprite(first + 1, 192 - real(displacement), 224, 1.024, 0);
        queue.set_blend(0, 255);
    }
    void vortex() const {
        tint(real(7), real(8), real(9));
        const auto image = world.assets.projectiles[18][0];
        const auto layer = [&](double x, double y, double scale, double speed) {
            sprites.draw(x, y, scale, static_cast<float>(frame * speed), image);
        };
        if (world.lifecycle.character == 2) {
            layer(192, 144, 12, -0.0033);
            layer(192, 304, 12, -0.006);
            layer(232, 224, 12, 0.005);
            layer(152, 224, 12, 0.008);
        } else {
            layer(192, 224, 6, -0.0033);
            layer(192, 224, 4, 0.005);
        }
        restoreBrightness();
    }
    void spellBackground() const {
        const bool omni = stage == 7;
        const auto scene = omni ? part : stage;
        switch (scene) {
        case 0: scroll(); break;
        case 1:
            tint(0.1, 0.1, 0.5);
            tile(0, 0, 0, true);
            restoreBrightness();
            queue.set_blend(2, 255);
            sprite(1, 192, 224, 1.2, real(0), true);
            queue.set_blend(0, 255);
            break;
        case 2:
            if (omni || part == 1)
                tile(1);
            else {
                tint(0.8, 0.2, 0.5);
                tile(2);
                restoreBrightness();
            }
            break;
        case 3:
            if (omni) {
                tint(0.4, 0.2, 0.3);
                tile(2);
                restoreBrightness();
            } else
                wave(1, 2);
            break;
        case 4:
            if (omni)
                wave(1, 2);
            else {
                tint(real(10), real(11), real(12));
                sprite(0, 192, 224, 1, 0);
                restoreBrightness();
            }
            break;
        case 5:
            if (omni) {
                tint(real(10), real(11), real(12));
                sprite(0, 192, 224, 1, 0);
                restoreBrightness();
            } else if (part != 1) {
                tint(0.3, 0.3, 0.3);
                tile(3, -160, -80);
                restoreBrightness();
            } else if (phase == 1)
                wave(5, 6);
            else {
                tint(0.5, 0.5, 0.5);
                sprite(4, 192, 224, 1, 0);
                restoreBrightness();
            }
            break;
        case 6:
            if (omni) {
                queue.set_blend(2, 76);
                tile(3, -160, -80);
                queue.set_blend(0, 255);
            } else if (part == 1) {
                tint(0.3, 0.3, 0.3);
                tile(4, -160, -80);
                restoreBrightness();
            } else if (phase == 17)
                vortex();
            else {
                queue.set_blend(1, 32);
                tile(3, pixel(real(2)), pixel(real(3)));
                if (phase != 16) sprites.draw(157, 174, 1, 0, world.assets.bossPortraits[7][0]);
                queue.set_blend(0, 255);
            }
            break;
        case 7:
            queue.set_blend(2, 255);
            tint(real(7), real(8), real(9));
            tile(3, pixel(real(2)), pixel(real(3)));
            restoreBrightness();
            queue.set_blend(0, 255);
            break;
        }
    }

    void circles() const {
        const auto& visual = world.boss_presentation;
        const auto& markers = world.assets.bossMarkers;
        queue.set_blend(2, 255);
        if (world.boss_phase.spell_overlay) {
            const auto& ring = visual.spell_ring_reals;
            for (int i = 0; i < 2; ++i)
                sprites.draw(crt_sse2::real(ring[0]), crt_sse2::real(ring[1]), crt_sse2::real(ring[2]),
                             static_cast<float>(frame * 0.5), markers[1]);
        }
        if (visual.entry_state) {
            const auto& entry = visual.entry_reals;
            const auto angle =
                static_cast<float>(static_cast<float>(crt_sse2::real(entry[1]) * 3.1415926535898) / 180.0);
            const auto scale = [&] {
                if (visual.entry_state == 2 || visual.entry_state == 4) {
                    const auto sine = crt_sse2::real(crt_sse2::sine_bits(entry[2]));
                    return static_cast<float>(sine * 0.14) + 1.0f;
                }
                const auto amount = crt_sse2::real(entry[0]);
                return static_cast<float>(amount * 0.01) + static_cast<float>(amount * 0.0014);
            }();
            const auto marker = [&](std::uint64_t x, std::uint64_t y) {
                sprites.draw(crt_sse2::real(x), crt_sse2::real(y), scale, angle, markers[0]);
            };
            const auto enemy = [&](std::uint32_t slot) -> const Enemy& {
                return slot == UINT32_MAX ? world.boss_stage.enemy_prefix : world.enemies.enemies[slot];
            };
            if (visual.entry_state == 4)
                marker(world.patterns.reals[0], world.patterns.reals[1]);
            else if (visual.entry_timer && (visual.entry_state == 1 || visual.entry_state == 2)) {
                for (unsigned i = 2; i <= 4; ++i) {
                    const auto& target = enemy(world.patterns.integers[i]);
                    if (visual.entry_state == 1 || target.active == 1) marker(target.position.x, target.position.y);
                }
            } else {
                const auto& target = enemy(world.boss_phase.boss_index);
                marker(target.position.x, target.position.y);
            }
        }
        queue.set_blend(0, 255);
    }

public:
    StageBackground(const GameState& state, RenderQueue& output)
        : world(state), queue(output), sprites(output, state.shake), images(state.resources),
          stage(state.lifecycle.stage), part(state.lifecycle.part), phase(state.lifecycle.subphase),
          frame(state.patterns.game_frame), brightness(static_cast<std::uint8_t>(state.lifecycle.flash)),
          left(32 + pixel(sprites.horizontal)), top(16 + pixel(sprites.vertical)) {}
    void paint() const {
        if (world.savedata.options[3]) {
            queue.set_area(left, top, left + 384, top + 448);
            if (world.lifecycle.boss_state == 2 || stage == 7)
                spellBackground();
            else
                scenery();
            queue.set_area(0, 0, 640, 480);
        }
        circles();
    }
};
}
