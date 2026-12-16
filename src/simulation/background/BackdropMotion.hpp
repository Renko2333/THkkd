#pragma once
#include "simulation/background/State.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"

namespace kaikeidou {
inline void updateOrbit(BackgroundState::Orbit orbit, const PreciseMath& math) {
    const auto cosine = trig::cosine(fp::stored(orbit.angle));
    orbit.x = math.store(
        math.sub(math.add(math.mul(cosine, math.constant(500.)), math.constant(192.)), math.constant(1075.)));
    const auto sine = trig::sine(fp::stored(orbit.angle));
    orbit.y = math.store(
        math.sub(math.add(math.mul(sine, math.constant(500.)), math.constant(224.)), math.constant(1075.)));
}
inline void placeWave(BackgroundState::Wave wave, const PreciseMath& math) {
    const auto value = trig::sine(fp::stored(wave.angle));
    wave.offset = math.store(math.mul(value, math.constant(192.)));
}
}
