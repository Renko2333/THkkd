#pragma once
#include "game/replay/Fields.hpp"
#include "simulation/BattleWorld.hpp"
#include <array>
#include <cstdint>
#include <type_traits>

namespace kaikeidou::verification {
namespace capture {
template <class Stream, class T> constexpr void fields(Stream& stream, T& v) {
    using V = std::remove_const_t<T>;
    checkpoint::detail::Fields<Stream&> io{stream};
    if constexpr (std::is_same_v<V, PlayerState>) {
        io(v.state, v.stateTicks, v.power, v.bossTargetYHigh, v.score, v.lives, v.bombs, v.oxygen, v.hydrogen,
           v.continues, v.invincibility, v.bombTicks, v.bombCaption, v.shotFallbackY);
        stream.skip(16);
        io(v.sprite);
        stream.skip(1);
        io(v.position, v.shotTicks, v.animationTicks, v.graze);
        stream.skip(1);
        io(v.fastSpeed, v.fastDiagonal, v.slowSpeed, v.slowDiagonal, v.attractionRadius, v.hitRadius,
           v.grazePerOxygen, v.startingHydrogen, v.clearTicks, v.clearBonus);
    } else if constexpr (std::is_same_v<V, Enemy>) {
        io(v.active, v.kind, v.behavior, v.age, v.facing, v.hp, v.maxHp, v.drops, v.sprite, v.id, v.contactDisabled,
           v.animation, v.animationTicks, v.animationFrame, v.position, v.velocity);
        stream.skip(6);
        io(v.bossPreviousX, v.previousX, v.parameters.counters, v.parameters.values);
    } else if constexpr (std::is_same_v<V, Projectile>) {
        io(v.state, v.kind, v.behavior, v.age, v.transitionTicks, v.grazeCooldown, v.color);
        stream.skip(2);
        io(v.blend, v.opacity, v.clearProtected, v.slot, v.contactDisabled, v.position, v.velocity, v.angle,
           v.speed, v.scale, v.counters, v.animationTicks, v.animationFrame, v.values);
    } else if constexpr (std::is_same_v<V, Bubble>) {
        io(v.active, v.behavior, v.age, v.touching, v.position, v.radius, v.targetRadius, v.color, v.phase,
           v.counters, v.values);
    } else if constexpr (std::is_same_v<V, Item>) {
        io(v.active, v.age, v.kind, v.homing, v.reward);
        stream.skip(1);
        io(v.position, v.drift, v.fallSpeed);
    } else if constexpr (std::is_same_v<V, Effect>) {
        io(v.active, v.age, v.color, v.kind, v.summon.kind, v.summon.hp, v.summon.behavior);
        stream.skip(17);
        io(v.position);
    } else if constexpr (std::is_same_v<V, EffectShake>) {
        io(v.active, v.ticks);
        stream.skip(1);
        io(v.magnitude, v.y, v.x);
    } else if constexpr (std::is_same_v<V, PlayerOption>) {
        stream.skip(2);
        io(v.position, v.normal, v.focused, v.offset, v.target, v.targetId, v.trail.x, v.trail.y, v.trail.angle);
    } else if constexpr (std::is_same_v<V, PrimaryShot>) {
        io(v.active, v.damage, v.position);
    } else if constexpr (std::is_same_v<V, WeaponShot>) {
        io(v.active, v.damage, v.phase);
        stream.skip(1);
        io(v.position, v.speed, v.angle, v.scale);
    } else if constexpr (std::is_same_v<V, PlayerBomb>) {
        io(v.active, v.strength, v.row);
        stream.skip(1);
        io(v.position, v.scale, v.radius, v.phase, v.rotation, v.intensity, v.spin, v.orbScale, v.center);
        stream.skip(2);
    } else if constexpr (std::is_same_v<V, DialogueFields>) {
        io(v.mode, v.elapsed, v.line, v.wait, v.speaker, v.players, v.opponents, v.playerFaces, v.opponentFaces,
           v.activePlayer, v.left, v.leftOffset, v.right, v.rightOffset, v.rightScale);
    } else {
        static_assert(!sizeof(T));
    }
}
struct Width {
    unsigned total = 0;
    template <class T> constexpr void number(T) {
        static_assert(sizeof(T) == 4 || sizeof(T) == 8);
        total += sizeof(T) / 4;
    }
    constexpr void skip(unsigned n) { total += n; }
};
template <class T> constexpr unsigned words() {
    T item{};
    Width width;
    fields(width, item);
    return width.total;
}
struct Output {
    std::uint32_t* data;
    template <class T> void number(T v) {
        *data++ = static_cast<std::uint32_t>(v);
        if constexpr (sizeof(T) == 8) *data++ = static_cast<std::uint32_t>(v >> 32);
    }
    void skip(unsigned n) { data += n; }
};
struct Input {
    const std::uint32_t* data;
    template <class T> void number(T& v) {
        v = static_cast<T>(*data++);
        if constexpr (sizeof(T) == 8) v |= static_cast<T>(*data++) << 32;
    }
    void skip(unsigned n) { data += n; }
};
}
template <class T> struct Record {
    std::array<std::uint32_t, capture::words<T>()> words{};

    void captureFrom(const T& value) {
        capture::Output out{words.data()};
        capture::fields(out, value);
    }
    void restore(T& value) const {
        capture::Input in{words.data()};
        capture::fields(in, value);
    }
};
static_assert(sizeof(Record<PlayerState>) == 240);
static_assert(sizeof(Record<Enemy>) == 248);
static_assert(sizeof(Record<Projectile>) == 240);
static_assert(sizeof(Record<Bubble>) == 192);
static_assert(sizeof(Record<Item>) == 64);
static_assert(sizeof(Record<Effect>) == 112);
static_assert(sizeof(Record<EffectShake>) == 32);
static_assert(sizeof(Record<PlayerOption>) == 560);
static_assert(sizeof(Record<PrimaryShot>) == 24);
static_assert(sizeof(Record<WeaponShot>) == 56);
static_assert(sizeof(Record<PlayerBomb>) == 112);
static_assert(sizeof(Record<DialogueFields>) == 192);

template <class T, std::size_t N>
bool readWord(const std::array<T, N>& records, std::uint32_t offset, std::uint32_t& word) {
    constexpr auto size = sizeof(Record<T>);
    if (offset > N * size - 4) return false;
    Record<T> row;
    row.captureFrom(records[offset / size]);
    word = row.words[(offset % size) / 4];
    return true;
}
}
