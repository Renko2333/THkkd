// 从 0x005eb160 恢复弹幕行为参数初始化，保留未列出配置的原字段。
#pragma once
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/StageState.hpp"
#include "simulation/projectile/ProjectilePool.hpp"
#include "simulation/math/Random.hpp"

namespace kaikeidou {
inline void initialize_projectile_pattern(ProjectilePools& pools, std::size_t index, std::uint32_t configuration,
                                          const StageState& parameters, Random& random, RandomPrecision precision) {
    auto& bullet = pools.bullets.at(index);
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
    switch (configuration) {
    case 0: bullet.behavior = directed(ProjectileBehavior::StraightUpLeft, quadrant()); break;
    case 1:
        bullet.values[0] = real[0];
        bullet.values[1] = real[1];
        bullet.behavior = directed(ProjectileBehavior::AccelerateUpLeft, quadrant());
        break;
    case 2:
        bullet.counters[0] = integer[0];
        bullet.counters[1] = integer[1];
        bullet.behavior = directed(ProjectileBehavior::RampUpLeft, quadrant());
        break;
    case 15:
        bullet.values[0] = real[0];
        bullet.age = integer[0];
        bullet.behavior = ProjectileBehavior::CurvingShot;
        break;
    case 16:
    case 70:
        bullet.values[0] = real[0];
        bullet.values[1] = bullet.angle;
        bullet.age = integer[0];
        bullet.behavior = configuration == 16 ? ProjectileBehavior::SineShot : ProjectileBehavior::VortexWave;
        break;
    case 19:
        bullet.counters[0] = integer[0];
        bullet.counters[1] = integer[1];
        bullet.counters[3] = integer[3];
        bullet.behavior = ProjectileBehavior::MudBoat;
        bullet.clearProtected = 1;
        break;
    case 24: {
        set_angle_base();
        bullet.values[2] = fp::bits(.14);
        const std::array<double, 6> values{{.91, .915, .93, .94, 0., 0.}};
        bullet.values[3] = fp::bits(values[parameters.difficulty < 6 ? parameters.difficulty : 3]);
        bullet.age = integer[0];
        bullet.behavior = ProjectileBehavior::MagneticWhirlpool;
        break;
    }
    case 29:
        set_angle_base();
        bullet.values[2] = fp::bits(.05);
        bullet.counters[0] = integer[0];
        bullet.age = 0u - integer[0] * 2u;
        bullet.behavior = ProjectileBehavior::Ammonite;
        break;
    case 30:
        set_angle_base();
        bullet.values[2] = binary_float::to_binary64(binary_float::multiply(binary_float::integer(integer[2]),
                                                                            binary_float::binary64(fp::bits(.03)),
                                                                            static_cast<unsigned>(precision)));
        bullet.counters[0] = integer[0];
        bullet.age = 0u - integer[0] * 3u;
        bullet.behavior = ProjectileBehavior::SpiralPulse;
        break;
    case 34:
        set_angle_base();
        bullet.behavior = ProjectileBehavior::BubbleOrbit;
        bullet.clearProtected = 1;
        break;
    case 36:
        set_angle_base();
        bullet.values[2] = fp::bits(.1);
        bullet.counters[0] = integer[1] << 1;
        bullet.age = 0u - integer[1] * 3u;
        bullet.behavior = ProjectileBehavior::NarutoWhirlpool;
        break;
    case 50:
        bullet.counters[0] = random.integer_bits(2, precision, true) * 30u - 30u;
        bullet.behavior = ProjectileBehavior::RandomBend;
        break;
    case 51: bullet.behavior = ProjectileBehavior::FourthStageWave; break;
    case 53:
        bullet.counters[0] = integer[3];
        bullet.counters[1] = integer[4];
        bullet.behavior = directed(ProjectileBehavior::RampUpLeft, quadrant());
        break;
    case 60: bullet.behavior = ProjectileBehavior::DreamShot; break;
    case 62: bullet.behavior = ProjectileBehavior::DreamShotHard; break;
    case 63:
        if (parameters.frame == 121)
            bullet.values[0] = 0;
        else
            bullet.values[0] = binary_float::to_binary64(
                binary_float::multiply(random.real_number(fp::bits(3141.), precision),
                                       binary_float::binary64(fp::bits(.001)), static_cast<unsigned>(precision)));
        bullet.behavior = ProjectileBehavior::AstralProjection;
        break;
    case 96:
        bullet.counters[0] = integer[0];
        bullet.counters[1] = integer[1];
        bullet.values[0] = fp::bits(2.);
        bullet.behavior = ProjectileBehavior::DelayRamp;
        break;
    case 115:
        bullet.behavior = ProjectileBehavior::ExtraSpiral;
        bullet.values[0] = 0;
        break;
    default: break;
    }
}
}
