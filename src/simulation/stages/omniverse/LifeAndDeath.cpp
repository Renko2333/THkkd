#include "simulation/stages/omniverse/LifeAndDeath.hpp"
#include "simulation/stages/omniverse/Challenges.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/math/Trigonometry.hpp"

namespace kaikeidou::stages {
namespace {
constexpr extended::ExtendedMath math{battleBits};

struct Cycle {
    std::uint32_t &boss, &defeats, &respawnTicks, &direction;
};
constexpr unsigned bossIndex = 0;
Cycle cycle(StageState& stage) {
    auto& counts = stage.integers;
    return {counts[bossIndex], counts[1], counts[2], counts[3]};
}

struct Volley {
    std::uint32_t &interval, &ticks;
};
Volley volley(Enemy& enemy) {
    auto& counters = enemy.parameters.counters;
    return {counters[0], counters[1]};
}

struct Orbit {
    std::uint64_t &centerX, &centerY, &angle, &radius;
    std::uint32_t& direction;

    void place(Position& position) const {
        const auto cosine = extended::cosine(angle);
        position.x = math.store(math.add(math.mul(cosine, math.load(radius)), math.load(centerX)));
        const auto sine = extended::sine(angle);
        position.y = math.store(
            math.add(math.mul(math.mul(sine, math.load(radius)), math.constant(0.9)), math.load(centerY)));
    }

    void start(Position& position, Position center, std::uint64_t rotation, unsigned turn) const {
        centerX = center.x;
        centerY = center.y;
        angle = rotation;
        radius = fp::bits(50.0);
        direction = turn;
        place(position);
    }

    bool advance(Position& position) const {
        place(position);
        angle = math.store(math.add(math.mul(math.integer(direction), math.constant(0.004)), math.load(angle)));
        radius = math.store(math.add(math.load(radius), math.constant(0.7)));
        return extended::le(math.constant(420.0), math.load(radius));
    }
};
template <class State> Orbit orbit(State& state) {
    auto& data = state.values;
    return {data[0], data[1], data[2], data[3], state.counters[0]};
}

struct Burst {
    std::uint32_t& expires;
    std::uint64_t &phase, &secondary, &frequency, &angle, &radius, &turn, &wobble, &wobbleRate, &boost;
};
Burst burst(Projectile& shot) {
    auto& values = shot.values;
    return {shot.counters[0], values[0], values[1], values[2], values[3],
            values[4],        values[5], values[6], values[7], values[8]};
}
}

void Challenges::lifeAndDeath() {
    auto state = cycle(stage);
    if (stage.frame == 0) {
        actions.beginAttack(60, 0, spells::LifeAndDeath);
        world.boss.attack.ringPhase = 0;
        state.defeats = 0;
        state.respawnTicks = 41;
        state.direction = 1;
    } else if (stage.frame == 100)
        effectAt(EffectKind::Charge, {{255, 255, 255}}, fp::bits(192.0), fp::bits(140.0));
    else if (stage.frame == 140) {
        effectAt(EffectKind::Flash, {{255, 255, 255}}, fp::bits(192.0), fp::bits(140.0));
        const auto slot = allocate(BulletKind::HeavyOrb, 0, {{255, 255, 255}}, 0, 1);
        if (slot != -1) {
            auto& b = links[static_cast<std::uint32_t>(slot)];
            b.position.x = fp::bits(192.0);
            b.position.y = fp::bits(140.0);
            b.behavior = ProjectileBehavior::LifeAndDeath;
            b.clearProtected = 1;
            b.angle = fp::bits(1.0);
        }
    } else if (stage.frame == 300)
        effectAt(EffectKind::Charge, {{255, 255, 255}}, fp::bits(192.0), fp::bits(140.0));
    if (signedFrame() < 200 || signedWord(state.respawnTicks) < 1) return;
    --state.respawnTicks;
    if (state.respawnTicks == 40)
        effectAt(EffectKind::Charge, {{0, 0, 0}}, fp::bits(192.0), fp::bits(140.0));
    else if (state.respawnTicks == 0) {
        effectAt(EffectKind::Flash, {{0, 0, 0}}, fp::bits(192.0), fp::bits(140.0));
        const auto slot = actions.spawnBoss(BossId::Kanpukugu);
        auto& e = world.enemies.slot(slot);
        e.behavior = EnemyBehavior::LifeAndDeath;
        e.position.x = fp::bits(192.0);
        e.position.y = fp::bits(140.0);
        e.maxHp = 50;
        e.hp = 50;
        auto shot = volley(e);
        shot.interval = 38;
        shot.ticks = 0;
        state.boss = slot;
        world.boss.attack.kind = AttackKind::Spell;
        world.boss.attack.enemyIndex = 0;
    }
}

namespace omniverse::lifeAndDeath {
const Position& dropPosition(const BattleWorld& world) {
    return world.enemies.slot(world.stage.integers[bossIndex]).position;
}

void fire(BattleWorld& world, Enemy& enemy) {
    const auto approach = [](std::uint64_t& value, std::uint64_t target) {
        value = math.store(math.add(math.div(math.sub(math.load(target), math.load(value)), math.constant(80.0)),
                                    math.load(value)));
    };
    approach(enemy.position.x, world.player.position.x);
    approach(enemy.position.y, fp::bits(70.0));
    auto shot = volley(enemy);
    if (shot.ticks++ != shot.interval) return;
    emit_projectiles(world.projectiles,
                     {{BulletKind::Orb, 2, {{0, 0, 0}}, 0, 255, 1},
                      enemy.position.x,
                      enemy.position.y,
                      7,
                      fp::bits(0.8975979010256572),
                      fp::bits(3.0),
                      0,
                      0,
                      LaunchPattern::Straight},
                     world.player, world.stage, world.random, battlePrecision);
    shot.ticks = 0;
    if (signedWord(shot.interval) > 2) --shot.interval;
}

void moveEmitter(Enemy& enemy) {
    if (orbit(enemy.parameters).advance(enemy.position) ||
        extended::lt(math.load(enemy.position.y), math.constant(-150.0)))
        enemy.active = 0;
}

void moveShard(Projectile& shot) {
    if (orbit(shot).advance(shot.position)) shot.phase = BulletPhase::Free;
}

void emitRing(BattleWorld& world, const Projectile& center) {
    auto& stage = world.stage;
    if (signedWord(stage.frame) < 340 || signedRemainder(stage.frame, 300) != 40) return;
    auto state = cycle(stage);
    const auto color = world.random.integer_bits(4, battlePrecision, true);
    constexpr std::array<std::uint32_t, 3> colors[]{
        {255, 0, 0}, {0, 0, 255}, {0, 255, 0}, {0, 255, 255}, {255, 127, 0}};
    const auto slot = spawnColoredEffect(world.effects, world.projectiles.sounds, color, 100,
                                         EnemyBehavior::RevolvingEmitter, fp::bits(192.0), fp::bits(140.0));
    auto& source = world.effects.slot(slot);
    const auto value = world.random.real_number(fp::bits(6283.0), battlePrecision);
    auto angle = math.store(math.mul(value, math.constant(0.001)));
    for (unsigned i = 0; i < 130; ++i) {
        if (i % 10 >= 3) {
            const auto index =
                allocate_projectile(world.projectiles, {BulletKind::Round, 1, colors[color], 2, 255, 0});
            if (index != -1) {
                auto& shot = world.projectiles.bullets[index];
                orbit(shot).start(shot.position, center.position, angle, state.direction);
                shot.behavior = ProjectileBehavior::LifeAndDeathShard;
                shot.clearProtected = 1;
            }
        } else if (auto* child = world.enemies.spawn()) {
            source.summon.apply(*child);
            orbit(child->parameters).start(child->position, center.position, angle, state.direction);
        }
        angle = math.store(math.add(math.load(angle), math.constant(0.04833219467061231)));
    }
    state.direction = 0u - state.direction;
}

void defeat(BattleActions& actions, Enemy& enemy) {
    using namespace binary_float;
    auto state = cycle(actions.world.stage);
    auto& projectiles = actions.world.projectiles;
    auto& random = actions.world.random;
    constexpr auto precision = battlePrecision;
    constexpr auto working = battleBits;

    for (unsigned iteration = 0; iteration < 10; ++iteration) {
        const auto angle = to_binary64(
            multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
        Number radius;
        if (!random.integer_bits(1, precision, true))
            radius = add(multiply(random.real_number(fp::bits(300.0), precision), binary64(fp::bits(0.1)), working),
                         integer(20), working);
        else
            radius = multiply(random.real_number(fp::bits(500.0), precision), binary64(fp::bits(0.1)), working);
        const auto distance = binary64(to_binary64(radius));
        const auto slot = allocate_projectile(
            projectiles,
            {iteration < 5 ? BulletKind::DarkPellet : BulletKind::DarkBead, 3, {{255, 255, 255}}, 0, 255, 0});
        if (slot == -1) continue;
        auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
        auto path = burst(bullet);
        bullet.position.x =
            to_binary64(add(multiply(trig::cosine(angle), distance, working), binary64(enemy.position.x), working));
        bullet.position.y =
            to_binary64(add(multiply(trig::sine(angle), distance, working), binary64(enemy.position.y), working));
        path.phase = to_binary64(
            multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
        path.secondary = to_binary64(
            multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
        path.frequency = to_binary64(
            add(multiply(random.real_number(fp::bits(100.0), precision), binary64(fp::bits(1e-05)), working),
                binary64(fp::bits(0.009)), working));
        path.angle = to_binary64(
            multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
        path.radius =
            to_binary64(add(multiply(integer(state.defeats), integer(60), working), integer(30), working));
        Number turn;
        if (!random.integer_bits(1, precision, true)) {
            auto amount =
                multiply(random.real_number(fp::bits(200.0), precision), binary64(fp::bits(0.0001)), working);
            amount.negative = !amount.negative;
            turn = add(binary64(fp::bits(-0.01)), amount, working);
        } else
            turn =
                add(multiply(random.real_number(fp::bits(200.0), precision), binary64(fp::bits(0.0001)), working),
                    binary64(fp::bits(0.01)), working);
        path.turn = to_binary64(turn);
        path.wobble = to_binary64(
            multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
        path.wobbleRate = to_binary64(
            add(multiply(random.real_number(fp::bits(300.0), precision), binary64(fp::bits(0.0001)), working),
                binary64(fp::bits(0.01)), working));
        path.boost = fp::bits(4.0);
        path.expires = 0xffffffffu;
        bullet.behavior = ProjectileBehavior::DeathBurst;
        bullet.clearProtected = 1;
    }
    ++state.defeats;
    state.respawnTicks = 90;
    set_effect_screen_shake(actions.world.shake, 10, 8);
    actions.effect(EffectKind::BossBurst, packedColor(0, 0, 0), enemy.position.x, enemy.position.y);
    enemy.active = 0;
}

void moveBurst(BattleWorld& world, Projectile& shot) {
    auto path = burst(shot);
    auto value = extended::sine(path.wobble);
    const auto radius = math.store(math.add(math.mul(value, math.constant(30.0)), math.load(path.radius)));
    value = extended::sine(path.angle);
    const auto dx =
        math.store(math.sub(math.add(math.mul(value, math.load(radius)), math.load(world.player.position.x)),
                            math.load(shot.position.x)));
    value = extended::cosine(path.angle);
    const auto dy =
        math.store(math.sub(math.add(math.mul(value, math.load(radius)), math.load(world.player.position.y)),
                            math.load(shot.position.y)));
    const auto angle = math.store(extended::atan2(dy, dx));
    value = extended::sine(path.phase);
    const auto first = math.store(math.add(math.mul(value, math.constant(0.23)), math.constant(0.5)));
    value = extended::sine(path.secondary);
    const auto speed = math.store(
        math.add(math.add(math.mul(value, math.constant(0.18)), math.load(first)), math.load(path.boost)));
    value = extended::cosine(angle);
    shot.position.x = math.store(math.add(math.mul(value, math.load(speed)), math.load(shot.position.x)));
    value = extended::sine(angle);
    shot.position.y = math.store(math.add(math.mul(value, math.load(speed)), math.load(shot.position.y)));
    path.phase = math.store(math.add(math.load(path.phase), math.load(path.frequency)));
    path.secondary = math.store(math.add(math.load(path.secondary), math.constant(0.0081)));
    path.angle = math.store(math.add(math.load(path.angle), math.load(path.turn)));
    path.wobble = math.store(math.add(math.load(path.wobble), math.load(path.wobbleRate)));
    path.boost = math.store(math.mul(math.load(path.boost), math.constant(0.98)));
    if (shot.age == path.expires) shot.phase = BulletPhase::Free;
}
}
}
