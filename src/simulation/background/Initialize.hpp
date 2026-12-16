#pragma once
#include "simulation/background/BackdropMotion.hpp"
#include "simulation/background/Mesh.hpp"
#include "simulation/background/Video.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/background/Scenery.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/background/BuildMesh.hpp"
#include "simulation/math/Random.hpp"
namespace kaikeidou {
template <class Scene>
inline void prepareScenery(Scene& scene, const StageState& stage, BackgroundState& c, BackgroundMeshPool& pool,
                           const PlayerState& player, Random& random, RandomPrecision precision) {
    using namespace binary_float;
    const auto bits = static_cast<unsigned>(precision);
    const PreciseMath m{bits};
    constexpr DepthRange seabed{800., 600., -500., -700.};
    constexpr DepthRange canal{800., 500., -500., -700.};
    constexpr DepthRange sky{200., 0., -200., -400.};
    const auto orbit = [&]() {
        const auto value = scene.platform_random(6283);
        auto path = c.orbit();
        path.angle = m.store(m.mul(m.integer(value), m.constant(.001)));
        updateOrbit(path, m);
    };
    const auto character_image = [&](bool extra) {
        double scale;
        if (stage.loadout.character == 0) {
            scene.bindLayer(3, Scenery::Reimu);
            scale = extra ? .15 : .3;
        } else if (stage.loadout.character == 1) {
            scene.bindLayer(3, Scenery::Marisa);
            scale = extra ? .3 : .7;
        } else {
            scene.bindLayer(3, Scenery::Sanae);
            scale = extra ? .15 : .5;
        }
        c.pilotTint.fill(fp::bits(scale));
    };
    scene.resetScenery();
    switch (stage.index) {
    case 0:
        c.scrollY(0) = fp::bits(-200.);
        c.scrollY(1) = fp::bits(224.);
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
        c.depth() = 0;
        c.wave().angle = 0;
        placeWave(c.wave(), m);
        break;
    case 4: {
        pool.count = 0;
        constexpr std::array tiles{Scenery::FloorLeft, Scenery::FloorCenter, Scenery::FloorRight};
        for (unsigned row = 0; row < 2; ++row)
            for (unsigned col = 0; col < 3; ++col) {
                const auto handle = scene.meshImage(tiles[col]);
                addMesh(pool, handle, MeshPlane::Floor, seabed, 124. + 200. * col, row ? 440. : 40., bits);
            }
        const auto handle = scene.meshImage(Scenery::FloorEdge);
        addMesh(pool, handle, MeshPlane::Wall, seabed, 24., 340., bits);
        addMesh(pool, handle, MeshPlane::Wall, seabed, 24., 140., bits);
        addMesh(pool, handle, MeshPlane::Wall, seabed, 624., 340., bits);
        addMesh(pool, handle, MeshPlane::Wall, seabed, 624., 140., bits);
        auto path = c.vortex();
        path.angle = path.turnPhase = path.radiusPhase = path.pulsePhase = 0;
        const auto wave = trig::sine(fp::stored(path.radiusPhase));
        path.radius = m.store(m.mul(wave, m.constant(60.)));
        const auto cosine = trig::cosine(fp::stored(path.angle));
        c.center.x = m.store(m.add(m.mul(cosine, m.load(path.radius)), m.constant(192.)));
        const auto sine = trig::sine(fp::stored(path.angle));
        c.center.y = m.store(m.add(m.mul(sine, m.load(path.radius)), m.constant(224.)));
        c.spellTint = {fp::bits(1.), fp::bits(1.), fp::bits(1.)};
        scene.bindLayer(0, Scenery::Vortex);
        scene.bindLayer(1, Scenery::Bubble);
        scene.bindLayer(2, Scenery::Foam);
        break;
    }
    case 5: {
        pool.count = 0;
        auto handle = scene.meshImage(Scenery::CanalCenter);
        addMesh(pool, handle, MeshPlane::Floor, canal, 324., -40., bits);
        handle = scene.meshImage(Scenery::CanalSide);
        for (double x : {-476., -276., -76., 124., 524., 724., 924., 1124.})
            addMesh(pool, handle, MeshPlane::Floor, canal, x, -40., bits);
        auto camera = c.camera();
        camera.followX = m.store(
            m.sub(m.constant(192.), m.mul(m.sub(m.load(player.position.x), m.constant(192.)), m.constant(1.2))));
        camera.x = fp::stored(camera.followX);
        camera.altitude = fp::bits(-150.);
        camera.followY = m.store(m.sub(m.load(camera.altitude),
                                       m.mul(m.sub(m.load(player.position.y), m.constant(224.)), m.constant(.02))));
        camera.y = fp::stored(camera.followY);
        scene.bindLayer(1, Scenery::Bubble);
        scene.bindLayer(2, Scenery::Foam);
        scene.bindLayer(3, Scenery::Credits);
        scene.bindLayer(4, Scenery::Vortex);
        scene.bindLayer(5, Scenery::WaveLeft);
        scene.bindLayer(6, Scenery::WaveRight);
        c.wave().angle = 0;
        placeWave(c.wave(), m);
        break;
    }
    case 6: {
        scene.bindLayer(0, Scenery::Extra);
        scene.bindLayer(5, Scenery::Extra);
        c.scrollY(0) = 0;
        c.scrollY(1) = fp::bits(-768.);
        c.scrollX(0) = 0u - random.integer_bits(300, precision, true);
        c.scrollX(1) = 0u - random.integer_bits(300, precision, true);
        c.colorTicks() = 60;
        c.palette() = random.integer_bits(5, precision, true);
        scene.bindLayer(4, Scenery::Credits);
        character_image(false);
        orbit();
        scene.bindLayer(1, Scenery::Bubble);
        scene.bindLayer(2, Scenery::Foam);
        pool.count = 0;
        const auto handle = scene.meshImage(Scenery::ExtraPlane);
        addMesh(pool, handle, MeshPlane::Billboard, sky, 324., 234., bits);
        c.radiusPhase() = 0;
        c.orbitPhase() = 0;
        break;
    }
    case 7:
        switch (stage.part) {
        case 0:
            c.scrollY(0) = fp::bits(-200.);
            c.scrollY(1) = fp::bits(224.);
            scene.bindLayer(1, Scenery::ScrollBase);
            scene.bindLayer(2, Scenery::ScrollFirst);
            scene.bindLayer(3, Scenery::ScrollSecond);
            break;
        case 1:
            c.oceanAngle() = 0;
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
            if (stage.loadout.character == 0) {
                c.spellTint = {fp::bits(.4), fp::bits(.1), fp::bits(.1)};
            } else if (stage.loadout.character == 1) {
                c.spellTint = {fp::bits(.1), fp::bits(.1), fp::bits(.4)};
            } else {
                c.spellTint = {fp::bits(.1), fp::bits(.4), fp::bits(.1)};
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
