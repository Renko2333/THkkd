#include "simulation/stages/omniverse/LifeAndDeath.hpp"
#include "simulation/stages/stage6/MarineBenefit.hpp"
#include "simulation/stages/extra/SpaceTime.hpp"
#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Color.hpp"
#include "simulation/math/Integer.hpp"

namespace kaikeidou {
namespace {
void burst(BattleActions& actions, Position position, unsigned color) {
    constexpr std::array<std::uint32_t, 6> colors{packedColor(255, 0, 0),   packedColor(0, 0, 255),
                                                  packedColor(0, 255, 0),   packedColor(0, 255, 255),
                                                  packedColor(255, 128, 0), packedColor(255, 0, 255)};
    if (color < colors.size()) actions.effect(EffectKind::EnemyBurst, colors[color], position.x, position.y);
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
    auto& stage = world.stage;
    const auto& player = world.player;
    if (enemy.summoned()) {
        enemy.active = 0;
        burst(*this, enemy.position, enemy.color());
        return;
    }
    if (!enemy.isBoss()) {
        enemy.active = 0;
        burst(*this, enemy.position, enemy.color());
        if (stage.marineBenefit() && enemy.drops) {
            if (enemy.kind <= EnemyKind::Large) stages::stage6::marineBenefit::retaliate(world, enemy);
            if (!player.bombTicks) dropEnemyItems(index);
        } else
            dropEnemyItems(index);
        return;
    }

    if (stage.index == 6 && stage.section() == StagePart::Boss &&
        stage.phase<ExtraAttack>() == ExtraAttack::SpaceTime)
        stages::extra::spaceTime::defeat(*this, enemy);
    else if (stage.challenge(Challenge::Light) && stage.loadout.character == 1)
        stages::omniverse::lifeAndDeath::defeat(*this, enemy);
    else if (world.boss.attack.active() && enemy.maxHp)
        endAttack(AttackEnd::Defeated);
}
}
