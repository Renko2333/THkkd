#include "simulation/Systems.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/TurnRate.hpp"
#include "simulation/math/ExtendedMath.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/stages/Selection.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"

namespace kaikeidou {
namespace {
constexpr PreciseMath math{battleBits};

void followPlayer(Bubble& bubble, const PlayerState& player) {
    const auto dx = math.store(math.sub(math.load(player.position.x), math.load(bubble.position.x))),
               dy = math.store(math.sub(math.load(player.position.y), math.load(bubble.position.y)));
    const auto angle = math.store(trig::atan2(dy, dx));
    const auto square =
        math.store(math.add(math.mul(math.load(dx), math.load(dx)), math.mul(math.load(dy), math.load(dy))));
    const auto distance = math.store(math.mul(finite_square_root(square, math.precision), math.constant(0.01)));
    const auto cosine = trig::cosine(angle);
    bubble.position.x = math.store(math.add(math.mul(cosine, math.load(distance)), math.load(bubble.position.x)));
    const auto sine = trig::sine(angle);
    bubble.position.y = math.store(math.add(math.mul(sine, math.load(distance)), math.load(bubble.position.y)));
}

void trackingBubble(Bubble& bubble, const Bubble& primary, const PlayerState& player) {
    if (bubble.phase == BubblePhase::Forming)
        bubble.radius = easeAllowZero(bubble.radius, bubble.targetRadius, fp::bits(20.0), math.precision);
    else if (bubble.phase == BubblePhase::Active) {
        followPlayer(bubble, player);
        if (bubble.behavior == BubbleBehavior::MarineBenefit)
            bubble.radius = easeAllowZero(bubble.radius, primary.targetRadius, fp::bits(50.0), math.precision);
    } else if (bubble.phase == BubblePhase::Clearing) {
        bubble.radius = easeAllowZero(bubble.radius, 0, fp::bits(20.0), math.precision);
        if (fp::real(bubble.radius) <= 1.) bubble.active = 0;
    }
}

void sirenBubble(Bubble& bubble, BattleWorld& world) {
    auto& pool = world.projectiles;
    auto& stage = world.stage;
    auto& random = world.random;
    auto& player = world.player;

    if (bubble.phase == BubblePhase::Forming) {
        bubble.radius = easeAllowZero(bubble.radius, bubble.targetRadius, fp::bits(20.0), math.precision);
        if (bubble.behavior == BubbleBehavior::SirenPulse &&
            binary_float::compare(math.sub(math.load(bubble.targetRadius), math.constant(0.1)),
                                  math.load(bubble.radius)) <= 0)
            bubble.phase = BubblePhase::Active;
    } else if (bubble.phase == BubblePhase::Active) {
        if (bubble.behavior == BubbleBehavior::SilentSiren) {
            if (signedWord(stage.frame) >= 200) {
                bubble.radius = math.store(math.mul(math.load(bubble.radius), math.constant(0.99)));
                if (fp::real(bubble.radius) <= 1.) bubble.active = 0;
            }
        } else {
            bubble.radius = math.store(math.mul(math.load(bubble.radius), math.constant(0.95)));
            if (fp::real(bubble.radius) <= fp::real(fp::bits(1.2))) {
                const auto spacing = turnStep(stage.integers[0], math.precision);
                const auto count = stage.integers[0];
                const auto y = bubble.position.y, x = bubble.position.x;
                const auto blue = colorInteger(math.mul(math.load(bubble.color[2]), math.constant(255.0)));
                const auto green = colorInteger(math.mul(math.load(bubble.color[1]), math.constant(255.0)));
                const auto red = colorInteger(math.mul(math.load(bubble.color[0]), math.constant(255.0)));
                emit_projectiles(pool,
                                 {{BulletKind::Bead, 0, {{red, green, blue}}, 0, 255, 0, SoundCue::Burst},
                                  x,
                                  y,
                                  count,
                                  spacing,
                                  fp::bits(0.5),
                                  0,
                                  0,
                                  LaunchPattern::Straight},
                                 player, stage, random, battlePrecision);
                bubble.active = 0;
            }
        }
    } else if (bubble.phase == BubblePhase::Clearing) {
        bubble.radius = easeAllowZero(bubble.radius, 0, fp::bits(20.0), math.precision);
        if (fp::real(bubble.radius) <= 1.) bubble.active = 0;
    }
}

void danceBubble(Bubble& bubble, BattleWorld& world) {
    auto& pool = world.projectiles;
    auto& stage = world.stage;
    auto& random = world.random;
    auto& player = world.player;
    auto& enemies = world.enemies;
    const auto& phase = world.boss.attack;
    const auto approach = [&](std::uint64_t target, double divisor) {
        bubble.radius = easeToward(bubble.radius, target, fp::bits(divisor), math.precision);
    };
    const auto retire = [&]() {
        approach(0, 20.0);
        if (fp::real(bubble.radius) <= 1.) bubble.active = 0;
    };
    if (bubble.behavior == BubbleBehavior::Fixed || bubble.behavior == BubbleBehavior::Boss) {
        if (bubble.phase == BubblePhase::Forming)
            approach(bubble.targetRadius, 20.0);
        else if (bubble.phase == BubblePhase::Active) {
            if (bubble.behavior == BubbleBehavior::Boss) {
                bubble.position.x = enemies.slot(phase.enemyIndex).position.x;
                bubble.position.y = math.store(
                    math.add(math.load(enemies.slot(phase.enemyIndex).position.y), math.constant(208.0)));
            }
        } else if (bubble.phase == BubblePhase::Clearing)
            retire();
        return;
    }
    if (bubble.behavior == BubbleBehavior::Cider) {
        if (bubble.phase == BubblePhase::Forming)
            approach(bubble.targetRadius, 20.0);
        else if (bubble.phase == BubblePhase::Active)
            bubble.position.y =
                easeToward(bubble.position.y, bubble.ciderTargetY(), fp::bits(80.0), math.precision);
        else if (bubble.phase == BubblePhase::Burst) {
            bubble.position.y =
                easeToward(bubble.position.y, bubble.ciderTargetY(), fp::bits(80.0), math.precision);
            bubble.radius = math.store(math.mul(math.load(bubble.radius), math.constant(0.9)));
            if (fp::real(bubble.radius) <= .8) {
                const auto count = selectRank<std::uint32_t>(stage.difficulty, {{2, 3, 3, 4, 0, 0}});
                auto speed = fp::bits(0.6);
                for (std::uint32_t i = 0; signedWord(i) <= signedWord(count); ++i) {
                    const auto difficulty = stage.difficulty;
                    const auto spacing = fp::bits(difficulty == 0   ? 0.6981317007977333
                                                  : difficulty == 1 ? 0.5711986642890546
                                                  : difficulty == 2 ? 0.41887902047864
                                                                    : 0.33069396353576846);
                    const auto bullets = difficulty == 0 ? 9u : difficulty == 1 ? 11u : difficulty == 2 ? 15u : 19u;
                    const auto y = bubble.position.y, x = bubble.position.x;
                    const auto blue = colorInteger(math.mul(math.load(bubble.color[2]), math.constant(255.0)));
                    const auto green = colorInteger(math.mul(math.load(bubble.color[1]), math.constant(255.0)));
                    const auto red = colorInteger(math.mul(math.load(bubble.color[0]), math.constant(255.0)));
                    emit_projectiles(pool,
                                     {{BulletKind::Pellet, 0, {{red, green, blue}}, 0, 255, 0},
                                      x,
                                      y,
                                      bullets,
                                      spacing,
                                      speed,
                                      0,
                                      0,
                                      LaunchPattern::Straight},
                                     player, stage, random, battlePrecision);
                    speed = math.store(math.add(math.load(speed), math.constant(0.25)));
                }
                bubble.position.y = fp::bits(698.0);
                bubble.phase = BubblePhase::Active;
                bubble.ciderTargetY() = fp::bits(392.0);
                bubble.radius = bubble.targetRadius;
            }
        } else if (bubble.phase == BubblePhase::Clearing)
            retire();
        return;
    }
    if (bubble.behavior == BubbleBehavior::CiderBurst) {
        if (bubble.phase == BubblePhase::Forming) {
            approach(bubble.targetRadius, 20.0);
            if (fp::real(bubble.radius) > 47.) {
                bubble.phase = BubblePhase::Active;
                enemies.slot(phase.enemyIndex).startPose(BossPose::Cast);
            }
        } else if (bubble.phase == BubblePhase::Active) {
            bubble.radius = math.store(math.mul(math.load(bubble.radius), math.constant(0.91)));
            if (fp::real(bubble.radius) <= .8) {
                auto speed = fp::bits(0.6);
                for (unsigned i = 0; i < 3; ++i) {
                    const auto y = bubble.position.y, x = bubble.position.x;
                    emit_projectiles(pool,
                                     {{BulletKind::Pellet, 0, {{255, 255, 255}}, 0, 255, 0},
                                      x,
                                      y,
                                      21,
                                      fp::bits(0.29919930034188574),
                                      speed,
                                      0,
                                      0,
                                      LaunchPattern::Straight},
                                     player, stage, random, battlePrecision);
                    speed = math.store(math.add(math.load(speed), math.constant(0.25)));
                }
                bubble.active = 0;
            }
        } else if (bubble.phase == BubblePhase::Clearing)
            retire();
        return;
    }
}

void physicsBubble(Bubble& bubble, const PlayerState& player, StageState& stage) {
    if (bubble.phase == BubblePhase::Forming) {
        bubble.radius = easeToward(bubble.radius, bubble.targetRadius, fp::bits(20.0), math.precision);
        return;
    }
    if (bubble.phase == BubblePhase::Active) {
        bubble.radius =
            easeToward(bubble.radius, bubble.targetRadius,
                       fp::bits(bubble.behavior == BubbleBehavior::BraneEntry ? 10.0 : 20.0), math.precision);
        if (bubble.behavior == BubbleBehavior::BraneEntry) return;
        const auto dx = math.store(math.sub(math.load(player.position.x), math.load(bubble.position.x))),
                   dy = math.store(math.sub(math.load(player.position.y), math.load(bubble.position.y)));
        const auto angle = math.store(trig::atan2(dy, dx));
        const auto squared =
            math.store(math.add(math.mul(math.load(dx), math.load(dx)), math.mul(math.load(dy), math.load(dy))));
        auto distance = finite_square_root(squared, math.precision);
        const auto speed =
            math.store(math.mul(distance, bubble.behavior == BubbleBehavior::EggEntry ? math.constant(0.006)
                                                                                      : math.load(stage.reals[1])));
        auto trig = trig::cosine(angle);
        bubble.position.x = math.store(math.add(math.mul(trig, math.load(speed)), math.load(bubble.position.x)));
        trig = trig::sine(angle);
        bubble.position.y = math.store(math.add(math.mul(trig, math.load(speed)), math.load(bubble.position.y)));
        if (bubble.behavior == BubbleBehavior::ColdEquations && fp::real(stage.reals[1]) < 0.015)
            stage.reals[1] = math.store(math.add(math.load(stage.reals[1]), math.constant(1e-05)));
        return;
    }
    if (bubble.phase == BubblePhase::Clearing) {
        bubble.radius = easeToward(bubble.radius, 0, fp::bits(20.0), math.precision);
        if (fp::real(bubble.radius) <= 1.) bubble.active = 0;
    }
}

void extraBubble(Bubble& bubble, const PlayerState& player, Bubble& zero) {
    if (bubble.phase == BubblePhase::Forming) {
        bubble.radius = easeToward(bubble.radius, bubble.targetRadius, fp::bits(20.0), math.precision);
        return;
    }
    if (bubble.phase == BubblePhase::Clearing) {
        bubble.radius = easeToward(bubble.radius, 0, fp::bits(20.0), math.precision);
        if (fp::real(bubble.radius) <= 1.) bubble.active = 0;
        return;
    }
    if (bubble.phase != BubblePhase::Active) return;
    if (bubble.behavior == BubbleBehavior::Brane) {
        const auto dx = math.store(math.sub(math.load(player.position.x), math.load(bubble.position.x))),
                   dy = math.store(math.sub(math.load(player.position.y), math.load(bubble.position.y)));
        const auto angle = math.store(trig::atan2(dy, dx));
        if (fp::real(bubble.braneAttraction()) < 0.01)
            bubble.braneAttraction() =
                math.store(math.add(math.load(bubble.braneAttraction()), math.constant(1e-06)));
        auto distance = finite_square_root(
            math.store(math.add(math.mul(math.load(dx), math.load(dx)), math.mul(math.load(dy), math.load(dy)))),
            math.precision);
        const auto speed = math.store(math.mul(distance, math.load(bubble.braneAttraction())));
        auto trig = trig::cosine(angle);
        bubble.position.x = math.store(math.add(math.mul(trig, math.load(speed)), math.load(bubble.position.x)));
        trig = trig::sine(angle);
        bubble.position.y = math.store(math.add(math.mul(trig, math.load(speed)), math.load(bubble.position.y)));
        return;
    }
    if (bubble.behavior == BubbleBehavior::Danse) {
        if (bubble.pulseTicks() == 0) {
            bubble.radius = easeToward(bubble.radius, bubble.targetRadius, fp::bits(30.0), math.precision);
            return;
        }
        bubble.pulseTicks() = bubble.pulseTicks() - 1;
        if (bubble.pulseTicks() == 0) {
            bubble.color[0] = fp::bits(0.5);
            bubble.color[1] = fp::bits(0.5);
            bubble.color[2] = fp::bits(0.5);
        }
        bubble.radius = easeToward(bubble.radius, fp::bits(80.0), fp::bits(10.0), math.precision);
        return;
    }
    const auto place = [&](auto path, double centerY) {
        auto value = trig::cosine(path.angle);
        bubble.position.x = math.store(math.add(math.mul(value, math.load(path.distance)), math.constant(192.0)));
        value = trig::sine(path.angle);
        bubble.position.y = math.store(math.add(math.mul(value, math.load(path.distance)), math.constant(centerY)));
    };
    if (bubble.behavior == BubbleBehavior::CosmicDance) {
        auto path = bubble.cosmic();
        place(path, 90.0);
        auto& gain = zero.cosmic().acceleration;
        path.angle = math.store(math.add(math.mul(math.load(path.step), math.load(gain)), math.load(path.angle)));
        if (fp::real(gain) < 1.) gain = math.store(math.add(math.load(gain), math.constant(0.001)));
    } else {
        auto path = bubble.rebirth();
        place(path, 224.0);
        const auto divisor = path.angleDivisor, target = path.targetAngle;
        path.angle = easeToward(path.angle, target, divisor, math.precision);
        const auto radial_divisor = path.distanceDivisor, radius = path.targetDistance;
        path.distance = easeToward(path.distance, radius, radial_divisor, math.precision);
        path.angleDivisor = easeToward(path.angleDivisor, fp::bits(40.0), fp::bits(40.0), math.precision);
        path.distanceDivisor = easeToward(path.distanceDivisor, fp::bits(40.0), fp::bits(40.0), math.precision);
    }
}

void treeBubble(Bubble& bubble) {
    constexpr extended::ExtendedMath ext{battleBits};
    if (bubble.phase == BubblePhase::Forming || bubble.phase == BubblePhase::Active) {
        if (bubble.phase == BubblePhase::Active)
            bubble.position.y = ext.store(ext.sub(ext.load(bubble.position.y), ext.constant(0.1)));
        extended::ease(bubble.radius, bubble.targetRadius, fp::bits(20.0), battleBits);
    } else if (bubble.phase == BubblePhase::Clearing) {
        extended::ease(bubble.radius, 0, fp::bits(20.0), battleBits);
        if (extended::ge(ext.constant(1.0), ext.load(bubble.radius))) bubble.active = 0;
    }
}
}

void updateBubbles(BattleWorld& world) {
    auto& bubbles = world.projectiles.bubbles;
    for (auto& bubble : bubbles) {
        if (bubble.active != 1) continue;
        switch (bubble.behavior) {
        case BubbleBehavior::Tracking:
        case BubbleBehavior::MarineBenefit: trackingBubble(bubble, bubbles[0], world.player); break;
        case BubbleBehavior::Fixed:
        case BubbleBehavior::Boss:
        case BubbleBehavior::Cider:
        case BubbleBehavior::CiderBurst: danceBubble(bubble, world); break;
        case BubbleBehavior::SilentSiren:
        case BubbleBehavior::SirenPulse: sirenBubble(bubble, world); break;
        case BubbleBehavior::BraneEntry:
        case BubbleBehavior::EggEntry:
        case BubbleBehavior::ColdEquations: physicsBubble(bubble, world.player, world.stage); break;
        case BubbleBehavior::Brane:
        case BubbleBehavior::CosmicDance:
        case BubbleBehavior::Danse:
        case BubbleBehavior::Rebirth: extraBubble(bubble, world.player, bubbles[0]); break;
        case BubbleBehavior::Tree: treeBubble(bubble); break;
        case BubbleBehavior::Inactive: break;
        }
        ++bubble.age;
    }
}
}
