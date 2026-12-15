#pragma once

#include "GameState.hpp"
#include <cstdint>
#include <cstring>

namespace kaikeidou::verification {
inline std::uint32_t word(const GameState& w, std::uint32_t address) {
    switch (address) {
        case 0xb43110: return w.replay.cursor;
        case 0xb4310c: return w.replay.mode;
        case 0xb43a08: return w.replay.count;
        case 0xb43108: return w.fire.replay_buttons;
        case 0xa74c08: return w.random.cursor();
        case 0xb3e2ec: return w.lifecycle.stage;
        case 0xb3e2e8: return w.patterns.game_frame;
        case 0xa77390: return w.lifecycle.part;
        case 0xa733c0: return w.lifecycle.subphase;
        case 0xa78e2c: return w.lifecycle.scene;
        case 0xa73060: return w.fire.fire_lock;
        case 0xa78e28: return w.music.current_track;
        case 0xa8ce58: return w.menu.outer_scene;
        case 0xa87f20: return w.menu.main_selected;
        case 0xa87f48: return w.menu.phase;
        case 0xa87f50: return w.lifecycle.scene_selection;
        case 0xa7a234: return w.enemies.next_id;
    }
    auto at = [address](const auto& object, std::uint32_t start) {
        std::uint32_t value;
        std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(&object) + (address - start), 4);
        return value;
    };
    if (address - 0xa8cd68 <= sizeof(w.player) - 4) return at(w.player, 0xa8cd68);
    if (address - 0xa87fe8 <= sizeof(w.enemies.enemies) - 4) return at(w.enemies.enemies, 0xa87fe8);
    if (address - 0xa8e660 <= sizeof(w.projectiles.bullets) - 4) return at(w.projectiles.bullets, 0xa8e660);
    if (address - 0xa87be0 <= sizeof(w.shots.common) - 4) return at(w.shots.common, 0xa87be0);
    if (address - 0xa79090 <= sizeof(w.shots.weapon) - 4) return at(w.shots.weapon, 0xa79090);
    if (address - 0xa758b0 <= sizeof(w.items.items) - 4) return at(w.items.items, 0xa758b0);
    if (address - 0xa8ce60 <= sizeof(w.projectiles.secondary) - 4) return at(w.projectiles.secondary, 0xa8ce60);
    return 0;
}
}
