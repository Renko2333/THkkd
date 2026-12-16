#include "simulation/stages/extra/SpaceTime.hpp"
#include "simulation/stages/extra/ExtraBoss.hpp"
#include "simulation/dialogue/Script.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/PreciseMath.hpp"
#include "simulation/projectile/PatternTools.hpp"

namespace kaikeidou::stages {
namespace {
struct Trio {
    std::uint32_t &rightMarker, &leftMarker;
    std::uint32_t &center, &right, &left;
    std::uint32_t& defeated;

    std::uint32_t& marker(unsigned side) const { return side ? leftMarker : rightMarker; }
    auto members() const { return std::array{center, right, left}; }
};
Trio trio(StageState& stage) {
    auto& ids = stage.integers;
    return {ids[0], ids[1], ids[2], ids[3], ids[4], ids[5]};
}

struct Actor {
    std::uint32_t &pilot, &blocked, &direction;
    std::uint64_t &phaseX, &phaseY, &rateX, &rateY;
};
Actor actor(Enemy& enemy) {
    auto& state = enemy.parameters;
    return {state.counters[0], state.counters[1], state.counters[2], state.values[0],
            state.values[1],   state.values[2],   state.values[3]};
}
struct Marker {
    std::uint32_t &pilot, &following;
    std::uint64_t &targetX, &targetY;
};
Marker marker(Projectile& shot) {
    return {shot.counters[0], shot.counters[1], shot.values[0], shot.values[1]};
}
struct Fragment {
    std::uint32_t &ticks, &delay, &direction;
    std::uint64_t &divisor, &targetX, &targetY;
};
Fragment fragment(Projectile& shot) {
    return {shot.counters[0], shot.counters[1], shot.counters[2], shot.values[4], shot.values[5], shot.values[6]};
}
struct Link {
    std::uint64_t &angle, &speed, &turn;
};
Link link(Projectile& shot) {
    return {shot.values[0], shot.values[1], shot.values[2]};
}
}

namespace extra::spaceTime {
void spawnTrio(BattleActions& actions) {
    auto& world = actions.world;
    auto& pool = world.enemies;
    const auto pilot = world.stage.loadout.character;
    const auto slots = trio(world.stage);
    const auto spawn = [&](std::uint32_t id, dialogue::Entrance pose) {
        const auto slot = actions.spawnBoss(BossId::Kanpukugu);
        auto& enemy = pool.slot(slot);
        enemy.position = {fp::bits(pose.x), fp::bits(pose.y)};
        enemy.approach({fp::bits(pose.targetX), fp::bits(pose.targetY)});
        actor(enemy).pilot = id;
        return slot;
    };
    slots.right = spawn((pilot + 1) % 3, {232, -30, 272, 50});
    slots.left = spawn((pilot + 2) % 3, {152, -30, 112, 50});
    slots.center = spawn(pilot, dialogue::entrance(dialogue::Event::ExtraTrio));
    for (auto slot : slots.members()) {
        auto& enemy = pool.slot(slot);
        enemy.maxHp = 9999999;
        enemy.hp = 9999999;
    }
}

void spawnMarkers(BattleWorld& world) {
    const auto slots = trio(world.stage);
    const auto pilot = world.stage.loadout.character;
    for (unsigned side = 0; side < 2; ++side) {
        const auto slot =
            allocate_projectile(world.projectiles, {BulletKind::PlayerImage, 1, {{0, 0, 0}}, 0, 255, 0});
        if (slot == -1) continue;
        auto& shot = world.projectiles.bullets[slot];
        auto image = marker(shot);
        image.pilot = (pilot + side + 1) % 3;
        image.following = 0;
        shot.position = {fp::bits(side ? 152.0 : 232.0), fp::bits(478.0)};
        image.targetX = fp::bits(side ? 112.0 : 272.0);
        image.targetY = fp::bits(224.0);
        shot.behavior = ProjectileBehavior::DialogueMarker;
        shot.clearProtected = 1;
        shot.contactDisabled = 1;
        slots.marker(side) = static_cast<std::uint32_t>(slot);
    }
}

void dropRewards(BattleActions& actions) {
    auto& world = actions.world;
    const auto slots = trio(world.stage);
    const auto drop = [&](unsigned index, ItemKind small, ItemKind large) {
        const auto& source = world.projectiles.linkPosition(index);
        actions.dropRings({fp::stored(source.x), fp::stored(source.y)}, 2, small, large);
    };
    drop(slots.rightMarker, ItemKind::Power, ItemKind::FullPower);
    drop(slots.leftMarker, ItemKind::Hydrogen, ItemKind::LargeOxygen);
}

void fire(BattleWorld& world, Enemy& enemy) {
    auto& projectiles = world.projectiles;
    const auto& clock = world.boss.clock;
    auto& random = world.random;
    const PreciseMath math{battleBits};
    auto boss = actor(enemy);

    if (boss.blocked || signedRemainder(enemy.age, 120) != 0) return;
    auto angle = math.store(math.mul(random.real_number(fp::bits(6283.0), battlePrecision), math.constant(0.001)));
    const bool early = signedWord(clock.secondsRemaining) >= 30;
    for (unsigned j = 0; j < (early ? 42u : 72u); ++j) {
        const auto slot = allocate_projectile(
            projectiles, early ? ProjectileAllocation{BulletKind::Round, 2, {{255, 0, 0}}, 2, 255, 0}
                               : ProjectileAllocation{BulletKind::InvertedRound, 2, {{0, 0, 0}}, 0, 255, 0});
        if (slot != -1) {
            auto& shot = projectiles.bullets[static_cast<std::uint32_t>(slot)];
            shot.position = enemy.position;
            auto trail = link(shot);
            trail.angle = angle;
            trail.speed = fp::bits(early ? 2.1 : 3.5);
            trail.turn = math.store(math.mul(math.integer(boss.direction), math.constant(0.024)));
            shot.behavior = ProjectileBehavior::SpaceTimeLink;
            if (early && boss.pilot == 1)
                shot.color = {0, 0, 255};
            else if (early && boss.pilot == 2)
                shot.color = {0, 255, 0};
        }
        angle = math.store(
            math.add(math.load(angle), math.constant(early ? 0.14959965017094287 : 0.08726646259971667)));
    }
    boss.direction = 0u - boss.direction;
}

void defeat(BattleActions& actions, Enemy& enemy) {
    auto& world = actions.world;
    const auto slots = trio(world.stage);
    auto& projectiles = world.projectiles;
    auto& random = world.random;
    const auto& player = world.player;
    constexpr auto precision = battlePrecision;

    if (++slots.defeated == 3) {
        const auto actors = slots.members();
        for (auto slot : actors)
            world.enemies.slot(slot).behavior = EnemyBehavior::Idle;
        for (auto slot : actors)
            world.enemies.slot(slot).contactDisabled = 1;
        for (auto slot : actors)
            world.enemies.slot(slot).pose = BossPose::Idle;
        actions.endAttack(AttackEnd::Defeated);
    } else {
        const auto slot = allocate_projectile(projectiles, {BulletKind::LargeOrb, 1, {{0, 0, 0}}, 0, 255, 0});
        if (slot != -1) {
            auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
            bullet.position = enemy.position;
            auto path = fragment(bullet);
            bullet.behavior = ProjectileBehavior::SpaceTimeFragment;
            const auto orbit = actor(enemy);
            bullet.values[0] = orbit.phaseX;
            bullet.values[1] = orbit.phaseY;
            bullet.values[2] = orbit.rateX;
            bullet.values[3] = orbit.rateY;
            path.divisor = fp::bits(100.0);
            path.targetX = player.position.x;
            path.targetY = player.position.y;
            path.ticks = 0;
            path.delay = 180;
            path.direction = random.integer_bits(1, precision, true) * 2u - 1u;
            bullet.clearProtected = 1;
        }
        set_effect_screen_shake(actions.world.shake, 10, 8);
        actions.effect(EffectKind::BossBurst, packedColor(0, 0, 0), enemy.position.x, enemy.position.y);
        enemy.active = 0;
    }
}

void moveLink(Projectile& shot) {
    const PreciseMath math{battleBits};
    auto trail = link(shot);
    auto value = trig::cosine(trail.angle);
    shot.position.x = math.store(math.add(math.mul(value, math.load(trail.speed)), math.load(shot.position.x)));
    value = trig::sine(trail.angle);
    shot.position.y = math.store(math.add(math.mul(value, math.load(trail.speed)), math.load(shot.position.y)));
    const auto age = signedWord(shot.age);
    if (age >= 30 && age <= 59) {
        trail.angle = math.store(math.add(math.load(trail.angle), math.load(trail.turn)));
        trail.speed = math.store(math.mul(math.load(trail.speed), math.constant(0.98)));
    }
    if (compare(math.constant(464.0), math.load(shot.position.y)) < 0 ||
        compare(math.constant(-16.0), math.load(shot.position.y)) > 0 ||
        compare(math.constant(400.0), math.load(shot.position.x)) < 0 ||
        compare(math.constant(-16.0), math.load(shot.position.x)) > 0)
        shot.phase = BulletPhase::Free;
}

void moveMarker(BattleActions& actions, Projectile& shot) {
    auto image = marker(shot);
    const auto& player = actions.world.player;
    const PreciseMath math{battleBits};
    if (image.following == 0) {
        shot.position.x = easeToward(shot.position.x, image.targetX, fp::bits(20.0), math.precision);
        shot.position.y = easeToward(shot.position.y, image.targetY, fp::bits(20.0), math.precision);
        return;
    }
    if (static_cast<std::uint32_t>(signedRemainder(shot.age, 300)) == image.pilot * 100u + 90u) {
        image.targetX = player.position.x;
        image.targetY = player.position.y;
    }
    shot.position.x = easeToward(shot.position.x, image.targetX, fp::bits(80.0), math.precision);
    shot.position.y = easeToward(shot.position.y, image.targetY, fp::bits(80.0), math.precision);
    const auto y = colorInteger(math.load(shot.position.y), true) + 16u;
    const auto x = colorInteger(math.load(shot.position.x), true) + 32u;
    actions.output.drawCircle(x, y, 50, 0xeeeeee, 0);
    for (auto& other : actions.world.projectiles.bullets) {
        if (!other.flying() || other.kind != BulletKind::Round) continue;
        const auto dx = math.store(math.sub(math.load(other.position.x), math.load(shot.position.x)));
        const auto dy = math.store(math.sub(math.load(other.position.y), math.load(shot.position.y)));
        const auto square =
            math.store(math.add(math.mul(math.load(dx), math.load(dx)), math.mul(math.load(dy), math.load(dy))));
        const auto distance = finite_square_root(square, math.precision);
        if (compare(distance, math.constant(50.0)) <= 0) {
            other.kind = BulletKind::Bead;
            other.blend = 0;
        }
    }
}

void moveFragment(BattleWorld& world, Projectile& shot) {
    auto& projectiles = world.projectiles;
    const auto& player = world.player;
    auto& random = world.random;
    const PreciseMath math{battleBits};
    auto path = fragment(shot);
    const auto prior = path.ticks, limit = path.delay;
    path.ticks = prior + 1u;
    if (prior == limit) {
        path.ticks = 0;
        const auto next = random.integer_bits(60, battlePrecision, true);
        path.delay = next + 180u;
        path.divisor = fp::bits(100.0);
        const auto angle =
            math.store(math.mul(random.real_number(fp::bits(6283.0), battlePrecision), math.constant(0.001)));
        const auto radius =
            math.store(math.mul(random.real_number(fp::bits(500.0), battlePrecision), math.constant(0.1)));
        auto value = trig::cosine(angle);
        path.targetX = math.store(math.add(math.mul(value, math.load(radius)), math.load(player.position.x)));
        value = trig::sine(angle);
        path.targetY = math.store(math.add(math.mul(value, math.load(radius)), math.load(player.position.y)));
    }
    shot.position.x = easeToward(shot.position.x, path.targetX, path.divisor, math.precision);
    shot.position.y = easeToward(shot.position.y, path.targetY, path.divisor, math.precision);
    path.divisor = easeToward(path.divisor, fp::bits(40.0), fp::bits(200.0), math.precision);
    if (signedRemainder(shot.age, 180) != 0) return;
    auto angle = math.store(math.mul(random.real_number(fp::bits(6283.0), battlePrecision), math.constant(0.001)));
    for (unsigned i = 0; i < 16; ++i) {
        const auto slot = allocate_projectile(projectiles, {BulletKind::InsetPellet, 3, {{0, 0, 0}}, 0, 255, 0});
        if (slot != -1) {
            auto& child = projectiles.bullets[static_cast<std::uint32_t>(slot)];
            child.position = shot.position;
            auto trail = link(child);
            trail.angle = angle;
            trail.speed = fp::bits(1.3);
            trail.turn = math.store(math.mul(math.integer(path.direction), math.constant(0.024)));
            child.behavior = ProjectileBehavior::SpaceTimeLink;
        }
        angle = math.store(math.add(math.load(angle), math.constant(0.392699081698725)));
        path.direction = 0u - path.direction;
    }
}
}

void ExtraBoss::spaceTime() {
    applyBombImmunity();
    const auto slots = trio(stage);
    if (stage.frame == 1) {
        actions.beginBossEffect();
        world.boss.animation.entryTimer = 1;
    } else if (stage.frame == 30) {
        auto right = world.enemies.slot(slots.right).motion();
        auto left = world.enemies.slot(slots.left).motion();
        auto center = world.enemies.slot(slots.center).motion();
        right.targetX = math.store(math.add(math.load(right.targetX), math.constant(30.0)));
        left.targetX = math.store(math.sub(math.load(left.targetX), math.constant(30.0)));
        center.targetY = math.store(math.add(math.load(center.targetY), math.constant(40.0)));
        right.targetY = math.store(math.add(math.load(right.targetY), math.constant(50.0)));
        left.targetY = math.store(math.add(math.load(left.targetY), math.constant(50.0)));
    } else if (stage.frame == 100) {
        slots.defeated = 0;
        actions.beginAttack(150, stage.bossHpMultiplier * 16000u, spells::SpaceTime);
        for (auto slot : {slots.right, slots.left}) {
            auto& member = world.enemies.slot(slot);
            member.maxHp = 13000;
            member.hp = 13000;
        }
    } else if (stage.frame == 160) {
        const auto actors = slots.members();
        for (unsigned i = 0; i < actors.size(); ++i) {
            auto& member = world.enemies.slot(actors[i]);
            auto motion = actor(member);
            member.behavior = EnemyBehavior::SpaceTime;
            motion.blocked = 0;
            motion.direction = 1;
            motion.phaseX = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
            motion.phaseY = math.store(math.mul(randomReal(6283.0), math.constant(0.001)));
            const auto factor = math.integer(i + 2u);
            motion.rateX = math.store(math.add(
                math.add(math.mul(factor, math.constant(0.0065)), math.constant(0.021)), math.constant(angle::pi)));
            motion.rateY = math.store(math.add(
                math.add(math.mul(factor, math.constant(0.0042)), math.constant(0.021)), math.constant(angle::pi)));
            member.age = i == 0 ? 0u : 60u;
        }
        marker(links[slots.rightMarker]).following = 1;
        marker(links[slots.leftMarker]).following = 1;
    }
}

void ExtraBoss::collapse() {
    if (stage.frame == 1) {
        for (auto slot : trio(stage).members())
            world.enemies.slot(slot).behavior = EnemyBehavior::Idle;
        projectiles.clearBullets(BulletClear::All);
    } else if (stage.frame == 32) {
        world.boss.actor.active = 0;
        world.boss.animation.entryState = 0;
        set_effect_screen_shake(world.shake, 10, 8);
        for (auto& member : world.enemies.enemies) {
            if (member.active != 1) continue;
            actions.effect(EffectKind::BossBurst, packedColor(0, 0, 0), member.position.x, member.position.y);
            member.active = 0;
        }
        projectiles.clearBullets(BulletClear::All);
    } else if (stage.frame == 33)
        projectiles.clearBullets(BulletClear::All);
    else if (stage.frame == 196) {
        stage.advancePhase();
    }
}

}
