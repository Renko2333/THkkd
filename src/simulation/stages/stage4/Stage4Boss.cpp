#include "simulation/math/PreciseMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/stages/stage4/Stage4Boss.hpp"
#include "simulation/stages/BossScript.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Trigonometry.hpp"

namespace kaikeidou::stages {
namespace {
struct Boss final : BossScript {
    using BossScript::BossScript;
    ProjectileLinks links{projectiles};

    Color colors(unsigned start) {
        return std::array<std::uint32_t, 3>{
            {stage.integers[start], stage.integers[start + 1], stage.integers[start + 2]}};
    }

    void effectAt(EffectKind kind, std::uint64_t x, std::uint64_t y, unsigned rgb) {
        auto color = colors(rgb);
        auto packed = packedColor(color[0], color[1], color[2]);
        allocate_effect(world.effects, projectiles.sounds, {kind, packed, x, y});
    }

    void effect(unsigned rgb) {
        const auto y = enemy().position.y, x = enemy().position.x;
        effectAt(EffectKind::BossCharge, x, y, rgb);
    }

    std::int32_t spawn(unsigned rgb, BulletKind kind = BulletKind::Familiar, std::uint32_t delayed = 1,
                       std::int32_t group = 1, std::uint32_t blend = 0) {
        return allocate_projectile(projectiles, {kind, group, colors(rgb), blend, 255, delayed});
    }

    void dialogue() {
        if (stage.frame == 1) {
            stage.integers[0] = byPilot({{255, 64, 64}});
            stage.integers[1] = byPilot({{64, 64, 255}});
            stage.integers[2] = byPilot({{64, 255, 64}});
            stage.integers[10] = byPilot({{64, 64, 255}});
            stage.integers[11] = byPilot({{64, 255, 64}});
            stage.integers[12] = byPilot({{255, 64, 64}});
            stage.integers[20] = byPilot({{64, 255, 64}});
            stage.integers[21] = byPilot({{255, 64, 64}});
            stage.integers[22] = byPilot({{64, 64, 255}});
            actions.startDialogue(7);
        }
    }

    void firstNonspell() {
        if (stage.frame == 1)
            actions.beginBossEffect();
        else if (stage.frame == 41)
            effect(10);
        else if (stage.frame == 61) {
            effect(20);
            castPose();
        } else if (stage.frame == 101) {
            world.boss.actor.opacity = 255;
            actions.beginAttack(40, stage.bossHpMultiplier * 12000u);
            enemy().behavior = EnemyBehavior::MirageFirstNonspell;
            enemy().parameters.values[0] = 0;
            enemy().parameters.values[1] = 0;
            enemy().parameters.counters[0] = pick({{90, 80, 70, 60, 0, 0}});
            enemy().parameters.values[2] = math.store(math.integer(pick({{16, 12, 15, 13, 0, 0}})));
            stage.integers[3] = 0;
        }
    }

    void mirage() {
        if (stage.frame == 1)
            moveToCenter(70.0);
        else if (stage.frame == 21) {
            enemy().behavior = EnemyBehavior::Mirage;
            castPose();
            const bool easy = signedWord(stage.difficulty) <= 1;
            auto slot = spawn(10);
            if (slot != -1) {
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.counters[0] = byPilot({{1, 2, 0}});
                b.counters[1] = 0;
                b.counters[2] = 0xffffffffu;
                b.values[0] = easy ? 0 : fp::bits(angle::pi);
                b.values[1] = 0;
                b.values[2] = fp::bits(44.0);
                b.values[3] = fp::bits(-0.07);
                b.position.x = fp::bits(easy ? 102.0 : 172.0);
                b.position.y = b.values[2];
                b.behavior = ProjectileBehavior::MirageSeed;
                b.clearProtected = 1;
                if (!easy) {
                    b.animationTicks = 0;
                    b.animationFrame = 0;
                }
            }
            slot = spawn(20);
            if (slot != -1) {
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.counters[0] = byPilot({{2, 0, 1}});
                b.counters[1] = 1;
                b.counters[2] = easy ? 0xfffffffeu : 0xffffffffu;
                b.values[0] = easy ? fp::bits(angle::pi) : 0;
                b.values[1] = 0;
                b.values[2] = fp::bits(easy ? 404.0 : 44.0);
                b.values[3] = fp::bits(easy ? 0.07 : -0.07);
                b.position.x = fp::bits(easy ? 282.0 : 212.0);
                b.position.y = b.values[2];
                b.behavior = ProjectileBehavior::MirageSeed;
                b.clearProtected = 1;
                if (!easy) {
                    b.animationTicks = 0;
                    b.animationFrame = 0;
                }
            }
            stage.integers[3] = pick({{9, 6, 4, 3, 0, 0}});
            stage.reals[0] = fp::bits(-angle::halfPi);
            stage.reals[1] = 0;
            stage.reals[2] = rankedBits({{fp::bits(1.6), fp::bits(2.0), fp::bits(2.5), fp::bits(2.8), 0, 0}});
            stage.reals[3] = rankedBits({{fp::bits(0.35), fp::bits(0.35), fp::bits(0.56), fp::bits(0.56), 0, 0}});
        } else if (stage.frame == 61) {
            actions.beginAttack(50, stage.bossHpMultiplier * 12000u, spells::Mirage(stage.difficulty));
        } else if (stage.frame == 130) {
            const bool easy = signedWord(stage.difficulty) <= 1;
            effectAt(EffectKind::Charge, fp::bits(easy ? 102.0 : 172.0), fp::bits(44.0), 10);
            effectAt(EffectKind::Charge, fp::bits(easy ? 282.0 : 212.0), fp::bits(easy ? 404.0 : 44.0), 20);
        }
    }

    void secondNonspell() {
        if (stage.frame == 1)
            moveToCenter(100.0);
        else if (stage.frame == 61) {
            effect(20);
            castPose();
        } else if (stage.frame == 101) {
            actions.beginAttack(40, stage.bossHpMultiplier * 9000u);
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(100.0);
            enemy().behavior = EnemyBehavior::MirageSecondNonspell;
            enemy().parameters.values[0] = 0;
            enemy().parameters.values[1] = 0;
            enemy().parameters.values[2] =
                rankedBits({{fp::bits(1.7), fp::bits(2.6), fp::bits(2.9), fp::bits(3.2), 0, 0}});
            enemy().parameters.values[3] =
                rankedBits({{fp::bits(1.2), fp::bits(1.6), fp::bits(1.7), fp::bits(1.8), 0, 0}});
            enemy().parameters.counters[0] = pick({{5, 4, 3, 3, 0, 0}});
            enemy().parameters.counters[1] = pick({{9, 7, 5, 4, 0, 0}});
            enemy().parameters.counters[2] = pick({{7, 4, 3, 3, 0, 0}});
            stage.integers[3] = 0;
        } else if (stage.frame == 161) {
            effect(10);
            castPose();
        }
    }

    void sensoryDeprivation() {
        if (stage.frame == 1)
            moveToCenter(224.0);
        else if (stage.frame == 61)
            effect(10);
        else if (stage.frame == 81) {
            effect(20);
            castPose();
            enemy().behavior = EnemyBehavior::Idle;
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(224.0);
            for (unsigned side = 0; side < 2; ++side) {
                auto slot = spawn(side ? 20 : 10);
                if (slot != -1) {
                    auto& b = links[static_cast<std::uint32_t>(slot)];
                    b.counters[0] = byPilot(side ? std::array<std::uint32_t, 3>{{2, 0, 1}}
                                                 : std::array<std::uint32_t, 3>{{1, 2, 0}});
                    b.counters[1] = side;
                    b.position.x = fp::bits(side ? 102.0 : 282.0);
                    b.position.y = fp::bits(224.0);
                    b.behavior = ProjectileBehavior::SensoryEmitter;
                    b.clearProtected = 1;
                    b.animationTicks = 0;
                    b.animationFrame = 0;
                    if (b.counters[0] == 0) {
                        b.velocity.x = fp::bits(-4.05);
                        b.velocity.y = fp::bits(-1.7);
                    } else if (b.counters[0] == 1) {
                        b.velocity.x = fp::bits(3.5);
                        b.velocity.y = fp::bits(2.7);
                    } else {
                        b.velocity.x = fp::bits(5.51);
                        b.velocity.y = 0;
                    }
                }
            }
            stage.integers[3] = pick({{18, 15, 10, 9, 0, 0}});
            stage.reals[2] = 0;
            stage.reals[3] = fp::bits(angle::pi);
            stage.reals[4] =
                rankedBits({{fp::bits(-0.0038), fp::bits(-0.0055), fp::bits(0.004), fp::bits(0.0045), 0, 0}});
            stage.reals[5] =
                rankedBits({{fp::bits(-0.0038), fp::bits(-0.0055), fp::bits(-0.004), fp::bits(-0.0045), 0, 0}});
            stage.reals[6] = rankedBits({{fp::bits(1.2), fp::bits(1.4), fp::bits(2.3), fp::bits(2.5), 0, 0}});
            auto sine = trig::sine(stage.reals[2]);
            stage.reals[0] =
                math.store(math.add(math.mul(sine, math.load(stage.reals[4])), math.load(stage.reals[4])));
            sine = trig::sine(stage.reals[3]);
            stage.reals[1] =
                math.store(math.add(math.mul(sine, math.load(stage.reals[5])), math.load(stage.reals[5])));
        } else if (stage.frame == 121) {
            actions.beginAttack(50, stage.bossHpMultiplier * 24000u, spells::SensoryDeprivation(stage.difficulty));
            for (std::uint32_t i = 0; i <= 7; ++i) {
                auto slot = spawn(10 + 10 * (i % 2), BulletKind::Orb, 1, 2, 2);
                if (slot != -1) {
                    auto& b = links[static_cast<std::uint32_t>(slot)];
                    auto a = math.store(math.mul(math.integer(i), math.constant(angle::quarterPi)));
                    auto cosine = trig::cosine(a);
                    b.position.x =
                        math.store(math.add(math.mul(cosine, math.constant(48.0)), math.constant(192.0)));
                    a = math.store(math.mul(math.integer(i), math.constant(angle::quarterPi)));
                    auto sine = trig::sine(a);
                    b.position.y = math.store(math.add(math.mul(sine, math.constant(48.0)), math.constant(224.0)));
                    b.behavior = ProjectileBehavior::SensorySpiral;
                    auto dx = math.store(math.sub(math.load(b.position.x), math.constant(192.0))),
                         dy = math.store(math.sub(math.load(b.position.y), math.constant(224.0)));
                    b.values[0] = math.store(trig::atan2(dy, dx));
                    auto sq = math.store(
                        math.add(math.mul(math.load(dx), math.load(dx)), math.mul(math.load(dy), math.load(dy))));
                    b.values[1] = math.store(finite_square_root(sq, battleBits));
                    b.values[2] = fp::bits(angle::pi);
                    b.counters[1] = 0u - (i % 2) - 1u;
                    b.clearProtected = 1;
                    b.age = 0xfffe7961u;
                }
            }
        } else if (stage.frame == 130) {
            effectAt(EffectKind::Charge, fp::bits(282.0), fp::bits(224.0), 10);
            effectAt(EffectKind::Charge, fp::bits(102.0), fp::bits(224.0), 20);
        }
        if (signedWord(stage.frame) >= 81) {
            auto saved = math.store(math.mul(math.load(stage.reals[4]), math.load(stage.reals[6])));
            auto sine = trig::sine(stage.reals[2]);
            stage.reals[0] = math.store(math.add(math.mul(sine, math.load(stage.reals[4])), math.load(saved)));
            saved = math.store(math.mul(math.load(stage.reals[5]), math.load(stage.reals[6])));
            sine = trig::sine(stage.reals[3]);
            stage.reals[1] = math.store(math.add(math.mul(sine, math.load(stage.reals[5])), math.load(saved)));
            stage.reals[2] = math.store(math.add(math.load(stage.reals[2]), math.constant(0.011)));
            stage.reals[3] = math.store(math.add(math.load(stage.reals[3]), math.constant(0.011)));
        }
    }

    void thirdNonspell() {
        if (stage.frame == 1)
            moveToCenter(224.0);
        else if (stage.frame == 41)
            effect(10);
        else if (stage.frame == 61) {
            effect(20);
            castPose();
        } else if (stage.frame == 101) {
            actions.beginAttack(40, stage.bossHpMultiplier * 8000u);
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(224.0);
            enemy().behavior = EnemyBehavior::MirageThirdNonspell;
            enemy().parameters.values[0] = 0;
            enemy().parameters.values[1] = fp::bits(angle::pi);
            enemy().parameters.counters[0] = pick({{15, 14, 13, 12, 0, 0}});
            enemy().parameters.counters[1] = pick({{2, 4, 5, 6, 0, 0}});
            enemy().parameters.values[2] = math.store(
                math.div(math.constant(angle::twoPi), math.integer(enemy().parameters.counters[1] + 1u)));
            enemy().parameters.values[3] = fp::bits(0.23);
            enemy().parameters.values[4] = fp::bits(-0.21);
            stage.integers[3] = 0;
            auto rate = rankedBits({{fp::bits(0.6), fp::bits(0.7), fp::bits(0.8), fp::bits(0.85), 0, 0}});
            stage.reals[0] = math.store(math.mul(math.load(rate), math.constant(0.012)));
            rate = rankedBits({{fp::bits(0.6), fp::bits(0.7), fp::bits(0.8), fp::bits(0.85), 0, 0}});
            stage.reals[1] = math.store(math.mul(math.load(rate), math.constant(-0.0138)));
            rate = rankedBits({{fp::bits(0.7), fp::bits(0.8), fp::bits(0.9), fp::bits(1.0), 0, 0}});
            stage.reals[2] = math.store(math.mul(math.load(rate), math.constant(0.8)));
        }
    }

    void perspective() {
        if (stage.frame == 1) {
            moveToCenter(60.0);
            stage.integers[3] = pick({{7, 6, 5, 4, 0, 0}});
            stage.integers[4] = 0;
            stage.reals[0] = fp::bits(1.0);
            stage.reals[1] = rankedBits({{fp::bits(1.0), fp::bits(1.1), fp::bits(1.2), fp::bits(1.3), 0, 0}});
            stage.reals[2] = 0;
        } else if (stage.frame == 61)
            effect(10);
        else if (stage.frame == 81) {
            effect(20);
            castPose();
            enemy().behavior = EnemyBehavior::Perspective;
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(60.0);
            for (unsigned side = 0; side < 2; ++side) {
                auto slot = spawn(side ? 20 : 10, BulletKind::Familiar, 1, 3);
                if (slot != -1) {
                    auto& b = links[static_cast<std::uint32_t>(slot)];
                    b.counters[0] = byPilot(side ? std::array<std::uint32_t, 3>{{2, 0, 1}}
                                                 : std::array<std::uint32_t, 3>{{1, 2, 0}});
                    b.counters[1] = side;
                    b.values[0] = fp::bits(side ? 292.0 : 92.0);
                    b.values[1] = fp::bits(100.0);
                    b.values[2] = b.values[0];
                    b.position.x = b.values[0];
                    b.position.y = b.values[1];
                    b.behavior = signedWord(stage.difficulty) > 1 ? ProjectileBehavior::DreamSealHard
                                                                  : ProjectileBehavior::DreamSeal;
                    b.clearProtected = 1;
                    b.age = side ? static_cast<std::uint32_t>(signedWord(stage.integers[3]) / 2) + 186u : 94u;
                    b.animationTicks = 0;
                    b.animationFrame = 0;
                }
            }
        } else if (stage.frame == 121) {
            actions.beginAttack(50, stage.bossHpMultiplier * 16000u, spells::Perspective(stage.difficulty));
        } else if (stage.frame == 130) {
            effectAt(EffectKind::Charge, fp::bits(92.0), fp::bits(100.0), 10);
            effectAt(EffectKind::Charge, fp::bits(292.0), fp::bits(100.0), 20);
        }
        if (signedWord(stage.frame) >= 170)
            easeInPlace(stage.reals[0], fp::bits(signedWord(stage.difficulty) <= 1 ? 0.3 : 3.0), fp::bits(60.0),
                        battleBits);
    }

    void transition() {
        if (stage.frame == 180) {
            stage.enter(Stage4Attack::PilotSpell);
        }
    }

    void dreamSeal() {
        if (stage.frame == 1)
            moveToCenter(50.0);
        else if (stage.frame == 81) {
            actions.beginAttack(60, 20000, spells::DreamSeal(stage.difficulty));
            enemy().behavior = EnemyBehavior::Idle;
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(50.0);
            effect(0);
            castPose();
        } else if (stage.frame == 121) {
            stage.integers[3] = 60;
            stage.integers[4] = 120;
            stage.integers[5] = pick({{1, 2, 2, 7, 0, 0}});
            stage.integers[8] = pick({{1, 1, 2, 7, 0, 0}});
            stage.integers[6] = pick({{16, 12, 12, 33, 0, 0}});
            stage.integers[7] = pick({{17, 17, 21, 41, 0, 0}});
            for (unsigned ring = 0; ring < 2; ++ring) {
                if (ring && signedWord(stage.difficulty) < 2) break;
                const auto count_slot = ring ? 8u : 5u;
                for (std::uint32_t i = 0; signedWord(i) <= signedWord(stage.integers[count_slot]); ++i) {
                    auto slot = spawn(0);
                    if (slot != -1) {
                        stage.integers[(ring ? 30u : 20u) + i] = static_cast<std::uint32_t>(slot);
                        auto& b = links[static_cast<std::uint32_t>(slot)];
                        b.counters[0] = 0;
                        b.counters[1] = 0;
                        b.values[0] =
                            math.store(math.add(math.mul(math.div(math.constant(angle::twoPi),
                                                                  math.integer(stage.integers[count_slot] + 1u)),
                                                         math.integer(i)),
                                                math.constant(-angle::halfPi)));
                        b.values[1] = fp::bits(ring ? 192.0 : 128.0);
                        b.values[2] = fp::bits(ring ? angle::halfPi : -angle::halfPi);
                        auto cosine = trig::cosine(b.values[0]);
                        b.position.x = math.store(
                            math.add(math.mul(cosine, math.load(b.values[1])), math.load(world.player.position.x)));
                        auto sine = trig::sine(b.values[0]);
                        b.position.y = math.store(
                            math.add(math.mul(sine, math.load(b.values[1])), math.load(world.player.position.y)));
                        b.behavior = ProjectileBehavior::Stationary;
                        b.clearProtected = 1;
                        b.age = signedQuotient(stage.integers[ring ? 7 : 6], stage.integers[count_slot] + 1u) * i;
                        b.animationTicks = 0;
                        b.animationFrame = 0;
                    }
                }
            }
        }
        if (signedWord(stage.frame) >= 121) {
            for (unsigned ring = 0; ring < 2; ++ring) {
                if (ring && signedWord(stage.difficulty) < 2) break;
                // 原外环更新也读取integer5，保留创建时使用integer8的差异。
                for (std::uint32_t i = 0; signedWord(i) <= signedWord(stage.integers[5]); ++i) {
                    auto& b = links[stage.integers[(ring ? 30u : 20u) + i]];
                    auto cosine = trig::cosine(b.values[0]);
                    b.position.x = math.store(
                        math.add(math.mul(cosine, math.load(b.values[1])), math.load(world.player.position.x)));
                    auto sine = trig::sine(b.values[0]);
                    b.position.y = math.store(
                        math.add(math.mul(sine, math.load(b.values[1])), math.load(world.player.position.y)));
                    sine = trig::sine(b.values[2]);
                    auto turn = math.add(math.mul(sine, math.constant(0.035)), math.constant(0.04));
                    b.values[0] = math.store(ring ? math.sub(math.load(b.values[0]), turn)
                                                  : math.add(turn, math.load(b.values[0])));
                    b.values[2] =
                        math.store(math.add(math.load(b.values[2]), math.constant(ring ? 0.0131 : 0.008)));
                    if (signedWord(stage.frame) >= 300 &&
                        signedRemainder(b.age, stage.integers[ring ? 7 : 6]) == 0) {
                        const bool alternate = b.counters[1] != 0;
                        const auto rgb = ring ? (alternate ? std::array<std::uint32_t, 3>{{0, 128, 255}}
                                                           : std::array<std::uint32_t, 3>{{255, 128, 0}})
                                              : (alternate ? std::array<std::uint32_t, 3>{{220, 0, 220}}
                                                           : std::array<std::uint32_t, 3>{{255, 0, 0}});
                        const auto y = b.position.y, x = b.position.x;
                        emit({{BulletKind::Tile, 2, rgb, 0, 255, 1},
                              x,
                              y,
                              1,
                              0,
                              fp::bits(alternate ? 2.1 : 1.4),
                              alternate ? fp::bits(ring ? -angle::halfPi : angle::halfPi) : 0,
                              0,
                              LaunchPattern::SecondaryRamp});
                        b.counters[1] = 1u - b.counters[1];
                    }
                }
            }
        }
    }

    void astralProjection() {
        if (stage.frame == 1)
            moveToCenter(170.0);
        else if (stage.frame == 81) {
            actions.beginAttack(60, 17000, spells::AstralProjection(stage.difficulty));
            enemy().behavior = EnemyBehavior::Idle;
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(170.0);
            effect(0);
            castPose();
        } else if (stage.frame == 121) {
            auto slot = spawn(0);
            if (slot != -1) {
                stage.integers[3] = static_cast<std::uint32_t>(slot);
                auto& b = links[static_cast<std::uint32_t>(slot)];
                b.counters[0] = 1;
                b.counters[1] = 0;
                b.values[0] = fp::bits(192.0);
                b.values[1] = fp::bits(120.0);
                b.values[2] = 0;
                b.values[3] = 0;
                b.values[4] = fp::bits(0.1);
                b.position.x = b.values[0];
                b.position.y = b.values[1];
                b.behavior = ProjectileBehavior::Stationary;
                b.clearProtected = 1;
                b.contactDisabled = 1;
                b.animationTicks = 0;
                b.animationFrame = 0;
            }
            const std::array<std::array<std::uint32_t, 3>, 6> palette{
                {{{255, 0, 255}}, {{255, 0, 0}}, {{255, 255, 0}}, {{0, 255, 0}}, {{0, 255, 255}}, {{0, 0, 255}}}};
            for (unsigned i = 0; i < 6; ++i) {
                slot = allocate_projectile(projectiles, {BulletKind::Hexagram, 2, palette[i], 0, 255, 1});
                if (slot != -1) {
                    stage.integers[5 + i] = static_cast<std::uint32_t>(slot);
                    auto& b = links[static_cast<std::uint32_t>(slot)];
                    b.values[0] = fp::bits(192.0);
                    b.values[1] = fp::bits(120.0);
                    b.behavior = ProjectileBehavior::Stationary;
                    b.clearProtected = 1;
                    b.contactDisabled = 1;
                }
            }
            stage.integers[4] = pick({{52, 40, 30, 22, 0, 0}});
        }
        if (signedWord(stage.frame) >= 121) {
            auto& center = links[stage.integers[3]];
            const bool easy = signedWord(stage.difficulty) <= 1;
            const auto mode = center.counters[1];
            const auto state = mode < 3 ? mode : 3u;
            const std::array<double, 4> target_x = easy ? std::array<double, 4>{{132.0, 32.0, 252.0, 352.0}}
                                                        : std::array<double, 4>{{344.0, 40.0, 344.0, 40.0}};
            const std::array<double, 4> target_y = easy ? std::array<double, 4>{{60.0, 120.0, 60.0, 120.0}}
                                                        : std::array<double, 4>{{40.0, 40.0, 408.0, 408.0}};
            center.values[0] =
                easeToward(center.values[0], fp::bits(target_x[state]), fp::bits(easy ? 40.0 : 60.0), battleBits);
            center.values[1] = easeToward(center.values[1], fp::bits(target_y[state]),
                                          fp::bits(easy        ? 60.0
                                                   : state % 2 ? 60.0
                                                               : 50.0),
                                          battleBits);
            auto sine = trig::sine(center.values[4]);
            auto turn = math.add(math.mul(sine, math.constant(0.028)), math.constant(0.07));
            center.values[2] = math.store(math.sub(math.load(center.values[2]), turn));
            center.values[4] = math.store(math.add(math.load(center.values[4]), math.constant(0.016)));
            center.values[3] = math.store(math.add(math.load(center.values[3]), math.constant(0.0125)));
            center.position.x = easeToward(center.position.x, center.values[0], fp::bits(60.0), battleBits);
            center.position.y =
                easeToward(center.position.y, center.values[1], fp::bits(easy ? 40.0 : 60.0), battleBits);
            sine = trig::sine(center.values[3]);
            const auto radius = math.store(math.mul(sine, math.constant(128.0)));
            for (unsigned i = 0; i < 6; ++i) {
                auto& b = links[stage.integers[5 + i]];
                const auto angle = math.store(math.add(math.mul(math.integer(i), math.constant(1.0471975511966)),
                                                       math.load(center.values[2])));
                auto cosine = trig::cosine(angle);
                b.position.x =
                    math.store(math.add(math.mul(cosine, math.load(radius)), math.load(center.position.x)));
                sine = trig::sine(angle);
                b.position.y =
                    math.store(math.add(math.mul(sine, math.load(radius)), math.load(center.position.y)));
            }
            if (signedWord(stage.frame) >= (easy ? 180 : 260) &&
                signedRemainder(stage.frame, stage.integers[4]) == 0) {
                const auto dx = math.store(
                               math.sub(math.load(world.player.position.x), math.load(center.position.x))),
                           dy = math.store(
                               math.sub(math.load(world.player.position.y), math.load(center.position.y)));
                const auto angle = math.store(trig::atan2(dy, dx));
                const std::array<std::array<std::uint32_t, 3>, 6> palette{{{{255, 0, 255}},
                                                                           {{255, 0, 0}},
                                                                           {{255, 255, 0}},
                                                                           {{0, 255, 0}},
                                                                           {{0, 255, 255}},
                                                                           {{0, 0, 255}}}};
                for (unsigned i = 0; i < 6; ++i) {
                    auto slot = allocate_projectile(projectiles, {BulletKind::Hexagram, 2, palette[i], 1, 128, 1});
                    if (slot != -1) {
                        auto& b = links[static_cast<std::uint32_t>(slot)];
                        b.position.x = links[stage.integers[5 + i]].position.x;
                        b.position.y = links[stage.integers[5 + i]].position.y;
                        auto cosine = trig::cosine(angle);
                        b.velocity.x = math.store(math.mul(cosine, math.constant(1.4)));
                        sine = trig::sine(angle);
                        b.velocity.y = math.store(math.mul(sine, math.constant(1.4)));
                        b.behavior = ProjectileBehavior::AstralProjection;
                    }
                }
            }
            if (signedRemainder(stage.frame, 200) == 0) {
                center.counters[1] = center.counters[1] + 1u;
                if (center.counters[1] == 4) center.counters[1] = 0;
            }
        }
    }

    void phantomMirror() {
        if (stage.frame == 1)
            moveToCenter(100.0);
        else if (stage.frame == 60)
            castPose();
        else if (stage.frame == 81) {
            actions.beginAttack(60, 22000, spells::PhantomMirror(stage.difficulty));
            enemy().behavior = EnemyBehavior::Idle;
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(100.0);
            stage.integers[3] = 40;
            stage.integers[4] = stage.integers[3] + 150u;
            stage.integers[5] = pick({{16, 24, 15, 17, 0, 0}});
            stage.integers[6] = 0u - pick({{120, 120, 200, 200, 0, 0}});
            stage.reals[0] = rankedBits({{fp::bits(1.5), fp::bits(1.8), fp::bits(1.8), fp::bits(1.8), 0, 0}});
        }
        if (signedWord(stage.difficulty) <= 1) {
            if (stage.frame == 100) {
                auto slot = spawn(0, BulletKind::Familiar, 0);
                auto& b = links[static_cast<std::uint32_t>(slot)];
                if (slot != -1) {
                    b.counters[0] = 2;
                    b.values[0] = fp::bits(224.0);
                    b.values[2] = fp::bits(2.7);
                    b.position.x = fp::bits(192.0);
                    b.position.y = fp::bits(9000.0);
                    b.behavior = ProjectileBehavior::PhantomMirror;
                    b.clearProtected = 1;
                    b.animationTicks = 0;
                    b.animationFrame = 0;
                }
                const auto y = b.values[0], x = b.position.x;
                effectAt(EffectKind::Charge, x, y, 0);
            }
        } else if (stage.frame == 100) {
            if (stage.difficulty == 3) {
                auto slot = spawn(0, BulletKind::Familiar, 0);
                auto& b = links[static_cast<std::uint32_t>(slot)];
                if (slot != -1) {
                    b.counters[0] = 2;
                    b.values[0] = fp::bits(224.0);
                    b.values[2] = fp::bits(-2.7);
                    b.position.x = fp::bits(192.0);
                    b.position.y = fp::bits(9000.0);
                    b.behavior = ProjectileBehavior::PhantomMirror;
                    b.clearProtected = 1;
                    b.animationTicks = 0;
                    b.animationFrame = 0;
                }
                const auto y = b.values[0], x = b.position.x;
                effectAt(EffectKind::Charge, x, y, 0);
            }
            for (unsigned side = 0; side < 2; ++side) {
                auto slot = spawn(0, BulletKind::Familiar, 0);
                auto& b = links[static_cast<std::uint32_t>(slot)];
                if (slot != -1) {
                    b.counters[0] = 2;
                    b.values[0] = math.store(math.integer(stage.difficulty == 2 ? 200u : 90u));
                    b.values[2] = fp::bits(2.7);
                    b.position.x = math.store(math.integer(side ? (stage.difficulty == 2 ? 302u : 332u)
                                                                : (stage.difficulty == 2 ? 82u : 52u)));
                    b.position.y = fp::bits(9000.0);
                    b.behavior = ProjectileBehavior::PhantomMirror;
                    b.clearProtected = 1;
                    b.animationTicks = 0;
                    b.animationFrame = 0;
                }
                const auto y = b.values[0], x = b.position.x;
                effectAt(EffectKind::Charge, x, y, 0);
            }
        }
    }

    void pilotSpell() {
        switch (stage.loadout.character) {
        case 0: dreamSeal(); break;
        case 1: astralProjection(); break;
        case 2: phantomMirror(); break;
        }
    }

    void step() {
        switch (stage.phase<Stage4Attack>()) {
        case Stage4Attack::Dialogue: dialogue(); break;
        case Stage4Attack::FirstNonspell: firstNonspell(); break;
        case Stage4Attack::Mirage: mirage(); break;
        case Stage4Attack::SecondNonspell: secondNonspell(); break;
        case Stage4Attack::SensoryDeprivation: sensoryDeprivation(); break;
        case Stage4Attack::ThirdNonspell: thirdNonspell(); break;
        case Stage4Attack::Perspective: perspective(); break;
        case Stage4Attack::Transition: transition(); break;
        case Stage4Attack::PilotSpell: pilotSpell(); break;
        case Stage4Attack::Defeat: defeat(8); break;
        case Stage4Attack::Clear: clearStage(); break;
        }
    }
};
}

void stepStage4Boss(BattleActions& actions) {
    Boss{actions}.step();
}
}
