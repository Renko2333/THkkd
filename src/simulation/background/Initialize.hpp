#pragma once
#include "simulation/background/Mesh.hpp"
#include "simulation/background/State.hpp"
#include "simulation/background/Video.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/background/Scenery.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "core/math/CrtSse2Trig.hpp"
#include "simulation/player/PlayerState.hpp"
#include "core/shared/BackgroundMesh.hpp"
#include "core/math/Random.hpp"
#include "core/player/OptionsMotion.hpp"
#include "core/player/PlayerOptions.hpp"
namespace kaikeidou {
template <class Scene>
inline void prepareScenery(Scene& scene, const StageState& stage, BackgroundState& c, BackgroundMeshPool& pool,
                           const PlayerState& player, Random& random, RandomPrecision precision) {
    using namespace binary_float;
    const auto bits = static_cast<unsigned>(precision);
    const PreciseMath m{bits};
    const auto set = [&](unsigned i, double value) { c.reals[i] = crt_sse2::bits(value); };
    const auto f = [](double value) { return to_binary32(binary64(crt_sse2::bits(value))); };
    const auto mesh = [&](std::uint32_t handle, std::uint32_t mode, double upper, double plane, double lower,
                          double bottom, double x, double y, std::uint32_t rows) {
        initialize_background_mesh(pool,
                                   {{handle, 512, 0, 0, 512, 512, f(100.), f(100.), mode, f(upper), f(plane),
                                     f(lower), f(bottom), f(x), f(y), rows}},
                                   bits);
    };
    const auto sine_scaled = [&](unsigned target, unsigned argument, double scale) {
        const auto value = trig::sine(options_detail::stored_bits(c.reals[argument]));
        c.reals[target] = m.store(m.mul(value, m.constant(scale)));
    };
    const auto orbit = [&]() {
        const auto value = scene.platform_random(6283);
        c.reals[4] = m.store(m.mul(m.integer(value), m.constant(.001)));
        const auto cosine = trig::cosine(options_detail::stored_bits(c.reals[4]));
        c.reals[2] = m.store(m.sub(m.add(m.mul(cosine, m.constant(500.)), m.constant(192.)), m.constant(1075.)));
        const auto sine = trig::sine(options_detail::stored_bits(c.reals[4]));
        c.reals[3] = m.store(m.sub(m.add(m.mul(sine, m.constant(500.)), m.constant(224.)), m.constant(1075.)));
    };
    const auto character_image = [&](bool extra) {
        double scale;
        if (stage.character == 0) {
            scene.bindLayer(3, Scenery::Reimu);
            scale = extra ? .15 : .3;
        } else if (stage.character == 1) {
            scene.bindLayer(3, Scenery::Marisa);
            scale = extra ? .3 : .7;
        } else {
            scene.bindLayer(3, Scenery::Sanae);
            scale = extra ? .15 : .5;
        }
        set(7, scale);
        set(8, scale);
        set(9, scale);
    };
    scene.resetScenery();
    switch (stage.index) {
    case 0:
        set(0, -200.);
        set(1, 224.);
        scene.openMovie(MovieSlot::Stage, VideoClip::StageOne);
        scene.bindLayer(1, Scenery::ScrollBase);
        scene.bindLayer(2, Scenery::ScrollFirst);
        scene.bindLayer(3, Scenery::ScrollSecond);
        break;
    case 1:
        scene.bindLayer(0, Scenery::Ocean);
        scene.bindLayer(1, Scenery::OceanRing);
        scene.openMovie(MovieSlot::Approach, VideoClip::Approach);
        scene.openMovie(MovieSlot::OceanA, VideoClip::Ocean);
        scene.openMovie(MovieSlot::OceanB, VideoClip::Ocean);
        break;
    case 2:
        scene.openMovie(MovieSlot::Stage, VideoClip::StageThree);
        scene.bindLayer(1, Scenery::StageThree);
        scene.bindLayer(2, Scenery::Whirlpool);
        break;
    case 3:
        scene.bindLayer(0, Scenery::Descent);
        scene.bindLayer(1, Scenery::WaveLeft);
        scene.bindLayer(2, Scenery::WaveRight);
        set(0, 0.);
        set(1, 0.);
        sine_scaled(2, 1, 192.);
        break;
    case 4: {
        pool.count = 0;
        constexpr std::array tiles{Scenery::FloorLeft, Scenery::FloorCenter, Scenery::FloorRight};
        for (unsigned row = 0; row < 2; ++row)
            for (unsigned col = 0; col < 3; ++col) {
                const auto handle = scene.meshImage(tiles[col]);
                mesh(handle, 2, 800., 600., -500., -700., 124. + 200. * col, row ? 440. : 40., 1);
            }
        const auto handle = scene.meshImage(Scenery::FloorEdge);
        mesh(handle, 1, 800., 600., -500., -700., 24., 340., 1);
        mesh(handle, 1, 800., 600., -500., -700., 24., 140., 1);
        mesh(handle, 1, 800., 600., -500., -700., 624., 340., 1);
        mesh(handle, 1, 800., 600., -500., -700., 624., 140., 1);
        set(0, 0.);
        set(1, 0.);
        set(2, 0.);
        set(3, 0.);
        sine_scaled(4, 2, 60.);
        const auto cosine = trig::cosine(options_detail::stored_bits(c.reals[0]));
        c.reals[5] = m.store(m.add(m.mul(cosine, m.load(c.reals[4])), m.constant(192.)));
        const auto sine = trig::sine(options_detail::stored_bits(c.reals[0]));
        c.reals[6] = m.store(m.add(m.mul(sine, m.load(c.reals[4])), m.constant(224.)));
        set(10, 1.);
        set(11, 1.);
        set(12, 1.);
        scene.bindLayer(0, Scenery::Vortex);
        scene.bindLayer(1, Scenery::Bubble);
        scene.bindLayer(2, Scenery::Foam);
        break;
    }
    case 5: {
        pool.count = 0;
        auto handle = scene.meshImage(Scenery::CanalCenter);
        mesh(handle, 2, 800., 500., -500., -700., 324., -40., 3);
        handle = scene.meshImage(Scenery::CanalSide);
        for (double x : {-476., -276., -76., 124., 524., 724., 924., 1124.})
            mesh(handle, 2, 800., 500., -500., -700., x, -40., 3);
        c.reals[0] = m.store(
            m.sub(m.constant(192.), m.mul(m.sub(m.load(player.position.x), m.constant(192.)), m.constant(1.2))));
        c.reals[1] = options_detail::stored_bits(c.reals[0]);
        set(4, -150.);
        c.reals[2] = m.store(
            m.sub(m.load(c.reals[4]), m.mul(m.sub(m.load(player.position.y), m.constant(224.)), m.constant(.02))));
        c.reals[3] = options_detail::stored_bits(c.reals[2]);
        scene.bindLayer(1, Scenery::Bubble);
        scene.bindLayer(2, Scenery::Foam);
        scene.bindLayer(3, Scenery::Credits);
        scene.bindLayer(4, Scenery::Vortex);
        scene.bindLayer(5, Scenery::WaveLeft);
        scene.bindLayer(6, Scenery::WaveRight);
        set(1, 0.);
        sine_scaled(2, 1, 192.);
        break;
    }
    case 6: {
        scene.bindLayer(0, Scenery::Extra);
        scene.bindLayer(5, Scenery::Extra);
        set(0, 0.);
        set(1, -768.);
        c.integers[0] = 0u - random.integer_bits(300, precision, true);
        c.integers[1] = 0u - random.integer_bits(300, precision, true);
        c.integers[2] = 60;
        c.integers[3] = random.integer_bits(5, precision, true);
        scene.bindLayer(4, Scenery::Credits);
        character_image(false);
        orbit();
        scene.bindLayer(1, Scenery::Bubble);
        scene.bindLayer(2, Scenery::Foam);
        pool.count = 0;
        const auto handle = scene.meshImage(Scenery::ExtraPlane);
        mesh(handle, 0, 200., 0., -200., -400., 324., 234., 8);
        set(5, 0.);
        set(6, 0.);
        break;
    }
    case 7:
        switch (stage.part) {
        case 0:
            set(0, -200.);
            set(1, 224.);
            scene.bindLayer(1, Scenery::ScrollBase);
            scene.bindLayer(2, Scenery::ScrollFirst);
            scene.bindLayer(3, Scenery::ScrollSecond);
            break;
        case 1:
            set(0, 0.);
            scene.bindLayer(0, Scenery::Ocean);
            scene.bindLayer(1, Scenery::OceanRing);
            break;
        case 2: scene.bindLayer(1, Scenery::StageThree); break;
        case 3: scene.bindLayer(2, Scenery::Whirlpool); break;
        case 4:
            scene.bindLayer(1, Scenery::WaveLeft);
            scene.bindLayer(2, Scenery::WaveRight);
            break;
        case 5:
            scene.bindLayer(0, Scenery::Vortex);
            scene.bindLayer(1, Scenery::Bubble);
            scene.bindLayer(2, Scenery::Foam);
            if (stage.character == 0) {
                set(10, .4);
                set(11, .1);
                set(12, .1);
            } else if (stage.character == 1) {
                set(10, .1);
                set(11, .1);
                set(12, .4);
            } else {
                set(10, .1);
                set(11, .4);
                set(12, .1);
            }
            break;
        case 6: scene.bindLayer(3, Scenery::Credits); break;
        case 7:
            character_image(true);
            scene.bindLayer(1, Scenery::Bubble);
            scene.bindLayer(2, Scenery::Foam);
            orbit();
            break;
        default: break;
        }
        break;
    default: break;
    }
}
}
