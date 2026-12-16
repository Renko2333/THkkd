#include "simulation/stages/stage6/Stage6Boss.hpp"
#include "simulation/stages/BossScript.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/enemy/EnemyDamage.hpp"
#include "simulation/player/PlayerShotHit.hpp"
#include "simulation/math/BinaryFloat32.hpp"
#include "simulation/projectile/BubbleContact.hpp"
#include "simulation/math/Rotation.hpp"

namespace kaikeidou::stages {
namespace {
struct Boss final : BossScript {
    using BossScript::BossScript;
    ProjectileLinks links{projectiles};

    std::uint32_t convert(Number value) {
        if (value.exponent > 31) return 0x80000000u;
        const auto stored = math.load(math.store(value));
        return stored.exponent >= 31 ? 0x80000000u : binary_float::truncate(stored);
    }

    std::int32_t coloredEffect(std::uint32_t color, std::uint32_t hp, EnemyBehavior behavior, std::uint64_t x,
                               std::uint64_t y) {
        return spawnColoredEffect(world.effects, projectiles.sounds, color, hp, behavior, x, y);
    }

    void spawnFromEffect(std::uint32_t index, std::uint32_t effect_index) {
        auto& target = world.enemies.slot(index);
        auto& source = world.effects.slot(effect_index);
        target.kind = source.enemyKind;
        target.maxHp = source.enemyHp;
        target.hp = target.maxHp;
        target.behavior = source.enemyBehavior;
        target.position.x = source.position.x;
        target.position.y = source.position.y;
    }

    void dialogue() {
        easeInPlace(world.background.reals[4], fp::bits(150.0), fp::bits(60.0), battleBits);
        if (stage.frame == 300) actions.startDialogue(12);
        (void)world.random.real_number(0, battlePrecision);
    }

    void firstNonspell() {
        if (stage.frame == 1) {
            moveToCenter(80.0);
            actions.beginBossEffect();
        } else if (stage.frame == 81) {
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(80.0);
            stage.integers[0] = 0;
            stage.integers[1] = 120;
            stage.integers[2] = pick({{11, 7, 9, 7, 0, 0}});
            stage.integers[4] = pick({{13, 11, 11, 11, 0, 0}});
            stage.integers[3] = pick({{220, 210, 200, 190, 0, 0}});
            stage.reals[0] = rankedBits({{fp::bits(2.0), fp::bits(2.3), fp::bits(2.5), fp::bits(2.6), 0, 0}});
            actions.beginAttack(40, stage.bossHpMultiplier * 15000u);
            enemy().behavior =
                signedWord(stage.difficulty) > 1 ? EnemyBehavior::DoubleSpray : EnemyBehavior::AlternatingSpray;
            enemy().parameters.counters[0] = 1;
        }
    }

    void secondNonspell() {
        const auto ribbon = [&](std::uint32_t direction, double divisor, double factor, double angle, bool red) {
            const auto index = allocate_projectile(
                projectiles,
                {18, 0, red ? std::array<std::uint32_t, 3>{{255, 0, 0}} : std::array<std::uint32_t, 3>{{0, 0, 255}},
                 2, 255, 0, 41});
            if (index == -1) return;
            auto& b = links[static_cast<std::uint32_t>(index)];
            b.counters[0] = direction;
            b.values[0] = math.store(math.sub(math.constant(224.0), math.load(enemy().position.y)));
            b.values[1] = fp::bits(divisor);
            b.values[2] = 0;
            const auto value = rankedBits({{fp::bits(0.7), fp::bits(0.8), fp::bits(1.0), fp::bits(1.0), 0, 0}});
            b.values[3] = math.store(math.mul(math.load(value), math.constant(factor)));
            b.values[4] = fp::bits(angle);
            b.position.x = enemy().position.x;
            b.position.y = enemy().position.y;
            b.behavior = ProjectileBehavior::Ribbon;
            b.clearProtected = 1;
        };
        if (stage.frame == 1) {
            enemy().behavior = EnemyBehavior::ApproachCenter;
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = math.store(math.integer(pick({{100, 100, 100, 224, 0, 0}})));
        } else if (stage.frame == 81) {
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = math.store(math.integer(pick({{100, 100, 100, 224, 0, 0}})));
            stage.integers[0] = 0;
            stage.integers[1] = 120;
            stage.integers[2] = pick({{15, 13, 7, 7, 0, 0}});
            stage.integers[3] = pick({{19, 15, 13, 13, 0, 0}});
            stage.reals[0] = rankedBits({{fp::bits(2.0), fp::bits(2.3), fp::bits(2.7), fp::bits(2.7), 0, 0}});
            actions.beginAttack(45, stage.bossHpMultiplier * 15000u);
        } else if (stage.frame == 100) {
            flash({{0, 0, 255}});
            castPose();
        } else if (stage.frame == 140) {
            if (stage.difficulty == 3) {
                ribbon(1, 190.0, 0.021, 0.0, false);
                ribbon(1, 190.0, 0.021, angle::pi, false);
            } else
                ribbon(1, 190.0, 0.021, -angle::halfPi, false);
            enemy().animation = 0;
        } else if (stage.frame == 200)
            enemy().parameters.values[1] = fp::bits(100.0);
        else if (stage.frame == 360) {
            flash({{255, 0, 0}});
            castPose();
        } else if (stage.frame == 400) {
            ribbon(0xffffffffu, 90.0, -0.033, -angle::halfPi, true);
            enemy().animation = 0;
        }
    }

    void thirdNonspell() {
        if (stage.frame == 1)
            moveToCenter(224.0);
        else if (stage.frame == 81) {
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(224.0);
            stage.integers[2] = pick({{7, 5, 3, 3, 0, 0}});
            stage.integers[3] = pick({{8, 7, 5, 4, 0, 0}});
            stage.integers[4] = 1;
            stage.integers[5] = pick({{23, 25, 27, 29, 0, 0}});
            stage.reals[0] = fp::bits(2.8);
            stage.reals[1] =
                rankedBits({{fp::bits(0.942), fp::bits(0.942), fp::bits(0.942), fp::bits(0.942), 0, 0}});
            actions.beginAttack(60, stage.bossHpMultiplier * 18000u);
        }
        if (signedFrame() >= 90) {
            if (signedRemainder(stage.frame, 300) == 90) {
                stage.integers[0] = 340;
                stage.integers[1] = stage.integers[0] + 60u;
                stage.integers[4] = 1u - stage.integers[4];
                flash(stage.integers[4] == 0 ? std::array<std::uint32_t, 3>{{0, 0, 255}}
                                             : std::array<std::uint32_t, 3>{{255, 0, 0}});
                castPose();
            } else if (signedRemainder(stage.frame, 300) == 130) {
                const bool vertical = stage.integers[4] != 0;
                for (unsigned side = 0; side < 2; ++side) {
                    const auto index =
                        allocate_projectile(projectiles, {18, 0,
                                                          vertical ? std::array<std::uint32_t, 3>{{255, 0, 0}}
                                                                   : std::array<std::uint32_t, 3>{{0, 0, 255}},
                                                          2, 255, 0, 41});
                    if (index == -1) continue;
                    auto& b = links[static_cast<std::uint32_t>(index)];
                    b.counters[0] = vertical ? 1u : 0u;
                    b.values[0] = fp::bits(vertical ? 192.0 : side == 0 ? 292.0 : 92.0);
                    b.values[1] = fp::bits(vertical ? (side == 0 ? 324.0 : 124.0) : 224.0);
                    b.values[2] = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
                    const auto sign = randomInteger(1);
                    const auto value = math.mul(randomReal(100.0), math.constant(0.0005));
                    const auto turn = math.store(sign ? math.add(value, math.constant(0.111))
                                                      : math.sub(math.constant(-0.111), value));
                    b.values[3] = turn;
                    if (vertical)
                        b.values[4] =
                            math.store(math.mul(math.load(stage.reals[0]), math.constant(side == 0 ? 1.18 : 0.83)));
                    else
                        b.values[4] = stage.reals[0];
                    b.position.x = enemy().position.x;
                    b.position.y = enemy().position.y;
                    b.behavior = ProjectileBehavior::Spiral;
                    b.clearProtected = 1;
                }
                enemy().animation = 0;
            }
            --stage.integers[0];
            --stage.integers[1];
        }
    }

    void fourthNonspell() {
        if (stage.frame == 1)
            moveToCenter(130.0);
        else if (stage.frame == 81) {
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(130.0);
            stage.integers[0] = 0;
            stage.integers[1] = 140;
            stage.integers[2] = pick({{15, 15, 9, 7, 0, 0}});
            stage.integers[3] = pick({{19, 19, 13, 11, 0, 0}});
            stage.reals[0] = rankedBits({{fp::bits(2.3), fp::bits(2.6), fp::bits(3.4), fp::bits(3.6), 0, 0}});
            stage.reals[1] = fp::bits(4.7123889803847);
            stage.reals[2] = 0;
            stage.reals[3] = 0;
            actions.beginAttack(60, stage.bossHpMultiplier * 13000u);
        } else if (stage.frame == 90) {
            flash({{0, 0, 255}});
            castPose();
        } else if (stage.frame == 120)
            flash({{255, 0, 0}});
        else if (stage.frame == 160) {
            for (unsigned side = 0; side < 2; ++side) {
                const auto index =
                    allocate_projectile(projectiles, {18, 0,
                                                      side == 0 ? std::array<std::uint32_t, 3>{{0, 0, 255}}
                                                                : std::array<std::uint32_t, 3>{{255, 0, 0}},
                                                      2, 255, 0, 41});
                if (index == -1) continue;
                auto& b = links[static_cast<std::uint32_t>(index)];
                b.counters[0] = side == 0 ? 1u : 0xffffffffu;
                b.values[0] = fp::bits(-angle::halfPi);
                b.values[1] = side == 0 ? 0 : fp::bits(angle::pi);
                b.position.x = enemy().position.x;
                b.position.y = enemy().position.y;
                b.behavior = ProjectileBehavior::OceanArc;
                b.clearProtected = 1;
            }
            enemy().animation = 0;
        } else if (stage.frame == 350) {
            flash({{0, 255, 0}});
            castPose();
        } else if (stage.frame == 390) {
            const auto index = allocate_projectile(projectiles, {18, 0, {{0, 255, 0}}, 2, 255, 0, 41});
            if (index != -1) {
                auto& b = links[static_cast<std::uint32_t>(index)];
                b.position.x = enemy().position.x;
                b.position.y = enemy().position.y;
                b.behavior = ProjectileBehavior::OceanHoming;
                b.values[0] = fp::bits(-angle::halfPi);
                b.clearProtected = 1;
            }
            enemy().animation = 0;
        }
        if (signedFrame() >= 170) {
            auto cosine = trig::cosine(stage.reals[2]);
            const auto base = math.store(math.sub(math.constant(0.015), math.mul(cosine, math.constant(0.002))));
            cosine = trig::cosine(stage.reals[3]);
            stage.reals[1] = math.store(math.add(math.sub(math.load(base), math.mul(cosine, math.constant(0.0015))),
                                                 math.load(stage.reals[1])));
            stage.reals[2] = math.store(math.add(math.load(stage.reals[2]), math.constant(0.025)));
            stage.reals[3] = math.store(math.add(math.load(stage.reals[3]), math.constant(0.009)));
        }
    }

    void birth() {
        if (stage.frame == 1) {
            enemy().behavior = EnemyBehavior::ApproachPoint;
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = fp::bits(120.0);
            enemy().parameters.values[2] = fp::bits(40.0);
            enemy().parameters.values[3] = fp::bits(40.0);
        } else if (stage.frame == 100) {
            actions.beginAttack(60, stage.bossHpMultiplier * 13000u, spells::Birth(stage.difficulty));
            stage.integers[0] = pick({{16, 14, 12, 10, 0, 0}});
            stage.integers[1] = pick({{6, 8, 10, 12, 0, 0}});
            stage.reals[0] = math.store(math.integer(pick({{260, 280, 300, 320, 0, 0}})));
            stage.reals[1] = rankedBits({{fp::bits(2.7), fp::bits(3.0), fp::bits(3.3), fp::bits(3.4), 0, 0}});
        } else if (stage.frame == 160) {
            flash({{255, 255, 255}});
            castPose();
        }
        if (signedFrame() >= 200) {
            if (stage.frame == 200) enemy().animation = 0;
            if (signedRemainder(stage.frame, stage.integers[0]) == 0) {
                std::uint64_t x, y;
                for (;;) {
                    x = math.store(randomReal(384.0));
                    y = math.store(world.random.real_number(stage.reals[0], battlePrecision));
                    const auto dx = math.store(math.sub(math.load(world.player.position.x), math.load(x))),
                               dy = math.store(math.sub(math.load(world.player.position.y), math.load(y)));
                    const auto squared = math.store(
                        math.add(math.mul(math.load(dx), math.load(dx)), math.mul(math.load(dy), math.load(dy))));
                    if (greater(finite_square_root(squared, battleBits), math.constant(140.0))) break;
                }
                const auto color = randomInteger(4u + (signedWord(stage.difficulty) > 2 ? 1u : 0u));
                const auto effect_index = static_cast<std::uint32_t>(
                    coloredEffect(color, color == 5 ? 200u : 30u, EnemyBehavior::Birth, x, y));
                const auto index = static_cast<std::uint32_t>(allocate_enemy(world.enemies));
                if (index != 0xffffffffu) spawnFromEffect(index, effect_index);
                const auto selected = world.enemies.slot(index).kind - 100u;
                if (selected <= 5) {
                    constexpr std::array<std::array<std::uint32_t, 3>, 6> colors{{{{255, 0, 0}},
                                                                                  {{0, 0, 255}},
                                                                                  {{0, 255, 0}},
                                                                                  {{0, 255, 255}},
                                                                                  {{255, 255, 0}},
                                                                                  {{255, 0, 255}}}};
                    const auto spacing = math.divideByInteger(math.constant(angle::twoPi), stage.integers[1]);
                    const auto count = stage.integers[1];
                    const auto origin_y = world.enemies.slot(index).position.y,
                               origin_x = world.enemies.slot(index).position.x;
                    emit({{15, 1, colors[selected], 0, 255, 0, 41},
                          origin_x,
                          origin_y,
                          count,
                          spacing,
                          fp::bits(3.5),
                          0,
                          0,
                          LaunchPattern::Ramp});
                }
                if (signedWord(stage.difficulty) >= 2) {
                    const auto angle = math.store(math.add(math.mul(randomReal(120.0), math.constant(0.001)),
                                                           math.constant(1.5107963267949)));
                    const auto speed =
                        math.store(math.add(math.mul(randomReal(200.0), math.constant(0.001)), math.constant(1.8)));
                    const auto origin_y = math.store(
                        math.sub(math.constant(-16.0), math.mul(randomReal(400.0), math.constant(0.01))));
                    const auto origin_x = math.store(
                        math.add(math.mul(randomReal(4240.0), math.constant(0.1)), math.constant(-20.0)));
                    emit({{4, 2, {{255, 255, 255}}, 0, 255, 0, 41},
                          origin_x,
                          origin_y,
                          1,
                          0,
                          speed,
                          angle,
                          1,
                          LaunchPattern::Straight});
                }
            }
            if (signedRemainder(stage.frame, 480) == 190) {
                enemy().parameters.values[0] = world.player.position.x;
                const auto value = randomReal(600.0);
                enemy().parameters.values[1] =
                    math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(90.0)));
                if (greater(math.constant(120.0), math.load(enemy().parameters.values[0])))
                    enemy().parameters.values[0] = fp::bits(120.0);
                else if (greater(math.load(enemy().parameters.values[0]), math.constant(264.0)))
                    enemy().parameters.values[0] = fp::bits(264.0);
                const auto offset = randomReal(20.0);
                enemy().parameters.values[0] = math.store(
                    math.add(math.add(offset, math.constant(-10.0)), math.load(enemy().parameters.values[0])));
            }
        }
    }

    void evolution() {
        if (stage.frame == 1) {
            moveToCenter(100.0);
            stage.integers[9] = stage.frame;
        } else if (stage.frame == 100) {
            actions.beginAttack(60, stage.bossHpMultiplier * 14000u, spells::Evolution(stage.difficulty));
            stage.integers[0] = 0;
            stage.integers[1] = pick({{15, 20, 20, 25, 0, 0}});
            stage.integers[2] = pick({{9, 15, 10, 12, 0, 0}});
        }
        if (signedFrame() >= 200) {
            const bool high = signedWord(stage.difficulty) > 1;
            const auto cycle = signedRemainder(stage.integers[9], high ? 600u : 400u);
            if (stage.integers[0] == 0) {
                if (cycle == 200 ||
                    (player_shot_hit_detail::count_visible(world.enemies) == 1 && world.player.bombTicks == 0)) {
                    stage.integers[0] = 1;
                    flash({{255, 255, 255}});
                    stage.integers[9] = 200;
                    castPose();
                }
            } else {
                const auto old_counter = stage.integers[0]++;
                if (old_counter == 40) {
                    stage.integers[0] = 0;
                    const auto y = enemy().position.y, x = enemy().position.x;
                    const auto effect_index = static_cast<std::uint32_t>(
                        coloredEffect(1, high ? 100u : 120u, EnemyBehavior::Evolution, x, y));
                    for (std::uint32_t i = 0; signedWord(i) <= signedWord(stage.integers[1]); ++i) {
                        const auto angle = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
                        const auto speed = math.store(
                            math.add(math.mul(randomReal(100.0), math.constant(0.01)), math.constant(1.2)));
                        const auto index = static_cast<std::uint32_t>(allocate_enemy(world.enemies));
                        if (index == 0xffffffffu) continue;
                        auto& child = world.enemies.slot(index);
                        if (high)
                            spawnFromEffect(index, effect_index);
                        else {
                            child.kind = i == 0 ? 105u : static_cast<std::uint32_t>(signedRemainder(i, 5)) + 100u;
                            child.maxHp = i == 0 ? (1000u + (stage.difficulty != 0 ? 200u : 0u))
                                                 : (80u + (stage.difficulty != 0 ? 10u : 0u));
                            child.hp = child.maxHp;
                            child.behavior = EnemyBehavior::Evolution;
                            child.age = 1000;
                            child.position.x = world.effects.slot(effect_index).position.x;
                            child.position.y = world.effects.slot(effect_index).position.y;
                        }
                        const auto cosine = trig::cosine(angle);
                        child.velocity.x = math.store(math.mul(cosine, math.load(speed)));
                        const auto sine = trig::sine(angle);
                        child.velocity.y = math.store(math.mul(sine, math.load(speed)));
                        child.parameters.counters[0] = high ? 90u : 60u;
                    }
                    const auto shoot = [&](std::array<std::uint32_t, 3> color, double spacingStep,
                                           double initialSpeed) {
                        const auto spacing = math.divideByInteger(math.constant(spacingStep), stage.integers[2]);
                        const auto count = stage.integers[2];
                        const auto origin_y = world.enemies.slot(world.boss.attack.enemyIndex).position.y,
                                   origin_x = world.enemies.slot(world.boss.attack.enemyIndex).position.x;
                        emit({{11, 0, color, 0, 255, 0, 41},
                              origin_x,
                              origin_y,
                              count,
                              spacing,
                              fp::bits(initialSpeed),
                              0,
                              0,
                              LaunchPattern::Straight});
                    };
                    if (high) shoot({{0, 0, 255}}, -2.5, 0.15);
                    shoot({{32, 32, 255}}, 2.5, 0.3);
                    if (high) shoot({{64, 64, 255}}, -2.5, 0.45);
                    enemy().animation = 0;
                }
            }
        }
        ++stage.integers[9];
    }

    void oceanTrench() {
        if (stage.frame == 1)
            moveToCenter(60.0);
        else if (stage.frame == 100) {
            actions.beginAttack(60, stage.bossHpMultiplier * 16000u, spells::OceanTrench(stage.difficulty));
            stage.reals[0] = fp::bits(1.0);
            stage.reals[1] = 0;
        } else if (stage.frame == 160) {
            flash({{0, 0, 255}});
            castPose();
        }
        if (signedFrame() >= 200) {
            const auto mode = stage.difficulty;
            stage.reals[0] =
                math.store(math.add(math.load(stage.reals[0]), math.constant(mode <= 1 ? 0.006 : 0.01)));
            if (mode > 2) stage.reals[1] = math.store(math.add(math.load(stage.reals[1]), math.constant(0.007)));
            auto angle = math.store(math.sub(math.load(stage.reals[0]), math.constant(1.0)));
            auto sine = trig::sine(angle);
            enemy().position.x =
                math.store(math.add(math.mul(sine, math.constant(mode <= 1 ? 120.0 : 80.0)), math.constant(192.0)));
            angle =
                math.store(math.mul(math.sub(math.load(stage.reals[0]), math.constant(1.0)), math.constant(2.3)));
            sine = trig::sine(angle);
            enemy().position.y = math.store(math.add(math.mul(sine, math.constant(20.0)), math.constant(60.0)));
            if (mode <= 1) {
                if (signedRemainder(stage.frame, 100) == 0) {
                    if (mode == 0) {
                        const auto y = enemy().position.y, x = enemy().position.x;
                        emit({{11, 2, {{220, 0, 255}}, 0, 255, 1, 41},
                              x,
                              y,
                              7,
                              fp::bits(0.2),
                              fp::bits(2.0),
                              0,
                              0,
                              LaunchPattern::Straight});
                    } else {
                        const auto dx = math.store(
                                       math.sub(math.load(world.player.position.x), math.load(enemy().position.x))),
                                   dy = math.store(
                                       math.sub(math.load(world.player.position.y), math.load(enemy().position.y)));
                        const auto aim = math.store(trig::atan2(dy, dx));
                        const auto y = enemy().position.y, x = enemy().position.x;
                        emit({{11, 2, {{220, 0, 255}}, 0, 255, 1, 41},
                              x,
                              y,
                              1,
                              0,
                              fp::bits(2.2),
                              aim,
                              1,
                              LaunchPattern::Straight});
                        constexpr std::array<std::array<double, 2>, 3> radii{
                            {{{28.0, 32.0}}, {{56.0, 64.0}}, {{84.0, 96.0}}}};
                        for (auto radii_pair : radii)
                            for (unsigned side = 0; side < 2; ++side) {
                                auto offset =
                                    math.store(side == 0 ? math.add(math.load(aim), math.constant(angle::halfPi))
                                                         : math.sub(math.load(aim), math.constant(angle::halfPi)));
                                const auto si = trig::sine(offset);
                                const auto origin_y = math.store(math.add(
                                    math.mul(si, math.constant(radii_pair[0])), math.load(enemy().position.y)));
                                offset =
                                    math.store(side == 0 ? math.add(math.load(aim), math.constant(angle::halfPi))
                                                         : math.sub(math.load(aim), math.constant(angle::halfPi)));
                                const auto co = trig::cosine(offset);
                                const auto origin_x = math.store(math.add(
                                    math.mul(co, math.constant(radii_pair[1])), math.load(enemy().position.x)));
                                emit({{11, 2, {{220, 0, 255}}, 0, 255, 1, 41},
                                      origin_x,
                                      origin_y,
                                      1,
                                      0,
                                      fp::bits(2.2),
                                      aim,
                                      1,
                                      LaunchPattern::Straight});
                            }
                    }
                }
            } else if (signedRemainder(stage.frame, mode == 2 ? 16u : 8u) == 0) {
                const auto y = math.store(math.sub(math.load(enemy().position.y), math.constant(8.0))),
                           x = math.store(math.sub(math.load(enemy().position.x), math.constant(6.0)));
                emit({{10, 2, {{0, 220, 0}}, 0, 255, 1, 41},
                      x,
                      y,
                      1,
                      0,
                      fp::bits(1.4),
                      0,
                      0,
                      LaunchPattern::Straight});
            }
            if (signedRemainder(stage.frame, 60) == 0) {
                const auto spawn_child = [&](EnemyBehavior behavior, std::uint32_t hp, double originX,
                                             double originY, unsigned phase_real, double amplitude, double center,
                                             double displacement, bool minus, double target_y, double divisor,
                                             std::uint32_t grid) {
                    boss = static_cast<std::uint32_t>(allocate_enemy(world.enemies));
                    if (boss == 0xffffffffu) return;
                    enemy().kind = randomInteger(4) + 100u;
                    enemy().maxHp = hp;
                    enemy().hp = hp;
                    enemy().behavior = behavior;
                    enemy().position.x = fp::bits(originX);
                    enemy().position.y = fp::bits(originY);
                    const auto wave = trig::sine(stage.reals[phase_real]);
                    auto target = math.add(math.mul(wave, math.constant(amplitude)), math.constant(center));
                    if (displacement)
                        target = minus ? math.sub(target, math.constant(displacement))
                                       : math.add(target, math.constant(displacement));
                    enemy().parameters.values[0] = math.store(target);
                    enemy().parameters.values[1] = fp::bits(target_y);
                    enemy().parameters.values[2] = fp::bits(divisor);
                    enemy().parameters.counters[0] = grid;
                    enemy().age = randomInteger(grid - 1u);
                };
                if (mode <= 1) {
                    const auto amplitude = mode == 0 ? 90.0 : 100.0, displacement = mode == 0 ? 45.0 : 40.0,
                               divisor = mode == 0 ? 65.0 : 80.0;
                    const auto grid = mode == 0 ? 8u : 7u;
                    spawn_child(EnemyBehavior::TrenchVertical, 500, 12.0, -30.0, 0, amplitude, 192.0, displacement,
                                true, 20.0, divisor, grid);
                    spawn_child(EnemyBehavior::TrenchVertical, 500, 372.0, -30.0, 0, amplitude, 192.0, displacement,
                                false, 20.0, divisor, grid);
                } else {
                    const auto target = mode == 2 ? 60.0 : 70.0, divisor = mode == 2 ? 190.0 : 250.0;
                    const auto grid = mode == 2 ? 12u : 25u;
                    spawn_child(EnemyBehavior::TrenchVertical, 500, 6.0, -30.0, 0, 60.0, 192.0, 0.0, false, target,
                                divisor, grid);
                    spawn_child(EnemyBehavior::TrenchVertical, 500, 378.0, -30.0, 0, 60.0, 192.0, 0.0, false,
                                target, divisor, grid);
                    if (mode != 2) {
                        spawn_child(EnemyBehavior::TrenchHorizontal, 100, 414.0, 10.0, 1, 60.0, 224.0, 0.0, false,
                                    70.0, 250.0, 25);
                        spawn_child(EnemyBehavior::TrenchHorizontal, 100, 414.0, 440.0, 1, 60.0, 224.0, 0.0, false,
                                    70.0, 250.0, 25);
                    }
                }
            }
            enemy().animation = 0;
        }
    }

    void animal() {
        if (stage.frame == 70) {
            actions.beginAttack(60, 16000, spells::Animal(stage.difficulty));
        } else if (stage.frame == 160) {
            enemy().behavior = EnemyBehavior::Idle;
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(224.0);
            flash({{255, 0, 0}});
            castPose();
        } else if (stage.frame == 200) {
            stage.integers[0] = 60;
            stage.integers[1] = 120;
            stage.integers[19] = pick({{5, 9, 13, 15, 0, 0}});
            stage.reals[0] = fp::bits(2.3);
            stage.reals[1] = fp::bits(0.91);
            stage.reals[3] = 0;
            stage.reals[4] = rankedBits({{fp::bits(2.1), fp::bits(2.1), fp::bits(2.1), fp::bits(2.2), 0, 0}});
            std::uint64_t angle = 0;
            for (unsigned i = 0; i < 12; ++i) {
                const auto index = static_cast<std::uint32_t>(
                    allocate_projectile(projectiles, {1, 0, {{255, 0, 0}}, 2, 255, 1, 41}));
                if (index != 0xffffffffu) {
                    auto& b = links[index];
                    b.behavior = ProjectileBehavior::Animal;
                    b.clearProtected = 1;
                    b.counters[0] = pick({{64, 50, 44, 38, 0, 0}});
                    b.values[0] = rankedBits({{fp::bits(2.2), fp::bits(2.3), fp::bits(2.4), fp::bits(2.5), 0, 0}});
                    b.values[1] = angle;
                    stage.integers[i + 3] = index;
                }
                const auto cosine = trig::cosine(angle);
                world.orbits[i].x = binary_float::to_binary32(cosine);
                const auto sine = trig::sine(angle);
                world.orbits[i].y = binary_float::to_binary32(sine);
                world.orbits[i].z = 0;
                angle = math.store(math.add(math.load(angle), math.constant(0.5235987755983)));
            }
            enemy().animation = 0;
        }
        if (signedFrame() >= 200) {
            easeInPlace(stage.reals[3], fp::bits(160.0), fp::bits(90.0), battleBits);
            for (unsigned i = 0; i < 12; ++i) {
                auto& point = world.orbits[i];
                stage6_rotate_float3(1, point, fp::bits(0.008), battleBits);
                stage6_rotate_float3(2, point, fp::bits(0.013), battleBits);
                auto& b = links[stage.integers[i + 3]];
                b.position.x =
                    math.store(math.add(math.mul(binary_float::finite_binary32(point.x), math.load(stage.reals[3])),
                                        math.constant(192.0)));
                b.position.y =
                    math.store(math.add(math.mul(binary_float::finite_binary32(point.y), math.load(stage.reals[3])),
                                        math.load(enemy().position.y)));
                b.opacity = convert(math.div(math.mul(binary_float::finite_binary32(point.z), math.constant(120.0)),
                                             math.constant(1.732))) +
                            200u;
            }
            if (signedRemainder(stage.frame, 70) == 60) {
                std::uint64_t angle = 0;
                if (stage.difficulty == 3) angle = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
                const auto speed = stage.reals[4];
                const auto spacing = math.divideByInteger(math.constant(angle::twoPi), stage.integers[19]);
                const auto count = stage.integers[19];
                const auto y = enemy().position.y, x = enemy().position.x;
                emit({{2, 0, {{255, 0, 0}}, 2, 255, 1, 43},
                      x,
                      y,
                      count,
                      spacing,
                      speed,
                      angle,
                      0,
                      LaunchPattern::Accelerating});
            }
        }
    }

    void mineral() {
        if (stage.frame == 70) {
            actions.beginAttack(60, 23000, spells::Mineral(stage.difficulty));
        } else if (stage.frame == 160) {
            enemy().behavior = EnemyBehavior::Idle;
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(224.0);
            flash({{0, 0, 255}});
            castPose();
        } else if (stage.frame == 200) {
            stage.reals[0] = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
            stage.reals[1] = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
            stage.reals[2] = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
            stage.reals[3] = fp::bits(angle::pi);
            stage.reals[5] = 0;
            stage.reals[7] = 0;
            stage.reals[6] = math.store(math.integer(pick({{4, 5, 7, 8, 0, 0}})));
            stage.reals[10] =
                rankedBits({{fp::bits(0.0035), fp::bits(0.0048), fp::bits(-0.0061), fp::bits(-0.0074), 0, 0}});
            stage.reals[11] =
                rankedBits({{fp::bits(0.004), fp::bits(0.0053), fp::bits(-0.0066), fp::bits(-0.0079), 0, 0}});
            stage.reals[12] =
                rankedBits({{fp::bits(0.0045), fp::bits(0.0059), fp::bits(-0.007), fp::bits(-0.0081), 0, 0}});
            for (unsigned i = 0; i < 8; ++i) {
                const auto index = static_cast<std::uint32_t>(
                    allocate_projectile(projectiles, {2, 0, {{0, 0, 255}}, 2, 255, 1, 41}));
                if (index != 0xffffffffu) {
                    auto& b = links[index];
                    b.position.x = fp::bits(192.0);
                    b.position.x = fp::bits(224.0);
                    b.behavior = ProjectileBehavior::Stationary;
                    b.clearProtected = 1;
                    stage.integers[i] = index;
                }
            }
            for (unsigned i = 0; i < 8; ++i) {
                world.orbits[i].x = i & 4 ? 0xbf800000u : 0x3f800000u;
                world.orbits[i].y = i & 2 ? 0xbf800000u : 0x3f800000u;
                world.orbits[i].z = i & 1 ? 0xbf800000u : 0x3f800000u;
            }
            enemy().animation = 0;
        } else if (stage.frame == 201) {
            constexpr std::array<std::array<unsigned, 2>, 12> edges{{{{0, 1}},
                                                                     {{0, 2}},
                                                                     {{0, 4}},
                                                                     {{1, 3}},
                                                                     {{1, 5}},
                                                                     {{2, 3}},
                                                                     {{2, 6}},
                                                                     {{3, 7}},
                                                                     {{4, 5}},
                                                                     {{4, 6}},
                                                                     {{5, 7}},
                                                                     {{6, 7}}}};
            for (auto edge : edges)
                for (std::uint32_t j = 1; signedWord(j) < signedWord(convert(math.load(stage.reals[6]))); ++j) {
                    const auto index = static_cast<std::uint32_t>(
                        allocate_projectile(projectiles, {9, 0, {{0, 0, 255}}, 2, 255, 1, 41}));
                    if (index == 0xffffffffu) continue;
                    auto& b = links[index];
                    b.behavior = ProjectileBehavior::Mineral;
                    b.clearProtected = 1;
                    b.counters[0] = stage.integers[edge[0]];
                    b.counters[1] = stage.integers[edge[1]];
                    b.values[0] = math.store(math.div(math.integer(j), math.load(stage.reals[6])));
                    b.position.x = fp::bits(192.0);
                    b.position.y = fp::bits(224.0);
                }
        }
        if (signedFrame() >= 200) {
            stage.reals[0] = math.store(math.add(math.load(stage.reals[0]), math.constant(0.0105)));
            stage.reals[1] = math.store(math.add(math.load(stage.reals[1]), math.constant(0.0138)));
            stage.reals[2] = math.store(math.add(math.load(stage.reals[2]), math.constant(0.0171)));
            stage.reals[3] = math.store(math.add(math.load(stage.reals[3]), math.constant(0.0152)));
            easeInPlace(stage.reals[5], stage.reals[6], fp::bits(150.0), battleBits);
            easeInPlace(stage.reals[6], fp::bits(170.0), fp::bits(150.0), battleBits);
            const auto wave = trig::sine(stage.reals[3]);
            const auto radius =
                math.store(math.add(math.mul(wave, math.constant(30.0)), math.load(stage.reals[5])));
            for (unsigned i = 0; i < 8; ++i) {
                auto& point = world.orbits[i];
                for (unsigned axis = 0; axis < 3; ++axis) {
                    const auto sine = trig::sine(stage.reals[axis]);
                    const auto angle = math.store(
                        math.add(math.mul(sine, math.constant(0.0025)), math.load(stage.reals[axis + 10])));
                    stage6_rotate_float3(axis, point, angle, battleBits);
                }
                auto& b = links[stage.integers[i]];
                b.position.x = math.store(math.add(
                    math.mul(binary_float::finite_binary32(point.x), math.load(radius)), math.constant(192.0)));
                b.position.y = math.store(math.add(
                    math.mul(binary_float::finite_binary32(point.y), math.load(radius)), math.constant(224.0)));
                b.opacity = convert(math.div(math.mul(binary_float::finite_binary32(point.z), math.constant(86.5)),
                                             math.constant(1.732))) +
                            168u;
            }
        }
    }

    void plant() {
        if (stage.frame == 70) {
            actions.beginAttack(60, 14000, spells::Plant(stage.difficulty));
        } else if (stage.frame == 160) {
            enemy().behavior = EnemyBehavior::Idle;
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(80.0);
            flash({{0, 255, 0}});
            stage.integers[0] = pick({{15, 11, 16, 13, 0, 0}});
            stage.integers[1] = pick({{28, 22, 17, 14, 0, 0}});
            stage.integers[2] = 128;
            stage.reals[0] = rankedBits({{fp::bits(1.8), fp::bits(2.1), fp::bits(2.3), fp::bits(2.5), 0, 0}});
            stage.reals[1] = math.store(math.integer(pick({{348, 378, 388, 398, 0, 0}})));
            castPose();
        }
        if (signedFrame() >= 200) {
            if (stage.frame == 200) enemy().animation = 0;
            if (signedRemainder(stage.frame, stage.integers[0]) == 0) {
                if (greater(math.load(stage.reals[1]), math.integer(stage.integers[2]))) stage.integers[2] += 12;
                const auto leaf = [&](bool right) {
                    const auto index = static_cast<std::uint32_t>(
                        allocate_projectile(projectiles, {11, 1, {{0, 255, 0}}, 0, 255, 0, 41}));
                    if (index == 0xffffffffu) return;
                    auto& b = links[index];
                    b.behavior = ProjectileBehavior::PlantSeed;
                    const auto x = math.mul(randomReal(200.0), math.constant(0.01));
                    b.position.x =
                        math.store(right ? math.sub(math.constant(412.0), x) : math.add(x, math.constant(-28.0)));
                    const auto y = world.random.real_number(math.store(math.integer(stage.integers[2] * 10u)),
                                                            battlePrecision);
                    b.position.y = math.store(math.add(math.mul(y, math.constant(0.1)), math.constant(32.0)));
                    const auto speed = math.mul(randomReal(140.0), math.constant(0.01));
                    b.velocity.x = math.store(right ? math.sub(math.constant(-2.0), speed)
                                                    : math.add(speed, math.constant(2.0)));
                    b.angle = right ? fp::bits(angle::pi) : 0;
                };
                leaf(false);
                if (signedWord(stage.difficulty) >= 2) leaf(true);
            }
            if (signedFrame() >= 300 && signedRemainder(stage.frame, stage.integers[1]) == 0) {
                const auto blue = randomInteger(127) + 128u;
                const auto red = randomInteger(127) + 128u;
                const auto index = static_cast<std::uint32_t>(
                    allocate_projectile(projectiles, {2, 2, {{red, 0, blue}}, 2, 255, 1, 41}));
                if (index != 0xffffffffu) {
                    auto& b = links[index];
                    b.behavior = ProjectileBehavior::PlantLeaf;
                    b.position.x = math.store(
                        math.add(math.mul(randomReal(4160.0), math.constant(0.1)), math.constant(-16.0)));
                    b.position.y = math.store(math.add(randomReal(40.0), math.constant(-16.0)));
                    b.velocity.x = math.store(
                        math.add(math.mul(randomReal(400.0), math.constant(0.001)), math.constant(-0.2)));
                    const auto speed = randomReal(150.0);
                    b.velocity.y =
                        math.store(math.add(math.mul(speed, math.constant(0.01)), math.load(stage.reals[0])));
                }
            }
        }
    }

    void pilotSpell() {
        switch (stage.loadout.character) {
        case 0: animal(); break;
        case 1: mineral(); break;
        case 2: plant(); break;
        }
    }

    void marineBenefit() {
        auto& circle = projectiles.bubbles[0];
        const auto shrink = [&](double amount) {
            circle.targetRadius = math.store(math.sub(math.load(circle.targetRadius), math.constant(amount)));
            if (greater({}, math.load(circle.targetRadius))) circle.targetRadius = 0;
        };
        if (world.player.bombTicks == 0)
            circle.targetRadius = math.store(math.sub(math.load(circle.targetRadius), math.constant(0.02)));
        stage.reals[1] = rankedBits({{fp::bits(70.0), fp::bits(55.0), fp::bits(40.0), fp::bits(30.0), 0, 0}});
        if (greater({}, math.load(circle.targetRadius))) circle.targetRadius = 0;
        if (stage.frame == 1) {
            actions.beginAttack(180, 26000, spells::MarineBenefit(stage.difficulty));
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = fp::bits(160.0);
            enemy().parameters.values[2] = fp::bits(60.0);
            stage.integers[0] = 0;
            stage.integers[1] = 0;
            stage.integers[2] = pick({{1, 1, 3, 3, 0, 0}});
            stage.integers[3] = pick({{1, 2, 3, 5, 0, 0}});
            stage.integers[4] = pick({{1, 2, 2, 3, 0, 0}});
            stage.integers[5] = pick({{1, 1, 3, 3, 0, 0}});
            stage.reals[0] = rankedBits({{fp::bits(2.35), fp::bits(2.45), fp::bits(2.55), fp::bits(2.65), 0, 0}});
        } else if (stage.frame == 61)
            flash({{255, 0, 0}});
        else if (stage.frame == 101) {
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(160.0);
            const auto item_begin = [&](std::uint32_t index, bool special) -> Item& {
                auto& item = world.items.items[index];
                item.active = 1;
                item.reward = 2;
                item.kind = special ? 1u : 0u;
                item.age = 0;
                item.homing = 0;
                item.position.x = enemy().position.x;
                if (greater({}, math.load(item.position.x)))
                    item.position.x = 0;
                else if (greater(math.load(item.position.x), math.constant(384.0)))
                    item.position.x = fp::bits(384.0);
                item.position.y = enemy().position.y;
                return item;
            };
            for (std::uint32_t ring = 0; ring <= 2; ++ring) {
                const auto base = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
                for (std::uint32_t j = 0; j <= 19; ++j) {
                    const auto index = static_cast<std::uint32_t>(find_free_item(world.items));
                    if (index == 0xffffffffu) continue;
                    auto& item = item_begin(index, false);
                    const auto part = math.mul(math.integer(j), math.constant(angle::pi));
                    const auto angle =
                        math.store(math.add(math.div(math.add(part, part), math.constant(20.0)), math.load(base)));
                    const auto speed = math.store(math.div(math.integer(ring * 12u + 48u), math.constant(20.0)));
                    const auto cosine = trig::cosine(angle);
                    item.drift.x = math.store(math.mul(cosine, math.load(speed)));
                    const auto sine = trig::sine(angle);
                    item.drift.y = math.store(math.mul(sine, math.load(speed)));
                    item.fallSpeed = fp::bits(-3.0);
                }
            }
            const auto index = static_cast<std::uint32_t>(find_free_item(world.items));
            if (index != 0xffffffffu) {
                auto& item = item_begin(index, true);
                const auto cosine = trig::cosine(0);
                item.drift.x = math.store(math.mul(cosine, {}));
                const auto sine = trig::sine(0);
                item.drift.y = math.store(math.mul(sine, {}));
                item.fallSpeed = fp::bits(-3.0);
            }
        } else if (stage.frame == 240)
            flash({{255, 255, 255}});
        if (signedFrame() < 280) {
            shrink(0.12);
            return;
        }
        if (world.player.bombTicks != 0) {
            world.boss.clock.immunity = 1;
            world.boss.actor.showMarker = 0;
        } else {
            world.boss.clock.immunity = 0;
            world.boss.actor.showMarker = 1;
        }
        const auto create_enemy = [&](std::uint32_t color, std::uint32_t hp, EnemyBehavior behavior, double originX,
                                      double originY) -> std::uint32_t {
            const auto source_index = static_cast<std::uint32_t>(
                coloredEffect(color, hp, behavior, fp::bits(originX), fp::bits(originY)));
            const auto index = static_cast<std::uint32_t>(allocate_enemy(world.enemies));
            if (index == 0xffffffffu) return index;
            auto& target = world.enemies.slot(index);
            auto& source = world.effects.slot(source_index);
            target.kind = source.enemyKind - 100u;
            target.maxHp = source.enemyHp;
            target.hp = target.maxHp;
            target.behavior = source.enemyBehavior;
            target.position.x = source.position.x;
            target.position.y = source.position.y;
            return index;
        };
        if (signedWord(stage.difficulty) >= 1) {
            const auto dx = math.store(
                           math.sub(math.load(world.enemies.slot(world.boss.attack.enemyIndex).position.x),
                                    math.load(world.player.position.x))),
                       dy = math.store(
                           math.sub(math.load(world.enemies.slot(world.boss.attack.enemyIndex).position.y),
                                    math.load(world.player.position.y)));
            const auto squared = math.store(
                math.add(math.mul(math.load(dx), math.load(dx)), math.mul(math.load(dy), math.load(dy))));
            const auto distance = finite_square_root(squared, battleBits);
            if (!greater(distance, math.constant(70.0))) {
                if (signedRemainder(stage.frame, 50) == 0) {
                    const auto index = create_enemy(5, 1, EnemyBehavior::MarineBenefitEdge, 40.0, 20.0);
                    if (index != 0xffffffffu) world.enemies.slot(index).parameters.values[0] = fp::bits(2.0);
                } else if (signedRemainder(stage.frame, 50) == 25) {
                    const auto index = create_enemy(5, 1, EnemyBehavior::MarineBenefitEdge, 344.0, 20.0);
                    if (index != 0xffffffffu) world.enemies.slot(index).parameters.values[0] = fp::bits(2.0);
                }
            }
        }
        const auto clearEnemies = [&]() {
            for (std::uint32_t i = 0; i < 80; ++i) {
                auto& child = world.enemies.slot(i);
                if (child.active != 1) continue;
                const auto kind = signedWord(child.kind);
                if (kind > 9 && kind < 100) continue;
                child.hp = 0;
                child.drops = 0;
                actions.defeatEnemy(i);
            }
        };
        const auto globalEffect = [&](std::array<std::uint32_t, 3> color) {
            const auto y = world.enemies.slot(world.boss.attack.enemyIndex).position.y,
                       x = world.enemies.slot(world.boss.attack.enemyIndex).position.x;
            const auto packed = packedColor(color[0], color[1], color[2]);
            allocate_effect(world.effects, projectiles.sounds, {12, packed, x, y});
        };
        const auto state = stage.integers[0];
        if (state <= 4) {
            constexpr std::array<double, 5> decrements{{0.006, 0.032, 0.11, 0.18, 0.2}};
            shrink(decrements[state]);
            bool spawn = true;
            if (state == 4 && stage.integers[1] != 0) {
                --stage.integers[1];
                spawn = false;
            }
            if (spawn) {
                if (state == 4) {
                    const auto cycle = signedRemainder(stage.frame, 360);
                    if (cycle == 0 || cycle == 120 || cycle == 240) {
                        const auto color = cycle == 0     ? std::array<std::uint32_t, 3>{{0, 0, 255}}
                                           : cycle == 120 ? std::array<std::uint32_t, 3>{{0, 255, 0}}
                                                          : std::array<std::uint32_t, 3>{{255, 0, 0}};
                        const auto y = enemy().position.y, x = enemy().position.x;
                        emit({{11, 0, color, 0, 255, 1, 41},
                              x,
                              y,
                              9,
                              fp::bits(0.08),
                              fp::bits(5.0),
                              0,
                              0,
                              LaunchPattern::Straight});
                    }
                }
                const auto cycle = signedRemainder(stage.frame, 42);
                const auto spawn_lane = [&](unsigned lane, std::uint32_t hp) {
                    constexpr std::array<EnemyBehavior, 6> behavior{
                        {EnemyBehavior::MarineBenefitForward, EnemyBehavior::MarineBenefitReverse,
                         EnemyBehavior::MarineBenefitForward, EnemyBehavior::MarineBenefitReverse,
                         EnemyBehavior::MarineBenefitForward, EnemyBehavior::MarineBenefitReverse}};
                    constexpr std::array<double, 6> y{{120.0, 100.0, 80.0, 60.0, 40.0, 20.0}};
                    constexpr std::array<double, 6> distance{{40.0, 60.0, 80.0, 100.0, 120.0, 140.0}};
                    constexpr std::array<std::uint32_t, 6> period{{336, 336, 336, 420, 462, 504}};
                    const auto index = create_enemy(lane, hp, behavior[lane], 192.0, y[lane]);
                    if (index != 0xffffffffu) {
                        auto& child = world.enemies.slot(index);
                        child.parameters.values[0] = fp::bits(-angle::halfPi);
                        child.parameters.values[1] = fp::bits(distance[lane]);
                        child.parameters.counters[0] = period[lane];
                    }
                };
                constexpr std::array<std::uint32_t, 5> common_hp{{160, 120, 80, 20, 40}};
                if (cycle == 0) {
                    spawn_lane(0, common_hp[state]);
                    if (state >= 1) {
                        constexpr std::array<std::uint32_t, 5> hp{{0, 320, 160, 40, 100}};
                        spawn_lane(3, hp[state]);
                    }
                } else if (cycle == 14) {
                    spawn_lane(1, common_hp[state]);
                    if (state >= 2) {
                        constexpr std::array<std::uint32_t, 5> hp{{0, 0, 320, 60, 200}};
                        spawn_lane(4, hp[state]);
                    }
                } else if (cycle == 28) {
                    spawn_lane(2, common_hp[state]);
                    if (state >= 3) spawn_lane(5, state == 3 ? 330u : 500u);
                }
            }
            if (state <= 2) {
                if (stage.integers[1] != 0) {
                    --stage.integers[1];
                    if (stage.integers[1] == 0) ++stage.integers[0];
                } else {
                    constexpr std::array<std::uint32_t, 3> threshold{{18000, 12000, 6000}};
                    if (signedWord(world.enemies.slot(world.boss.attack.enemyIndex).hp) <= threshold[state]) {
                        clearEnemies();
                        stage.integers[1] = 40;
                        globalEffect(state == 0 ? std::array<std::uint32_t, 3>{{0, 255, 255}}
                                                : std::array<std::uint32_t, 3>{{255, 0, 255}});
                    }
                }
            }
        }
        if (signedWord(stage.integers[0]) <= 2 && signedWord(world.boss.clock.secondsRemaining) <= 29) {
            stage.integers[0] = 4;
            clearEnemies();
            stage.integers[1] = 40;
            globalEffect({{255, 0, 255}});
        }
    }

    void transition() {
        if (stage.frame == 1) {
            enemy().behavior = EnemyBehavior::ApproachCenter;
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = math.store(math.integer(byPilot({{224, 224, 80}})));
            stage.enter(Stage6Attack::PilotSpell);
        }
    }

    void marineBenefitBubble() {
        (void)world.random.real_number(0, battlePrecision);
        auto& circle = projectiles.bubbles[0];
        if (stage.frame == 0)
            world.boss.clock.immunity = 2;
        else if (stage.frame == 60) {
            enemy().behavior = EnemyBehavior::ApproachWithDamping;
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = fp::bits(160.0);
            enemy().parameters.values[2] = fp::bits(210.0);
        } else if (stage.frame == 160) {
            circle.active = 1;
            projectiles.sounds.raise(SoundCue::Bubble);
            circle.position.x = fp::bits(192.0);
            circle.position.y = fp::bits(330.0);
            circle.radius = fp::bits(800.0);
            circle.targetRadius = fp::bits(120.0);
            circle.color[0] = fp::bits(1.0);
            circle.color[1] = fp::bits(1.0);
            circle.color[2] = fp::bits(1.0);
            circle.behavior = BubbleBehavior::MarineBenefit;
            circle.touching = 0;
            circle.phase = BubblePhase::Forming;
            castPose();
        }
        if (greater(math.add(math.load(circle.targetRadius), math.constant(1.0)), math.load(circle.radius)) &&
            markBubbleContacts(projectiles, world.player, battleBits)) {
            stage.advancePhase();
            circle.phase = BubblePhase::Active;
            circle.radius = circle.targetRadius;
        }
    }

    void defeat() {
        if (stage.frame == 32)
            actions.retireBoss(0);
        else if (stage.frame == 196) {
            stage.advancePhase();
        }
    }

    void clear() {
        if (stage.frame == 1)
            actions.awardStageClear();
        else if (stage.frame == 256)
            world.ending.fade = 1;
        else if (stage.frame == 511) {
            actions.output.pauseBackground();
            actions.output.playMusic(15);
            actions.output.beginEnding(stage.loadout.character, world.player.continues != 0);
        }
    }

    void step() {
        switch (stage.phase<Stage6Attack>()) {
        case Stage6Attack::Dialogue: dialogue(); break;
        case Stage6Attack::FirstNonspell: firstNonspell(); break;
        case Stage6Attack::SecondNonspell: secondNonspell(); break;
        case Stage6Attack::ThirdNonspell: thirdNonspell(); break;
        case Stage6Attack::FourthNonspell: fourthNonspell(); break;
        case Stage6Attack::Birth: birth(); break;
        case Stage6Attack::Evolution: evolution(); break;
        case Stage6Attack::OceanTrench: oceanTrench(); break;
        case Stage6Attack::PilotSpell: pilotSpell(); break;
        case Stage6Attack::MarineBenefit: marineBenefit(); break;
        case Stage6Attack::Transition: transition(); break;
        case Stage6Attack::MarineBenefitBubble: marineBenefitBubble(); break;
        case Stage6Attack::Defeat: defeat(); break;
        case Stage6Attack::Clear: clear(); break;
        }
    }
};
}

void stepStage6Boss(BattleActions& actions) {
    Boss{actions}.step();
}
}
