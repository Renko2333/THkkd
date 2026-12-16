#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/math/Random.hpp"

namespace kaikeidou {
enum class LaunchPattern : std::uint32_t {
    Straight = 0,
    Accelerating = 1,
    Ramp = 2,
    CurvingShot = 15,
    SineShot = 16,
    MudBoat = 19,
    MagneticWhirlpool = 24,
    Ammonite = 29,
    SpiralPulse = 30,
    BubbleOrbit = 34,
    NarutoWhirlpool = 36,
    RandomBend = 50,
    FourthStageWave = 51,
    SecondaryRamp = 53,
    DreamShot = 60,
    DreamShotHard = 62,
    AstralProjection = 63,
    VortexWave = 70,
    DelayRamp = 96,
    ExtraSpiral = 115,
};

inline void initializePattern(Projectile& bullet, LaunchPattern pattern, const StageState& parameters,
                              Random& random, RandomPrecision precision) {
    const auto negative_or_nan = [](std::uint64_t value) {
        const auto absolute = value & fp::magnitudeMask;
        return ((value >> 63) && absolute != 0) || absolute > fp::infinity;
    };
    const auto quadrant = [&]() {
        return (negative_or_nan(bullet.velocity.x) ? 0u : 2u) + (negative_or_nan(bullet.velocity.y) ? 0u : 1u);
    };
    const auto set_angle_base = [&]() {
        bullet.values[0] = bullet.angle;
        bullet.values[1] = 0;
    };

    const auto& integer = parameters.integers;
    const auto& real = parameters.reals;
    switch (pattern) {
    case LaunchPattern::Straight: bullet.behavior = directed(ProjectileBehavior::StraightUpLeft, quadrant()); break;
    case LaunchPattern::Accelerating:
        bullet.values[0] = real[0];
        bullet.values[1] = real[1];
        bullet.behavior = directed(ProjectileBehavior::AccelerateUpLeft, quadrant());
        break;
    case LaunchPattern::Ramp:
        bullet.counters[0] = integer[0];
        bullet.counters[1] = integer[1];
        bullet.behavior = directed(ProjectileBehavior::RampUpLeft, quadrant());
        break;
    case LaunchPattern::CurvingShot:
        bullet.values[0] = real[0];
        bullet.age = integer[0];
        bullet.behavior = ProjectileBehavior::CurvingShot;
        break;
    case LaunchPattern::SineShot:
    case LaunchPattern::VortexWave:
        bullet.values[0] = real[0];
        bullet.values[1] = bullet.angle;
        bullet.age = integer[0];
        bullet.behavior =
            pattern == LaunchPattern::SineShot ? ProjectileBehavior::SineShot : ProjectileBehavior::VortexWave;
        break;
    case LaunchPattern::MudBoat:
        bullet.counters[0] = integer[0];
        bullet.counters[1] = integer[1];
        bullet.counters[3] = integer[3];
        bullet.behavior = ProjectileBehavior::MudBoat;
        bullet.clearProtected = 1;
        break;
    case LaunchPattern::MagneticWhirlpool: {
        set_angle_base();
        bullet.values[2] = fp::bits(.14);
        const std::array<double, 6> values{{.91, .915, .93, .94, 0., 0.}};
        bullet.values[3] = fp::bits(values[parameters.difficulty < 6 ? parameters.difficulty : 3]);
        bullet.age = integer[0];
        bullet.behavior = ProjectileBehavior::MagneticWhirlpool;
        break;
    }
    case LaunchPattern::Ammonite:
        set_angle_base();
        bullet.values[2] = fp::bits(.05);
        bullet.counters[0] = integer[0];
        bullet.age = 0u - integer[0] * 2u;
        bullet.behavior = ProjectileBehavior::Ammonite;
        break;
    case LaunchPattern::SpiralPulse:
        set_angle_base();
        bullet.values[2] = binary_float::to_binary64(binary_float::multiply(binary_float::integer(integer[2]),
                                                                            binary_float::binary64(fp::bits(.03)),
                                                                            static_cast<unsigned>(precision)));
        bullet.counters[0] = integer[0];
        bullet.age = 0u - integer[0] * 3u;
        bullet.behavior = ProjectileBehavior::SpiralPulse;
        break;
    case LaunchPattern::BubbleOrbit:
        set_angle_base();
        bullet.behavior = ProjectileBehavior::BubbleOrbit;
        bullet.clearProtected = 1;
        break;
    case LaunchPattern::NarutoWhirlpool:
        set_angle_base();
        bullet.values[2] = fp::bits(.1);
        bullet.counters[0] = integer[1] << 1;
        bullet.age = 0u - integer[1] * 3u;
        bullet.behavior = ProjectileBehavior::NarutoWhirlpool;
        break;
    case LaunchPattern::RandomBend:
        bullet.counters[0] = random.integer_bits(2, precision, true) * 30u - 30u;
        bullet.behavior = ProjectileBehavior::RandomBend;
        break;
    case LaunchPattern::FourthStageWave: bullet.behavior = ProjectileBehavior::FourthStageWave; break;
    case LaunchPattern::SecondaryRamp:
        bullet.counters[0] = integer[3];
        bullet.counters[1] = integer[4];
        bullet.behavior = directed(ProjectileBehavior::RampUpLeft, quadrant());
        break;
    case LaunchPattern::DreamShot: bullet.behavior = ProjectileBehavior::DreamShot; break;
    case LaunchPattern::DreamShotHard: bullet.behavior = ProjectileBehavior::DreamShotHard; break;
    case LaunchPattern::AstralProjection:
        if (parameters.frame == 121)
            bullet.values[0] = 0;
        else
            bullet.values[0] = binary_float::to_binary64(
                binary_float::multiply(random.real_number(fp::bits(3141.), precision),
                                       binary_float::binary64(fp::bits(.001)), static_cast<unsigned>(precision)));
        bullet.behavior = ProjectileBehavior::AstralProjection;
        break;
    case LaunchPattern::DelayRamp:
        bullet.counters[0] = integer[0];
        bullet.counters[1] = integer[1];
        bullet.values[0] = fp::bits(2.);
        bullet.behavior = ProjectileBehavior::DelayRamp;
        break;
    case LaunchPattern::ExtraSpiral:
        bullet.behavior = ProjectileBehavior::ExtraSpiral;
        bullet.values[0] = 0;
        break;
    default: break;
    }
}
}
