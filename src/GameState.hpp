#pragma once
#include "simulation/BattleWorld.hpp"
#include "core/frontend/MenuSceneRuntimeContext.hpp"
#include "resources/GameAssets.hpp"

namespace kaikeidou {
struct GameStartEntryGaps {
    ObjectRecord<56> resource_reals_tail;    // A73468..A7349F。
    ObjectRecord<24> resource_integers_tail; // A75840..A75857。
    ObjectRecord<64> pattern_reals_tail;     // A87EB0..A87EEF；随后16字节直接别名enemy_prefix。
    std::uint32_t boss_a7ea4c = 0, boss_a7ea54 = 0, boss_a7eb44 = 0;
    ObjectRecord<52> boss_a7ea64; // A7EA64..A7EA97。
    ObjectRecord<80> boss_a7eba8; // A7EBA8..A7EBF7；下一地址为SaveData.options。
};
struct ReplayState {
    std::uint32_t mode = 0, cursor = 0, count = 0;
    bool ended = false;
};

struct GameState : BattleWorld {
    MusicPresentationContext music;
    GameAssets assets;
    SaveData savedata;
    MenuStartContext menu;
    MenuSceneRuntimeContext scene;
    ReplayState replay;
    GameStartEntryGaps gaps;
};
}
