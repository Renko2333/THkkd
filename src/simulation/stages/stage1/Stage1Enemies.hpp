#pragma once
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteDivide.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/player/OptionsMotion.hpp"
#include "simulation/player/PlayerOptions.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"
#include "simulation/projectile/ProjectilePattern.hpp"
#include <cmath>

namespace kaikeidou::stages::stage1::enemies {

inline void openingCurve(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    const auto& stage = world.stage;
    auto& random = world.random;
    const PreciseMath math{battleBits};
    const auto age_bits = enemy.age;
    const auto age =
        age_bits >> 31 ? static_cast<std::int64_t>(age_bits) - 0x100000000ll : static_cast<std::int64_t>(age_bits);
    const bool left_side = enemy.parameters.counters[0] == 0;
    if (age < 101) {
        enemy.position.x =
            math.store(math.add(math.constant(left_side ? 2. : -2.), binary_float::binary64(enemy.position.x)));
        const auto dy = math.integer(static_cast<std::uint32_t>(4 - age / 20));
        enemy.position.y = math.store(math.add(dy, binary_float::binary64(enemy.position.y)));
    } else if (age == 150) {
        const auto kind_bits = enemy.kind;
        const auto kind = kind_bits >> 31 ? static_cast<std::int64_t>(kind_bits) - 0x100000000ll
                                          : static_cast<std::int64_t>(kind_bits);
        if (stage.difficulty == 0 && kind > 1) return;
        const std::array<std::uint32_t, 6> counts{{1, 1, 5, 7, 0, 0}};
        const std::array<double, 6> speeds{{1.1, 1.3, 1.6, 1.6, 0., 0.}};
        const auto difficulty = stage.difficulty < 6 ? stage.difficulty : 3;
        ProjectileEmission emission;
        emission.allocation.kind = 0;
        emission.allocation.group = 0;
        emission.allocation.color =
            left_side ? std::array<std::uint32_t, 3>{{255, 0, 0}} : std::array<std::uint32_t, 3>{{0, 204, 0}};
        emission.allocation.blend = 0;
        emission.allocation.opacity = 255;
        emission.allocation.delayed = 1;
        emission.allocation.sound = 41;
        emission.x = enemy.position.x;
        emission.y = enemy.position.y;
        emission.count = counts[difficulty];
        emission.spacing = fp::bits(.2);
        emission.speed = fp::bits(speeds[difficulty]);
        emission.angle = 0;
        emission.absolute = 0;
        emission.pattern = LaunchPattern::Straight;
        emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
    } else if (age > 169) {
        auto horizontal = math.add(binary_float::binary64(enemy.velocity.x), math.constant(1.));
        if (!left_side) horizontal.negative = !horizontal.negative;
        enemy.position.x = math.store(math.add(binary_float::binary64(enemy.position.x), horizontal));
        enemy.position.y = math.store(math.sub(binary_float::binary64(enemy.position.y), math.constant(.7)));
        enemy.velocity.x = math.store(math.add(binary_float::binary64(enemy.velocity.x), math.constant(.09)));
        const auto x = fp::real(enemy.position.x);
        if (x > 404. || x < -20.) enemy.active = 0;
    }
    random.integer_bits(1, battlePrecision, true);
}

inline void pausedFormation(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    const auto add_to = [&](std::uint64_t& destination, std::uint64_t operand) {
        destination = binary_float::to_binary64(
            binary_float::add(binary_float::binary64(destination), binary_float::binary64(operand), battleBits));
    };
    const auto age = signedWord(enemy.age);
    const auto entry_end = signedWord(enemy.parameters.counters[0] << 1);
    if (age <= entry_end) {
        add_to(enemy.position.x, enemy.velocity.x);
        add_to(enemy.position.y, enemy.velocity.y);
    } else if (age == 50) {
        stage.reals[0] = fp::bits(2.);
        stage.reals[1] = fp::bits(.95);
        const std::array<std::uint32_t, 6> counts{{2, 3, 9, 11, 0, 0}};
        const std::array<double, 6> spacings{{.7, .45, .22, .2, 0., 0.}};
        const std::array<double, 6> speeds{{1.1, 1.3, 2., 2.2, 0., 0.}};
        const auto difficulty = stage.difficulty < 6 ? stage.difficulty : 3;
        ProjectileEmission emission;
        emission.allocation.kind = 0;
        emission.allocation.group = 0;
        emission.allocation.color = {{221, 34, 0}};
        emission.allocation.blend = 0;
        emission.allocation.opacity = 255;
        emission.allocation.delayed = 1;
        emission.allocation.sound = 41;
        emission.x = enemy.position.x;
        emission.y = enemy.position.y;
        emission.count = counts[difficulty];
        emission.spacing = fp::bits(spacings[difficulty]);
        emission.speed = fp::bits(speeds[difficulty]);
        emission.angle = 0;
        emission.absolute = 0;
        emission.pattern = LaunchPattern::Accelerating;
        emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
    } else if (age >= 160) {
        add_to(enemy.position.x, enemy.parameters.values[0]);
        add_to(enemy.position.y, fp::bits(1.));
        const auto x = fp::real(enemy.position.x);
        if (x <= -20. || x >= 404.) enemy.active = 0;
    }
    random.integer_bits(1, battlePrecision, true);
}

inline void verticalSine(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto working = battleBits;
    const auto number = [](std::uint64_t value) { return binary64(value); };
    enemy.position.x =
        to_binary64(add(multiply(trig::sine(enemy.parameters.values[1]), number(fp::bits(20.)), working),
                        number(enemy.parameters.values[0]), working));
    enemy.position.y = to_binary64(add(number(enemy.position.y), number(fp::bits(.9)), working));
    enemy.parameters.values[1] =
        to_binary64(add(number(enemy.parameters.values[1]), number(enemy.parameters.values[2]), working));
    if (fp::real(enemy.position.y) > 468.) enemy.active = 0;
    const auto difficulty_bits = stage.difficulty;
    const auto signed_difficulty =
        difficulty_bits >> 31 ? static_cast<std::int64_t>(difficulty_bits) - 0x100000000ll : difficulty_bits;
    const bool low_difficulty = signed_difficulty <= 1;
    const auto age = enemy.age;
    if (age == 80 || (!low_difficulty && age == 14)) {
        stage.reals[0] = fp::bits(2.);
        stage.reals[1] = fp::bits(.95);
        const auto difficulty = difficulty_bits < 6 ? difficulty_bits : 3;
        const std::array<double, 6> speeds{{1.1, 1.3, 1.8, 2., 0., 0.}};
        const std::array<double, 6> low_spacings{{.8, .7, 0., 0., 0., 0.}};
        const std::array<double, 6> high_spacings{{0., 0., .2, .18, 0., 0.}};
        const bool red = enemy.kind == 0;
        ProjectileEmission emission;
        emission.allocation.kind = 3;
        emission.allocation.group = 0;
        emission.allocation.color =
            red ? std::array<std::uint32_t, 3>{{255, 34, 34}} : std::array<std::uint32_t, 3>{{34, 34, 255}};
        emission.allocation.blend = 0;
        emission.allocation.opacity = 255;
        emission.allocation.delayed = 1;
        emission.allocation.sound = 41;
        emission.x = enemy.position.x;
        emission.y = enemy.position.y;
        emission.count = low_difficulty ? (red ? 1u : 2u) : (red ? 7u : 6u);
        emission.spacing = fp::bits(low_difficulty ? low_spacings[difficulty] : high_spacings[difficulty]);
        emission.speed = fp::bits(speeds[difficulty]);
        emission.angle = 0;
        emission.absolute = 0;
        emission.pattern = LaunchPattern::Accelerating;
        emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
    }
    random.integer_bits(1, battlePrecision, true);
}

inline void wideVerticalSine(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto working = battleBits;
    const auto horizontal = multiply(trig::sine(enemy.parameters.values[1]), binary64(fp::bits(20.)), working);
    enemy.position.x = to_binary64(add(horizontal, binary64(enemy.parameters.values[0]), working));
    auto drift = multiply(binary64(enemy.parameters.values[2]), binary64(fp::bits(30.)), working);
    drift.negative = !drift.negative;
    enemy.parameters.values[0] = to_binary64(add(binary64(enemy.parameters.values[0]), drift, working));
    enemy.position.y = to_binary64(add(binary64(enemy.position.y), binary64(fp::bits(.9)), working));
    enemy.parameters.values[1] =
        to_binary64(add(binary64(enemy.parameters.values[1]), binary64(enemy.parameters.values[2]), working));
    const auto x = fp::real(enemy.position.x);
    if (x < -50. || x > 434.) enemy.active = 0;
    const bool low_difficulty = signedWord(stage.difficulty) <= 1;
    const auto age = enemy.age;
    if ((low_difficulty && age == 120) || (!low_difficulty && (age == 14 || age == 80))) {
        stage.reals[0] = fp::bits(2.);
        stage.reals[1] = fp::bits(.95);
        const bool nonpositive = fp::real(enemy.parameters.values[2]) <= 0.;
        const std::array<double, 6> speeds{{1.1, 1.3, 1.8, 2., 0., 0.}};
        const std::array<double, 6> low_spacing{{.8, .7, 0., 0., 0., 0.}};
        const std::array<double, 6> high_spacing{{0., 0., .2, .18, 0., 0.}};
        const auto difficulty = stage.difficulty < 6 ? stage.difficulty : 3;
        ProjectileEmission emission;
        emission.allocation.kind = 0;
        emission.allocation.group = 0;
        emission.allocation.color =
            nonpositive ? std::array<std::uint32_t, 3>{{34, 255, 34}} : std::array<std::uint32_t, 3>{{255, 119, 0}};
        emission.allocation.blend = 0;
        emission.allocation.opacity = 255;
        emission.allocation.delayed = 1;
        emission.allocation.sound = 41;
        emission.x = enemy.position.x;
        emission.y = enemy.position.y;
        emission.count = low_difficulty ? (nonpositive ? 2u : 1u) : (nonpositive ? 6u : 7u);
        emission.spacing = fp::bits(low_difficulty ? low_spacing[difficulty] : high_spacing[difficulty]);
        emission.speed = fp::bits(speeds[difficulty]);
        emission.angle = 0;
        emission.absolute = 0;
        emission.pattern = LaunchPattern::Accelerating;
        emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
    }
    random.integer_bits(1, battlePrecision, true);
}

inline void lateralOscillation(Enemy& enemy) {

    using namespace binary_float;
    const auto store = [&](std::uint64_t& offset, Number value) { offset = to_binary64(value); };
    const auto real = [&](std::uint64_t offset) { return binary64(offset); };
    const auto constant = [](double value) { return binary64(fp::bits(value)); };
    store(enemy.position.x, add(multiply(trig::sine(enemy.parameters.values[1]), constant(20.), battleBits),
                                real(enemy.parameters.values[0]), battleBits));
    const auto y = fp::real(enemy.position.y);
    if (y > 100. && y < 138.) {
        store(enemy.position.y, add(real(enemy.position.y), constant(.4), battleBits));
        auto displacement = multiply(real(enemy.parameters.values[2]), constant(80.), battleBits);
        displacement.negative = !displacement.negative;
        store(enemy.parameters.values[0], add(real(enemy.parameters.values[0]), displacement, battleBits));
    } else
        store(enemy.position.y, add(real(enemy.position.y), constant(.9), battleBits));
    store(enemy.parameters.values[1],
          add(real(enemy.parameters.values[1]), real(enemy.parameters.values[2]), battleBits));
    if (fp::real(enemy.position.y) > 468.) enemy.active = 0;
}

inline void horizontalSine(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto working = battleBits;
    const auto n = [](std::uint64_t bits) { return binary64(bits); };
    auto displacement = multiply(n(enemy.parameters.values[2]), n(fp::bits(50.)), working);
    displacement.negative = !displacement.negative;
    enemy.position.x = to_binary64(add(n(enemy.position.x), displacement, working));
    enemy.position.y = to_binary64(add(multiply(trig::sine(enemy.parameters.values[1]), n(fp::bits(20.)), working),
                                       n(enemy.parameters.values[0]), working));
    if (signedWord(enemy.age) > 100) {
        const auto x = fp::real(enemy.position.x);
        if (x < -20. || x > 404.) enemy.active = 0;
    }
    enemy.parameters.values[1] =
        to_binary64(add(n(enemy.parameters.values[1]), n(enemy.parameters.values[2]), working));
    enemy.parameters.values[0] = to_binary64(add(n(enemy.parameters.values[0]), n(fp::bits(.4)), working));
    const bool low = signedWord(stage.difficulty) <= 1;
    if (enemy.age == (low ? 76u : 36u)) {
        stage.reals[0] = fp::bits(2.);
        stage.reals[1] = fp::bits(.95);
        const auto difficulty = stage.difficulty < 6 ? stage.difficulty : 3;
        const std::array<double, 6> speeds{{1.1, 1.3, 1.8, 2., 0., 0.}};
        const std::array<double, 6> low_spacings{{.55, .4, 0., 0., 0., 0.}};
        const std::array<double, 6> high_spacings{{0., 0., .2, .18, 0., 0.}};
        ProjectileEmission emission;
        emission.allocation.kind = 10;
        emission.allocation.group = 0;
        emission.allocation.color = enemy.kind == 0 ? std::array<std::uint32_t, 3>{{255, 34, 34}}
                                                    : std::array<std::uint32_t, 3>{{0, 255, 0}};
        emission.allocation.blend = 0;
        emission.allocation.opacity = 255;
        emission.allocation.delayed = 1;
        emission.allocation.sound = 41;
        emission.x = enemy.position.x;
        emission.y = enemy.position.y;
        emission.count = low ? 2u : 5u;
        emission.spacing = fp::bits(low ? low_spacings[difficulty] : high_spacings[difficulty]);
        emission.speed = fp::bits(speeds[difficulty]);
        emission.angle = 0;
        emission.absolute = 0;
        emission.pattern = LaunchPattern::Accelerating;
        emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
    }
}

inline void crossingShot(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto working = battleBits;
    enemy.position.x = to_binary64(add(binary64(enemy.position.x), binary64(enemy.velocity.x), working));
    enemy.position.y = to_binary64(add(binary64(enemy.position.y), binary64(fp::bits(1.8)), working));
    if (fp::real(enemy.position.y) >= 468.) enemy.active = 0;
    if (enemy.age != 92) return;
    const std::array<double, 6> speeds{{1.7, 1.9, 1.9, 2.1, 0., 0.}};
    const std::array<double, 6> spacings{{.78, .52, .26, .17, 0., 0.}};
    const auto emit = [&](LaunchPattern pattern, const std::array<std::uint32_t, 6>& counts) {
        const auto difficulty = stage.difficulty < 6 ? stage.difficulty : 3;
        ProjectileEmission emission;
        emission.allocation.kind = 3;
        emission.allocation.group = 0;
        emission.allocation.color = {{0, 204, 204}};
        emission.allocation.blend = 0;
        emission.allocation.opacity = 255;
        emission.allocation.delayed = 1;
        emission.allocation.sound = 41;
        emission.speed = fp::bits(speeds[difficulty]);
        emission.spacing = fp::bits(spacings[difficulty]);
        emission.count = counts[difficulty];
        emission.x = enemy.position.x;
        emission.y = enemy.position.y;
        emission.angle = 0;
        emission.absolute = 0;
        emission.pattern = pattern;
        emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
    };
    const auto signed_difficulty =
        stage.difficulty >> 31 ? static_cast<std::int64_t>(stage.difficulty) - 0x100000000ll : stage.difficulty;
    if (signed_difficulty >= 2) {
        stage.reals[0] = fp::bits(2.);
        stage.reals[1] = fp::bits(.93);
        emit(LaunchPattern::Accelerating, {{2, 2, 4, 6, 0, 0}});
    }
    emit(LaunchPattern::Straight, {{2, 4, 3, 5, 0, 0}});
}

inline void parabolaRight(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto working = battleBits;
    const auto n = [](std::uint64_t bits) { return binary64(bits); };
    enemy.position.x = to_binary64(add(n(enemy.position.x), n(fp::bits(.9)), working));
    enemy.position.y = to_binary64(add(n(enemy.position.y), n(enemy.velocity.y), working));
    enemy.velocity.y = to_binary64(add(n(enemy.velocity.y), n(fp::bits(.015)), working));
    if (fp::real(enemy.position.y) >= 468.) enemy.active = 0;
    const auto difficulty = stage.difficulty;
    const bool high = difficulty < 0x80000000u && difficulty >= 2;
    if ((high && enemy.age == 60) || enemy.age == 170) {
        stage.integers[0] = 0;
        stage.integers[1] = 120;
        const auto index = difficulty < 6 ? difficulty : 3;
        const std::array<std::uint32_t, 6> counts{{9, 13, 31, 39, 0, 0}};
        const std::array<double, 6> speeds{{1.3, 1.6, 2.2, 2.5, 0., 0.}};
        ProjectileEmission emission;
        emission.allocation.kind = 10;
        emission.allocation.group = 0;
        emission.allocation.color = {{255, 17, 119}};
        emission.allocation.blend = 0;
        emission.allocation.opacity = 255;
        emission.allocation.delayed = 1;
        emission.allocation.sound = 41;
        emission.x = enemy.position.x;
        emission.y = enemy.position.y;
        emission.count = counts[index];
        emission.spacing = emission.count
                               ? to_binary64(divide(n(fp::bits(angle::twoPi)), integer(emission.count), working))
                               : fp::infinity;
        emission.speed = fp::bits(speeds[index]);
        emission.angle = 0;
        emission.absolute = 0;
        emission.pattern = LaunchPattern::Ramp;
        emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
    }
}

namespace leftParabola {
inline std::uint32_t difficulty_index(std::uint32_t difficulty) {
    return difficulty < 6 ? difficulty : 3;
}
inline std::uint32_t count(std::uint32_t difficulty) {
    const std::array<std::uint32_t, 6> counts{{9, 13, 31, 39, 0, 0}};
    return counts[difficulty_index(difficulty)];
}
}
inline void parabolaLeft(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto working = battleBits;
    enemy.position.x = to_binary64(add(binary64(enemy.position.x), binary64(fp::bits(-.9)), working));
    enemy.position.y = to_binary64(add(binary64(enemy.position.y), binary64(enemy.velocity.y), working));
    enemy.velocity.y = to_binary64(add(binary64(enemy.velocity.y), binary64(fp::bits(0.015)), working));
    if (fp::real(enemy.position.y) >= 468.) enemy.active = 0;
    const auto signed_difficulty =
        stage.difficulty >> 31 ? static_cast<std::int64_t>(stage.difficulty) - 0x100000000ll : stage.difficulty;
    if (!((signed_difficulty >= 2 && enemy.age == 80) || enemy.age == 170)) return;
    stage.integers[0] = 0;
    stage.integers[1] = 120;
    const std::array<double, 6> speeds{{1.3, 1.6, 2.2, 2.5, 0., 0.}};
    const auto speed = fp::bits(speeds[leftParabola::difficulty_index(stage.difficulty)]);
    const auto divisor = leftParabola::count(stage.difficulty);
    const auto spacing =
        divisor ? to_binary64(divide(binary64(fp::bits(angle::twoPi)), integer(divisor), working)) : fp::infinity;
    const auto count = leftParabola::count(stage.difficulty);
    ProjectileEmission emission;
    emission.allocation.kind = 10;
    emission.allocation.group = 0;
    emission.allocation.color = {{17, 119, 255}};
    emission.allocation.blend = 0;
    emission.allocation.opacity = 255;
    emission.allocation.delayed = 1;
    emission.allocation.sound = 41;
    emission.speed = speed;
    emission.spacing = spacing;
    emission.count = count;
    emission.x = enemy.position.x;
    emission.y = enemy.position.y;
    emission.angle = 0;
    emission.absolute = 0;
    emission.pattern = LaunchPattern::Ramp;
    emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
}

inline void verticalReversal(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto age = enemy.age;
    const bool descending = age <= 80 || age >= 0x80000000u;
    auto step = binary64(fp::bits(3.));
    step.negative = !descending;
    enemy.position.y = to_binary64(add(binary64(enemy.position.y), step, battleBits));
    if (!descending && fp::real(enemy.position.y) < -20.) enemy.active = 0;
    if (age == 80 && stage.difficulty >= 2 && stage.difficulty < 0x80000000u) {
        ProjectileEmission emission;
        emission.allocation.kind = 10;
        emission.allocation.group = 2;
        emission.allocation.color = {{0, 0, 255}};
        emission.allocation.blend = 0;
        emission.allocation.opacity = 255;
        emission.allocation.delayed = 0;
        emission.allocation.sound = 41;
        emission.x = enemy.position.x;
        emission.y = enemy.position.y;
        emission.count = 1;
        emission.spacing = 0;
        emission.speed = fp::bits(2.);
        emission.angle = fp::bits(angle::halfPi);
        emission.absolute = 1;
        emission.pattern = LaunchPattern::Straight;
        emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
    }
}

inline void cornerRight(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto age = enemy.age;
    const auto working = battleBits;
    const auto move = [&](std::uint64_t& offset, double amount) {
        offset = to_binary64(add(binary64(offset), binary64(fp::bits(amount)), working));
    };
    if (age <= 80 || age >= 0x80000000u)
        move(enemy.position.x, 2.);
    else if (age <= 110)
        move(enemy.position.y, 2.);
    else {
        move(enemy.position.x, -3.);
        if (fp::real(enemy.position.x) < -30.) enemy.active = 0;
    }
    const auto difficulty = stage.difficulty;
    const bool high = difficulty >= 2 && difficulty < 0x80000000u;
    if ((age != 30 || !high) && age != 110) return;
    const auto index = difficulty < 6 ? difficulty : 3;
    const std::array<std::uint32_t, 6> counts{{1, 1, 5, 7, 0, 0}};
    const std::array<double, 6> spacings{{.3, .25, .2, .18, 0., 0.}};
    const std::array<double, 6> speeds{{1.1, 1.5, 2., 2., 0., 0.}};
    const auto fire = [&](LaunchPattern pattern) {
        ProjectileEmission emission;
        emission.allocation.kind = 0;
        emission.allocation.group = 1;
        emission.allocation.color = {{0, 255, 255}};
        emission.allocation.blend = 0;
        emission.allocation.opacity = 255;
        emission.allocation.delayed = 0;
        emission.allocation.sound = 41;
        emission.x = enemy.position.x;
        emission.y = enemy.position.y;
        emission.count = counts[index];
        emission.spacing = fp::bits(spacings[index]);
        emission.speed = fp::bits(speeds[index]);
        emission.angle = 0;
        emission.absolute = 0;
        emission.pattern = pattern;
        emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
    };
    const auto timed_fire = [&](std::uint32_t delay) {
        stage.integers[0] = 0;
        stage.integers[1] = delay;
        fire(LaunchPattern::Ramp);
    };
    if (difficulty >= 1 && difficulty < 0x80000000u) {
        if (high) timed_fire(45);
        timed_fire(30);
    }
    timed_fire(15);
    fire(LaunchPattern::Straight);
}

inline void cornerLeft(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto working = battleBits;
    const auto age = signedWord(enemy.age);
    if (age <= 80) {
        enemy.position.x = to_binary64(add(binary64(enemy.position.x), binary64(fp::bits(-2.)), working));
    } else if (age <= 110) {
        enemy.position.y = to_binary64(add(binary64(enemy.position.y), binary64(fp::bits(2.)), working));
    } else {
        enemy.position.x = to_binary64(add(binary64(enemy.position.x), binary64(fp::bits(3.)), working));
        if (fp::real(enemy.position.x) > 414.) enemy.active = 0;
    }
    if (!((enemy.age == 30 && signedWord(stage.difficulty) >= 2) || enemy.age == 110)) return;
    const auto emit = [&](LaunchPattern pattern, std::uint32_t timer) {
        if (pattern == LaunchPattern::Ramp) {
            stage.integers[0] = 0;
            stage.integers[1] = timer;
        }
        const auto difficulty = stage.difficulty < 6 ? stage.difficulty : 3;
        const std::array<double, 6> speeds{{1.1, 1.5, 2., 2., 0., 0.}};
        const std::array<double, 6> spacings{{.3, .25, .2, .18, 0., 0.}};
        const std::array<std::uint32_t, 6> counts{{1, 1, 5, 7, 0, 0}};
        ProjectileEmission emission;
        emission.allocation.kind = 0;
        emission.allocation.group = 1;
        emission.allocation.color = {{255, 128, 0}};
        emission.allocation.blend = 0;
        emission.allocation.opacity = 255;
        emission.allocation.delayed = 0;
        emission.allocation.sound = 41;
        emission.speed = fp::bits(speeds[difficulty]);
        emission.spacing = fp::bits(spacings[difficulty]);
        emission.count = counts[difficulty];
        emission.x = enemy.position.x;
        emission.y = enemy.position.y;
        emission.angle = 0;
        emission.absolute = 0;
        emission.pattern = pattern;
        emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
    };
    if (signedWord(stage.difficulty) >= 1) {
        if (signedWord(stage.difficulty) >= 2) emit(LaunchPattern::Ramp, 45);
        emit(LaunchPattern::Ramp, 30);
    }
    emit(LaunchPattern::Ramp, 15);
    emit(LaunchPattern::Straight, 0);
}

inline void fallingVolley(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto working = battleBits;
    enemy.position.y = to_binary64(add(binary64(enemy.position.y), binary64(enemy.velocity.y), working));
    const auto y = fp::real(enemy.position.y);
    if (y > 480.) enemy.active = 0;
    const auto difficulty = stage.difficulty;
    const std::array<std::uint32_t, 6> periods{{29, 25, 13, 8, 0, 0}};
    const auto period = periods[difficulty < 6 ? difficulty : 3];
    if (signedRemainder(enemy.age, period) != 0 || y >= 454.) return;
    const auto emit = [&](std::array<std::uint32_t, 3> color, std::uint64_t spacing, std::uint64_t angle) {
        ProjectileEmission emission;
        emission.allocation.kind = 0;
        emission.allocation.group = 0;
        emission.allocation.color = color;
        emission.allocation.blend = 0;
        emission.allocation.opacity = 255;
        emission.allocation.delayed = 1;
        emission.allocation.sound = 41;
        emission.x = enemy.position.x;
        emission.y = enemy.position.y;
        emission.count = 2;
        emission.spacing = spacing;
        emission.speed = to_binary64(
            add(multiply(integer(difficulty), binary64(fp::bits(.4)), working), binary64(fp::bits(1.5)), working));
        emission.angle = angle;
        emission.absolute = 1;
        emission.pattern = LaunchPattern::Straight;
        emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
    };
    emit({{204, 204, 0}}, fp::bits(angle::halfPi), fp::bits(-angle::halfPi));
    emit({{0, 204, 204}}, fp::bits(angle::halfPi), fp::bits(angle::halfPi));
    if (signedWord(difficulty) >= 1) {
        emit({{204, 0, 204}}, fp::bits(angle::pi), fp::bits(angle::halfPi));
        if (signedWord(difficulty) >= 2) emit({{34, 34, 255}}, fp::bits(angle::pi), 0);
    }
}

namespace midbossMotion {

inline void ease(std::uint64_t& field, std::uint64_t target, std::uint64_t divisor, RandomPrecision precision) {
    field = easeToward(field, target, divisor, static_cast<unsigned>(precision));
}
inline void move(Enemy& enemy, const StageState& parameters, std::uint64_t divisor, RandomPrecision precision) {
    ease(enemy.position.x, parameters.reals[0], divisor, precision);
    ease(enemy.position.y, parameters.reals[1], divisor, precision);
}
inline std::uint64_t to_degrees(std::uint64_t angle, unsigned bits) {
    using namespace binary_float;
    return to_binary64(divide(multiply(binary64(angle), integer(180), bits), binary64(fp::bits(angle::pi)), bits));
}
inline std::uint64_t to_radians(std::uint64_t angle, unsigned bits) {
    using namespace binary_float;
    return to_binary64(divide(multiply(binary64(angle), binary64(fp::bits(angle::pi)), bits), integer(180), bits));
}
inline void choose_target(Enemy& enemy, std::uint64_t player_x, StageState& parameters, Random& random,
                          RandomPrecision precision, bool sixteenth) {
    using namespace binary_float;
    const auto bits = static_cast<unsigned>(precision);
    enemy.age = 0;
    const auto px = fp::real(player_x);
    const auto clamped = px < 120. ? 120. : (px > 264. ? 264. : px);
    if (fp::real(enemy.position.x) > clamped) {
        const auto shift = random.real_number(fp::bits(80.), precision);
        parameters.reals[0] =
            to_binary64(add(subtract(binary64(enemy.position.x), shift, bits), integer(20), bits));
    } else {
        const auto shift = random.real_number(fp::bits(80.), precision);
        parameters.reals[0] =
            to_binary64(subtract(add(shift, binary64(enemy.position.x), bits), integer(20), bits));
    }
    if (fp::real(parameters.reals[0]) < 60.)
        parameters.reals[0] = to_binary64(add(random.real_number(fp::bits(30.), precision), integer(60), bits));
    else if (fp::real(parameters.reals[0]) > 324.)
        parameters.reals[0] =
            to_binary64(subtract(integer(324), random.real_number(fp::bits(30.), precision), bits));
    parameters.reals[1] = to_binary64(
        add(random.real_number(fp::bits(sixteenth ? 40. : 70.), precision), integer(sixteenth ? 35u : 40u), bits));
}
inline void fire(Enemy& enemy, ProjectilePools& projectiles, std::uint64_t player_x, std::uint64_t player_y,
                 const StageState& parameters, RandomPrecision precision, bool sixteenth) {
    using namespace binary_float;
    const auto bits = static_cast<unsigned>(precision);
    const auto dx = to_binary64(subtract(binary64(player_x), binary64(enemy.position.x), bits));
    const auto dy = to_binary64(subtract(binary64(player_y), binary64(enemy.position.y), bits));
    const auto aim = to_binary64(trig::atan2(dy, dx));
    const auto vx = to_binary64(multiply(trig::cosine(aim), binary64(parameters.reals[3]), bits));
    const auto vy = to_binary64(multiply(trig::sine(aim), binary64(parameters.reals[3]), bits));
    const auto degrees = to_degrees(aim, bits);
    for (unsigned ring = 0; ring < (sixteenth ? 2u : 1u); ++ring) {
        for (std::uint32_t i = 0; signedWord(i) <= signedWord(parameters.integers[sixteenth ? 0 : 4]); ++i) {
            const auto slot = allocate_projectile(projectiles, {10, 0, {{0, 255, 10}}, 0, 255, 1, 41});
            if (slot == -1) continue;
            auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
            bullet.behavior = ProjectileBehavior::GambleCharge;
            bullet.position.x = enemy.position.x;
            bullet.position.y = enemy.position.y;
            Number offset;
            if (sixteenth) {
                const auto value = signedWord(i * 360u) / signedWord(parameters.integers[0] + 1u);
                offset = integer(static_cast<std::uint32_t>(value));
            } else
                offset = multiply(integer(i), binary64(parameters.reals[2]), bits);
            const auto angle = to_radians(to_binary64(add(offset, binary64(degrees), bits)), bits);
            bullet.angle = angle;
            const auto cos = trig::cosine(angle);
            bullet.velocity.x =
                to_binary64(sixteenth ? multiply(cos, binary64(fp::bits(3.5)), bits) : add(cos, cos, bits));
            const auto sin = trig::sine(angle);
            bullet.velocity.y =
                to_binary64(sixteenth ? multiply(sin, binary64(fp::bits(3.5)), bits) : add(sin, sin, bits));
            bullet.values[0] = vx;
            bullet.values[1] = vy;
            bullet.values[2] = aim;
            bullet.values[3] = sixteenth ? (ring ? fp::bits(0.985) : fp::bits(0.93)) : fp::bits(0.99);
            bullet.age = 0;
        }
    }
}
}
inline void approachCenter(Enemy& enemy) {

    midbossMotion::ease(enemy.position.x, enemy.parameters.values[0], fp::bits(20.), battlePrecision);
    midbossMotion::ease(enemy.position.y, enemy.parameters.values[1], fp::bits(20.), battlePrecision);
}
inline void approachPoint(Enemy& enemy) {

    midbossMotion::ease(enemy.position.x, enemy.parameters.values[0], enemy.parameters.values[2], battlePrecision);
    midbossMotion::ease(enemy.position.y, enemy.parameters.values[1], enemy.parameters.values[3], battlePrecision);
}
inline void midbossWander(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    midbossMotion::move(enemy, stage, fp::bits(30.), battlePrecision);
    const auto age = enemy.age;
    if (age == stage.integers[0] || age == stage.integers[1] || age == stage.integers[2])
        midbossMotion::fire(enemy, projectiles, playerX, playerY, stage, battlePrecision, false);
    else if (age == stage.integers[3])
        midbossMotion::choose_target(enemy, playerX, stage, random, battlePrecision, false);
}
inline void gamble(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto bits = battleBits;
    midbossMotion::move(enemy, stage, fp::bits(signedWord(enemy.age) >= 150 ? 18. : 30.), battlePrecision);
    const auto age = enemy.age;
    if (age == 150 || age == 200)
        midbossMotion::fire(enemy, projectiles, playerX, playerY, stage, battlePrecision, true);
    else if (age == 155) {
        if (fp::real(stage.reals[0]) <= 192.)
            stage.reals[0] =
                to_binary64(add(random.real_number(fp::bits(80.), battlePrecision), integer(242), bits));
        else
            stage.reals[0] = to_binary64(
                binary_float::subtract(integer(142), random.real_number(fp::bits(80.), battlePrecision), bits));
        stage.reals[1] = to_binary64(add(random.real_number(fp::bits(40.), battlePrecision), integer(35), bits));
    } else if (age == 270)
        midbossMotion::choose_target(enemy, playerX, stage, random, battlePrecision, true);
}

inline void crossingWaves(BattleWorld& world, Enemy& enemy) {
    const auto behavior = enemy.behavior;
    auto& projectiles = world.projectiles;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto working = battleBits;
    const auto subtract = [&](Number a, Number b) {
        b.negative = !b.negative;
        return add(a, b, working);
    };
    const auto age = signedWord(enemy.age);
    const auto difficulty = stage.difficulty < 6 ? stage.difficulty : 3;
    const auto emit = [&](std::uint32_t kind, std::array<std::uint32_t, 3> color, std::uint32_t opacity,
                          std::uint32_t count, double spacing, double speed, std::uint64_t angle,
                          std::uint32_t absolute, LaunchPattern pattern, std::uint32_t delayed) {
        ProjectileEmission e;
        e.allocation.kind = kind;
        e.allocation.group = 0;
        e.allocation.color = color;
        e.allocation.blend = behavior == EnemyBehavior::StationaryGuard ? 0 : 2;
        e.allocation.opacity = opacity;
        e.allocation.delayed = delayed;
        e.allocation.sound = 41;
        e.x = enemy.position.x;
        e.y = enemy.position.y;
        e.count = count;
        e.spacing = fp::bits(spacing);
        e.speed = fp::bits(speed);
        e.angle = angle;
        e.absolute = absolute;
        e.pattern = pattern;
        emit_projectiles(projectiles, e, playerX, playerY, stage, random, battlePrecision);
    };
    if (behavior == EnemyBehavior::StationaryGuard) {
        if (age <= 30 || age >= 900) {
            enemy.position.y =
                easeToward(enemy.position.y, fp::bits(age <= 30 ? 120. : -40.), fp::bits(20.), working);
            if (age >= 900 && fp::real(enemy.position.y) < -30.) enemy.active = 0;
        } else {
            if (signedRemainder(enemy.age, stage.integers[0]) == 0) {
                constexpr std::array<std::uint32_t, 6> counts{{5, 7, 15, 19, 0, 0}};
                constexpr std::array<double, 6> spacing{{.31, .25, .11, .08, 0., 0.}},
                    speed{{1.1, 1.4, 2., 2.2, 0., 0.}};
                emit(10, {{0, 0, 255}}, 255, counts[difficulty], spacing[difficulty], speed[difficulty], 0, 0,
                     LaunchPattern::Accelerating, 1);
            }
        }
        return;
    }
    enemy.position.x = to_binary64(add(binary64(enemy.position.x), binary64(enemy.velocity.x), working));
    if (age < (behavior == EnemyBehavior::CrossingFormation ? 8 : 20)) return;
    const auto opacity = [&](std::uint32_t i) {
        auto value = subtract(integer(255), divide(integer(i * 255u), integer(7), working));
        return truncate(rounded(value, 0, 53));
    };
    if (behavior == EnemyBehavior::CrossingFormation && age == 8 && enemy.parameters.counters[0] != 0) {
        constexpr std::array<double, 6> speed{{1.3, 1.6, 2.7, 3.2, 0., 0.}};
        stage.reals[0] =
            to_binary64(multiply(subtract(random.real_number(fp::bits(100.), battlePrecision), integer(50)),
                                 binary64(fp::bits(.001)), working));
        for (std::uint32_t i = 0; i < 8; ++i) {
            stage.integers[0] = 0u - i * 2u;
            emit(10,
                 enemy.kind == 1 ? std::array<std::uint32_t, 3>{{0, 0, 255}}
                                 : std::array<std::uint32_t, 3>{{0, 255, 0}},
                 opacity(i), 1, 0., speed[difficulty], fp::bits(angle::halfPi), 1, LaunchPattern::CurvingShot, 0);
        }
    } else if (behavior == EnemyBehavior::CenterVolley && enemy.parameters.counters[1] == 0 &&
               fp::real(enemy.position.x) >= 192.) {
        enemy.parameters.counters[1] = 1;
        constexpr std::array<double, 6> speed{{1.5, 1.9, 4., 5., 0., 0.}}, spacing{{.25, .2, .14, .1, 0., 0.}};
        constexpr std::array<std::uint32_t, 6> counts{{1, 1, 5, 7, 0, 0}};
        stage.reals[0] = 0;
        for (std::uint32_t i = 0; i < 8; ++i) {
            stage.integers[0] = 0u - i;
            emit(10, {{255, 0, 0}}, opacity(i), counts[difficulty], spacing[difficulty], speed[difficulty], 0, 0,
                 LaunchPattern::CurvingShot, 0);
        }
    } else if (behavior == EnemyBehavior::DepartingFormation && age == 30 &&
               ((stage.difficulty <= 2 && signedWord(enemy.kind) <= std::int64_t(stage.difficulty) + 1) ||
                stage.difficulty == 3)) {
        constexpr std::array<double, 6> speed{{1.5, 1.9, 3., 3.8, 0., 0.}};
        constexpr std::array<std::uint32_t, 6> counts{{4, 8, 18, 28, 0, 0}};
        stage.reals[0] = random.integer_bits(1, battlePrecision, true) == 0 ? fp::bits(angle::pi) : 0;
        for (std::uint32_t i = 0; i <= counts[difficulty]; ++i) {
            stage.integers[0] = 0u - i;
            emit(15, {{255, 32, 255}}, 255, 1, 0., speed[difficulty], 0, 0, LaunchPattern::SineShot, 0);
        }
    }
    const auto x = fp::real(enemy.position.x);
    if (x > 404. || x < -20.) enemy.active = 0;
}

inline void mudBoat(Enemy& enemy) {

    using namespace binary_float;
    const auto working = battleBits;
    if (enemy.parameters.counters[0] == 0) {
        enemy.position.x = easeToward(enemy.position.x, enemy.parameters.values[0], fp::bits(20.), working);
        enemy.position.y = easeToward(enemy.position.y, enemy.parameters.values[1], fp::bits(20.), working);
    } else
        enemy.position.x =
            to_binary64(add(binary64(enemy.position.x), binary64(enemy.parameters.values[2]), working));
}
inline void tanukiWar(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    auto& effects = world.effects;
    const auto playerX = world.player.position.x;
    const auto playerY = world.player.position.y;
    const auto& stage = world.stage;
    auto& random = world.random;
    using namespace binary_float;
    const auto working = battleBits;
    const auto age = enemy.age, threshold = stage.integers[1] + 40u;
    if (signedWord(age) < signedWord(threshold)) {
        if (age == stage.integers[1]) {
            const auto y = fp::stored(enemy.position.y), x = fp::stored(enemy.position.x);
            const auto color = packedColor(0, 0, 255);
            allocate_effect(effects, projectiles.sounds, {12, color, x, y});
            enemy.animation = 3;
            enemy.animationTicks = 0;
            enemy.animationFrame = 0;
        } else {
            enemy.position.x = easeToward(enemy.position.x, enemy.parameters.values[0], fp::bits(20.), working);
            enemy.position.y = easeToward(enemy.position.y, enemy.parameters.values[1], fp::bits(20.), working);
        }
        return;
    }
    if (age == threshold) enemy.animation = 0;
    const auto remainder = signedWord(age) % 140;
    if (remainder != 0 && remainder != 12 && remainder != 24 &&
        !(signedWord(stage.difficulty) >= 2 && (remainder == 36 || remainder == 48)))
        return;
    if (remainder == 0) {
        const auto sub = [&](Number a, Number b) {
            b.negative = !b.negative;
            return to_binary64(add(a, b, working));
        };
        const auto dx = sub(binary64(playerX), binary64(enemy.position.x)),
                   dy = sub(binary64(playerY), binary64(enemy.position.y));
        enemy.parameters.values[2] = to_binary64(trig::atan2(dy, dx));
    }
    const auto difficulty = stage.difficulty < 6 ? stage.difficulty : 3u;
    constexpr std::array<std::uint32_t, 6> counts{{3, 3, 13, 13, 0, 0}};
    constexpr std::array<std::uint64_t, 6> spacing{
        {fp::bits(0.52), fp::bits(0.52), fp::bits(0.2), fp::bits(0.2), 0, 0}};
    ProjectileEmission emission;
    emission.allocation = {1, 2, {{0, 0, 255}}, 0, 255, 1, 41};
    emission.x = fp::stored(enemy.position.x);
    emission.y = fp::stored(enemy.position.y);
    emission.count = counts[difficulty];
    emission.spacing = spacing[difficulty];
    emission.speed = fp::bits(2.);
    emission.angle = fp::stored(enemy.parameters.values[2]);
    emission.absolute = 1;
    emission.pattern = LaunchPattern::Straight;
    emit_projectiles(projectiles, emission, playerX, playerY, stage, random, battlePrecision);
}
}
