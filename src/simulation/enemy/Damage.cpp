#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/Color.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/math/Trigonometry.hpp"
#include "simulation/projectile/ProjectileEmitter.hpp"

namespace kaikeidou {
namespace {
void burst(BattleActions& actions, Position position, unsigned color) {
    constexpr std::array<std::uint32_t, 6> colors{packedColor(255, 0, 0),   packedColor(0, 0, 255),
                                                  packedColor(0, 255, 0),   packedColor(0, 255, 255),
                                                  packedColor(255, 128, 0), packedColor(255, 0, 255)};
    if (color < colors.size()) actions.effect(EffectKind::EnemyBurst, colors[color], position.x, position.y);
}

void defeatSpaceTime(BattleActions& actions, Enemy& enemy) {
    auto& world = actions.world;
    auto& stage = world.stage;
    auto& enemies = world.enemies;
    auto& projectiles = world.projectiles;
    auto& random = world.random;
    const auto& player = world.player;
    constexpr auto precision = battlePrecision;

    ++stage.integers[5];
    if (stage.integers[5] == 3) {
        for (unsigned field = 2; field <= 4; ++field)
            enemies.enemies[stage.integers[field]].behavior = EnemyBehavior::Idle;
        for (unsigned field = 2; field <= 4; ++field)
            enemies.enemies[stage.integers[field]].contactDisabled = 1;
        for (unsigned field = 2; field <= 4; ++field)
            enemies.enemies[stage.integers[field]].animation = 0;
        actions.endAttack(AttackEnd::Defeated);
    } else {
        const auto slot = allocate_projectile(projectiles, {BulletKind::LargeOrb, 1, {{0, 0, 0}}, 0, 255, 0});
        if (slot != -1) {
            auto& bullet = projectiles.bullets[static_cast<std::size_t>(slot)];
            bullet.position.x = enemy.position.x;
            bullet.position.y = enemy.position.y;
            bullet.behavior = ProjectileBehavior::SpaceTimeFragment;
            for (unsigned field = 0; field < 4; ++field)
                bullet.values[field] = enemy.parameters.values[field];
            bullet.values[4] = fp::bits(100.0);
            bullet.values[5] = player.position.x;
            bullet.values[6] = player.position.y;
            bullet.counters[0] = 0;
            bullet.counters[1] = 180;
            bullet.counters[2] = random.integer_bits(1, precision, true) * 2u - 1u;
            bullet.clearProtected = 1;
        }
        set_effect_screen_shake(actions.world.shake, 10, 8);
        actions.effect(EffectKind::BossBurst, packedColor(0, 0, 0), enemy.position.x, enemy.position.y);
        enemy.active = 0;
    }
}
void defeatLight(BattleActions& actions, Enemy& enemy) {
    using namespace binary_float;
    auto& stage = actions.world.stage;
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
        bullet.position.x =
            to_binary64(add(multiply(trig::cosine(angle), distance, working), binary64(enemy.position.x), working));
        bullet.position.y =
            to_binary64(add(multiply(trig::sine(angle), distance, working), binary64(enemy.position.y), working));
        for (unsigned i = 0; i < 2; ++i)
            bullet.values[i] = to_binary64(
                multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
        bullet.values[2] = to_binary64(
            add(multiply(random.real_number(fp::bits(100.0), precision), binary64(fp::bits(1e-05)), working),
                binary64(fp::bits(0.009)), working));
        bullet.values[3] = to_binary64(
            multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
        bullet.values[4] =
            to_binary64(add(multiply(integer(stage.integers[1]), integer(60), working), integer(30), working));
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
        bullet.values[5] = to_binary64(turn);
        bullet.values[6] = to_binary64(
            multiply(random.real_number(fp::bits(6283.0), precision), binary64(fp::bits(0.001)), working));
        bullet.values[7] = to_binary64(
            add(multiply(random.real_number(fp::bits(300.0), precision), binary64(fp::bits(0.0001)), working),
                binary64(fp::bits(0.01)), working));
        bullet.values[8] = fp::bits(4.0);
        bullet.counters[0] = 0xffffffffu;
        bullet.behavior = ProjectileBehavior::DeathBurst;
        bullet.clearProtected = 1;
    }
    ++stage.integers[1];
    stage.integers[2] = 90;
    set_effect_screen_shake(actions.world.shake, 10, 8);
    actions.effect(EffectKind::BossBurst, packedColor(0, 0, 0), enemy.position.x, enemy.position.y);
    enemy.active = 0;
}

}

void BattleActions::damage(U slot, U amount) {
    world.projectiles.sounds.raise(SoundCue::EnemyHit);
    auto& enemy = world.enemies.enemies[slot];
    const auto& clock = world.boss.clock;
    if (enemy.isBoss() && (clock.inGracePeriod() || clock.guard != BossGuard::Off)) {
        if (clock.guard != BossGuard::IgnoreHits) world.player.score += 10u;
        return;
    }
    enemy.hp -= amount;
    world.player.score += 10u;
    if (signedWord(enemy.hp) <= 0) defeatEnemy(slot);
}

void BattleActions::defeatEnemy(U index) {
    auto& enemy = world.enemies.enemies[index];
    const auto kind = enemy.kind;
    auto& stage = world.stage;
    auto& projectiles = world.projectiles;
    auto& random = world.random;
    const auto& player = world.player;
    constexpr auto precision = battlePrecision;
    if (signedWord(kind) >= 100) {
        enemy.active = 0;
        burst(*this, enemy.position, kind - 100u);
        return;
    }
    if (signedWord(kind) < 10) {
        enemy.active = 0;
        burst(*this, enemy.position, kind);
        if (stage.marineBenefit() && enemy.drops) {
            if (kind <= 5) {
                constexpr std::array<std::array<std::uint32_t, 3>, 6> colors{{{{255, 0, 0}},
                                                                              {{0, 0, 255}},
                                                                              {{0, 255, 0}},
                                                                              {{0, 255, 255}},
                                                                              {{255, 255, 0}},
                                                                              {{255, 0, 255}}}};
                const std::array<std::uint64_t, 6> spacing{{fp::bits(0.02), fp::bits(0.07), fp::bits(0.12),
                                                            fp::bits(0.05), fp::bits(0.05), fp::bits(0.75)}};
                ProjectileEmission emission;
                constexpr BulletKind retaliation[]{BulletKind::Bead,   BulletKind::Bead,  BulletKind::Bead,
                                                   BulletKind::Pellet, BulletKind::Round, BulletKind::Orb};
                emission.allocation = {retaliation[kind], 0, colors[kind], kind == 5 ? 2u : 0u, 255, 1};
                emission.x = enemy.position.x;
                emission.y = enemy.position.y;
                emission.count = kind < 3 ? stage.integers[2]
                                          : (kind == 3 ? stage.integers[3]
                                                       : (kind == 4 ? stage.integers[4] : stage.integers[5]));
                emission.spacing = spacing[kind];
                emission.speed = stage.reals[0];
                emit_projectiles(projectiles, emission, player.position.x, player.position.y, stage, random,
                                 precision);
            }
            if (!player.bombTicks) dropEnemyItems(index);
        } else
            dropEnemyItems(index);
        return;
    }

    if (stage.index == 6 && stage.section() == StagePart::Boss &&
        stage.phase<ExtraAttack>() == ExtraAttack::SpaceTime)
        defeatSpaceTime(*this, enemy);
    else if (stage.index == 7 && stage.part == 7 && stage.loadout.character == 1)
        defeatLight(*this, enemy);
    else if (world.boss.attack.active() && enemy.maxHp)
        endAttack(AttackEnd::Defeated);
}
}
