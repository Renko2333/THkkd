#include "simulation/stages/stage6/MarineBenefit.hpp"
#include "simulation/stages/BossScript.hpp"
#include "simulation/math/Angles.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/math/FiniteSqrt.hpp"
#include "simulation/effects/ColoredEffect.hpp"
#include "simulation/projectile/BubbleContact.hpp"

namespace kaikeidou::stages::stage6::marineBenefit {
namespace {
struct Pattern {
    std::uint32_t &wave, &transitionTicks, &beads, &pellets, &rounds, &orbs;
    std::uint64_t &speed, &rankRadius;
    unsigned count(unsigned lane) const {
        return lane < 3 ? beads : lane == 3 ? pellets : lane == 4 ? rounds : orbs;
    }
};
Pattern parameters(StageState& stage) {
    auto& counts = stage.integers;
    return {counts[0], counts[1], counts[2], counts[3], counts[4], counts[5], stage.reals[0], stage.reals[1]};
}

struct Orbit {
    std::uint64_t &angle, &radius;
    std::uint32_t& period;
};
Orbit pathOf(Enemy& enemy) {
    auto& path = enemy.parameters;
    return {path.values[0], path.values[1], path.counters[0]};
}

struct Lane {
    EnemyBehavior direction;
    double y, radius;
    unsigned period;
    std::array<unsigned, 5> hp;
};
constexpr Lane lanes[] = {{EnemyBehavior::MarineBenefitForward, 120.0, 40.0, 336, {160, 120, 80, 20, 40}},
                          {EnemyBehavior::MarineBenefitReverse, 100.0, 60.0, 336, {160, 120, 80, 20, 40}},
                          {EnemyBehavior::MarineBenefitForward, 80.0, 80.0, 336, {160, 120, 80, 20, 40}},
                          {EnemyBehavior::MarineBenefitReverse, 60.0, 100.0, 420, {0, 320, 160, 40, 100}},
                          {EnemyBehavior::MarineBenefitForward, 40.0, 120.0, 462, {0, 0, 320, 60, 200}},
                          {EnemyBehavior::MarineBenefitReverse, 20.0, 140.0, 504, {0, 0, 0, 330, 500}}};

class Attack final : public BossScript {
    Enemy* summon(unsigned color, unsigned hp, EnemyBehavior behavior, double x, double y) {
        const auto effect =
            spawnColoredEffect(world.effects, projectiles.sounds, color, hp, behavior, fp::bits(x), fp::bits(y));
        auto* child = world.enemies.spawn();
        if (child) {
            auto& source = world.effects.slot(effect);
            child->kind = static_cast<EnemyKind>(summonedColor(source.summon.kind));
            child->maxHp = source.summon.hp;
            child->hp = child->maxHp;
            child->behavior = source.summon.behavior;
            child->position = source.position;
        }
        return child;
    }

    void spawnEdge() {
        if (signedWord(stage.difficulty) < 1) return;
        const auto tick = signedRemainder(stage.frame, 50);
        if (tick != 0 && tick != 25) return;
        const auto dx = math.store(math.sub(math.load(enemy().position.x), math.load(world.player.position.x)));
        const auto dy = math.store(math.sub(math.load(enemy().position.y), math.load(world.player.position.y)));
        const auto squared =
            math.store(math.add(math.mul(math.load(dx), math.load(dx)), math.mul(math.load(dy), math.load(dy))));
        if (greater(finite_square_root(squared, battleBits), math.constant(70.0))) return;
        if (auto* child = summon(5, 1, EnemyBehavior::MarineBenefitEdge, tick == 0 ? 40.0 : 344.0, 20.0))
            child->parameters.values[0] = fp::bits(2.0);
    }

    void spawnLane(unsigned index, unsigned wave) {
        const auto& lane = lanes[index];
        const auto hp = lane.hp[wave];
        if (!hp) return;
        if (auto* child = summon(index, hp, lane.direction, 192.0, lane.y)) {
            auto path = pathOf(*child);
            path.angle = fp::bits(-angle::halfPi);
            path.radius = fp::bits(lane.radius);
            path.period = lane.period;
        }
    }

    void rings(unsigned wave) {
        const auto cycle = signedRemainder(stage.frame, 42);
        if (cycle == 0 || cycle == 14 || cycle == 28) {
            const auto lane = static_cast<unsigned>(cycle) / 14;
            spawnLane(lane, wave);
            spawnLane(lane + 3, wave);
        }
    }

    void finalVolley() {
        const auto cycle = signedRemainder(stage.frame, 360);
        if (cycle != 0 && cycle != 120 && cycle != 240) return;
        constexpr Color colors[]{{0, 0, 255}, {0, 255, 0}, {255, 0, 0}};
        const auto position = enemy().position;
        emit({{BulletKind::Oval, 0, colors[cycle / 120], 0, 255, 1},
              position.x,
              position.y,
              9,
              fp::bits(0.08),
              fp::bits(5.0),
              0,
              0,
              LaunchPattern::Straight});
    }

    void transition(Pattern pattern, Color color) {
        auto& all = world.enemies.enemies;
        for (unsigned i = 0; i < all.size(); ++i) {
            auto& child = all[i];
            if (child.active != 1 || child.isBoss()) continue;
            child.hp = 0;
            child.drops = 0;
            actions.defeatEnemy(i);
        }
        pattern.transitionTicks = 40;
        flash(color);
    }

public:
    using BossScript::BossScript;

    void prepare() {
        (void)world.random.real_number(0, battlePrecision);
        auto& circle = projectiles.bubbles[0];
        if (stage.frame == 0)
            world.boss.clock.guard = BossGuard::IgnoreHits;
        else if (stage.frame == 60) {
            enemy().approachDamped({fp::bits(192.0), fp::bits(160.0)}, fp::bits(210.0));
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

    void step() {
        auto pattern = parameters(stage);
        auto& circle = projectiles.bubbles[0];
        const auto shrink = [&](double amount) {
            circle.targetRadius = math.store(math.sub(math.load(circle.targetRadius), math.constant(amount)));
            if (greater({}, math.load(circle.targetRadius))) circle.targetRadius = 0;
        };
        if (world.player.bombTicks == 0)
            circle.targetRadius = math.store(math.sub(math.load(circle.targetRadius), math.constant(0.02)));
        pattern.rankRadius = rankedBits({{fp::bits(70.0), fp::bits(55.0), fp::bits(40.0), fp::bits(30.0), 0, 0}});
        if (greater({}, math.load(circle.targetRadius))) circle.targetRadius = 0;
        if (stage.frame == 1) {
            actions.beginAttack(180, 26000, spells::MarineBenefit(stage.difficulty));
            auto path = enemy().motion();
            path.target({fp::bits(192.0), fp::bits(160.0)});
            path.divisorX = fp::bits(60.0);
            pattern.wave = 0;
            pattern.transitionTicks = 0;
            pattern.beads = pick({{1, 1, 3, 3, 0, 0}});
            pattern.pellets = pick({{1, 2, 3, 5, 0, 0}});
            pattern.rounds = pick({{1, 2, 2, 3, 0, 0}});
            pattern.orbs = pick({{1, 1, 3, 3, 0, 0}});
            pattern.speed = rankedBits({{fp::bits(2.35), fp::bits(2.45), fp::bits(2.55), fp::bits(2.65), 0, 0}});
        } else if (stage.frame == 61)
            flash({{255, 0, 0}});
        else if (stage.frame == 101) {
            enemy().position.x = fp::bits(192.0);
            enemy().position.y = fp::bits(160.0);
            actions.dropRings(enemy().position, 3, ItemKind::Power, ItemKind::LargePower,
                              ItemReward::PowerAndBubble);
        } else if (stage.frame == 240)
            flash({{255, 255, 255}});
        if (signedFrame() < 280) {
            shrink(0.12);
            return;
        }
        if (world.player.bombTicks != 0) {
            world.boss.clock.guard = BossGuard::ScoreOnly;
            world.boss.actor.showMarker = 0;
        } else {
            world.boss.clock.guard = BossGuard::Off;
            world.boss.actor.showMarker = 1;
        }

        spawnEdge();
        const auto wave = pattern.wave;
        constexpr auto finalWave = 4u;
        if (wave <= finalWave) {
            constexpr double decrements[]{0.006, 0.032, 0.11, 0.18, 0.2};
            shrink(decrements[wave]);
            if (wave == finalWave && pattern.transitionTicks)
                --pattern.transitionTicks;
            else {
                if (wave == finalWave) finalVolley();
                rings(wave);
            }
            if (wave <= 2) {
                constexpr unsigned threshold[]{18000, 12000, 6000};
                if (pattern.transitionTicks) {
                    if (--pattern.transitionTicks == 0) ++pattern.wave;
                } else if (signedWord(enemy().hp) <= threshold[wave]) {
                    transition(pattern, wave == 0 ? Color{0, 255, 255} : Color{255, 0, 255});
                }
            }
        }
        if (signedWord(pattern.wave) <= 2 && signedWord(world.boss.clock.secondsRemaining) <= 29) {
            pattern.wave = finalWave;
            transition(pattern, {255, 0, 255});
        }
    }
};
}

void prepare(BattleActions& actions) {
    Attack{actions}.prepare();
}
void attack(BattleActions& actions) {
    Attack{actions}.step();
}

void orbit(BattleActions& actions, Enemy& enemy, std::uint32_t index) {
    constexpr PreciseMath math{battleBits};
    auto path = pathOf(enemy);
    const auto cosine = trig::cosine(path.angle);
    enemy.position.x = math.store(math.add(math.mul(cosine, math.load(path.radius)), math.constant(192.0)));
    const auto sine = trig::sine(path.angle);
    enemy.position.y = math.store(math.add(math.mul(sine, math.load(path.radius)), math.constant(160.0)));
    const bool forward = enemy.behavior == EnemyBehavior::MarineBenefitForward;
    if (!path.period)
        path.angle = forward ? fp::infinity : fp::negativeInfinity;
    else {
        const auto rate = math.div(math.constant(angle::twoPi), math.integer(path.period));
        path.angle =
            math.store(forward ? math.add(rate, math.load(path.angle)) : math.sub(math.load(path.angle), rate));
    }
    if (enemy.age == path.period) {
        enemy.hp = 0;
        enemy.drops = 0;
        actions.defeatEnemy(index);
    }
}

void descend(BattleWorld& world, Enemy& enemy) {
    constexpr PreciseMath math{battleBits};
    enemy.position.y = math.store(math.add(math.load(enemy.position.y), math.load(enemy.parameters.values[0])));
    if (signedRemainder(enemy.age, 80) == 10)
        emit_projectiles(world.projectiles,
                         {{BulletKind::Orb, 0, {{255, 0, 255}}, 2, 255, 1},
                          enemy.position.x,
                          enemy.position.y,
                          1,
                          0,
                          fp::bits(2.6),
                          0,
                          0,
                          LaunchPattern::Straight},
                         world.player, world.stage, world.random, battlePrecision);
    if (fp::real(enemy.position.y) > fp::real(fp::bits(488.0))) enemy.active = 0;
}

void retaliate(BattleWorld& world, const Enemy& enemy) {
    struct Volley {
        BulletKind kind;
        std::array<std::uint32_t, 3> color;
        double spacing;
        unsigned blend;
    };
    constexpr Volley volleys[]{
        {BulletKind::Bead, {255, 0, 0}, 0.02, 0},    {BulletKind::Bead, {0, 0, 255}, 0.07, 0},
        {BulletKind::Bead, {0, 255, 0}, 0.12, 0},    {BulletKind::Pellet, {0, 255, 255}, 0.05, 0},
        {BulletKind::Round, {255, 255, 0}, 0.05, 0}, {BulletKind::Orb, {255, 0, 255}, 0.75, 2}};
    const auto& volley = volleys[unsigned(enemy.kind)];
    const auto pattern = parameters(world.stage);
    ProjectileEmission emission;
    emission.allocation = {volley.kind, 0, volley.color, volley.blend, 255, 1};
    emission.x = enemy.position.x;
    emission.y = enemy.position.y;
    emission.count = pattern.count(unsigned(enemy.kind));
    emission.spacing = fp::bits(volley.spacing);
    emission.speed = pattern.speed;
    emit_projectiles(world.projectiles, emission, world.player, world.stage, world.random, battlePrecision);
}
}
