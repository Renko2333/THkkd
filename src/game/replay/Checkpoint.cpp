#include "simulation/boss/BossState.hpp"
#include "simulation/boss/SpellCard.hpp"
#include "game/replay/Checkpoint.hpp"
#include "game/replay/StateFields.hpp"
#include <algorithm>

namespace kaikeidou::checkpoint {
namespace {
std::uint32_t decode(GameState& w, const GameCheckpoint& point) {
    detail::Fields<detail::Reader> input{{point.state.data()}};
    std::uint32_t cursor = 0;
    detail::fields<false>(input, w, cursor);
    w.stage.index = point.stage;
    w.replay.cursor = point.cursor;
    return cursor;
}
}

std::size_t size() {
    return detail::length<false>();
}

void capture(const GameState& w, GameCheckpoint& point) {
    point.stage = w.stage.index;
    point.cursor = w.replay.cursor;
    point.music = w.music.current_track;
    point.state.resize(size());
    detail::Fields<detail::Writer> output{{point.state.data()}};
    auto cursor = w.random.cursor();
    detail::fields<false>(output, w, cursor);
}

void restore(GameState& w, const GameCheckpoint& point) {
    w.random = Random(decode(w, point));
}

bool valid(const GameCheckpoint& point, const RunSpec& spec) {
    if (point.state.size() != size() || point.music > 16) return false;
    auto state = std::make_unique<GameState>();
    auto& w = *state;
    if (decode(w, point) >= random_table.size()) return false;
    const auto& c = w.projectiles.cursors;
    const auto& life = w.stage;
    const auto& boss = w.boss.attack;
    if (life.part > 7 || life.subphase > 25 || boss.kind > AttackKind::Spell ||
        w.player.life > PlayerLife::Respawning || w.player.power > 400 || !w.player.grazePerOxygen ||
        w.player.sprite >= 12 || w.enemies.next_id >= 1000 || c[0] > 3000 || c[1] > 1000 || c[2] < 1000 ||
        c[2] > 2000 || c[3] < 2000 || c[3] > 3000 || boss.enemyIndex >= w.enemies.enemies.size() ||
        boss.spell > spells::MoreLight.number || boss.result > 1 ||
        (boss.remainingSpells != UINT32_MAX && boss.remainingSpells > 10) || w.boss.animation.entryState > 4 ||
        ((w.boss.actor.active || w.boss.animation.portraitVisible || boss.active()) &&
         w.boss.actor.id >= BossId::Count) ||
        w.music.banner.track > 17 || w.boss.clock.guard > BossGuard::IgnoreHits)
        return false;
    if (spec.mode != GameMode::Training && point.stage < 7 && (life.part || life.subphase)) return false;
    if (point.stage == 7 && (life.part != spec.challenge || boss.spell < spells::TanukiSlumber.number))
        return false;
    if ((boss.casting() || boss.ringPhase) && point.stage != 7 &&
        (!boss.spell || boss.spell >= spells::TanukiSlumber.number))
        return false;
    for (const auto& b : w.projectiles.bullets)
        if (b.phase > BulletPhase::Clearing || (b.occupied() && b.kind >= BulletKind::Count)) return false;
    for (const auto& item : w.items.items)
        if (item.active && (item.kind >= ItemKind::Count || item.homing > Attraction::Nearby ||
                            item.reward > ItemReward::Challenge))
            return false;
    for (const auto& e : w.enemies.enemies) {
        if (e.active != 1) continue;
        if (e.kind < 10 || e.kind >= 100) {
            if ((e.kind >= 100 ? e.kind - 100 : e.kind) >= w.assets.enemies.size() || e.sprite >= 4) return false;
        } else if (e.kind > 17 || (e.animationFrame > 3 && e.animationFrame != UINT32_MAX))
            return false;
    }
    return true;
}
}
