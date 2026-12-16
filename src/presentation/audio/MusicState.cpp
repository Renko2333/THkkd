#include "simulation/math/FloatBits.hpp"
#include "presentation/audio/MusicState.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/FiniteDivide.hpp"
#include "simulation/player/OptionsMotion.hpp"

namespace kaikeidou {
std::uint32_t soundVolume(std::uint32_t percent) {
    using namespace binary_float;
    const auto fraction = divide(integer(percent), integer(100), battleBits);
    const auto gain = multiply(fraction, integer(255), battleBits);
    return truncate(binary64(to_binary64(gain)));
}

void MusicBanner::announce(std::uint32_t number) {
    ticks = 420;
    x = fp::bits(800.);
    track = number;
}

void MusicBanner::advance() {
    if (!ticks) return;
    const auto time = signedWord(--ticks);
    if (time >= 360) return;
    if (time >= 100)
        x = easeToward(x, fp::bits(380.), fp::bits(20.), battleBits);
    else if (time <= 60)
        x = easeToward(x, fp::bits(800.), fp::bits(30.), battleBits);
}
}
