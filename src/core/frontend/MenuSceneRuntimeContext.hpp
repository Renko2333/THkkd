#pragma once
#include "game/menu/TitleState.hpp"
namespace kaikeidou {
struct MenuSceneRuntimeContext {
    struct {
        std::uint32_t practice_selected = 0, weapon = 0;
    } selection;
    MenuTitleReturnContext title;
    std::array<std::uint32_t, 256> keyboard_counts{};
    std::array<std::uint32_t, 16> logical_input{};
};
}
