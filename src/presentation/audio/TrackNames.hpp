#pragma once
#include <cstdint>
#include <string_view>

namespace kaikeidou {
struct MusicTrack {
    std::string_view file;
    std::string_view banner;
};
inline constexpr MusicTrack tracks[] = {{"bgm/bgm00.mp3", "BGM 从水面流淌出的水底"},
                                        {"bgm/bgm10.mp3", "BGM 大洋的风情 ～ Fantastic Sea"},
                                        {"bgm/bgm11.mp3", "BGM 未捕狸时便算壶"},
                                        {"bgm/bgm20.mp3", "BGM 大水团上的眺望"},
                                        {"bgm/bgm21.mp3", "BGM Naruko Stream"},
                                        {"bgm/bgm30.mp3", "BGM 海燕的鸣动 ～ Natural Forecast"},
                                        {"bgm/bgm31.mp3", "BGM 唱歌座头朝天望"},
                                        {"bgm/bgm40.mp3", "BGM 未开拓世界 ～ Inner Space"},
                                        {"bgm/bgm41.mp3", "BGM Submarine幻视幻觉"},
                                        {"bgm/bgm50.mp3", "BGM 两百海里宴正酣 ～ Preyed Feast"},
                                        {"bgm/bgm51.mp3", "BGM 神造人鱼会做化人之梦吗？"},
                                        {"bgm/bgm60.mp3", "BGM 活命之泉"},
                                        {"bgm/bgm61.mp3", "BGM 深海七花 ～ Forgotten Benefit"},
                                        {"bgm/bgm70.mp3", "BGM 的里雅斯特号的足迹"},
                                        {"bgm/bgm71.mp3", "BGM 旅人艾萨克的蝴蝶"},
                                        {"bgm/bgm80.mp3", "BGM 潮汐干涸之时"},
                                        {"bgm/bgm81.mp3", "BGM 海乙女之诗 ～ Cobalt Dream"},
                                        {"bgm/bgm90.mp3", "BGM error"}};

inline constexpr std::string_view trackTitle(std::uint32_t track) {
    return tracks[track].banner.substr(4);
}
}
