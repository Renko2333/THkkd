#pragma once
#include "simulation/item/ItemKind.hpp"
#include "simulation/boss/BossId.hpp"
#include "simulation/effects/Sound.hpp"
#include "simulation/background/Scenery.hpp"
#include <array>
#include <cstdint>

namespace kaikeidou {
struct GameAssets {
    using Handle = std::uint32_t;
    std::array<Handle, 4> boardFrame{};
    Handle focusRing{};
    std::array<Handle, 2> spellResult{};
    Handle dialoguePanel{};
    Handle enemyMarker{};
    std::array<Handle, static_cast<unsigned>(Scenery::Count)> scenery{};
    Handle backdrop(Scenery image) const { return scenery[static_cast<unsigned>(image)]; }
    std::array<Handle, 10> staff{};
    std::array<Handle, 7> stageTitles{};
    std::array<Handle, 6> stageThreeTitle{};
    Handle lifeStar{};
    Handle bombStar{};
    std::array<Handle, 2> oxygenBar{};
    std::array<Handle, 2> hydrogenBar{};
    std::array<std::array<Handle, 4>, 30> projectiles{};
    std::array<std::array<Handle, 12>, 3> players{};
    std::array<Handle, 3> primaryShots{};
    std::array<std::array<Handle, 3>, 3> weaponShots{};
    std::array<std::array<Handle, 3>, 3> options{};
    std::array<std::array<Handle, 3>, 3> bombs{};
    std::array<std::array<Handle, 4>, 6> enemies{};
    std::array<std::array<Handle, 16>, 9> bosses{};
    std::array<std::array<Handle, 5>, unsigned(BossId::Count)> bossPortraits{};
    std::array<Handle, 2> bossMarkers{};
    std::array<Handle, 7> bossNames{};
    std::array<std::array<Handle, 8>, 3> playerPortraits{};
    std::array<Handle, unsigned(ItemKind::Count)> items{};
    std::array<std::array<Handle, 5>, 3> endings{};
    std::array<Handle, 5> menuObjects{};
    std::array<Handle, 6> difficulties{};
    std::array<Handle, unsigned(SoundCue::Count)> sounds{};
    std::array<Handle, 17> fonts{};
};
}
