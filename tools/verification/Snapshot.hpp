#pragma once
#include "Records.hpp"

#include "game/session/Session.hpp"
#include <cstdint>

namespace kaikeidou::verification {
inline std::uint32_t playerWord(const GameState& w, unsigned offset) {
    static constexpr std::uint32_t endings[9][4]{
        {0xe1bde2cdu, 0xb9a1e7bdu, 0x00000000u, 0x00000000u}, {0xeec3ebcfu, 0xb9a1ecd6u, 0x00000000u, 0x00000000u},
        {0xb3e7f4d1u, 0xb9a1f1d3u, 0x00000000u, 0x00000000u}, {0xc7d0c7c0u, 0xcbd4c4b5u, 0xb9a1afb6u, 0x00000000u},
        {0xf0bbb6c0u, 0xb9a1a8bbu, 0x00000000u, 0x00000000u}, {0xd5c8ecccu, 0xb9a1d5d5u, 0x00000000u, 0x00000000u},
        {0xabb6aed6u, 0xb9a1e7b7u, 0x00000000u, 0x00000000u}, {0xabc9e4b4u, 0xa3baaed6u, 0x0000b9a1u, 0x00000000u},
        {0xc1c9ccc2u, 0xb9a1e2b9u, 0x00000000u, 0x00000000u},
    };
    if (offset >= 72 && offset < 88) return endings[w.stage.loadout.index()][(offset - 72) / 4];
    Record<PlayerState> record;
    record.captureFrom(w.player);
    return record.words[offset / 4];
}

inline std::uint32_t word(const GameSession& run, std::uint32_t address) {
    const auto& w = run.world();
    switch (address) {
    case 0xb43110: return w.replay.cursor;
    case 0xb4310c: return run.playing();
    case 0xb43a08: return run.playing() ? run.data().count : 0;
    case 0xb43108: return w.input.recorded;
    case 0xa74c08: return w.random.cursor();
    case 0xb3e2ec: return w.stage.index;
    case 0xb3e2e8: return w.stage.frame;
    case 0xa77390: return w.stage.part;
    case 0xa733c0: return w.stage.subphase;
    case 0xa78e2c: return unsigned(w.stage.status);
    case 0xa73060: return w.dialogue.fields.line;
    case 0xa78e28: return w.music.current_track;
    case 0xa8ce58: {
        constexpr unsigned values[]{0, 10, 100, 101, 102};
        return values[unsigned(w.screen)];
    }
    case 0xa87f20: return w.menu.selection;
    case 0xa87f48: {
        if (w.stage.running() || w.pause.phase == PausePhase::Fade) return 0;
        const unsigned initial = w.stage.paused() ? 0 : 1;
        if (w.pause.phase == PausePhase::Choose) return initial;
        const unsigned title =
            w.stage.status == BattleStatus::PracticeDefeated || w.stage.status == BattleStatus::PracticeCleared ? 0
                                                                                                                : 1;
        return initial + (w.pause.cursor == title ? 1 : 2);
    }
    case 0xa87f50: return w.pause.cursor;
    case 0xa7a234: return w.enemies.next_id;
    }
    if (address - 0xa8cd68 < 240) return playerWord(w, address - 0xa8cd68);
    std::uint32_t value = 0;
    if (readWord(w.enemies.enemies, address - 0xa87fe8, value)) return value;
    if (readWord(w.projectiles.bullets, address - 0xa8e660, value)) return value;
    if (readWord(w.shots.common, address - 0xa87be0, value)) return value;
    if (readWord(w.shots.weapon, address - 0xa79090, value)) return value;
    if (readWord(w.items.items, address - 0xa758b0, value)) return value;
    if (readWord(w.projectiles.bubbles, address - 0xa8ce60, value)) return value;
    return 0;
}
}
