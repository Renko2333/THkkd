#pragma once
#include "game/menu/TitleState.hpp"
namespace kaikeidou {
struct MenuSceneRuntimeContext {
    MenuTitleReturnContext title;
    std::array<std::uint32_t, 256> keyboard_counts{};
    std::array<std::uint32_t, 16> logical_input{};
};
}
