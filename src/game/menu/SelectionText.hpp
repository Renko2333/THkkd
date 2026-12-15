#pragma once
#include <array>
#include <string_view>

namespace kaikeidou {
struct WeaponDescription {
    std::string_view name, shot, spell;
};
struct PilotDescription {
    std::string_view name, ability, bonus;
    std::array<WeaponDescription, 3> weapons;
};

inline constexpr std::array<PilotDescription, 3> pilots{{
    {"博丽 灵梦", "特技：被弹bomb允许时间长", "　　　氧点容易增加", {{
        {"前方集中装备", "Shot:「红外线探测器」", "Spellcard:赤符「红外结界」"},
        {"自动瞄准装备", "Shot:「诱导激光校准」", "Spellcard:朱符「梦想妙朱」"},
        {"无限花序装备", "Shot:「绯红之焰」", "Spellcard:绯符「阴阳绯玉」"},
    }}},
    {"雾雨 魔理沙", "特技：道具回收范围大", "　　　氢点容易增加", {{
        {"尾随配置装备", "Shot:「星之印记」", "Spellcard:青符「天狼星的运动」"},
        {"光速贯通装备", "Shot:「星座激光」", "Spellcard:蓝符「湛蓝火花」"},
        {"方向调整装备", "Shot:「天空照明」", "Spellcard:苍符「苍天日照」"},
    }}},
    {"东风谷 早苗", "特技：主枪射击威力高", "　　　miss时容易回复power值", {{
        {"广狭二重装备", "Shot:「神奈子大人的神德」", "Spellcard:绿符「春之东风」"},
        {"超广范围装备", "Shot:「诹访子大人的铁轮」", "Spellcard:翠符「翡翠色之海」"},
        {"热核炸弹装备", "Shot:「海底太阳」", "Spellcard:碧符「碧绿闪光」"},
    }}},
}};

inline constexpr std::array<std::string_view, 8> opponents{
    "须佐乃森木叶", "涡岛鸣子", "雨津海遥", "水无月燕", "深堂香澄", "八百比惠", "八百比海琴", "观福宫()70]-[!|v|￡"
};

inline constexpr std::array<std::string_view, 17> music_notes{
    "标题画面的主题曲。",
    "1面的主题曲。",
    "须佐乃森木叶的主题曲。",
    "2面的主题曲。",
    "涡岛鸣子的主题曲。",
    "3面的主题曲。",
    "水无月燕的主题曲。",
    "4面的主题曲。",
    "深堂香澄的主题曲。",
    "5面的主题曲。",
    "八百比惠的主题曲。",
    "6面的主题曲。",
    "八百比海琴的主题曲。",
    "Extra面的主题曲。",
    "观福宫()70]-[!|v|￡的主题曲。",
    "ED的主题曲。",
    "职员表的主题曲。"
};
}
