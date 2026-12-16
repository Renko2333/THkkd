#pragma once
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/Rules.hpp"
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/CircleCollision.hpp"
#include "simulation/math/ExtendedMath.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"

namespace kaikeidou::stages::omniverse {
using namespace extended;
inline bool overlaps(std::uint64_t ax, std::uint64_t ay, std::uint64_t bx, std::uint64_t by, std::uint64_t ar,
                     std::uint64_t br, unsigned precision) {
    for (auto value : {ax, ay, bx, by})
        if ((value & fp::exponentMask) == fp::infinity) return false;
    return circles_overlap(ax, ay, bx, by, ar, br, precision);
}
struct ChallengeActors {
    BattleActions& actions;
    std::uint32_t index;
    BattleWorld& world = actions.world;
    StageState& stage = world.stage;
    static constexpr ExtendedMath math{battleBits};
    ProjectileLinks links{world.projectiles};
    Number randomReal(double amount) { return world.random.real_number(fp::bits(amount), battlePrecision); }
    std::uint32_t randomInteger(std::uint32_t max) { return world.random.integer_bits(max, battlePrecision, true); }
    std::int32_t allocate(BulletKind kind, std::int32_t group, std::array<std::uint32_t, 3> color,
                          std::uint32_t blend = 0, std::uint32_t delayed = 0) {
        return allocate_projectile(world.projectiles, {kind, group, color, blend, 255, delayed});
    }
    void emit(const ProjectileEmission& emission) {
        emit_projectiles(world.projectiles, emission, world.player, stage, world.random, battlePrecision);
    }
    void ease(std::uint64_t& value, std::uint64_t target, std::uint64_t divisor) {
        value = math.store(math.add(math.div(math.sub(math.load(target), math.load(value)), math.load(divisor)),
                                    math.load(value)));
    }
    void move(Projectile& b, std::uint64_t vx, std::uint64_t vy) {
        b.position.x = math.store(math.add(math.load(vx), math.load(b.position.x)));
        b.position.y = math.store(math.add(math.load(vy), math.load(b.position.y)));
    }
    void moveScaled(Projectile& b) {
        b.position.x =
            math.store(math.add(math.mul(math.load(b.velocity.x), math.load(b.speed)), math.load(b.position.x)));
        b.position.y =
            math.store(math.add(math.mul(math.load(b.velocity.y), math.load(b.speed)), math.load(b.position.y)));
    }
    void clip(Projectile& b, double left, double right, double top, double bottom) {
        if (gt(math.load(b.position.y), math.constant(bottom)) || lt(math.load(b.position.y), math.constant(top)) ||
            gt(math.load(b.position.x), math.constant(right)) || lt(math.load(b.position.x), math.constant(left)))
            b.phase = BulletPhase::Free;
    }

    void startRing();
    void fireRing();
    void fadeRing();
    void fireRingGroups(std::uint32_t phase);
    void finishRing();
    void placeRingChild(Projectile& child) {
        auto value = extended::cosine(child.values[2]);
        child.position.x =
            math.store(math.add(math.mul(value, math.load(child.values[3])), math.load(child.values[0])));
        value = extended::sine(child.values[2]);
        child.position.y =
            math.store(math.add(math.mul(value, math.load(child.values[3])), math.load(child.values[1])));
        child.behavior = ProjectileBehavior::BlackStarShard;
        child.animationFrame = 0;
    }
    void ringEffect(std::uint32_t channel, std::uint64_t x, std::uint64_t y) {
        const auto color = packedColor(channel, channel, channel);
        allocate_effect(world.effects, world.projectiles.sounds, {EffectKind::Charge, color, x, y});
    }

    void enemyMotherAndDaughter();
    void enemyRevolvingEmitter();
    void enemyTanukiSlumber();
    void enemyFlood();
    void enemyDefyingFatePair();
    void enemyDefyingFateFan();
    void enemyLifeAndDeath();
    void lightEmitters();
    void shotMotherAndDaughter();
    void shotFloodDrop();
    void shotTimedShard();
    void shotLane();
    void shotKnowledgeTrail();
    void shotLilith();
    void shotSaltShard();
    void shotLightShard();
    void shotLightHoming();
    void shotBlackStarRay();
    void shotBlackStarOrbit();
    void shotOrbitShard();
    void shotMoreLight();
    void shotTanukiSlumber();
    void shotSlumberBurst();
    void shotFlood();
    void creationTracks();
    void shotBirthdayEve();
    void shotTreeOfKnowledge();
    void shotCreationBurst();
    void shotDefyingFate();
    void shotSaltAndLight();
    void shotLightAnchor();
    void shotBlackStar();
    void shotLifeAndDeath();
    void shotDeathBurst();
};

inline void ChallengeActors::enemyMotherAndDaughter() {
    auto& b = world.enemies.enemies[index];
    auto value = extended::sine(b.parameters.values[0]);
    b.position.x = math.store(math.add(math.mul(value, math.constant(70.0)), math.constant(192.0)));
    b.parameters.values[0] = math.store(math.add(math.load(b.parameters.values[0]), math.constant(0.014)));
}

inline void ChallengeActors::enemyRevolvingEmitter() {
    auto& b = world.enemies.enemies[index];
    auto value = extended::cosine(b.parameters.values[2]);
    b.position.x =
        math.store(math.add(math.mul(value, math.load(b.parameters.values[3])), math.load(b.parameters.values[0])));
    value = extended::sine(b.parameters.values[2]);
    b.position.y =
        math.store(math.add(math.mul(math.mul(value, math.load(b.parameters.values[3])), math.constant(0.9)),
                            math.load(b.parameters.values[1])));
    b.parameters.values[2] = math.store(math.add(
        math.mul(math.integer(b.parameters.counters[0]), math.constant(0.004)), math.load(b.parameters.values[2])));
    b.parameters.values[3] = math.store(math.add(math.load(b.parameters.values[3]), math.constant(0.7)));
    if (le(math.constant(420.0), math.load(b.parameters.values[3])) ||
        lt(math.load(b.position.y), math.constant(-150.0)))
        b.active = 0;
}

inline void ChallengeActors::shotMotherAndDaughter() {
    auto& b = world.projectiles.bullets[index];
    auto value = extended::sine(b.values[0]);
    b.position.x = math.store(math.add(math.mul(value, math.constant(192.0)), math.constant(192.0)));
    b.position.y = math.store(
        math.add(math.mul(math.integer(b.counters[0]), math.load(stage.reals[3])), math.load(b.position.y)));
    b.values[0] = math.store(
        math.add(math.mul(math.integer(b.counters[0]), math.load(stage.reals[2])), math.load(b.values[0])));
    if (gt(math.load(b.position.y), math.constant(480.0)) || lt(math.load(b.position.y), math.constant(-32.0)))
        b.phase = BulletPhase::Free;
    else if (compare(math.load(b.values[1]), math.load(0)) != 0 && ge(math.integer(b.age), math.load(b.values[1])))
        b.phase = BulletPhase::Free;
}

inline void ChallengeActors::shotFloodDrop() {
    auto& b = world.projectiles.bullets[index];
    move(b, b.velocity.x, b.velocity.y);
    if (lt(math.load(b.position.y), math.load(0)) || gt(math.load(b.position.y), math.constant(448.0))) {
        b.velocity.y = math.store(math.mul(math.load(b.velocity.y), math.constant(-1.0)));
        b.position.y = math.store(math.add(math.load(b.position.y), math.load(b.velocity.y)));
        b.angle = math.store(extended::atan2(b.velocity.y, b.velocity.x));
    }
    if (lt(math.load(b.position.x), math.constant(-24.0)) || gt(math.load(b.position.x), math.constant(408.0)))
        b.phase = BulletPhase::Free;
}

inline void ChallengeActors::shotTimedShard() {
    auto& b = world.projectiles.bullets[index];
    if (b.age == b.counters[0]) world.projectiles.bullets[index].clear(BulletClear::All);
}

inline void ChallengeActors::shotLane() {
    auto& b = world.projectiles.bullets[index];
    const auto behavior = b.behavior;
    const bool horizontal = behavior == ProjectileBehavior::LaneLeft || behavior == ProjectileBehavior::LaneRight;
    auto& position = horizontal ? b.position.x : b.position.y;
    position = math.store(math.add(math.load(position), math.load(horizontal ? b.velocity.x : b.velocity.y)));
    if (behavior == ProjectileBehavior::LaneLeft || behavior == ProjectileBehavior::LaneUp) {
        if (lt(math.load(position), math.constant(-8.0))) b.phase = BulletPhase::Free;
    } else if (gt(math.load(position), math.constant(behavior == ProjectileBehavior::LaneDown ? 456.0 : 392.0)))
        b.phase = BulletPhase::Free;
    b.contactDisabled =
        stage.integers[0] != static_cast<unsigned>(behavior) - static_cast<unsigned>(ProjectileBehavior::LaneLeft);
}

inline void ChallengeActors::shotKnowledgeTrail() {
    auto& b = world.projectiles.bullets[index];
    b.values[7] = b.position.x;
    b.values[8] = b.position.y;
    b.values[9] = b.angle;
    b.position.x = links[b.counters[0]].values[7];
    b.position.y = links[b.counters[0]].values[8];
    b.angle = links[b.counters[0]].values[9];
}

inline void ChallengeActors::shotLilith() {
    auto& b = world.projectiles.bullets[index];
    moveScaled(b);
    ease(b.speed, b.values[1], b.values[0]);
    clip(b, -32.0, 416.0, -32.0, 480.0);
}

inline void ChallengeActors::shotSaltShard() {
    auto& b = world.projectiles.bullets[index];
    move(b, b.values[0], b.values[1]);
    b.values[1] = math.store(math.add(math.load(b.values[1]), math.load(b.values[2])));
    b.values[2] = math.store(math.mul(math.load(b.values[2]), math.load(b.values[3])));
    if (gt(math.load(b.position.y), math.load(stage.reals[0])) &&
        gt(math.load(b.values[4]), math.load(b.values[1]))) {
        b.values[0] =
            math.store(math.mul(math.sub(math.constant(0.98), math.load(stage.reals[1])), math.load(b.values[0])));
        b.values[1] = math.store(math.mul(math.load(b.values[1]), math.constant(0.95)));
    }
    if (lt(math.load(b.position.x), math.constant(-8.0)) || gt(math.load(b.position.x), math.constant(392.0)) ||
        lt(math.load(b.position.y), math.constant(-8.0)))
        b.phase = BulletPhase::Free;
}

inline void ChallengeActors::shotLightShard() {
    auto& b = world.projectiles.bullets[index];
    if (signedWord(b.age) < 0) return;
    moveScaled(b);
    if (signedWord(b.age) <= 59)
        b.speed = math.store(math.mul(math.load(b.speed), math.constant(0.95)));
    else if (signedWord(b.age) <= 109)
        b.speed = math.store(
            math.add(math.add(math.mul(math.constant(0.02), math.load(b.values[0])), math.constant(0.08)),
                     math.load(b.speed)));
    clip(b, -20.0, 404.0, -20.0, 468.0);
}

inline void ChallengeActors::shotLightHoming() {
    auto& b = world.projectiles.bullets[index];
    const auto dx = math.store(math.sub(math.load(world.player.position.x), math.load(b.position.x))),
               dy = math.store(math.sub(math.load(world.player.position.y), math.load(b.position.y)));
    const auto angle = math.store(extended::atan2(dy, dx));
    auto value = extended::cosine(angle);
    b.position.x = math.store(math.add(math.mul(value, math.constant(0.5)), math.load(b.position.x)));
    value = extended::sine(angle);
    b.position.y = math.store(math.add(math.mul(value, math.constant(0.5)), math.load(b.position.y)));
}

inline void ChallengeActors::shotBlackStarRay() {
    auto& b = world.projectiles.bullets[index];
    moveScaled(b);
    b.speed = math.store(math.add(math.load(b.speed), math.constant(0.03)));
    clip(b, -20.0, 404.0, -20.0, 468.0);
}

inline void ChallengeActors::shotBlackStarOrbit() {
    auto& b = world.projectiles.bullets[index];
    auto value = extended::cosine(b.values[0]);
    b.position.x = math.store(math.add(math.mul(value, math.load(b.speed)), math.load(b.position.x)));
    value = extended::sine(b.values[0]);
    b.position.y = math.store(math.add(math.mul(value, math.load(b.speed)), math.load(b.position.y)));
    if (signedWord(b.age) <= 19)
        b.values[0] = math.store(
            math.add(math.mul(math.integer(b.counters[0]), math.load(b.values[1])), math.load(b.values[0])));
    else if (signedWord(b.age) <= 49) {
        b.speed = math.store(math.mul(math.load(b.speed), math.constant(0.985)));
        b.values[0] = math.store(
            math.add(math.mul(math.integer(b.counters[0]), math.constant(0.05)), math.load(b.values[0])));
    } else if (signedWord(b.age) <= 69) {
        b.speed = math.store(math.add(math.load(b.speed), math.load(b.values[2])));
        b.values[0] = math.store(
            math.add(math.mul(math.integer(b.counters[0]), math.constant(0.02)), math.load(b.values[0])));
    } else
        b.speed = math.store(math.add(math.mul(math.load(b.values[2]), math.constant(1.2)), math.load(b.speed)));
    clip(b, -20.0, 404.0, -20.0, 468.0);
}

inline void ChallengeActors::shotOrbitShard() {
    auto& b = world.projectiles.bullets[index];
    const auto behavior = b.behavior;
    auto value = extended::cosine(b.values[2]);
    b.position.x = math.store(math.add(math.mul(value, math.load(b.values[3])), math.load(b.values[0])));
    value = extended::sine(b.values[2]);
    auto dy = math.mul(value, math.load(b.values[3]));
    if (behavior == ProjectileBehavior::LifeAndDeathShard) dy = math.mul(dy, math.constant(0.9));
    b.position.y = math.store(math.add(dy, math.load(b.values[1])));
    if (behavior == ProjectileBehavior::BlackStarShard) {
        b.values[2] = math.store(math.add(math.load(b.values[2]), math.load(b.values[4])));
        b.values[3] = math.store(math.sub(math.load(b.values[3]), math.load(b.values[5])));
        if (ge(math.constant(2.0), math.load(b.values[3]))) b.phase = BulletPhase::Free;
    } else {
        b.values[2] = math.store(
            math.add(math.mul(math.integer(b.counters[0]), math.constant(0.004)), math.load(b.values[2])));
        b.values[3] = math.store(math.add(math.load(b.values[3]), math.constant(0.7)));
        if (le(math.constant(420.0), math.load(b.values[3]))) b.phase = BulletPhase::Free;
    }
}

inline void ChallengeActors::shotMoreLight() {
    auto& b = world.projectiles.bullets[index];
    move(b, b.velocity.x, b.velocity.y);
    b.angle = math.store(math.add(math.load(b.angle), math.load(b.values[0])));
    clip(b, -64.0, 448.0, -64.0, 512.0);
}

inline void ChallengeActors::enemyDefyingFatePair() {
    auto& b = world.enemies.enemies[index];
    b.position.x = math.store(math.add(math.load(b.position.x), math.load(b.velocity.x)));
    b.position.y = math.store(math.add(math.load(b.position.y), math.load(b.velocity.y)));
    if (lt(math.load(b.position.x), math.constant(10.0)) || gt(math.load(b.position.x), math.constant(374.0)))
        b.velocity.x = math.store(math.mul(math.load(b.velocity.x), math.constant(-1.0)));
    if (lt(math.load(b.position.y), math.constant(10.0)) || gt(math.load(b.position.y), math.constant(438.0)))
        b.velocity.y = math.store(math.mul(math.load(b.velocity.y), math.constant(-1.0)));
    switch (stage.frame) {
    case 500: b.kind = 103; break;
    case 1000: b.kind = 102; break;
    case 1500: b.kind = 104; break;
    case 2000: b.kind = 100; break;
    case 2500: b.kind = 105; break;
    default: break;
    }
    BulletKind kind;
    std::uint32_t limit, blend = 0;
    std::array<std::uint32_t, 3> color{};
    switch (b.kind) {
    case 103:
        if (signedRemainder(b.age, 110) > 12 || signedRemainder(b.age, 3) != 0) return;
        kind = BulletKind::Bead;
        limit = 120;
        color = {{0, 255, 255}};
        break;
    case 102:
        if (signedRemainder(b.age, 130) > 24 || signedRemainder(b.age, 3) != 0) return;
        kind = BulletKind::Bead;
        limit = 120;
        color = {{0, 255, 0}};
        break;
    case 104:
        if (signedRemainder(b.age, 80) != 0) return;
        kind = BulletKind::Pellet;
        limit = 180;
        color = {{255, 255, 0}};
        break;
    case 100:
        if (signedRemainder(b.age, 120) != 0 && signedRemainder(b.age, 120) != 6) return;
        kind = BulletKind::Round;
        limit = 180;
        color = {{255, 0, 0}};
        break;
    case 105:
        if (signedRemainder(b.age, 150) != 0) return;
        kind = BulletKind::Orb;
        limit = 16;
        blend = 2;
        color = {{255, 0, 255}};
        break;
    default: return;
    }
    const auto slot = allocate(kind, 0, color, blend, 1);
    if (slot == -1) return;
    auto& child = links[static_cast<std::uint32_t>(slot)];
    child.position.x = b.position.x;
    child.position.y = b.position.y;
    child.behavior = ProjectileBehavior::TimedShard;
    child.counters[0] = limit;
}

inline void ChallengeActors::enemyDefyingFateFan() {
    auto& b = world.enemies.enemies[index];
    b.position.x = math.store(math.add(math.load(b.position.x), math.load(b.velocity.x)));
    b.position.y = math.store(math.add(math.load(b.position.y), math.load(b.velocity.y)));
    if (signedRemainder(b.age, 45) != 40) return;
    emit({{BulletKind::Oval, 2, {{0, 0, 0}}, 0, 255, 1},
          b.position.x,
          b.position.y,
          5,
          fp::bits(1.2566370614359201),
          fp::bits(4.0),
          0,
          0,
          LaunchPattern::Straight});
    const auto value = randomReal(6283.0);
    const auto angle = math.store(math.mul(value, math.constant(0.001)));
    emit({{BulletKind::Rice, 3, {{0, 0, 0}}, 0, 255, 1},
          b.position.x,
          b.position.y,
          5,
          fp::bits(1.2566370614359201),
          fp::bits(2.9),
          angle,
          1,
          LaunchPattern::Straight});
}
inline void ChallengeActors::enemyLifeAndDeath() {
    auto& b = world.enemies.enemies[index];
    ease(b.position.x, world.player.position.x, fp::bits(80.0));
    ease(b.position.y, fp::bits(70.0), fp::bits(80.0));
    const auto previous = b.parameters.counters[1], limit = b.parameters.counters[0];
    b.parameters.counters[1] = b.parameters.counters[1] + 1u;
    if (previous != limit) return;
    emit({{BulletKind::Orb, 2, {{0, 0, 0}}, 0, 255, 1},
          b.position.x,
          b.position.y,
          7,
          fp::bits(0.8975979010256572),
          fp::bits(3.0),
          0,
          0,
          LaunchPattern::Straight});
    b.parameters.counters[1] = 0;
    if (signedWord(b.parameters.counters[0]) > 2) b.parameters.counters[0] = b.parameters.counters[0] - 1u;
}
inline void ChallengeActors::lightEmitters() {
    auto& b = world.enemies.enemies[index];
    b.position.x = math.store(math.add(math.load(b.position.x), math.load(b.velocity.x)));
    if (gt(math.load(b.position.x), math.load(0)) && lt(math.load(b.position.x), math.constant(384.0)) &&
        signedRemainder(b.age, 100) == 0) {
        if (world.enemies.enemies[index].behavior == EnemyBehavior::LightRing ||
            world.enemies.enemies[index].behavior == EnemyBehavior::LightOffsetRing)
            emit({{BulletKind::DarkPellet, 1, {{0, 0, 0}}, 0, 255, 0},
                  b.position.x,
                  b.position.y,
                  15,
                  fp::bits(0.41887902047864),
                  fp::bits(world.enemies.enemies[index].behavior == EnemyBehavior::LightRing ? 3.0 : 3.3),
                  world.enemies.enemies[index].behavior == EnemyBehavior::LightRing ? 0
                                                                                    : fp::bits(0.4487989505128286),
                  0,
                  LaunchPattern::Straight});
        else if (world.enemies.enemies[index].behavior == EnemyBehavior::LightRandomRing) {
            const auto value = randomReal(6283.0);
            const auto angle = math.store(math.mul(value, math.constant(0.001)));
            emit({{BulletKind::DarkPellet, 1, {{0, 0, 0}}, 0, 255, 0},
                  b.position.x,
                  b.position.y,
                  7,
                  fp::bits(0.8975979010256572),
                  fp::bits(2.8),
                  angle,
                  0,
                  LaunchPattern::Straight});
        } else if (world.enemies.enemies[index].behavior == EnemyBehavior::LightStream) {
            for (auto speed : {1.5, 2.0, 2.5, 3.0})
                emit({{BulletKind::DarkPellet, 1, {{0, 0, 0}}, 0, 255, 0},
                      b.position.x,
                      b.position.y,
                      1,
                      0,
                      fp::bits(speed),
                      0,
                      0,
                      LaunchPattern::Straight});
        } else {
            for (auto angle : {0.15, -0.15})
                emit({{BulletKind::DarkPellet, 1, {{0, 0, 0}}, 0, 255, 0},
                      b.position.x,
                      b.position.y,
                      2,
                      fp::bits(0.05),
                      fp::bits(2.8),
                      fp::bits(angle),
                      0,
                      LaunchPattern::Straight});
        }
    }
    if (gt(math.load(b.position.x), math.constant(404.0)) || lt(math.load(b.position.x), math.constant(-20.0)))
        b.active = 0;
}

inline void ChallengeActors::enemyFlood() {
    auto& b = world.enemies.enemies[index];
    ease(b.position.x, b.parameters.values[0], fp::bits(20.0));
    if (signedRemainder(b.age, 250) == 249) {
        b.parameters.values[0] = world.player.position.x;
        if (lt(math.load(b.parameters.values[0]), math.constant(80.0))) {
            const auto value = randomReal(200.0);
            b.parameters.values[0] = math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(80.0)));
        } else if (gt(math.load(b.parameters.values[0]), math.constant(304.0))) {
            const auto value = randomReal(200.0);
            b.parameters.values[0] =
                math.store(math.sub(math.constant(304.0), math.mul(value, math.constant(0.1))));
        }
    }
    if (signedRemainder(b.age, 600) == 60) {
        constexpr std::array<std::array<std::uint32_t, 3>, 6> colors{
            {{{0, 0, 255}}, {{0, 255, 255}}, {{0, 255, 0}}, {{255, 255, 0}}, {{255, 0, 0}}, {{255, 0, 255}}}};
        const auto phase = b.parameters.counters[0];
        if (phase < 6) {
            b.parameters.counters[1] = colors[phase][0];
            b.parameters.counters[2] = colors[phase][1];
            b.parameters.counters[3] = colors[phase][2];
        }
        const auto y = b.position.y, x = b.position.x;
        const auto color =
            packedColor(b.parameters.counters[1], b.parameters.counters[2], b.parameters.counters[3]);
        allocate_effect(world.effects, world.projectiles.sounds, {EffectKind::BossCharge, color, x, y});
        return;
    }
    if (signedRemainder(b.age, 600) != 100) return;
    const auto spawn = [&](double target_x, double target_y) {
        const auto slot =
            allocate(BulletKind::Orb, 0,
                     {{b.parameters.counters[1], b.parameters.counters[2], b.parameters.counters[3]}}, 2, 1);
        if (slot == -1) return;
        auto& child = links[static_cast<std::uint32_t>(slot)];
        child.position.x = b.position.x;
        child.position.y = math.store(math.sub(math.load(b.position.y), math.constant(50.0)));
        child.behavior = ProjectileBehavior::Flood;
        child.values[0] = fp::bits(target_x);
        child.values[1] = fp::bits(target_y);
        child.values[2] = b.parameters.values[1];
        child.values[3] = 0;
        child.clearProtected = 1;
    };
    if (signedWord(b.parameters.counters[0]) <= 2) {
        spawn(192.0, 180.0);
        spawn(80.0, 140.0);
        spawn(304.0, 140.0);
    } else {
        spawn(142.0, 140.0);
        spawn(242.0, 140.0);
    }
    if (b.parameters.counters[0] == 0) {
        spawn(192.0, 400.0);
        spawn(100.0, 340.0);
        spawn(284.0, 340.0);
    }
    b.parameters.values[1] = math.store(math.add(math.load(b.parameters.values[1]), math.constant(0.15)));
    b.parameters.counters[0] = b.parameters.counters[0] + 1u;
}

inline void ChallengeActors::enemyTanukiSlumber() {
    auto& b = world.enemies.enemies[index];
    if (signedRemainder(b.age, 300) == 260) {
        const auto y = b.position.y, x = b.position.x;
        const auto color = packedColor(0, 255, 0);
        allocate_effect(world.effects, world.projectiles.sounds, {EffectKind::BossCharge, color, x, y});
        b.animation = 3;
        b.animationTicks = 0;
        b.animationFrame = 0;
        stage.integers[0] += 6u;
    }
    const auto step = signedRemainder(b.age, 300);
    if (step == 0 || step == 20 || step == 40 || step == 60 || step == 80) {
        const auto group = static_cast<unsigned>(step / 20);
        if (group == 0) b.animation = 0;
        constexpr double centers[5][2]{{172.0, 212.0}, {132.0, 252.0}, {92.0, 292.0}, {52.0, 332.0}, {12.0, 372.0}};
        constexpr double targets[5][2]{
            {192.0, 192.0}, {162.0, 222.0}, {122.0, 262.0}, {72.0, 312.0}, {12.0, 372.0}};
        for (unsigned side = 0; side < 2; ++side) {
            const auto slot = allocate(BulletKind::Orb, 0, {{0, 255, 0}}, 2, 1);
            if (slot == -1) continue;
            auto& child = links[static_cast<std::uint32_t>(slot)];
            child.position.x = b.position.x;
            child.position.y = math.store(math.sub(math.load(b.position.y), math.constant(40.0)));
            auto value = randomReal(100.0);
            auto delta = math.mul(value, math.constant(0.1));
            child.values[0] = math.store(side == 0 ? math.sub(math.constant(centers[group][side]), delta)
                                                   : math.add(delta, math.constant(centers[group][side])));
            value = randomReal(100.0);
            child.values[1] = math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(10.0)));
            child.values[2] = group == 0   ? fp::bits(2.0)
                              : group == 1 ? fp::bits(1.5)
                              : group == 2 ? fp::bits(1.0)
                              : group == 3 ? fp::bits(0.5)
                                           : 0;
            const auto dx = math.store(math.sub(math.constant(targets[group][side]), math.load(child.values[0]))),
                       dy = math.store(math.sub(math.constant(448.0), math.load(child.values[1])));
            child.values[3] = math.store(extended::atan2(dy, dx));
            auto n = randomInteger(3);
            child.counters[0] = n;
            n = randomInteger(4);
            child.counters[1] = n;
            child.behavior = ProjectileBehavior::TanukiSlumber;
            child.clearProtected = 1;
        }
        if (group == 4) {
            b.parameters.values[0] = 0;
            b.parameters.counters[0] = 255;
        }
    }
    if (signedRemainder(b.age, 300) < 140 || signedRemainder(b.age, 300) > 239 || signedRemainder(b.age, 3) != 0)
        return;
    emit({{BulletKind::Oval, 0, {{255, b.parameters.counters[0], 0}}, 0, 255, 1},
          b.position.x,
          b.position.y,
          3,
          b.parameters.values[0],
          fp::bits(7.0),
          0,
          0,
          LaunchPattern::Straight});
    emit({{BulletKind::Oval, 0, {{255, 0, 0}}, 0, 255, 1},
          b.position.x,
          b.position.y,
          10,
          fp::bits(0.5),
          fp::bits(7.0),
          fp::bits(angle::pi),
          0,
          LaunchPattern::Straight});
    b.parameters.values[0] = math.store(math.add(math.load(b.parameters.values[0]), math.constant(0.01)));
    b.parameters.counters[0] = b.parameters.counters[0] - 8u;
}

inline void ChallengeActors::shotSaltAndLight() {
    auto& b = world.projectiles.bullets[index];
    const bool left = b.counters[0] != 0;
    const bool hit =
        left ? le(math.load(b.position.x), math.constant(20.0)) : ge(math.load(b.position.x), math.constant(364.0));
    if (!hit) {
        auto value = extended::cosine(b.values[0]);
        b.position.x = math.store(math.add(math.mul(value, math.load(b.speed)), math.load(b.position.x)));
        value = extended::sine(b.values[0]);
        b.position.y = math.store(math.add(math.mul(value, math.load(b.speed)), math.load(b.position.y)));
        b.speed = math.store(math.add(math.load(b.speed), math.load(b.values[1])));
        b.values[1] = math.store(math.add(math.load(b.values[1]), math.constant(0.02)));
        return;
    }
    b.position.x = fp::bits(left ? 20.0 : 364.0);
    b.counters[0] = left ? 0u : 1u;
    const auto dx = math.store(math.sub(math.constant(left ? 364.0 : 20.0), math.load(b.position.x)));
    auto value = randomReal(1200.0);
    const auto dy = math.store(
        math.sub(math.sub(math.constant(468.0), math.mul(value, math.constant(0.1))), math.load(b.position.y)));
    b.values[0] = math.store(extended::atan2(dy, dx));
    b.speed = stage.reals[2];
    b.values[1] = 0;
    for (unsigned i = 0; i < 26; ++i) {
        const auto red = randomInteger(100);
        const auto blue = red + randomInteger(35) + 120u;
        const auto green = red + randomInteger(90) + 30u;
        const auto slot = allocate(BulletKind::Pellet, 0, {{red, green, blue}}, 0, 0);
        if (slot == -1) continue;
        auto& child = links[static_cast<std::uint32_t>(slot)];
        value = randomReal(6283.0);
        const auto direction = math.store(math.mul(value, math.constant(0.001)));
        value = randomReal(4000.0);
        const auto radius = math.store(math.mul(value, math.constant(0.01)));
        value = randomReal(6283.0);
        const auto angle = math.store(math.mul(value, math.constant(0.001)));
        value = randomReal(150.0);
        const auto speed = math.store(math.add(math.mul(value, math.constant(0.01)), math.constant(1.0)));
        value = extended::cosine(direction);
        child.position.x = math.store(math.add(math.mul(value, math.load(radius)), math.load(b.position.x)));
        value = extended::sine(direction);
        child.position.y = math.store(math.add(math.mul(value, math.load(radius)), math.load(b.position.y)));
        child.behavior = ProjectileBehavior::SaltShard;
        child.speed = 0;
        value = extended::cosine(angle);
        child.values[0] = math.store(math.mul(value, math.load(speed)));
        value = extended::sine(angle);
        child.values[1] = math.store(math.add(math.mul(value, math.load(speed)), math.constant(2.2)));
        value = randomReal(100.0);
        child.values[2] = math.store(math.sub(math.constant(-0.1), math.mul(value, math.constant(0.001))));
        child.values[3] = fp::bits(0.98);
        value = randomReal(100.0);
        child.values[4] = math.store(math.sub(math.constant(-0.95), math.mul(value, math.constant(0.001))));
    }
    if (world.shake.active == 0) set_effect_screen_shake(world.shake, 6, 12);
}

inline void ChallengeActors::shotTreeOfKnowledge() {
    auto& b = world.projectiles.bullets[index];
    b.values[7] = b.position.x;
    b.values[8] = b.position.y;
    b.values[9] = b.angle;
    const auto base = math.store(math.add(math.load(stage.reals[0]), math.load(b.values[1])));
    auto value = extended::sine(b.values[0]);
    b.angle = math.store(math.add(
        math.div(math.mul(math.mul(value, math.load(b.values[2])), math.load(b.speed)), math.load(b.values[3])),
        math.load(base)));
    if (signedWord(b.age) >= 0) {
        b.values[0] =
            math.store(math.add(math.div(math.mul(math.constant(0.2), math.load(b.speed)), math.load(b.values[3])),
                                math.load(b.values[0])));
        value = extended::cosine(b.angle);
        b.position.x = math.store(math.add(math.mul(value, math.load(b.speed)), math.load(b.position.x)));
        value = extended::sine(b.angle);
        b.position.y = math.store(math.add(math.mul(value, math.load(b.speed)), math.load(b.position.y)));
    }
    if (lt(math.load(b.position.x), math.constant(-32.0)))
        b.position.x = math.store(math.add(math.load(b.position.x), math.constant(448.0)));
    else if (gt(math.load(b.position.x), math.constant(416.0)))
        b.position.x = math.store(math.sub(math.load(b.position.x), math.constant(448.0)));
    if (lt(math.load(b.position.y), math.constant(-32.0)))
        b.position.y = math.store(math.add(math.load(b.position.y), math.constant(512.0)));
    else if (gt(math.load(b.position.y), math.constant(480.0)))
        b.position.y = math.store(math.sub(math.load(b.position.y), math.constant(512.0)));
    if (static_cast<std::uint32_t>(signedRemainder(stage.frame, 216)) != b.counters[0]) return;
    const auto dx = math.store(math.sub(math.load(world.player.position.x), math.load(b.position.x))),
               dy = math.store(math.sub(math.load(world.player.position.y), math.load(b.position.y)));
    const auto angle = math.store(extended::atan2(dy, dx));
    const auto slot = allocate(BulletKind::Round, 0, {{200, 0, 0}}, 0, 1);
    if (slot == -1) return;
    auto& child = links[static_cast<std::uint32_t>(slot)];
    child.position.x = b.position.x;
    child.position.y = b.position.y;
    child.behavior = ProjectileBehavior::Lilith;
    value = extended::cosine(angle);
    child.velocity.x = math.store(value);
    value = extended::sine(angle);
    child.velocity.y = math.store(value);
    child.speed = 0;
    child.values[0] = fp::bits(150.0);
    child.values[1] = fp::bits(2.0);
}
inline void ChallengeActors::shotCreationBurst() {
    auto& b = world.projectiles.bullets[index];
    auto value = extended::sine(b.values[0]);
    b.angle = math.store(math.add(
        math.div(math.mul(math.mul(value, math.load(b.values[2])), math.load(b.speed)), math.load(b.values[3])),
        math.load(b.values[1])));
    b.values[0] =
        math.store(math.add(math.div(math.mul(math.constant(0.2), math.load(b.speed)), math.load(b.values[3])),
                            math.load(b.values[0])));
    value = extended::cosine(b.angle);
    b.position.x = math.store(math.add(math.mul(value, math.load(b.speed)), math.load(b.position.x)));
    value = extended::sine(b.angle);
    b.position.y = math.store(math.add(math.mul(value, math.load(b.speed)), math.load(b.position.y)));
    clip(b, -32.0, 416.0, -32.0, 480.0);
}

inline void ChallengeActors::shotTanukiSlumber() {
    auto& b = world.projectiles.bullets[index];
    if (signedWord(b.age) <= 49) {
        ease(b.position.x, b.values[0], fp::bits(15.0));
        ease(b.position.y, b.values[1], fp::bits(15.0));
    } else {
        if (b.age == 50) {
            b.color = {255, 0, 0};
            const auto dx = math.store(math.sub(math.load(world.player.position.x), math.load(b.position.x))),
                       dy = math.store(math.sub(math.load(world.player.position.y), math.load(b.position.y)));
            b.values[3] = math.store(extended::atan2(dy, dx));
            auto value = extended::cosine(b.values[3]);
            b.values[4] = math.store(value);
            value = extended::sine(b.values[3]);
            b.values[5] = math.store(value);
        }
        b.position.x =
            math.store(math.add(math.mul(math.load(b.values[4]), math.load(b.values[2])), math.load(b.position.x)));
        b.position.y =
            math.store(math.add(math.mul(math.load(b.values[5]), math.load(b.values[2])), math.load(b.position.y)));
        ease(b.values[2], fp::bits(6.0), fp::bits(20.0));
        if (static_cast<std::uint32_t>(signedRemainder(b.age, 4)) == b.counters[0]) {
            const auto slot = allocate(BulletKind::Pearl, 0, {{0, 0, 255}}, 2, 1);
            if (slot != -1) {
                auto& child = links[static_cast<std::uint32_t>(slot)];
                child.position.x = b.position.x;
                child.position.y = b.position.y;
                child.behavior = ProjectileBehavior::SlumberBurst;
                child.values[0] = b.values[4];
                child.values[1] = b.values[5];
                child.age = b.age;
            }
        }
    }
    clip(b, -32.0, 416.0, -32.0, 480.0);
}
inline void ChallengeActors::shotSlumberBurst() {
    auto& b = world.projectiles.bullets[index];
    if (signedWord(b.age) >= signedWord(600u - stage.integers[0])) {
        if (b.age == 600u - stage.integers[0]) b.color = {255, 0, 255};
        b.position.x =
            math.store(math.sub(math.load(b.position.x), math.mul(math.load(b.values[0]), math.constant(6.0))));
        b.position.y =
            math.store(math.sub(math.load(b.position.y), math.mul(math.load(b.values[1]), math.constant(6.0))));
        if (ge(math.load(b.values[1]), math.load(0))) {
            if (lt(math.load(b.position.y), math.constant(-16.0))) b.phase = BulletPhase::Free;
        } else if (gt(math.load(b.position.y), math.constant(464.0)))
            b.phase = BulletPhase::Free;
        if (ge(math.load(b.values[0]), math.load(0))) {
            if (lt(math.load(b.position.x), math.constant(-16.0))) b.phase = BulletPhase::Free;
        } else if (gt(math.load(b.position.x), math.constant(400.0)))
            b.phase = BulletPhase::Free;
    } else if (signedWord(b.age) >= 350) {
        if (b.age == 350) b.color = {0, 255, 255};
        b.position.x =
            math.store(math.add(math.mul(math.load(b.values[0]), math.constant(6.0)), math.load(b.position.x)));
        b.position.y =
            math.store(math.add(math.mul(math.load(b.values[1]), math.constant(6.0)), math.load(b.position.y)));
    }
}
inline void ChallengeActors::creationTracks() {
    const auto behavior = world.projectiles.bullets[index].behavior;
    auto& b = world.projectiles.bullets[index];
    auto value = extended::cosine(b.values[0]);
    if (behavior == ProjectileBehavior::CreationSecond)
        value = extended::cosine(
            math.store(math.add(math.mul(value, math.load(b.values[4])), math.constant(angle::halfPi))));
    b.position.x =
        math.store(math.add(math.mul(value, behavior == ProjectileBehavior::CreationThird ? math.constant(200.0)
                                                                                          : math.load(b.values[1])),
                            math.constant(192.0)));
    if (behavior == ProjectileBehavior::CreationThird)
        b.position.y = math.store(math.add(math.constant(50.0), math.load(b.values[1])));
    else {
        if (behavior == ProjectileBehavior::CreationSecond) {
            value = extended::cosine(b.values[0]);
            value = extended::sine(
                math.store(math.add(math.mul(value, math.load(b.values[4])), math.constant(angle::halfPi))));
        } else
            value = extended::sine(b.values[0]);
        b.position.y = math.store(math.add(math.mul(value, math.load(b.values[1])), math.constant(50.0)));
    }
    if (signedWord(b.age) >= 210) {
        auto change = math.mul(math.mul(math.load(b.values[2]),
                                        math.constant(behavior == ProjectileBehavior::CreationFirst    ? 3.1
                                                      : behavior == ProjectileBehavior::CreationSecond ? 2.5
                                                                                                       : 2.85)),
                               math.integer(b.counters[0]));
        b.angle = math.store(behavior == ProjectileBehavior::CreationFirst ? math.sub(math.load(b.angle), change)
                                                                           : math.add(change, math.load(b.angle)));
        change = math.mul(math.integer(b.counters[0]), math.load(b.values[2]));
        b.values[0] =
            math.store(behavior == ProjectileBehavior::CreationFirst ? math.sub(math.load(b.values[0]), change)
                                                                     : math.add(change, math.load(b.values[0])));
        ease(b.values[2],
             behavior == ProjectileBehavior::CreationFirst
                 ? b.values[4]
                 : fp::bits(behavior == ProjectileBehavior::CreationSecond ? 0.013 : 0.022),
             fp::bits(100.0));
        const auto slot =
            allocate(BulletKind::Pearl, 0,
                     behavior == ProjectileBehavior::CreationFirst    ? std::array<std::uint32_t, 3>{{0, 255, 0}}
                     : behavior == ProjectileBehavior::CreationSecond ? std::array<std::uint32_t, 3>{{0, 0, 255}}
                                                                      : std::array<std::uint32_t, 3>{{255, 0, 0}},
                     2, 1);
        if (slot != -1) {
            auto& child = links[static_cast<std::uint32_t>(slot)];
            value = extended::cosine(b.angle);
            child.position.x = math.store(math.add(math.mul(value, math.constant(48.0)), math.load(b.position.x)));
            value = extended::sine(b.angle);
            child.position.y = math.store(math.add(math.mul(value, math.constant(48.0)), math.load(b.position.y)));
            child.behavior = ProjectileBehavior::TimedShard;
            child.counters[0] = signedRemainder(b.age, 21) == 0                 ? 200u
                                : behavior == ProjectileBehavior::CreationFirst ? 60u
                                                                                : 40u;
        }
    }
    if (gt(math.load(b.values[3]), math.load(b.values[1])))
        b.values[1] = math.store(math.add(math.load(b.values[1]), math.constant(2.0)));
}

inline void ChallengeActors::shotFlood() {
    auto& b = world.projectiles.bullets[index];
    if (signedWord(b.age) <= 120) {
        ease(b.position.x, b.values[0], fp::bits(25.0));
        ease(b.position.y, b.values[1], fp::bits(25.0));
        return;
    }
    if (signedWord(b.age) <= 220) {
        if (signedRemainder(b.age, 3) != 0) return;
        auto value = randomReal(6283.0);
        const auto direction = math.store(math.mul(value, math.constant(0.001)));
        value = randomReal(3000.0);
        const auto radius = math.store(math.add(math.mul(value, math.constant(0.01)), math.constant(1.0)));
        value = randomReal(600.0);
        const auto angle =
            math.store(math.add(math.mul(value, math.constant(0.001)), math.constant(-1.8707963267949002)));
        value = randomReal(149.0);
        const auto speed = math.store(math.add(math.mul(value, math.constant(0.001)), math.load(b.values[2])));
        const auto slot = allocate(BulletKind::Rice, 0, {{b.color[0], b.color[1], b.color[2]}}, 0, 1);
        if (slot == -1) return;
        auto& child = links[static_cast<std::uint32_t>(slot)];
        value = extended::cosine(direction);
        child.position.x = math.store(math.add(math.mul(value, math.load(radius)), math.load(b.position.x)));
        value = extended::sine(direction);
        child.position.y = math.store(math.add(math.mul(value, math.load(radius)), math.load(b.position.y)));
        child.behavior = ProjectileBehavior::FloodDrop;
        child.angle = angle;
        value = extended::cosine(angle);
        child.velocity.x = math.store(math.mul(value, math.load(speed)));
        value = extended::sine(angle);
        child.velocity.y = math.store(math.mul(value, math.load(speed)));
        return;
    }
    if (signedWord(b.age) < 250) return;
    if (b.age == 250) {
        const auto dx = math.store(math.sub(math.load(world.player.position.x), math.load(b.position.x))),
                   dy = math.store(math.sub(math.load(world.player.position.y), math.load(b.position.y)));
        const auto angle = math.store(extended::atan2(dy, dx));
        auto value = extended::cosine(angle);
        b.velocity.x = math.store(value);
        value = extended::sine(angle);
        b.velocity.y = math.store(value);
    }
    b.position.x =
        math.store(math.add(math.mul(math.load(b.velocity.x), math.load(b.values[3])), math.load(b.position.x)));
    b.position.y =
        math.store(math.add(math.mul(math.load(b.velocity.y), math.load(b.values[3])), math.load(b.position.y)));
    ease(b.values[3], fp::bits(0.5), fp::bits(50.0));
    clip(b, -32.0, 416.0, -32.0, 480.0);
}
inline void ChallengeActors::shotBirthdayEve() {
    auto& b = world.projectiles.bullets[index];
    if (b.counters[0] == 0) {
        auto value = extended::cosine(b.values[0]);
        b.position.x = math.store(math.add(math.mul(value, math.load(b.values[1])), math.constant(192.0)));
        value = extended::sine(b.values[0]);
        b.position.y = math.store(math.add(math.mul(value, math.load(b.values[1])), math.constant(224.0)));
        if (!gt(math.load(b.values[1]), math.load(0))) return;
        b.values[1] = math.store(math.sub(math.load(b.values[1]), math.load(b.values[4])));
        ease(b.values[4], fp::bits(1.0), fp::bits(100.0));
        if (!ge(math.load(0), math.load(b.values[1]))) return;
        if (b.counters[1] == 0) {
            b.counters[0] = 1;
            b.values[1] = 0;
            return;
        }
        b.counters[0] = 2;
        if (b.counters[1] == 1) {
            const auto dx = math.store(math.sub(math.load(world.player.position.x), math.constant(192.0))),
                       dy = math.store(math.sub(math.load(world.player.position.y), math.constant(224.0)));
            auto target = extended::atan2(dy, dx);
            const auto angle = math.store(
                math.add(target, math.div(math.mul(math.integer(stage.integers[0]), math.constant(angle::pi)),
                                          math.constant(5.0))));
            ++stage.integers[0];
            value = extended::cosine(angle);
            b.velocity.x = math.store(math.mul(value, math.constant(1.5)));
            value = extended::sine(angle);
            b.velocity.y = math.store(math.mul(value, math.constant(1.5)));
            b.color = {255, 255, 0};
        } else {
            const auto dx = math.store(math.sub(math.load(world.player.position.x), math.constant(192.0))),
                       dy = math.store(math.sub(math.load(world.player.position.y), math.constant(224.0)));
            const auto angle = math.store(extended::atan2(dy, dx));
            value = extended::cosine(angle);
            b.velocity.x = math.store(math.mul(value, math.constant(0.4)));
            value = extended::sine(angle);
            b.velocity.y = math.store(math.mul(value, math.constant(0.4)));
            b.color = {0, 0, 255};
        }
        b.position.x = fp::bits(192.0);
        b.position.y = fp::bits(224.0);
        return;
    }
    if (b.counters[0] == 1) {
        auto value = extended::cosine(math.store(math.add(math.load(stage.reals[0]), math.load(b.values[2]))));
        b.position.x = math.store(math.add(math.mul(value, math.load(b.values[1])), math.constant(192.0)));
        value = extended::sine(math.store(math.add(math.load(stage.reals[0]), math.load(b.values[2]))));
        b.position.y = math.store(math.add(math.mul(value, math.load(b.values[1])), math.constant(224.0)));
        b.values[1] = math.store(math.add(math.load(b.values[1]), math.constant(0.044)));
        return;
    }
    move(b, b.velocity.x, b.velocity.y);
    clip(b, -32.0, 416.0, -32.0, 480.0);
}

inline void ChallengeActors::fireRingGroups(std::uint32_t phase) {
    auto& b = world.projectiles.bullets[index];
    const auto rings = [&](unsigned arms, unsigned radial, double angle_step, double shrink, bool spiral) {
        auto value = randomReal(6283.0);
        auto angle = math.store(math.mul(value, math.constant(0.001)));
        for (unsigned i = 0; i < arms; ++i) {
            for (unsigned j = 0; j < radial; ++j) {
                const auto slot = allocate(BulletKind::Oxygen, 0, {{0, 0, 0}});
                if (slot == -1) continue;
                auto& child = links[static_cast<std::uint32_t>(slot)];
                child.values[0] = b.position.x;
                child.values[1] = b.position.y;
                child.values[2] =
                    spiral ? math.store(math.add(math.mul(math.integer(j), math.constant(0.07)), math.load(angle)))
                           : angle;
                child.values[3] = spiral ? fp::bits(400.0)
                                         : math.store(math.add(math.mul(math.integer(j), math.constant(14.0)),
                                                               math.constant(400.0)));
                child.values[4] =
                    spiral ? math.store(math.mul(math.integer(b.counters[1]), math.constant(0.014))) : 0;
                child.values[5] = fp::bits(shrink);
                placeRingChild(child);
            }
            angle = math.store(math.add(math.load(angle), math.constant(angle_step)));
        }
    };
    if (phase == 3) {
        if (signedRemainder(b.age, 80) != 0) return;
        rings(14, 8, 0.4487989505128286, 3.2, false);
        if (signedWord(stage.frame) >= 2800) {
            b.age = 0xffffffb0u;
            b.counters[0] = 4;
            const auto n = randomInteger(1);
            b.counters[1] = n * 2u - 1u;
        }
        return;
    }
    if (signedWord(b.age) < 0) return;
    if (phase == 4) {
        if (signedRemainder(b.age, 112) != 0) return;
        rings(5, 11, 1.2566370614359201, 0.88, true);
        b.counters[1] = 0u - b.counters[1];
        if (signedWord(stage.frame) >= 3800) {
            b.age = 0xffffff88u;
            b.counters[0] = 5;
            const auto n = randomInteger(1);
            b.counters[1] = n * 2u - 1u;
        }
        return;
    }
    if (signedRemainder(b.age, 140) == 0) rings(11, 10, 0.5711986642890546, 1.85, false);
    if (signedRemainder(b.age, 112) != 40) return;
    rings(5, 11, 1.2566370614359201, 0.88, true);
    b.counters[1] = 0u - b.counters[1];
    if (signedWord(stage.frame) >= 4800) {
        b.age = 0xffffff56u;
        b.counters[0] = 6;
    }
}
inline void ChallengeActors::finishRing() {
    auto& b = world.projectiles.bullets[index];
    if (b.age == 0xffffffceu) {
        const auto y = b.position.y, x = b.position.x;
        ringEffect(0, x, y);
        for (auto a : {30.0, 354.0, 192.0})
            ringEffect(0, fp::bits(a), fp::bits(428.0));
    }
    if (signedWord(b.age) < 0 || signedRemainder(b.age, 8) != 0) return;
    auto angle = fp::bits(angle::halfPi);
    for (unsigned i = 0; i < 36; ++i) {
        const auto slot = allocate(BulletKind::Oxygen, 0, {{0, 0, 0}});
        if (slot != -1) {
            auto& child = links[static_cast<std::uint32_t>(slot)];
            child.values[0] = b.position.x;
            child.values[1] = b.position.y;
            child.values[2] = angle;
            child.values[3] = fp::bits(400.0);
            child.values[4] = 0;
            child.values[5] = fp::bits(2.1);
            placeRingChild(child);
        }
        angle = math.store(math.add(math.load(angle), math.constant(0.17453292519943334)));
    }
}
inline void ChallengeActors::shotBlackStar() {
    switch (world.projectiles.bullets[index].counters[0]) {
    case 0: startRing(); break;
    case 1: fireRing(); break;
    case 2: fadeRing(); break;
    case 3:
    case 4:
    case 5: fireRingGroups(world.projectiles.bullets[index].counters[0]); break;
    case 6: finishRing(); break;
    default: break;
    }
}

inline void ChallengeActors::startRing() {
    auto& b = world.projectiles.bullets[index];
    if (signedRemainder(b.age, 40) > 19) return;
    auto angle = b.values[0];
    const auto radius = math.store(
        math.sub(math.constant(40.0), math.mul(math.integer(static_cast<std::uint32_t>(signedRemainder(b.age, 40))),
                                               math.constant(1.3))));
    for (unsigned i = 0; i < 16; ++i) {
        const auto slot = allocate(BulletKind::Pellet, 0, {{240, 240, 240}});
        if (slot != -1) {
            auto& child = links[static_cast<std::uint32_t>(slot)];
            auto value = extended::cosine(angle);
            child.position.x = math.store(math.add(math.mul(value, math.load(radius)), math.load(b.position.x)));
            value = extended::sine(angle);
            child.position.y = math.store(math.add(math.mul(value, math.load(radius)), math.load(b.position.y)));
            child.behavior = ProjectileBehavior::BlackStarRay;
            value = extended::cosine(angle);
            child.velocity.x = math.store(math.mul(value, math.constant(3.4)));
            value = extended::sine(angle);
            child.velocity.y = math.store(math.mul(value, math.constant(3.4)));
            child.speed = fp::bits(1.0);
        }
        angle = math.store(math.add(math.load(angle), math.constant(0.392699081698725)));
    }
    if (signedRemainder(b.age, 40) != 19) return;
    if (randomInteger(1))
        b.values[0] = math.store(math.add(math.load(b.values[0]), math.constant(0.15707963267949002)));
    else {
        const auto positive = randomInteger(1);
        const auto value = randomReal(157.0);
        const auto change = math.mul(value, math.constant(0.001));
        b.values[0] = math.store(positive ? math.add(change, math.load(b.values[0]))
                                          : math.sub(math.load(b.values[0]), change));
    }
    if (signedWord(stage.frame) >= 800) {
        b.age = 0xffffffd8u;
        b.counters[0] = 1;
        b.counters[1] = 0;
    }
}
inline void ChallengeActors::fireRing() {
    auto& b = world.projectiles.bullets[index];
    if (signedWord(b.age) >= 0 && signedRemainder(b.age, 34) == 0) {
        auto value = randomReal(6283.0);
        auto angle = math.store(math.mul(value, math.constant(0.001)));
        const auto radius = fp::bits(24.0);
        for (unsigned i = 0; i < 14; ++i) {
            const auto slot = allocate(BulletKind::Pellet, 0, {{240, 240, 240}});
            if (slot != -1) {
                auto& child = links[static_cast<std::uint32_t>(slot)];
                value = extended::cosine(angle);
                child.position.x =
                    math.store(math.add(math.mul(value, math.load(radius)), math.load(b.position.x)));
                value = extended::sine(angle);
                child.position.y =
                    math.store(math.add(math.mul(value, math.load(radius)), math.load(b.position.y)));
                child.behavior = ProjectileBehavior::BlackStarRay;
                value = extended::cosine(angle);
                child.velocity.x = math.store(math.mul(value, math.constant(0.8)));
                value = extended::sine(angle);
                child.velocity.y = math.store(math.mul(value, math.constant(0.8)));
                child.speed = fp::bits(1.0);
            }
            angle = math.store(math.add(math.load(angle), math.constant(0.4487989505128286)));
        }
    }
    if (signedWord(b.age) < 120) return;
    const auto part = signedRemainder(b.age, 120);
    unsigned group;
    if (part >= 0 && part <= 19)
        group = 0;
    else if (part >= 20 && part <= 39)
        group = 1;
    else if (part >= 60 && part <= 79)
        group = 2;
    else if (part >= 80 && part <= 99)
        group = 3;
    else
        return;
    constexpr unsigned resets[4]{0, 30, 60, 90};
    if (part == static_cast<std::int64_t>(resets[group])) {
        auto value = randomReal(100.0);
        auto change = math.mul(value, math.constant(0.001));
        b.values[0] = math.store(group == 0   ? math.add(change, math.load(0))
                                 : group == 1 ? math.sub(math.constant(-0.2), change)
                                 : group == 2 ? math.sub(math.constant(angle::pi), change)
                                              : math.add(change, math.constant(3.3415926535898004)));
        value = randomReal(100.0);
        b.values[1] = math.store(math.mul(value, math.constant(1e-05)));
    }
    const auto slot = allocate(BulletKind::Pellet, 0, {{240, 240, 240}});
    if (slot != -1) {
        auto& child = links[static_cast<std::uint32_t>(slot)];
        child.values[0] = b.values[0];
        child.values[1] = b.values[1];
        child.values[2] = math.store(math.add(
            math.mul(math.integer(19u - (static_cast<std::uint32_t>(signedRemainder(b.age, 120)) - resets[group])),
                     math.constant(0.0017)),
            math.constant(0.05)));
        child.counters[0] = group < 2 ? 1u : 0xffffffffu;
        auto value = extended::cosine(child.values[0]);
        child.position.x = math.store(math.add(math.mul(value, math.constant(40.0)), math.load(b.position.x)));
        value = extended::sine(child.values[0]);
        child.position.y = math.store(math.add(math.mul(value, math.constant(40.0)), math.load(b.position.y)));
        child.behavior = ProjectileBehavior::BlackStarOrbit;
        child.speed = fp::bits(1.4);
    }
    if (group == 3 && signedRemainder(b.age, 120) == 99 && signedWord(b.age) >= 1100) {
        b.age = 0xffffffffu;
        b.counters[0] = 2;
    }
}
inline void ChallengeActors::fadeRing() {
    auto& b = world.projectiles.bullets[index];
    if (b.age == 60) {
        const auto y = b.position.y, x = b.position.x;
        ringEffect(255, x, y);
    } else if (b.age == 103) {
        const auto y = b.position.y, x = b.position.x;
        ringEffect(127, x, y);
    } else if (b.age == 147) {
        const auto y = b.position.y, x = b.position.x;
        ringEffect(0, x, y);
        for (auto a : {30.0, 354.0, 192.0})
            ringEffect(0, fp::bits(a), fp::bits(428.0));
    }
    if (signedWord(b.age) < 60) return;
    const auto shade = 255u - (b.age * 2u - 120u);
    world.background.pilotTint[0] =
        math.store(math.add(math.load(world.background.pilotTint[0]), math.constant(0.0011811023622047244)));
    world.background.pilotTint[1] =
        math.store(math.add(math.load(world.background.pilotTint[1]), math.constant(0.00039370078740157496)));
    world.background.pilotTint[2] =
        math.store(math.add(math.load(world.background.pilotTint[2]), math.constant(0.00039370078740157496)));
    if (b.age == 187) {
        b.color[0] = 0;
        b.color[1] = 0;
        b.color[2] = 0;
        b.age = 0xffffffffu;
        b.counters[0] = 3;
    } else {
        b.color[0] = shade;
        b.color[1] = shade;
        b.color[2] = shade;
    }
}

inline void ChallengeActors::shotLightAnchor() {
    auto& b = world.projectiles.bullets[index];
    ease(b.position.x, b.values[1], b.values[0]);
    ease(b.position.y, b.values[2], b.values[0]);
    if (b.age == 0) {
        const auto dx = math.store(math.sub(math.load(world.player.position.x), math.load(b.position.x))),
                   dy = math.store(math.sub(math.load(world.player.position.y), math.load(b.position.y)));
        auto target = extended::atan2(dy, dx);
        auto angle = math.store(math.sub(target, math.mul(math.load(b.values[3]), math.constant(3.0))));
        for (unsigned arm = 0; arm < 7; ++arm) {
            for (unsigned j = 0; j < 8; ++j) {
                const auto green = randomInteger(127);
                const auto slot = allocate(BulletKind::Pearl, 0, {{255, green, 0}}, 2, 0);
                if (slot == -1) continue;
                auto& child = links[static_cast<std::uint32_t>(slot)];
                auto value = extended::cosine(angle);
                child.position.x =
                    math.store(math.add(math.mul(value, math.constant(40.0)), math.load(b.position.x)));
                value = extended::sine(angle);
                child.position.y =
                    math.store(math.add(math.mul(value, math.constant(40.0)), math.load(b.position.y)));
                child.behavior = ProjectileBehavior::LightShard;
                value = extended::cosine(angle);
                child.velocity.x = math.store(value);
                value = extended::sine(angle);
                child.velocity.y = math.store(value);
                child.speed = fp::bits(3.0);
                child.values[0] = math.store(math.integer(7u - j));
                child.age = 0u - 2u * j;
            }
            angle = math.store(math.add(math.load(angle), math.load(b.values[3])));
        }
        b.values[3] = math.store(math.sub(math.load(b.values[3]), math.constant(0.002)));
        return;
    }
    if (b.age == 40) {
        b.values[0] = math.store(math.mul(math.load(b.values[0]), math.constant(0.99)));
        b.values[1] = world.player.position.x;
        const auto value = randomReal(600.0);
        b.values[2] = math.store(math.add(math.mul(value, math.constant(0.1)), math.constant(30.0)));
        return;
    }
    if (b.age == b.counters[0]) {
        b.age = 0xffffffffu;
        b.counters[0] = b.counters[0] - 1u;
    }
}
inline void ChallengeActors::shotLifeAndDeath() {
    if (signedWord(stage.frame) < 340 || signedRemainder(stage.frame, 300) != 40) return;
    auto& b = world.projectiles.bullets[index];
    const auto color = randomInteger(4);
    constexpr std::array<std::array<std::uint32_t, 3>, 5> colors{
        {{{255, 0, 0}}, {{0, 0, 255}}, {{0, 255, 0}}, {{0, 255, 255}}, {{255, 127, 0}}}};
    const auto effect_index = spawnColoredEffect(world.effects, world.projectiles.sounds, color, 100,
                                                 EnemyBehavior::RevolvingEmitter, fp::bits(192.0), fp::bits(140.0));
    auto& source = world.effects.slot(static_cast<std::uint32_t>(effect_index));
    auto value = randomReal(6283.0);
    auto angle = math.store(math.mul(value, math.constant(0.001)));
    for (unsigned i = 0; i < 130; ++i) {
        if (i % 10 >= 3) {
            const auto slot = allocate(BulletKind::Round, 1, colors[color], 2, 0);
            if (slot != -1) {
                auto& child = links[static_cast<std::uint32_t>(slot)];
                child.values[0] = b.position.x;
                child.values[1] = b.position.y;
                child.values[2] = angle;
                child.values[3] = fp::bits(50.0);
                child.counters[0] = stage.integers[3];
                value = extended::cosine(child.values[2]);
                child.position.x =
                    math.store(math.add(math.mul(value, math.load(child.values[3])), math.load(child.values[0])));
                value = extended::sine(child.values[2]);
                child.position.y =
                    math.store(math.add(math.mul(math.mul(value, math.load(child.values[3])), math.constant(0.9)),
                                        math.load(child.values[1])));
                child.behavior = ProjectileBehavior::LifeAndDeathShard;
                child.clearProtected = 1;
            }
        } else {
            const auto slot = allocate_enemy(world.enemies);
            if (slot != -1) {
                auto& child = world.enemies.slot(static_cast<std::uint32_t>(slot));
                source.summon.apply(child);
                child.parameters.values[0] = b.position.x;
                child.parameters.values[1] = b.position.y;
                child.parameters.values[2] = angle;
                child.parameters.values[3] = fp::bits(50.0);
                child.parameters.counters[0] = stage.integers[3];
                value = extended::cosine(child.parameters.values[2]);
                child.position.x = math.store(math.add(math.mul(value, math.load(child.parameters.values[3])),
                                                       math.load(child.parameters.values[0])));
                value = extended::sine(child.parameters.values[2]);
                child.position.y = math.store(
                    math.add(math.mul(math.mul(value, math.load(child.parameters.values[3])), math.constant(0.9)),
                             math.load(child.parameters.values[1])));
            }
        }
        angle = math.store(math.add(math.load(angle), math.constant(0.04833219467061231)));
    }
    stage.integers[3] = 0u - stage.integers[3];
}

inline void ChallengeActors::shotDefyingFate() {
    auto& b = world.projectiles.bullets[index];
    move(b, b.velocity.x, b.velocity.y);
    for (std::uint32_t i = 1; i < 80; ++i) {
        auto& e = world.enemies.slot(i);
        if (e.active != 1) continue;
        if (overlaps(b.position.x, b.position.y, e.position.x, e.position.y, fp::bits(32.0), fp::bits(16.0),
                     math.precision)) {
            e.hp = 0;
            e.drops = 0;
            actions.defeatEnemy(i);
        }
    }
    if (gt(math.load(b.position.y), math.constant(448.0)) || lt(math.load(b.position.y), math.load(0)) ||
        gt(math.load(b.position.x), math.constant(384.0)) || lt(math.load(b.position.x), math.load(0))) {
        b.velocity.x = 0;
        b.velocity.y = 0;
    }
}
inline void ChallengeActors::shotDeathBurst() {
    auto& b = world.projectiles.bullets[index];
    auto value = extended::sine(b.values[6]);
    const auto radius = math.store(math.add(math.mul(value, math.constant(30.0)), math.load(b.values[4])));
    value = extended::sine(b.values[3]);
    const auto dx = math.store(math.sub(
        math.add(math.mul(value, math.load(radius)), math.load(world.player.position.x)), math.load(b.position.x)));
    value = extended::cosine(b.values[3]);
    const auto dy = math.store(math.sub(
        math.add(math.mul(value, math.load(radius)), math.load(world.player.position.y)), math.load(b.position.y)));
    const auto angle = math.store(extended::atan2(dy, dx));
    value = extended::sine(b.values[0]);
    const auto first = math.store(math.add(math.mul(value, math.constant(0.23)), math.constant(0.5)));
    value = extended::sine(b.values[1]);
    const auto speed = math.store(
        math.add(math.add(math.mul(value, math.constant(0.18)), math.load(first)), math.load(b.values[8])));
    value = extended::cosine(angle);
    b.position.x = math.store(math.add(math.mul(value, math.load(speed)), math.load(b.position.x)));
    value = extended::sine(angle);
    b.position.y = math.store(math.add(math.mul(value, math.load(speed)), math.load(b.position.y)));
    b.values[0] = math.store(math.add(math.load(b.values[0]), math.load(b.values[2])));
    b.values[1] = math.store(math.add(math.load(b.values[1]), math.constant(0.0081)));
    b.values[3] = math.store(math.add(math.load(b.values[3]), math.load(b.values[5])));
    b.values[6] = math.store(math.add(math.load(b.values[6]), math.load(b.values[7])));
    b.values[8] = math.store(math.mul(math.load(b.values[8]), math.constant(0.98)));
    if (b.age == b.counters[0]) b.phase = BulletPhase::Free;
}
}
