#pragma once
#include "simulation/background/State.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/CrtSse2Trig.hpp"
#include "simulation/player/PlayerState.hpp"
#include "simulation/background/Viewport.hpp"
#include "simulation/math/Random.hpp"
#include "simulation/math/BinaryFloat32.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/player/OptionsMotion.hpp"
#include "simulation/player/PlayerOptions.hpp"
namespace kaikeidou {
inline void advanceScenery(BackgroundState& c, const StageState& life, bool casting, const PlayerState& player,
                           Random& random, RandomPrecision precision, BattleEvents& output) {
    const auto& frame = life.frame;
    using namespace binary_float;
    const auto bits = static_cast<unsigned>(precision);
    const PreciseMath m{bits};
    const auto q = [&](unsigned i) { return m.load(c.reals[i]); };
    const auto sum = [&](unsigned i, double amount) { c.reals[i] = m.store(m.add(q(i), m.constant(amount))); };
    const auto sub = [&](unsigned i, double amount) { c.reals[i] = m.store(m.sub(q(i), m.constant(amount))); };
    const auto scroll = [&]() {
        sum(0, 2.5);
        sum(1, 2.5);
        if (crt_sse2::real(c.reals[0]) >= 648.) sub(0, 848.);
        if (crt_sse2::real(c.reals[1]) >= 648.) sub(1, 848.);
    };
    const auto sine = [&](unsigned angle, unsigned target) {
        sum(angle, .0065);
        const auto value = trig::sine(options_detail::stored_bits(c.reals[angle]));
        c.reals[target] = m.store(m.mul(value, m.constant(192.)));
    };
    const auto orbit = [&]() {
        sub(4, .002);
        const auto cosine = trig::cosine(options_detail::stored_bits(c.reals[4]));
        c.reals[2] = m.store(m.sub(m.add(m.mul(cosine, m.constant(500.)), m.constant(192.)), m.constant(1075.)));
        const auto sine_value = trig::sine(options_detail::stored_bits(c.reals[4]));
        c.reals[3] =
            m.store(m.sub(m.add(m.mul(sine_value, m.constant(500.)), m.constant(224.)), m.constant(1075.)));
    };
    const auto viewport = [&](unsigned x, unsigned y) {
        const auto vy = options_detail::stored_bits(c.reals[y]), vx = options_detail::stored_bits(c.reals[x]);
        output.setViewport(backgroundViewport(vx, vy, bits));
    };
    switch (life.index) {
    case 0: scroll(); break;
    case 1: {
        sum(0, .02);
        const auto phase = c.integers[0];
        if (phase < 1 || phase > 5) break;
        c.integers[1] -= 1;
        if (c.integers[1] != 0) break;
        if (phase == 1) {
            c.integers[0] = 2;
            c.integers[1] = 1920;
            output.closeMovie(MovieSlot::Approach);
        } else if (phase == 2) {
            c.integers[0] = 3;
            c.integers[1] = 255;
            output.playMovie(MovieSlot::OceanB, true);
        } else if (phase == 3) {
            c.integers[0] = 4;
            c.integers[1] = 1920;
            output.pauseMovie(MovieSlot::OceanA);
        } else if (phase == 4) {
            c.integers[0] = 5;
            c.integers[1] = 255;
            output.playMovie(MovieSlot::OceanA, true);
        } else {
            c.integers[0] = 2;
            c.integers[1] = 1920;
            output.pauseMovie(MovieSlot::OceanB);
        }
        break;
    }
    case 3:
        if (casting)
            sine(1, 2);
        else if (life.part == 0 && signedWord(frame) >= 450 && signedWord(frame) <= 949) {
            c.reals[0] = m.store(m.sub(q(0), divide(integer(frame - 450u), m.constant(2500.), bits)));
        } else if (signedWord(frame) >= 950 && crt_sse2::real(c.reals[0]) > -1552.)
            sub(0, .2);
        break;
    case 4: viewport(5, 6); break;
    case 5:
        if (casting) {
            if (life.subphase == 1) sine(5, 6);
        } else {
            const auto tx = m.store(m.sub(
                m.constant(192.), m.mul(m.sub(m.load(player.position.x), m.constant(192.)), m.constant(1.2))));
            c.reals[0] = easeToward(c.reals[0], tx, crt_sse2::bits(40.), bits);
            c.reals[1] = easeToward(c.reals[1], options_detail::stored_bits(c.reals[0]), crt_sse2::bits(40.), bits);
            const auto ty =
                m.store(m.sub(q(4), m.mul(m.sub(m.load(player.position.y), m.constant(224.)), m.constant(.02))));
            c.reals[2] = easeToward(c.reals[2], ty, crt_sse2::bits(40.), bits);
            c.reals[3] = easeToward(c.reals[3], options_detail::stored_bits(c.reals[2]), crt_sse2::bits(40.), bits);
            viewport(1, 3);
        }
        break;
    case 6:
        if (casting)
            orbit();
        else if (signedWord(life.part) <= 1 && signedWord(life.subphase) <= 3) {
            for (unsigned i = 0; i < 2; ++i) {
                if (crt_sse2::real(c.reals[i]) < 768.)
                    sum(i, 1.2);
                else {
                    sub(i, 1536.);
                    c.integers[i] = 0u - random.integer_bits(300, precision, true);
                }
            }
            c.integers[2] -= 1;
            if (c.integers[2] == 0) {
                c.integers[2] = 60;
                std::uint32_t next;
                do {
                    next = random.integer_bits(5, precision, true);
                } while (next == c.integers[3]);
                c.integers[3] = next;
            }
        } else {
            sum(5, .0039);
            sum(6, .0055);
            const auto wave = trig::sine(options_detail::stored_bits(c.reals[5]));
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
            const auto sy = trig::sine(options_detail::stored_bits(c.reals[6]));
            const auto y = m.store(m.add(m.mul(sy, m.load(amplitude)), m.load(base_y)));
            const auto ca = trig::cosine(angle);
            const auto base_x = m.store(m.add(m.mul(ca, m.load(radius)), m.constant(192.)));
            const auto cx = trig::cosine(options_detail::stored_bits(c.reals[6]));
            const auto x = m.store(m.add(m.mul(cx, m.load(amplitude)), m.load(base_x)));
            output.setViewport(backgroundViewport(x, y, bits));
        }
        break;
    case 7:
        switch (life.part) {
        case 0: scroll(); break;
        case 1: sum(0, .02); break;
        case 4: sine(1, 2); break;
        case 7: orbit(); break;
        default: break;
        }
        break;
    default: break;
    }
}
}
