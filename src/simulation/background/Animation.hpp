#pragma once
#include "simulation/background/BackdropMotion.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/background/Viewport.hpp"
#include "simulation/math/Random.hpp"
#include "simulation/math/BinaryFloat32.hpp"
#include "simulation/math/FiniteSqrt.hpp"
namespace kaikeidou {
inline void advanceScenery(BackgroundState& c, const StageState& life, bool casting, const PlayerState& player,
                           Random& random, RandomPrecision precision, BattleEvents& output) {
    const auto& frame = life.frame;
    using namespace binary_float;
    const auto bits = static_cast<unsigned>(precision);
    const PreciseMath m{bits};
    const auto addTo = [&](std::uint64_t& value, double amount) {
        value = m.store(m.add(m.load(value), m.constant(amount)));
    };
    const auto reduce = [&](std::uint64_t& value, double amount) {
        value = m.store(m.sub(m.load(value), m.constant(amount)));
    };
    const auto scroll = [&]() {
        addTo(c.scrollY(0), 2.5);
        addTo(c.scrollY(1), 2.5);
        if (fp::real(c.scrollY(0)) >= 648.) reduce(c.scrollY(0), 848.);
        if (fp::real(c.scrollY(1)) >= 648.) reduce(c.scrollY(1), 848.);
    };
    const auto wave = [&](BackgroundState::Wave path) {
        addTo(path.angle, .0065);
        placeWave(path, m);
    };
    const auto orbit = [&]() {
        auto path = c.orbit();
        reduce(path.angle, .002);
        updateOrbit(path, m);
    };
    const auto viewport = [&](std::uint64_t x, std::uint64_t y) {
        const auto vy = fp::stored(y), vx = fp::stored(x);
        output.setViewport(backgroundViewport(vx, vy, bits));
    };
    switch (life.index) {
    case 0: scroll(); break;
    case 1: {
        addTo(c.oceanAngle(), .02);
        const auto layer = c.oceanLayer();
        if (layer == OceanLayer::Approach || !c.oceanElapsed()) break;
        switch (layer) {
        case OceanLayer::FadeIn:
            c.holdOcean(OceanLayer::OceanA);
            output.closeMovie(MovieSlot::Approach);
            break;
        case OceanLayer::OceanA:
            c.fadeOcean(OceanLayer::FadeToB);
            output.playMovie(MovieSlot::OceanB, true);
            break;
        case OceanLayer::FadeToB:
            c.holdOcean(OceanLayer::OceanB);
            output.pauseMovie(MovieSlot::OceanA);
            break;
        case OceanLayer::OceanB:
            c.fadeOcean(OceanLayer::FadeToA);
            output.playMovie(MovieSlot::OceanA, true);
            break;
        case OceanLayer::FadeToA:
            c.holdOcean(OceanLayer::OceanA);
            output.pauseMovie(MovieSlot::OceanB);
            break;
        case OceanLayer::Approach: break;
        }
        break;
    }
    case 3:
        if (casting)
            wave(c.wave());
        else if (life.part == 0 && signedWord(frame) >= 450 && signedWord(frame) <= 949) {
            c.depth() = m.store(m.sub(m.load(c.depth()), divide(integer(frame - 450u), m.constant(2500.), bits)));
        } else if (signedWord(frame) >= 950 && fp::real(c.depth()) > -1552.)
            reduce(c.depth(), .2);
        break;
    case 4: viewport(c.center.x, c.center.y); break;
    case 5:
        if (casting) {
            if (life.subphase == 1) wave(c.canalWave());
        } else {
            auto camera = c.camera();
            const auto tx = m.store(m.sub(
                m.constant(192.), m.mul(m.sub(m.load(player.position.x), m.constant(192.)), m.constant(1.2))));
            camera.followX = easeToward(camera.followX, tx, fp::bits(40.), bits);
            camera.x = easeToward(camera.x, fp::stored(camera.followX), fp::bits(40.), bits);
            const auto ty =
                m.store(m.sub(m.load(camera.altitude),
                              m.mul(m.sub(m.load(player.position.y), m.constant(224.)), m.constant(.02))));
            camera.followY = easeToward(camera.followY, ty, fp::bits(40.), bits);
            camera.y = easeToward(camera.y, fp::stored(camera.followY), fp::bits(40.), bits);
            viewport(camera.x, camera.y);
        }
        break;
    case 6:
        if (casting)
            orbit();
        else if (signedWord(life.part) <= 1 && signedWord(life.subphase) <= 3) {
            for (unsigned i = 0; i < 2; ++i) {
                if (fp::real(c.scrollY(i)) < 768.)
                    addTo(c.scrollY(i), 1.2);
                else {
                    reduce(c.scrollY(i), 1536.);
                    c.scrollX(i) = 0u - random.integer_bits(300, precision, true);
                }
            }
            c.colorTicks() -= 1;
            if (c.colorTicks() == 0) {
                c.colorTicks() = 60;
                std::uint32_t next;
                do {
                    next = random.integer_bits(5, precision, true);
                } while (next == c.palette());
                c.palette() = next;
            }
        } else {
            addTo(c.radiusPhase(), .0039);
            addTo(c.orbitPhase(), .0055);
            const auto wave = trig::sine(fp::stored(c.radiusPhase()));
            const auto amplitude = m.store(m.add(m.mul(wave, m.constant(40.)), m.constant(50.)));
            const auto dx = m.sub(m.load(player.position.x), m.constant(192.)),
                       dy = m.sub(m.load(player.position.y), m.constant(224.));
            const auto squared = m.store(m.add(m.mul(dx, dx), m.mul(dy, dy)));
            const auto radius = m.store(m.mul(finite_square_root(squared, bits), m.constant(.2)));
            const auto ax = m.store(m.sub(m.constant(192.), m.load(player.position.x))),
                       ay = m.store(m.sub(m.constant(224.), m.load(player.position.y)));
            const auto angle = m.store(trig::atan2(ay, ax));
            const auto sa = trig::sine(angle);
            const auto base_y = m.store(m.add(m.mul(sa, m.load(radius)), m.constant(224.)));
            const auto sy = trig::sine(fp::stored(c.orbitPhase()));
            const auto y = m.store(m.add(m.mul(sy, m.load(amplitude)), m.load(base_y)));
            const auto ca = trig::cosine(angle);
            const auto base_x = m.store(m.add(m.mul(ca, m.load(radius)), m.constant(192.)));
            const auto cx = trig::cosine(fp::stored(c.orbitPhase()));
            const auto x = m.store(m.add(m.mul(cx, m.load(amplitude)), m.load(base_x)));
            output.setViewport(backgroundViewport(x, y, bits));
        }
        break;
    case 7:
        switch (life.part) {
        case 0: scroll(); break;
        case 1: addTo(c.oceanAngle(), .02); break;
        case 4: wave(c.wave()); break;
        case 7: orbit(); break;
        default: break;
        }
        break;
    default: break;
    }
}
}
