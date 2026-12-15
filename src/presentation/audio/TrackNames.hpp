#pragma once
#include <array>
#include <cstdint>
#include <string_view>

namespace kaikeidou {
inline constexpr std::array<std::string_view,18> musicBanners{
    "BGM 从水面流淌出的水底",
    "BGM 大洋的风情 ～ Fantastic Sea",
    "BGM 未捕狸时便算壶",
    "BGM 大水团上的眺望",
    "BGM Naruko Stream",
    "BGM 海燕的鸣动 ～ Natural Forecast",
    "BGM 唱歌座头朝天望",
    "BGM 未开拓世界 ～ Inner Space",
    "BGM Submarine幻视幻觉",
    "BGM 两百海里宴正酣 ～ Preyed Feast",
    "BGM 神造人鱼会做化人之梦吗？",
    "BGM 活命之泉",
    "BGM 深海七花 ～ Forgotten Benefit",
    "BGM 的里雅斯特号的足迹",
    "BGM 旅人艾萨克的蝴蝶",
    "BGM 潮汐干涸之时",
    "BGM 海乙女之诗 ～ Cobalt Dream",
    "BGM error"
};

inline constexpr std::string_view trackTitle(std::uint32_t track) {
    return musicBanners[track].substr(4);
}
}
