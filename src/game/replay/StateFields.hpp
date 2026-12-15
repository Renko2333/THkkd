#pragma once
#include "GameState.hpp"
#include <memory>
#include <type_traits>

namespace kaikeidou::checkpoint::detail {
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
template <bool Training, class IO, class State> void objects(IO& io, State& w) {
    io(w.enemies.next_id);
    for (auto& e : w.enemies.enemies)
        io(e.active, e.kind, e.behavior, e.age, e.facing, e.hp, e.maxHp, e.drops, e.sprite, e.id, e.contactDisabled,
           e.animation, e.animationTicks, e.animationFrame, e.position, e.velocity, e.transition.phase,
           e.transition.timer, e.transition.selection, e.bossPreviousX, e.previousX, e.parameters.counters,
           e.parameters.values);
    io(w.projectiles.cursors);
    for (auto& b : w.projectiles.secondary)
        io(b.active, b.behavior, b.age, b.touching, b.position, b.radius, b.targetRadius, b.color, b.phase,
           b.counters, b.values);
    if constexpr (Training) return;
    for (auto& b : w.projectiles.bullets)
        io(b.state, b.kind, b.behavior, b.age, b.transitionTicks, b.grazeCooldown, b.color, b.blend, b.opacity,
           b.clearProtected, b.slot, b.contactDisabled, b.position, b.velocity, b.angle, b.speed, b.scale,
           b.counters, b.animationTicks, b.animationFrame, b.values);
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
    io(w.stage.boss_state, phase.boss_index, w.stage.hit_flag, phase.bomb_flag, phase.spell_remaining,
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
    io(w.stage.part, w.stage.subphase, w.stage.frame, w.stage.flash);
    io(w.stage.integers, w.stage.pattern_integer_5, w.stage_patterns.integers_6_to_19,
       w.stage4_patterns.integers_20_to_39);
    io(w.stage.reals, w.boss_stage.extra_reals, w.stage_patterns.real_4, w.extended_patterns.reals_5_to_9,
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
    io(w.fire.replay_buttons, w.stage.scene_phase, w.stage.scene_selection, w.menu.timer);
}
template <bool Training, class IO, class State> void fields(IO& io, State& w, std::uint32_t& cursor) {
    io(cursor);
    stage(io, w);
    if constexpr (!Training) player(io, w);
    boss(io, w);
    objects<Training>(io, w);
}

template <bool Training> std::size_t length() {
    static const auto length = [] {
        auto state = std::make_unique<GameState>();
        Fields<Size> counter{};
        std::uint32_t cursor = 0;
        fields<Training>(counter, *state, cursor);
        return counter.stream.total;
    }();
    return length;
}

}
