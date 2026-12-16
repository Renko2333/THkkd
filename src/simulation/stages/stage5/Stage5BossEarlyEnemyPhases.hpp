#pragma once
#include "simulation/math/Angles.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/ThrowGuard.hpp"
namespace kaikeidou {
namespace stage5_boss_early_detail {
struct EnemyPhase {
    double x, y, horizontalTarget, horizontalEasing, verticalTarget, verticalEasing;
    std::uint32_t duration, next;
    double nextHorizontal, nextVertical;
    bool spawn;
};
inline constexpr std::array<EnemyPhase, 20> enemy_phases{{
    {30.0, 140.0, 20.0, 30.0, 20.0, 20.0, 60, 1, 120.0, 40.0, true},
    {354.0, 30.0, 20.0, 30.0, 20.0, 20.0, 180, 2, 40.0, 40.0, false},
    {354.0, 140.0, 20.0, 30.0, 20.0, 20.0, 60, 3, 120.0, 40.0, true},
    {30.0, 30.0, 20.0, 30.0, 20.0, 20.0, 180, 0, 40.0, 40.0, false},
    {30.0, 140.0, 20.0, 30.0, 20.0, 20.0, 60, 1, 20.0, 40.0, true},
    {354.0, 30.0, 10.0, 20.0, 20.0, 20.0, 40, 2, 20.0, 40.0, true},
    {30.0, 30.0, 10.0, 20.0, 20.0, 20.0, 40, 3, 100.0, 40.0, true},
    {354.0, 30.0, 20.0, 30.0, 20.0, 20.0, 160, 4, 40.0, 40.0, false},
    {354.0, 140.0, 20.0, 30.0, 20.0, 20.0, 60, 5, 20.0, 40.0, true},
    {30.0, 30.0, 10.0, 20.0, 20.0, 20.0, 40, 6, 20.0, 40.0, true},
    {354.0, 30.0, 10.0, 20.0, 20.0, 20.0, 40, 7, 100.0, 40.0, true},
    {30.0, 30.0, 20.0, 30.0, 20.0, 20.0, 160, 0, 40.0, 40.0, false},
    {30.0, 140.0, 10.0, 30.0, 10.0, 20.0, 30, 1, 120.0, 40.0, true},
    {354.0, 30.0, 10.0, 30.0, 10.0, 20.0, 140, 2, 40.0, 40.0, false},
    {244.0, 30.0, 10.0, 20.0, 10.0, 30.0, 30, 3, 40.0, 120.0, true},
    {354.0, 418.0, 10.0, 20.0, 10.0, 30.0, 140, 4, 40.0, 40.0, false},
    {354.0, 308.0, 10.0, 30.0, 10.0, 20.0, 30, 5, 120.0, 40.0, true},
    {30.0, 418.0, 10.0, 30.0, 10.0, 20.0, 140, 6, 40.0, 40.0, false},
    {140.0, 418.0, 10.0, 20.0, 10.0, 30.0, 30, 7, 40.0, 120.0, true},
    {30.0, 30.0, 10.0, 20.0, 10.0, 30.0, 140, 0, 40.0, 40.0, false},
}};
template <class RandomSource>
inline void initialize_phase_spawn(unsigned phase, Projectile& b, RandomSource& random, RandomPrecision precision,
                                   const PreciseMath& m) {
    switch (phase) {
    case 0:
        b.position.x = m.store(
            m.sub(m.constant(-8.0), m.mul(random.real_number(fp::bits(320.0), precision), m.constant(0.05))));
        b.position.y = fp::bits(-30.0);
        b.behavior = ProjectileBehavior::WaterDanceHorizontal;
        b.values[0] = fp::bits(1.9);
        b.values[1] = fp::bits(0.2);
        b.clearProtected = 1u;
        break;
    case 2:
        b.position.x = m.store(
            m.add(m.mul(random.real_number(fp::bits(320.0), precision), m.constant(0.05)), m.constant(392.0)));
        b.position.y = fp::bits(-30.0);
        b.behavior = ProjectileBehavior::WaterDanceHorizontal;
        b.values[0] = fp::bits(-1.9);
        b.values[1] = fp::bits(0.2);
        b.clearProtected = 1u;
        break;
    case 4:
        b.position.x = m.store(
            m.sub(m.constant(-8.0), m.mul(random.real_number(fp::bits(80.0), precision), m.constant(0.05))));
        b.position.y = fp::bits(-30.0);
        b.behavior = ProjectileBehavior::WaterDanceStream;
        b.values[0] = fp::bits(8.4);
        b.values[1] = fp::bits(0.2);
        b.counters[0] = 3u;
        b.counters[1] = random.integer_bits(1, precision, true);
        b.counters[2] = 3u;
        b.clearProtected = 1u;
        break;
    case 5:
        b.position.x = m.store(
            m.add(m.mul(random.real_number(fp::bits(80.0), precision), m.constant(0.05)), m.constant(392.0)));
        b.position.y = fp::bits(-30.0);
        b.behavior = ProjectileBehavior::WaterDanceStream;
        b.values[0] = fp::bits(-8.4);
        b.values[1] = fp::bits(0.2);
        b.counters[0] = 3u;
        b.counters[1] = random.integer_bits(1, precision, true);
        b.counters[2] = 3u;
        b.clearProtected = 1u;
        break;
    case 6:
        b.position.x = m.store(
            m.sub(m.constant(-8.0), m.mul(random.real_number(fp::bits(320.0), precision), m.constant(0.05))));
        b.position.y = fp::bits(-30.0);
        b.behavior = ProjectileBehavior::WaterDanceStream;
        b.values[0] = fp::bits(2.35);
        b.values[1] = fp::bits(0.2);
        b.counters[0] = 6u;
        b.counters[1] = random.integer_bits(1, precision, true);
        b.counters[2] = 8u;
        b.clearProtected = 1u;
        break;
    case 8:
        b.position.x = m.store(
            m.add(m.mul(random.real_number(fp::bits(80.0), precision), m.constant(0.05)), m.constant(392.0)));
        b.position.y = fp::bits(-30.0);
        b.behavior = ProjectileBehavior::WaterDanceStream;
        b.values[0] = fp::bits(-8.4);
        b.values[1] = fp::bits(0.2);
        b.counters[0] = 3u;
        b.counters[1] = random.integer_bits(1, precision, true);
        b.counters[2] = 3u;
        b.clearProtected = 1u;
        break;
    case 9:
        b.position.x = m.store(
            m.sub(m.constant(-8.0), m.mul(random.real_number(fp::bits(80.0), precision), m.constant(0.05))));
        b.position.y = fp::bits(-30.0);
        b.behavior = ProjectileBehavior::WaterDanceStream;
        b.values[0] = fp::bits(8.4);
        b.values[1] = fp::bits(0.2);
        b.counters[0] = 3u;
        b.counters[1] = random.integer_bits(1, precision, true);
        b.counters[2] = 3u;
        b.clearProtected = 1u;
        break;
    case 10:
        b.position.x = m.store(
            m.add(m.mul(random.real_number(fp::bits(320.0), precision), m.constant(0.05)), m.constant(392.0)));
        b.position.y = fp::bits(-30.0);
        b.behavior = ProjectileBehavior::WaterDanceStream;
        b.values[0] = fp::bits(-2.35);
        b.values[1] = fp::bits(0.2);
        b.counters[0] = 6u;
        b.counters[1] = random.integer_bits(1, precision, true);
        b.counters[2] = 8u;
        b.clearProtected = 1u;
        break;
    case 12:
        b.position.x = m.store(
            m.sub(m.constant(-8.0), m.mul(random.real_number(fp::bits(320.0), precision), m.constant(0.05))));
        b.position.y = fp::bits(-20.0);
        b.behavior = ProjectileBehavior::WaterDanceVertical;
        b.values[1] = fp::bits(0.2);
        b.values[3] = fp::bits(angle::halfPi);
        b.counters[1] = random.integer_bits(1, precision, true);
        b.counters[3] = 0u;
        b.clearProtected = 1u;
        break;
    case 14:
        b.position.x = fp::bits(404.0);
        b.position.y = m.store(
            m.sub(m.constant(-8.0), m.mul(random.real_number(fp::bits(320.0), precision), m.constant(0.05))));
        b.behavior = ProjectileBehavior::WaterDanceVertical;
        b.values[0] = fp::bits(0.0);
        b.values[2] = fp::bits(2.5);
        b.values[1] = fp::bits(0.2);
        b.values[3] = fp::bits(angle::pi);
        b.counters[1] = random.integer_bits(1, precision, true);
        b.counters[3] = 1u;
        b.clearProtected = 1u;
        break;
    case 16:
        b.position.x = m.store(
            m.add(m.mul(random.real_number(fp::bits(320.0), precision), m.constant(0.05)), m.constant(392.0)));
        b.position.y = fp::bits(478.0);
        b.behavior = ProjectileBehavior::WaterDanceVertical;
        b.values[0] = fp::bits(-1.9);
        b.values[2] = fp::bits(0.0);
        b.values[1] = fp::bits(0.2);
        b.values[3] = fp::bits(-angle::halfPi);
        b.counters[1] = random.integer_bits(1, precision, true);
        b.counters[3] = 2u;
        b.clearProtected = 1u;
        break;
    case 18:
        b.position.x = fp::bits(-20.0);
        b.position.y = m.store(
            m.add(m.mul(random.real_number(fp::bits(320.0), precision), m.constant(0.05)), m.constant(456.0)));
        b.behavior = ProjectileBehavior::WaterDanceVertical;
        b.values[0] = fp::bits(0.0);
        b.values[2] = fp::bits(-2.5);
        b.values[1] = fp::bits(0.2);
        b.values[3] = fp::bits(0.0);
        b.counters[1] = random.integer_bits(1, precision, true);
        b.counters[3] = 3u;
        b.clearProtected = 1u;
        break;
    default: THKKD_THROW((std::out_of_range("Stage5 early phase has no spawn")));
    }
}
}
}
