#pragma once

#include "game/session/GameState.hpp"
#include <cstdint>
#include <cstring>

namespace kaikeidou::verification {
inline std::uint32_t playerWord(const GameState& w, unsigned offset) {
    const auto& p = w.player;
    switch (offset) {
    case 0: return p.state;
    case 4: return p.stateTicks;
    case 8: return p.power;
    case 12: return p.bossTargetYHigh;
    case 16: return p.score;
    case 20: return p.lives;
    case 24: return p.bombs;
    case 28: return p.oxygen;
    case 32: return p.hydrogen;
    case 36: return p.continues;
    case 40: return p.invincibility;
    case 44: return p.bombTicks;
    case 48: return std::uint32_t(p.bombCaption.x);
    case 52: return std::uint32_t(p.bombCaption.x >> 32);
    case 56: return std::uint32_t(p.bombCaption.y);
    case 60: return std::uint32_t(p.bombCaption.y >> 32);
    case 64: return std::uint32_t(p.shotFallbackY);
    case 68: return std::uint32_t(p.shotFallbackY >> 32);
    case 136: return p.sprite;
    case 144: return std::uint32_t(p.position.x);
    case 148: return std::uint32_t(p.position.x >> 32);
    case 152: return std::uint32_t(p.position.y);
    case 156: return std::uint32_t(p.position.y >> 32);
    case 160: return p.shotTicks;
    case 164: return p.animationTicks;
    case 168: return p.graze;
    case 176: return std::uint32_t(p.fastSpeed);
    case 180: return std::uint32_t(p.fastSpeed >> 32);
    case 184: return std::uint32_t(p.fastDiagonal);
    case 188: return std::uint32_t(p.fastDiagonal >> 32);
    case 192: return std::uint32_t(p.slowSpeed);
    case 196: return std::uint32_t(p.slowSpeed >> 32);
    case 200: return std::uint32_t(p.slowDiagonal);
    case 204: return std::uint32_t(p.slowDiagonal >> 32);
    case 208: return std::uint32_t(p.attractionRadius);
    case 212: return std::uint32_t(p.attractionRadius >> 32);
    case 216: return std::uint32_t(p.hitRadius);
    case 220: return std::uint32_t(p.hitRadius >> 32);
    case 224: return p.grazePerOxygen;
    case 228: return p.startingHydrogen;
    case 232: return p.clearTicks;
    case 236: return p.clearBonus;
    default: break;
    }
    static constexpr std::uint32_t endings[9][4]{
        {0xe1bde2cdu, 0xb9a1e7bdu, 0x00000000u, 0x00000000u}, {0xeec3ebcfu, 0xb9a1ecd6u, 0x00000000u, 0x00000000u},
        {0xb3e7f4d1u, 0xb9a1f1d3u, 0x00000000u, 0x00000000u}, {0xc7d0c7c0u, 0xcbd4c4b5u, 0xb9a1afb6u, 0x00000000u},
        {0xf0bbb6c0u, 0xb9a1a8bbu, 0x00000000u, 0x00000000u}, {0xd5c8ecccu, 0xb9a1d5d5u, 0x00000000u, 0x00000000u},
        {0xabb6aed6u, 0xb9a1e7b7u, 0x00000000u, 0x00000000u}, {0xabc9e4b4u, 0xa3baaed6u, 0x0000b9a1u, 0x00000000u},
        {0xc1c9ccc2u, 0xb9a1e2b9u, 0x00000000u, 0x00000000u},
    };
    if (offset >= 72 && offset < 88)
        return endings[w.stage.character * 3 + w.options_context.weapon][(offset - 72) / 4];
    return 0;
}

inline std::uint32_t word(const GameState& w, std::uint32_t address) {
    switch (address) {
    case 0xb43110: return w.replay.cursor;
    case 0xb4310c: return w.replay.mode;
    case 0xb43a08: return w.replay.count;
    case 0xb43108: return w.input.recorded;
    case 0xa74c08: return w.random.cursor();
    case 0xb3e2ec: return w.stage.index;
    case 0xb3e2e8: return w.stage.frame;
    case 0xa77390: return w.stage.part;
    case 0xa733c0: return w.stage.subphase;
    case 0xa78e2c: return w.stage.scene;
    case 0xa73060: return w.dialogue.fields.line;
    case 0xa78e28: return w.music.current_track;
    case 0xa8ce58: return w.menu.outer_scene;
    case 0xa87f20: return w.menu.main_selected;
    case 0xa87f48: return w.stage.scene_phase;
    case 0xa87f50: return w.stage.scene_selection;
    case 0xa7a234: return w.enemies.next_id;
    }
    auto at = [address](const auto& object, std::uint32_t start) {
        std::uint32_t value;
        std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(&object) + (address - start), 4);
        return value;
    };
    if (address - 0xa8cd68 < 240) return playerWord(w, address - 0xa8cd68);
    if (address - 0xa87fe8 <= sizeof(w.enemies.enemies) - 4) return at(w.enemies.enemies, 0xa87fe8);
    if (address - 0xa8e660 <= sizeof(w.projectiles.bullets) - 4) return at(w.projectiles.bullets, 0xa8e660);
    if (address - 0xa87be0 <= sizeof(w.shots.common) - 4) return at(w.shots.common, 0xa87be0);
    if (address - 0xa79090 <= sizeof(w.shots.weapon) - 4) return at(w.shots.weapon, 0xa79090);
    if (address - 0xa758b0 <= sizeof(w.items.items) - 4) return at(w.items.items, 0xa758b0);
    if (address - 0xa8ce60 <= sizeof(w.projectiles.secondary) - 4) return at(w.projectiles.secondary, 0xa8ce60);
    return 0;
}
}
