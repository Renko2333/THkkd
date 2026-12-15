#include "game/replay/Checkpoint.hpp"
#include "GameState.hpp"
#include <algorithm>
#include <memory>
#include <type_traits>

namespace kaikeidou::checkpoint {
namespace {
struct Size {
    std::size_t total = 0;
    template <class T> void number(const T&) { total += sizeof(T); }
};
struct Writer {
    std::uint8_t* out;
    template <class T> void number(T value) {
        using U = std::make_unsigned_t<T>;
        const auto bits = static_cast<U>(value);
        for (unsigned i = 0; i < sizeof(T); ++i)
            *out++ = static_cast<std::uint8_t>(bits >> (i * 8));
    }
};
struct Reader {
    const std::uint8_t* in;
    template <class T> void number(T& value) {
        using U = std::make_unsigned_t<T>;
        U bits = 0;
        for (unsigned i = 0; i < sizeof(T); ++i)
            bits |= static_cast<U>(*in++) << (i * 8);
        value = static_cast<T>(bits);
    }
};

template <class Stream> struct Fields {
    Stream stream;
    template <class T> void one(T& value) {
        using V = std::remove_const_t<T>;
        if constexpr (std::is_integral_v<V>)
            stream.number(value);
        else if constexpr (std::is_same_v<V, Position>)
            (*this)(value.x, value.y);
        else if constexpr (std::is_same_v<V, Float3>)
            (*this)(value.x, value.y, value.z);
        else
            for (auto& item : value)
                one(item);
    }
    template <class... T> void operator()(T&... values) { (one(values), ...); }
};

template <class IO, class State> void player(IO& io, State& w) {
    auto& p = w.player;
    io(p.state, p.stateTicks, p.power, p.score, p.lives, p.bombs, p.oxygen, p.hydrogen, p.continues,
       p.invincibility, p.bombTicks, p.bombCaption, p.sprite, p.position, p.shotTicks, p.animationTicks, p.graze,
       p.fastSpeed, p.fastDiagonal, p.slowSpeed, p.slowDiagonal, p.attractionRadius, p.hitRadius, p.grazePerOxygen,
       p.startingHydrogen, p.clearTicks, p.clearBonus);
    for (auto& option : w.options.options)
        io(option.position, option.normal, option.focused, option.offset, option.target, option.targetId,
           option.trail.x, option.trail.y, option.trail.angle);
    for (auto& shot : w.shots.common)
        io(shot.active, shot.damage, shot.position);
    for (auto& shot : w.shots.weapon)
        io(shot.active, shot.damage, shot.phase, shot.position, shot.speed, shot.angle, shot.scale);
    for (auto& bomb : w.bombs.bombs)
        io(bomb.active, bomb.strength, bomb.row, bomb.position, bomb.scale, bomb.radius, bomb.phase, bomb.rotation,
           bomb.intensity, bomb.spin, bomb.orbScale, bomb.center, bomb.tail);
}
template <class IO, class State> void objects(IO& io, State& w) {
    io(w.enemies.next_id);
    for (auto& e : w.enemies.enemies)
        io(e.active, e.kind, e.behavior, e.age, e.facing, e.hp, e.maxHp, e.drops, e.sprite, e.id, e.contactDisabled,
           e.animation, e.animationTicks, e.animationFrame, e.position, e.velocity, e.transition.phase,
           e.transition.timer, e.transition.selection, e.bossPreviousX, e.previousX, e.parameters.counters,
           e.parameters.values);
    io(w.projectiles.cursors);
    for (auto& b : w.projectiles.bullets)
        io(b.state, b.kind, b.behavior, b.age, b.transitionTicks, b.grazeCooldown, b.color, b.blend, b.opacity,
           b.clearProtected, b.slot, b.contactDisabled, b.position, b.velocity, b.angle, b.speed, b.scale,
           b.counters, b.animationTicks, b.animationFrame, b.values);
    for (auto& b : w.projectiles.secondary)
        io(b.active, b.behavior, b.age, b.touching, b.position, b.radius, b.targetRadius, b.color, b.phase,
           b.counters, b.values);
    for (auto& item : w.items.items)
        io(item.active, item.age, item.kind, item.homing, item.reward, item.position, item.drift, item.fallSpeed);
    const auto effect = [&](auto& e) {
        io(e.active, e.age, e.color, e.kind, e.enemyKind, e.enemyHp, e.enemyBehavior, e.parameters, e.position);
    };
    for (auto& e : w.effects.effects)
        effect(e);
    effect(w.runtime.effect_prefix);
    io(w.shake.active, w.shake.ticks, w.shake.magnitude, w.shake.x, w.shake.y);
}

template <class IO, class State> void boss(IO& io, State& w) {
    auto& boss = w.boss_allocation;
    io(boss.active, boss.kind, boss.showMarker, boss.opacity);
    auto& phase = w.boss_phase;
    io(w.lifecycle.boss_state, phase.boss_index, phase.hit_flag, phase.bomb_flag, phase.spell_remaining,
       phase.spell_index, phase.result, phase.result_timer, phase.bonus, phase.spell_overlay);
    auto& timer = w.protection;
    io(timer.immunity, timer.secondsRemaining, timer.duration, timer.graceSeconds);
    auto& visual = w.boss_presentation;
    io(visual.frameInSecond, visual.portraitVisible, visual.boss_name, visual.spell_panel_reals, visual.entry_state,
       visual.entry_timer, visual.entry_reals, visual.spell_ring_reals, visual.bonus_decrement);
    io(w.boss_stage.spell_name);
    auto& fallback = w.boss_stage.enemy_prefix;
    io(fallback.active, fallback.kind, fallback.behavior, fallback.age);
}

template <class IO, class State> void stage(IO& io, State& w) {
    io(w.lifecycle.part, w.lifecycle.subphase, w.patterns.game_frame, w.lifecycle.flash);
    io(w.patterns.integers, w.death.pattern_integer_5, w.stage_patterns.integers_6_to_19,
       w.stage4_patterns.integers_20_to_39);
    io(w.patterns.reals, w.boss_stage.extra_reals, w.stage_patterns.real_4, w.extended_patterns.reals_5_to_9,
       w.stage_patterns.reals_10_to_19, w.extended_patterns.reals_20_to_29, w.stage_patterns.boss_hp_multiplier);
    io(w.runtime.vectors, w.ex_vectors);
    io(w.title.active, w.title.age, w.title.opacity, w.resources.integers, w.resources.reals);
    auto& d = w.dialogue.fields;
    io(d.mode, d.elapsed, d.line, d.wait, d.speaker, d.players, d.opponents, d.playerFaces, d.opponentFaces,
       d.activePlayer, d.left, d.leftOffset, d.right, d.rightOffset, d.rightScale, w.dialogue.titleTicks,
       w.dialogue.titleOpacity);
    for (auto& mesh : w.meshes.meshes)
        for (auto& row : mesh.rows) {
            io(row.centerX, row.centerY, row.depth);
            for (auto& v : row.vertices)
                io(v.x, v.y, v.z, v.red, v.green, v.blue, v.alpha, v.u, v.v);
        }
    auto& music = w.music.banner;
    io(music.ticks, music.x, music.text);
    io(w.fire.replay_buttons, w.lifecycle.scene_phase, w.lifecycle.scene_selection, w.menu.timer);
}
template <class IO, class State> void fields(IO& io, State& w, std::uint32_t& cursor) {
    io(cursor);
    stage(io, w);
    player(io, w);
    boss(io, w);
    objects(io, w);
}

std::uint32_t decode(GameState& w, const GameCheckpoint& point) {
    Fields<Reader> input{{point.state.data()}};
    std::uint32_t cursor = 0;
    fields(input, w, cursor);
    w.lifecycle.stage = point.stage;
    w.replay.cursor = point.cursor;
    return cursor;
}
}

std::size_t size() {
    static const auto length = [] {
        auto state = std::make_unique<GameState>();
        Fields<Size> counter{};
        std::uint32_t cursor = 0;
        fields(counter, *state, cursor);
        return counter.stream.total;
    }();
    return length;
}

void capture(const GameState& w, GameCheckpoint& point) {
    point.stage = w.lifecycle.stage;
    point.cursor = w.replay.cursor;
    point.music = w.music.current_track;
    point.state.resize(size());
    Fields<Writer> output{{point.state.data()}};
    auto cursor = w.random.cursor();
    fields(output, w, cursor);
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
    const auto& life = w.lifecycle;
    const auto& boss = w.boss_phase;
    if (life.part > 7 || life.subphase > 25 || life.boss_state > 2 || w.player.power > 400 ||
        !w.player.grazePerOxygen || w.player.sprite >= 12 || w.enemies.next_id >= 1000 || c[0] > 3000 ||
        c[1] > 1000 || c[2] < 1000 || c[2] > 2000 || c[3] < 2000 || c[3] > 3000 ||
        boss.boss_index >= w.enemies.enemies.size() || boss.spell_index > 166 || boss.result > 1 ||
        (boss.spell_remaining != UINT32_MAX && boss.spell_remaining > 10) || w.boss_presentation.entry_state > 4 ||
        ((w.boss_allocation.active || w.boss_presentation.portraitVisible) && w.boss_allocation.kind >= 8) ||
        w.music.banner.text.back() || w.boss_stage.spell_name.back() || w.boss_presentation.boss_name.back())
        return false;
    if (spec.mode != GameMode::Training && point.stage < 7 && (life.part || life.subphase)) return false;
    if (point.stage == 7 && (life.part != spec.challenge || boss.spell_index < 153)) return false;
    if (life.boss_state == 2 && point.stage != 7 && boss.spell_index >= 160) return false;
    for (const auto& b : w.projectiles.bullets)
        if (b.state > 3 || (b.state && b.kind >= 40)) return false;
    for (const auto& item : w.items.items)
        if (item.active && item.kind >= w.assets.items.size()) return false;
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
