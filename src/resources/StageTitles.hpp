#pragma once
#include <array>
#include <string_view>

namespace kaikeidou {
inline constexpr std::array<std::string_view, 7> stage_title_paths{
    {"dat/img/board/title0.png", "dat/img/board/title1.png", "dat/img/board/title2_0.png",
     "dat/img/board/title3.png", "dat/img/board/title4.png", "dat/img/board/title5.png",
     "dat/img/board/title6.png"}};
inline constexpr std::array<std::string_view, 6> stage_title_animation_paths{
    {"dat/img/board/title2_0.png", "dat/img/board/title2_1.png", "dat/img/board/title2_2.png",
     "dat/img/board/title2_3.png", "dat/img/board/title2_4.png", "dat/img/board/title2_5.png"}};
inline constexpr std::array<std::string_view, 10> staffPaths{
    "dat/img/ending/staff00.png", "dat/img/ending/staff01.png", "dat/img/ending/staff02.png",
    "dat/img/ending/staff03.png", "dat/img/ending/staff04.png", "dat/img/ending/staff05.png",
    "dat/img/ending/staff06.png", "dat/img/ending/staff07.png", "dat/img/ending/staff08.png",
    "dat/img/ending/staff09.png"};

}
