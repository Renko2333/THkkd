#pragma once
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/math/FloatBits.hpp"
#include "presentation/render/Mesh.hpp"
#include "presentation/render/StageSprites.hpp"

namespace kaikeidou {
class StageBackground {
    const GameState& world;
    RenderQueue& queue;
    const StageSprites sprites;
    const BackgroundState& images;
    const unsigned stage, part, phase;
    const int frame;
    const int brightness;
    const int left, top;

    void tile(unsigned index, int x = 0, int y = 0, bool transparent = false) const {
        queue.draw_graph(left + x, top + y, world.layers[index], transparent);
    }
    void sprite(unsigned index, double x, double y, double scale, double angle, bool transparent = false) const {
        sprites.draw(x, y, scale, angle, world.layers[index], transparent);
    }
    void restoreBrightness() const { queue.set_bright(brightness, brightness, brightness); }
    void tint(double red, double green, double blue) const {
        const auto intensity = [this](double channel) { return pixel(static_cast<float>(brightness * channel)); };
        queue.set_bright(intensity(red), intensity(green), intensity(blue));
    }
    void tint(const BackgroundState::Tint& color) const {
        tint(fp::real(color[0]), fp::real(color[1]), fp::real(color[2]));
    }
    void ocean() const {
        const auto layer = images.oceanLayer();
        const auto opacity = images.oceanTicks();
        if (layer == OceanLayer::Approach) return tile(2);
        tint(0.1, 0.7, 1);
        if (layer == OceanLayer::FadeToB || layer == OceanLayer::OceanB)
            tile(4);
        else
            tile(3, 0, 0, true);
        if (layer == OceanLayer::FadeIn || layer == OceanLayer::FadeToB || layer == OceanLayer::FadeToA) {
            if (layer == OceanLayer::FadeIn) restoreBrightness();
            queue.set_blend(1, opacity);
            if (layer == OceanLayer::FadeIn)
                tile(2);
            else if (layer == OceanLayer::FadeToB)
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
        switch (images.palette()) {
        case 0: tint(1, 0.2, 0.2); break;
        case 1: tint(1, 1, 0); break;
        case 2: tint(0.2, 1, 0.2); break;
        case 3: tint(0, 1, 1); break;
        case 4: tint(0.2, 0.2, 1); break;
        case 5: tint(1, 0, 1); break;
        }
        tile(0, images.scrollX(0), pixel(fp::real(images.scrollY(0))));
        tile(5, images.scrollX(1), pixel(fp::real(images.scrollY(1))));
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
        case 3: tile(0, 0, pixel(fp::real(images.depth()))); break;
        case 4:
        case 5: drawBackgroundMeshes(world.meshes, queue); break;
        case 6: extra(); break;
        }
    }
    void scroll() const {
        tint(0.02, 0.1, 0);
        tile(1, 0, 0, true);
        for (unsigned i = 0; i < 2; ++i) {
            const auto y = fp::real(images.scrollY(i));
            const auto fraction = y > 0 ? static_cast<float>(y / 648.0) : 0.0f;
            tint(static_cast<float>(fraction * 0.55), 0.3,
                 static_cast<float>(0.1 - static_cast<float>(fraction * 0.1)));
            sprite(2 + i, 192, y, 1, 0, true);
        }
        restoreBrightness();
    }
    void wave(unsigned first, std::uint64_t displacement) const {
        queue.set_blend(2, 64);
        sprite(first, 192 + fp::real(displacement), 224, 1.024, 0);
        sprite(first + 1, 192 - fp::real(displacement), 224, 1.024, 0);
        queue.set_blend(0, 255);
    }
    void vortex() const {
        tint(images.pilotTint);
        const auto image = world.assets.projectiles[18][0];
        const auto layer = [&](double x, double y, double scale, double speed) {
            sprites.draw(x, y, scale, static_cast<float>(frame * speed), image);
        };
        if (world.stage.loadout.character == 2) {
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
            sprite(1, 192, 224, 1.2, fp::real(images.oceanAngle()), true);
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
                wave(1, images.waveOffset());
            break;
        case 4:
            if (omni)
                wave(1, images.waveOffset());
            else {
                tint(images.spellTint);
                sprite(0, 192, 224, 1, 0);
                restoreBrightness();
            }
            break;
        case 5:
            if (omni) {
                tint(images.spellTint);
                sprite(0, 192, 224, 1, 0);
                restoreBrightness();
            } else if (part != 1) {
                tint(0.3, 0.3, 0.3);
                tile(3, -160, -80);
                restoreBrightness();
            } else if (phase == 1)
                wave(5, images.canalWaveOffset());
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
                tile(3, pixel(fp::real(images.orbitOffset().x)), pixel(fp::real(images.orbitOffset().y)));
                if (phase != 16) sprites.draw(157, 174, 1, 0, world.assets.bossPortraits[7][0]);
                queue.set_blend(0, 255);
            }
            break;
        case 7:
            queue.set_blend(2, 255);
            tint(images.pilotTint);
            tile(3, pixel(fp::real(images.orbitOffset().x)), pixel(fp::real(images.orbitOffset().y)));
            restoreBrightness();
            queue.set_blend(0, 255);
            break;
        }
    }

    void circles() const {
        const auto& visual = world.boss.animation;
        const auto& markers = world.assets.bossMarkers;
        queue.set_blend(2, 255);
        if (world.boss.attack.ringPhase) {
            const auto& ring = visual.ring;
            for (int i = 0; i < 2; ++i)
                sprites.draw(fp::real(ring.x), fp::real(ring.y), fp::real(ring.scale),
                             static_cast<float>(frame * 0.5), markers[1]);
        }
        if (visual.entryState) {
            const auto& entry = visual.entrance;
            const auto angle =
                static_cast<float>(static_cast<float>(fp::real(entry.angle) * 3.1415926535898) / 180.0);
            const auto scale = [&] {
                if (visual.entryState == 2 || visual.entryState == 4) {
                    const auto sine = fp::real(crt_sse2::sine_bits(entry.pulse));
                    return static_cast<float>(sine * 0.14) + 1.0f;
                }
                const auto amount = fp::real(entry.size);
                return static_cast<float>(amount * 0.01) + static_cast<float>(amount * 0.0014);
            }();
            const auto marker = [&](std::uint64_t x, std::uint64_t y) {
                sprites.draw(fp::real(x), fp::real(y), scale, angle, markers[0]);
            };
            const auto enemy = [&](std::uint32_t slot) -> const Enemy& { return world.enemies.slot(slot); };
            if (visual.entryState == 4)
                marker(world.stage.reals[0], world.stage.reals[1]);
            else if (visual.entryTimer && (visual.entryState == 1 || visual.entryState == 2)) {
                for (unsigned i = 2; i <= 4; ++i) {
                    const auto& target = enemy(world.stage.integers[i]);
                    if (visual.entryState == 1 || target.active == 1) marker(target.position.x, target.position.y);
                }
            } else {
                const auto& target = enemy(world.boss.attack.enemyIndex);
                marker(target.position.x, target.position.y);
            }
        }
        queue.set_blend(0, 255);
    }

public:
    StageBackground(const GameState& state, RenderQueue& output)
        : world(state), queue(output), sprites(output, state.shake), images(state.background),
          stage(state.stage.index), part(state.stage.part), phase(state.stage.subphase), frame(state.stage.frame),
          brightness(static_cast<std::uint8_t>(state.stage.flash)), left(32 + pixel(sprites.horizontal)),
          top(16 + pixel(sprites.vertical)) {}
    void paint() const {
        if (world.savedata.options.backgrounds) {
            queue.set_area(left, top, left + 384, top + 448);
            if (world.boss.attack.casting() || stage == 7)
                spellBackground();
            else
                scenery();
            queue.set_area(0, 0, 640, 480);
        }
        circles();
    }
};
}
