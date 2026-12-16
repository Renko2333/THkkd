#include "simulation/stages/stage1/Stage1Boss.hpp"
#include "simulation/stages/BossScript.hpp"
#include "simulation/math/FiniteDivide.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/Angles.hpp"

namespace kaikeidou::stages {
namespace {
using namespace binary_float;
struct Boss final : BossScript {
    using BossScript::BossScript;
    std::uint64_t toRadians(std::uint64_t value) {
        return to_binary64(
            divide(multiply(binary64(value), math.constant(angle::pi), battleBits), integer(180), battleBits));
    }

    Number toDegrees(std::uint64_t value) {
        return divide(multiply(binary64(value), integer(180), battleBits), math.constant(angle::pi), battleBits);
    }

    void effect(EffectKind kind, std::uint64_t x, std::uint64_t y, bool red = false) {
        const auto color = packedColor(red ? 255u : 0u, red ? 0u : 255u, 0);
        allocate_effect(world.effects, projectiles.sounds, {kind, color, x, y});
    }

    void transition(std::uint64_t x, std::uint64_t y) {
        effect(EffectKind::BossCharge, x, y);
        castPose();
    }

    void emitWave(std::int64_t remainder, bool second) {
        constexpr std::array<std::uint32_t, 8> widths{{0, 1, 2, 3, 3, 2, 1, 0}};
        if (remainder >= 0 && remainder < 8)
            stage.integers[2] = widths[static_cast<std::size_t>(remainder)];
        else if (remainder >= 14 && remainder < 22)
            stage.integers[2] = widths[static_cast<std::size_t>(remainder - 14)];
        if (!second) {
            if (remainder == 0 || remainder == 14)
                stage.integers[1] = world.random.integer_bits(40, battlePrecision, true) + 250;
        } else if (remainder == 0) {
            const auto dx = to_binary64(math.sub(binary64(world.player.position.x), binary64(enemy().position.x)));
            const auto dy = to_binary64(math.sub(binary64(world.player.position.y), binary64(enemy().position.y)));
            const auto aim =
                to_binary64(add(toDegrees(to_binary64(trig::atan2(dy, dx))), math.constant(180.0), battleBits));
            const auto factor = rankedBits({{fp::bits(1.0), fp::bits(0.7), fp::bits(1.1), fp::bits(1.0), 0, 0}});
            stage.reals[0] = to_binary64(
                add(multiply(binary64(factor), integer(stage.integers[3]), battleBits), binary64(aim), battleBits));
            stage.integers[3] += signedWord(stage.difficulty) > 1 ? 30u : 60u;
            if (signedWord(stage.integers[3]) >= 60) stage.integers[3] = 0xffffffe2u;
        } else if (remainder == 14)
            stage.reals[0] = to_binary64(
                add(world.random.real_number(fp::bits(40.0), battlePrecision), math.constant(250.0), battleBits));
        const auto across = toRadians(second ? to_binary64(math.sub(binary64(stage.reals[0]), math.constant(90.0)))
                                             : to_binary64(integer(stage.integers[1] - 90)));
        const auto speed =
            to_binary64(multiply(integer(static_cast<std::uint32_t>(remainder * 2 + (remainder > 7 ? -25 : 3))),
                                 math.constant(0.5), battleBits));
        const std::uint32_t group = remainder > 7 ? 1u : (second ? 2u : 0u);
        for (std::uint32_t i = 0; signedWord(i) <= signedWord(stage.integers[2]); ++i) {
            const auto slot = allocate_projectile(projectiles, {BulletKind::Rice, 0, {{0, 255, 10}}, 0, 255, 1});
            if (slot == -1) continue;
            auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
            const auto offset = to_binary64(
                multiply(math.sub(multiply(integer(stage.integers[2]), math.constant(0.5), battleBits), integer(i)),
                         math.constant(50.0), battleBits));
            bullet.position.x = to_binary64(add(multiply(trig::cosine(across), binary64(offset), battleBits),
                                                binary64(enemy().position.x), battleBits));
            bullet.position.y = to_binary64(add(multiply(trig::sine(across), binary64(offset), battleBits),
                                                binary64(enemy().position.y), battleBits));
            bullet.angle = toRadians(second ? stage.reals[0] : to_binary64(integer(stage.integers[1])));
            bullet.velocity.x = to_binary64(multiply(trig::cosine(bullet.angle), binary64(speed), battleBits));
            bullet.velocity.y = to_binary64(multiply(trig::sine(bullet.angle), binary64(speed), battleBits));
            bullet.counters[0] = group;
            if (second && group == 2) bullet.values[2] = stage.reals[0];
            bullet.age = static_cast<std::uint32_t>(remainder > 7 ? remainder - 14 : remainder);
            bullet.behavior = ProjectileBehavior::TanukiWave;
        }
    }

    void dialogue() {
        if (stage.frame == 1) actions.startDialogue(0);
    }

    void firstNonspell() {
        const auto remainder = signedFrame() % signedWord(pick({{250, 200, 100, 80, 0, 0}}));
        if (signedFrame() < 34) {
            if (stage.frame == 1)
                actions.beginBossEffect();
            else if (stage.frame == 12)
                transition(enemy().position.x, enemy().position.y);
            else if (stage.frame == 33) {
                stage.frame = pick({{229, 179, 79, 51, 0, 0}});
                stage.integers[0] = 0;
                actions.beginAttack(30, stage.bossHpMultiplier * 11000u);
                enemy().behavior = EnemyBehavior::Approach;
                enemy().age = 40;
                enemy().pose = BossPose::Idle;
            }
        } else {
            if (remainder < 8 || (remainder > 13 && remainder < 22)) emitWave(remainder, false);
            if (remainder == signedWord(pick({{148, 112, 26, 8, 0, 0}})) && ++stage.integers[0] == 2) {
                stage.integers[0] = 0;
                enemy().age = 0;
                auto target = world.player.position.x;
                if (fp::real(target) < fp::real(fp::bits(120.0)))
                    target = fp::bits(120.0);
                else if (fp::real(target) > fp::real(fp::bits(264.0)))
                    target = fp::bits(264.0);
                if (fp::real(enemy().position.x) <= fp::real(target))
                    enemy().parameters.values[0] =
                        to_binary64(math.sub(add(world.random.real_number(fp::bits(80.0), battlePrecision),
                                                 binary64(enemy().position.x), battleBits),
                                             math.constant(20.0)));
                else
                    enemy().parameters.values[0] =
                        to_binary64(add(math.sub(binary64(enemy().position.x),
                                                 world.random.real_number(fp::bits(80.0), battlePrecision)),
                                        math.constant(20.0), battleBits));
                if (fp::real(enemy().parameters.values[0]) < fp::real(fp::bits(60.0)))
                    enemy().parameters.values[0] =
                        to_binary64(add(world.random.real_number(fp::bits(30.0), battlePrecision),
                                        math.constant(60.0), battleBits));
                else if (fp::real(enemy().parameters.values[0]) > fp::real(fp::bits(324.0)))
                    enemy().parameters.values[0] = to_binary64(
                        math.sub(math.constant(324.0), world.random.real_number(fp::bits(30.0), battlePrecision)));
                enemy().parameters.values[1] = to_binary64(add(
                    world.random.real_number(fp::bits(70.0), battlePrecision), math.constant(110.0), battleBits));
            }
        }
    }

    void mudBoat() {
        if (stage.frame == 32) {
            actions.beginAttack(40, stage.bossHpMultiplier * 9500u, spells::MudBoat(stage.difficulty));
            enemy().age = 0;
            enemy().parameters.counters[0] = 0;
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = fp::bits(90.0);
            enemy().behavior = EnemyBehavior::MudBoat;
            stage.integers[4] = 10;
            stage.integers[5] = pick({{20, 20, 32, 32, 0, 0}}) + 1;
            stage.integers[6] = pick({{40, 30, 19, 16, 0, 0}});
            stage.integers[7] = pick({{8, 8, 8, 8, 0, 0}});
            stage.reals[4] = rankedBits({{fp::bits(2.0), fp::bits(2.0), fp::bits(2.5), fp::bits(2.5), 0, 0}});
            for (unsigned i = 10; i < 20; ++i)
                stage.integers[i] = 0;
        } else if (stage.frame == 80) {
            world.enemies.slot(world.boss.attack.enemyIndex).parameters.values[0] = fp::bits(24.0);
            enemy().parameters.values[1] = fp::bits(60.0);
        } else if (signedFrame() > 137) {
            if (signedFrame() % signedWord(stage.integers[6]) == 0) {
                stage.integers[stage.integers[4]] = stage.integers[5];
                stage.reals[stage.integers[4]] = to_binary64(multiply(
                    world.random.real_number(fp::bits(3840.0), battlePrecision), math.constant(0.1), battleBits));
                if (++stage.integers[4] == 20) stage.integers[4] = 10;
            }
            for (unsigned i = 10; i < 20; ++i) {
                auto& count = stage.integers[i];
                if (count && signedWord(--count) % signedWord(stage.integers[7]) == 0) {
                    const auto slot =
                        allocate_projectile(projectiles, {BulletKind::Pearl, 0, {{0, 128, 255}}, 2, 255, 1});
                    if (slot == -1) continue;
                    auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
                    bullet.position.x = stage.reals[i];
                    bullet.position.y = fp::bits(4.0);
                    bullet.velocity.y = stage.reals[4];
                    bullet.behavior = ProjectileBehavior::MudDrop;
                }
            }
            const auto cycle = signedWord(stage.frame - 138) % signedWord(pick({{350, 300, 228, 210, 0, 0}}));
            if (stage.frame == 138) {
                enemy().age = 0;
                enemy().parameters.values[0] = fp::bits(24.0);
                enemy().parameters.values[1] = fp::bits(60.0);
            } else if (cycle == 6 && signedWord(stage.difficulty) >= 2) {
                const bool right = fp::real(enemy().position.x) >= 192.;
                const auto x = fp::bits(right ? 368.0 : 16.0), angle = right ? fp::bits(angle::pi) : 0;
                const auto offset = integer((4 - stage.difficulty) << 6);
                const auto base = to_binary64(fp::real(world.player.position.y) >= fp::real(fp::bits(224.0))
                                                  ? math.sub(binary64(world.player.position.y), offset)
                                                  : add(offset, binary64(world.player.position.y), battleBits));
                const auto y = to_binary64(math.sub(
                    add(world.random.real_number(fp::bits(40.0), battlePrecision), binary64(base), battleBits),
                    math.constant(20.0)));
                for (unsigned i = 0; i <= 12; ++i) {
                    stage.integers[0] = i * 6;
                    stage.integers[1] = i * 6 + 1;
                    emit({{BulletKind::Oval, 1, {{0, 255, 0}}, 2, 255, 0},
                          x,
                          y,
                          1,
                          0,
                          fp::bits(1.12),
                          angle,
                          1,
                          LaunchPattern::Ramp});
                }
            } else if (cycle == 16) {
                const bool right = fp::real(enemy().position.x) >= 192.;
                const auto x = fp::bits(right ? 400.0 : -16.0), angle = right ? fp::bits(angle::pi) : 0;
                stage.integers[2] = pick({{78, 60, 24, 24, 0, 0}});
                for (unsigned i = 0; i < 6; ++i) {
                    stage.integers[0] = i * 5;
                    stage.integers[1] = i * 5 + 1;
                    stage.integers[3] = static_cast<std::uint32_t>(signedWord(i * stage.integers[2]) / 6);
                    emit({{BulletKind::Oval, 1, {{187, 51, 0}}, 2, 255, 0},
                          x,
                          fp::bits(92.0),
                          1,
                          0,
                          fp::bits(2.1),
                          angle,
                          1,
                          LaunchPattern::MudBoat});
                }
            } else if (cycle == 48) {
                enemy().parameters.counters[0] = 1;
                const bool right = fp::real(enemy().position.x) >= 192.;
                enemy().position.x = fp::bits(right ? 360.0 : 24.0);
                enemy().parameters.values[2] = fp::bits(right ? -2.1 : 2.1);
            } else if (cycle == 208) {
                enemy().parameters.values[2] = 0;
                enemy().position.x = to_binary64(integer(fp::real(enemy().position.x) >= 192. ? 360u : 24u));
            }
        }
    }

    void secondNonspell() {
        const auto remainder = signedWord(stage.frame - 40) % signedWord(pick({{195, 155, 87, 64, 0, 0}}));
        if (stage.frame == 1) {
            enemy().approach({fp::bits(192.0), fp::bits(140.0)});
        } else if (stage.frame == 60)
            transition(fp::bits(192.0), fp::bits(140.0));
        else if (stage.frame == 100) {
            stage.frame = pick({{194, 154, 86, 63, 0, 0}}) + 40;
            stage.integers[4] = 0;
            stage.integers[3] = 0xffffffe2u;
            actions.beginAttack(30, stage.bossHpMultiplier * 11000u);
            enemy().age = 40;
            enemy().approach({enemy().position.x, enemy().position.y});
            enemy().pose = BossPose::Idle;
        } else if (signedFrame() > 100) {
            if (remainder < 8 || (remainder > 13 && remainder < 22)) emitWave(remainder, true);
            if (remainder == signedWord(pick({{118, 102, 26, 8, 0, 0}})) && ++stage.integers[4] == 2) {
                stage.integers[4] = 0;
                enemy().age = 0;
                enemy().parameters.values[0] =
                    to_binary64(math.sub(add(world.random.real_number(fp::bits(100.0), battlePrecision),
                                             math.constant(192.0), battleBits),
                                         math.constant(50.0)));
                enemy().parameters.values[1] =
                    to_binary64(math.sub(add(world.random.real_number(fp::bits(60.0), battlePrecision),
                                             math.constant(140.0), battleBits),
                                         math.constant(30.0)));
            }
        }
    }

    void tanukiWar() {
        if (stage.frame == 1) stage.integers[0] = pick({{502, 452, 268, 208, 0, 0}});
        if (stage.frame == 32) {
            actions.beginAttack(41, pick({{25000, 19500, 19500, 24000, 0, 0}}),
                                spells::TanukiWar(stage.difficulty));
            enemy().age = 0;
            enemy().parameters.values[0] = fp::bits(192.0);
            enemy().parameters.values[1] = fp::bits(60.0);
            enemy().behavior = stage.difficulty == 3 ? EnemyBehavior::Approach : EnemyBehavior::TanukiWar;
            stage.integers[1] = pick({{660, 660, 380, 380, 0, 0}});
        }
        if (stage.difficulty == 0) {
            const auto easy = [&](std::uint32_t first, bool second) {
                const auto r = signedFrame() % 20;
                const bool left = r == (second ? 10 : 0), right = r == (second ? 0 : 10);
                if (signedFrame() >= first && signedFrame() < first + 131 && (left || right)) {
                    const auto y =
                        to_binary64(multiply(integer(stage.frame - first), math.constant(3.4), battleBits));
                    effect(EffectKind::Charge, left ? 0 : fp::bits(384.0), y, !left);
                }
                if (signedFrame() >= first + 40 && signedFrame() < first + 171 && (left || right)) {
                    const auto slot =
                        allocate_projectile(projectiles, {BulletKind::Orb, 1,
                                                          left ? std::array<std::uint32_t, 3>{{0, 255, 0}}
                                                               : std::array<std::uint32_t, 3>{{255, 0, 0}},
                                                          2, 255, 0});
                    ProjectileLinks links(projectiles);
                    auto& bullet = links[slot];
                    bullet.values[0] = left ? fp::bits(angle::pi) : 0;
                    bullet.values[1] = fp::bits(left ? 92.0 : 292.0);
                    bullet.values[2] = fp::bits(0.0130899693899575);
                    bullet.position.x =
                        to_binary64(add(multiply(trig::cosine(bullet.values[0]), math.constant(92.0), battleBits),
                                        binary64(bullet.values[1]), battleBits));
                    bullet.position.y =
                        to_binary64(multiply(integer(stage.frame - first - 40), math.constant(3.4), battleBits));
                    bullet.clearProtected = 1;
                    bullet.behavior = ProjectileBehavior::TanukiBurst;
                }
            };
            easy(130, false);
            easy(370, true);
        } else if (stage.difficulty == 1 || stage.difficulty == 2) {
            if (stage.frame == 88 || stage.frame == stage.integers[0] - 40) {
                for (unsigned i = 0; i < 14; ++i) {
                    const bool selected = stage.difficulty == 1 ? ((i % 2) == (stage.frame == 88 ? 0u : 1u))
                                                                : (stage.frame == 88 ? i < 8 : i > 7);
                    if (!selected) continue;
                    const auto y = to_binary64(integer(i * 34));
                    effect(EffectKind::Charge, 0, y, true);
                    effect(EffectKind::Charge, fp::bits(384.0), y);
                }
            } else if (stage.frame == 128 || stage.frame == stage.integers[0]) {
                for (unsigned i = 0; i < 14; ++i) {
                    const bool selected = stage.difficulty == 1 ? ((i % 2) == (stage.frame == 128 ? 0u : 1u))
                                                                : (stage.frame == 128 ? i < 8 : i > 7);
                    if (!selected) continue;
                    const auto first =
                        allocate_projectile(projectiles, {BulletKind::Orb, 1, {{255, 0, 0}}, 2, 255, 0});
                    const auto second =
                        allocate_projectile(projectiles, {BulletKind::Orb, 1, {{0, 255, 0}}, 2, 255, 0});
                    ProjectileLinks links(projectiles);
                    auto& a = links[first];
                    auto& b = links[second];
                    if (stage.difficulty == 1)
                        b.values[7] = fp::bits(-0.5625);
                    else if (stage.difficulty == 2)
                        b.values[7] = i % 2 ? fp::bits(-0.8) : fp::bits(1.0);
                    a.position.x = fp::bits(-32.0);
                    a.position.y = to_binary64(integer(i * 34));
                    a.velocity.x = rankedBits({{fp::bits(1.3), fp::bits(1.5), fp::bits(2.5), fp::bits(2.5), 0, 0}});
                    a.clearProtected = 1;
                    a.behavior = ProjectileBehavior::Stationary;
                    b.position.x = fp::bits(416.0);
                    b.position.y = a.position.y;
                    b.velocity.x =
                        rankedBits({{fp::bits(-1.3), fp::bits(-1.5), fp::bits(-2.5), fp::bits(-2.5), 0, 0}});
                    b.clearProtected = 1;
                    b.counters[0] = static_cast<std::uint32_t>(first);
                    b.values[0] = a.velocity.x;
                    b.counters[1] = 0;
                    b.values[1] = 0;
                    b.values[2] = to_binary64(integer(pick({{180, 190, 210, 210, 0, 0}})));
                    b.values[3] = fp::bits(0.2);
                    b.behavior = ProjectileBehavior::TanukiLink;
                }
            }
        } else {
            const auto orbit = [&](bool second) {
                const auto slot =
                    allocate_projectile(projectiles, {BulletKind::Rice, 2,
                                                      second ? std::array<std::uint32_t, 3>{{200, 0, 0}}
                                                             : std::array<std::uint32_t, 3>{{0, 200, 0}},
                                                      0, 255, 1});
                ProjectileLinks links(projectiles);
                auto& b = links[slot];
                b.values[0] = to_binary64(multiply(world.random.real_number(fp::bits(6283.0), battlePrecision),
                                                   math.constant(0.001), battleBits));
                b.values[1] = fp::bits(1.0);
                b.position.x = to_binary64(
                    add(multiply(trig::cosine(b.values[0]), math.constant(second ? 64.0 : 16.0), battleBits),
                        binary64(second ? world.player.position.x : enemy().position.x), battleBits));
                b.position.y = to_binary64(
                    add(multiply(trig::sine(b.values[0]), math.constant(second ? 64.0 : 16.0), battleBits),
                        binary64(second ? world.player.position.y : enemy().position.y), battleBits));
                b.velocity.x = to_binary64(multiply(trig::cosine(b.values[0]), math.constant(1.0), battleBits));
                const auto sine = to_binary64(multiply(trig::sine(b.values[0]), math.constant(1.0), battleBits));
                const auto scale =
                    add(world.random.real_number(fp::bits(60.0), battlePrecision), math.constant(0.1), battleBits);
                b.velocity.y = to_binary64(
                    multiply(multiply(scale, binary64(sine), battleBits), math.constant(0.01), battleBits));
                b.angle = to_binary64(trig::atan2(b.velocity.y, b.velocity.x));
                b.behavior = second ? ProjectileBehavior::TanukiReverse : ProjectileBehavior::TanukiAimed;
            };
            if (stage.frame == 130) effect(EffectKind::Charge, enemy().position.x, enemy().position.y);
            if (signedFrame() > 169 && signedFrame() % 4 == 0) orbit(false);
            if (stage.frame == 290) effect(EffectKind::PlayerCharge, enemy().position.x, enemy().position.y, true);
            if (signedFrame() > 329 && signedFrame() % 5 == 2) orbit(true);
            if (signedFrame() > 399) {
                if (signedFrame() % 300 == 100)
                    effect(EffectKind::Charge, enemy().position.x, enemy().position.y);
                else if (signedFrame() % 300 == 140)
                    emit({{BulletKind::Orb, 1, {{0, 255, 0}}, 2, 255, 1},
                          enemy().position.x,
                          enemy().position.y,
                          1,
                          0,
                          fp::bits(3.4),
                          0,
                          0,
                          LaunchPattern::Straight});
            }
        }
    }

    void step() {
        switch (stage.phase<Stage1Attack>()) {
        case Stage1Attack::Dialogue: dialogue(); break;
        case Stage1Attack::FirstNonspell: firstNonspell(); break;
        case Stage1Attack::MudBoat: mudBoat(); break;
        case Stage1Attack::SecondNonspell: secondNonspell(); break;
        case Stage1Attack::TanukiWar: tanukiWar(); break;
        case Stage1Attack::Defeat: defeat(1); break;
        case Stage1Attack::Clear: clearStage(); break;
        }
    }
};
}

void stepStage1Boss(BattleActions& actions) {
    Boss{actions}.step();
}
}
