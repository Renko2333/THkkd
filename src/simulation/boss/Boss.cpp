#include "simulation/BattleActions.hpp"
#include "simulation/BattleWorld.hpp"
#include "simulation/Rules.hpp"
#include "simulation/Color.hpp"
#include "simulation/effects/EffectUpdate.hpp"
#include "simulation/math/FloatBits.hpp"
#include "simulation/math/Integer.hpp"
#include "simulation/boss/BossPhaseMath.hpp"

namespace kaikeidou {
namespace {
unsigned spellCount(const StageState& stage) {
    constexpr unsigned counts[] = {1, 2, 2, 3, 3, 4};
    if (stage.index == 7) return 0;
    if (stage.section() == StagePart::Midboss) return stage.index == 6 ? 2u : 0u;
    if (stage.index == 6) return stage.subphase == 0 ? 9u : 0u;
    return counts[stage.index];
}
void clearAttackProjectiles(const StageState& stage, ProjectilePools& projectiles) {
    if (stage.index == 6 && stage.part == 1 && stage.phase<ExtraMidboss>() == ExtraMidboss::LowTide) {
        projectiles.clearBullets(BulletClear::RespectProtection);
        for (auto& bullet : projectiles.bullets)
            if (bullet.kind == BulletKind::LargeOrb) {
                bullet.behavior = ProjectileBehavior::Stationary;
                break;
            }
    } else {
        projectiles.clearBullets(BulletClear::All);
        projectiles.clearBubbles();
    }
}
}
std::uint32_t BattleActions::spawnBoss(BossId id) {
    auto& actor = world.boss.actor;
    auto& phase = world.boss.attack;
    auto& pool = world.enemies.enemies;
    for (std::size_t index = 0; index < pool.size(); ++index) {
        auto& enemy = pool[index];
        if (enemy.active != 0) continue;
        enemy.active = 1;
        enemy.kind = unsigned(id) + 10u;
        enemy.age = 0;
        actor.active = 1;
        phase.enemyIndex = static_cast<std::uint32_t>(index);
        actor.showMarker = 1;
        actor.opacity = 255;
        phase.kind = AttackKind::Inactive;
        world.boss.clock.guard = BossGuard::Off;
        actor.id = id;
        enemy.id = 1000;
        enemy.contactDisabled = 1;
        enemy.animation = 0;
        enemy.animationTicks = 0;
        enemy.animationFrame = 0;
        phase.remainingSpells = spellCount(world.stage);
        return phase.enemyIndex;
    }
    return UINT32_MAX;
}

void BattleActions::beginAttack(U seconds, U hp, SpellCard spell) {
    auto& phase = world.boss.attack;
    auto& animation = world.boss.animation;
    auto& clock = world.boss.clock;
    const auto index = phase.enemyIndex;
    auto& enemy = world.enemies.enemies[index];
    enemy.maxHp = hp;
    enemy.hp = hp;
    enemy.age = 0;
    enemy.contactDisabled = 0;
    phase.playerHit = 0;
    phase.usedBomb = 0;
    world.boss.actor.showMarker = 1;
    clock.secondsRemaining = seconds - 1u;
    clock.frameInSecond = 0;
    clock.duration = seconds;
    clock.graceSeconds = 2;
    clock.guard = BossGuard::Off;
    if (!spell.number) {
        phase.kind = AttackKind::Nonspell;
        return;
    }
    output.announceSpell(spell);
    phase.kind = AttackKind::Spell;
    animation.portraitVisible = 1;
    animation.panel.portraitX = fp::bits(512.0);
    animation.panel.portraitOpacity = fp::bits(255.0);
    animation.panel.textX = fp::bits(384.0);
    animation.panel.textY = fp::bits(424.0);
    phase.ringPhase = 1;
    animation.ring.scale = 0;
    animation.ring.x = fp::stored(enemy.position.x);
    animation.ring.y = fp::stored(enemy.position.y);
    animation.ring.decay = boss_spell_ring_rate(seconds, battlePrecision);
    phase.spell = spell.number;
    phase.bonus =
        world.stage.difficulty == 5 ? 8000000u : (world.stage.index + 1u + world.stage.difficulty) * 2000000u;
    phase.bonusLoss =
        enemy.maxHp == 0 ? 0u : boss_spell_bonus_decrement(phase.bonus, clock.duration, battlePrecision);
}

void BattleActions::beginBossEffect() {
    auto& presentation = world.boss.animation;
    presentation.entryState = 1;
    presentation.entrance.speed = fp::bits(16.0);
    presentation.entrance.damping = fp::bits(1.0);
    presentation.entrance.angle = 0;
    presentation.entrance.pulse = 0;
    presentation.entrance.size = 0;
    presentation.entryTimer = 0;
}

void BattleActions::retireBoss(BossExit mode) {
    auto& enemy = world.enemies.enemies[world.boss.attack.enemyIndex];
    if (mode == BossExit::Collect) {
        for (auto& item : world.items.items)
            if (item.active != 0 && item.homing == Attraction::Drifting) item.homing = Attraction::AutoCollect;
    }
    world.boss.actor.active = 0;
    enemy.active = 0;
    world.boss.animation.entryState = 0;
    if (mode == BossExit::Retreat) return;
    set_effect_screen_shake(world.shake, 10, 8);
    const auto kind = enemy.kind;
    if (kind < 10 || kind > 17) return;
    constexpr std::array<std::array<std::uint32_t, 3>, unsigned(BossId::Count)> colors{{{{0, 221, 0}},
                                                                                        {{255, 128, 0}},
                                                                                        {{0, 255, 255}},
                                                                                        {{128, 128, 128}},
                                                                                        {{221, 0, 255}},
                                                                                        {{255, 0, 0}},
                                                                                        {{0, 0, 255}},
                                                                                        {{0, 0, 0}}}};
    const auto y = fp::stored(enemy.position.y);
    const auto x = fp::stored(enemy.position.x);
    const auto& rgb = colors[kind - 10];
    const auto color = packedColor(rgb[0], rgb[1], rgb[2]);
    effect(EffectKind::BossBurst, color, x, y);
}

void BattleActions::endAttack(AttackEnd reason) {
    auto& phase = world.boss.attack;
    auto& pool = world.enemies.enemies;
    if (phase.casting()) output.controlMovies(false);
    world.stage.advancePhase();
    auto& boss = pool[phase.enemyIndex];
    boss.behavior = EnemyBehavior::Idle;
    boss.contactDisabled = 1;
    boss.animation = 0;
    const bool timeout = reason == AttackEnd::Timeout;
    if (phase.casting()) {
        --phase.remainingSpells;
        const bool survival = boss.maxHp == 0;
        phase.resultTicks = 160;
        phase.result = (!timeout || survival) && !phase.playerHit && !phase.usedBomb;
        if (phase.result) world.player.score += phase.bonus;
        if (timeout && survival && !phase.playerHit) dropEnemyItems(phase.enemyIndex);
        output.recordSpell(timeout, phase.result != 0);
    }
    if (!timeout) {
        if (!phase.playerHit) dropEnemyItems(phase.enemyIndex);
        effect(EffectKind::AttackEnd, packedColor(255, 255, 255), boss.position.x, boss.position.y);
    }
    clearAttackProjectiles(world.stage, world.projectiles);
    phase.kind = AttackKind::Inactive;
    phase.ringPhase = 0;
    for (U slot = 0; slot < pool.size(); ++slot) {
        auto& enemy = pool[slot];
        if (enemy.active != 1 || enemy.isBoss()) continue;
        enemy.hp = 0;
        enemy.drops = 0;
        defeatEnemy(slot);
    }
}
}
