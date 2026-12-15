#pragma once
#include "simulation/dialogue/Script.hpp"

namespace kaikeidou::dialogue::stage1 {
inline constexpr Line reimu_before[]{
    {Cue::Player, 2, 0, "啊，好闷热啊", "这条河有没有深到可以游泳呢？"},
    {Cue::Wait, 0, keep, "", "", Event::Stage1, 0, true},
    {Cue::Boss, 0, 0, "等下"},
    {Cue::Boss, 0, keep, "不来玩吗？"},
    {Cue::Player, 4, keep, "深到可以玩水吗？", "你也来一起凉快凉快吧", Event::Title},
    {Cue::Boss, 2, keep, "不是玩水", "是决一胜负哦"},
    {Cue::Player, 0, keep, "话说刚才见到的不就是你吗", "那个，绿色的猫……不对是狸？"},
    {Cue::Player, 3, keep, "但是那家伙那里的狐狸不是红色的啊"},
    {Cue::Boss, 1, keep, "虽然不知道你在说什么，", "一起来玩吧？"},
    {Cue::Player, 7, keep, "绿色有种不成熟感呢", "你就变成黄叶一样的狐狸色吧"},
    {Cue::Boss, 2, keep, "变成红叶的颜色？", "我又不是鹿"},
    {Cue::Player, 1, keep, "红叶不是那只白色的狗狗吗？"},
    {Cue::Boss, 0, keep, "什么颜色都好，是时候上了！", "", Event::None, 2},
    {Cue::Exit},
};

inline constexpr Line marisa_before[]{
    {Cue::Player, 0, 1, "居然还有这样的河啊", "一定藏着奇怪的家伙"},
    {Cue::Wait, 0, keep, "", "", Event::Stage1, 0, true},
    {Cue::Boss, 0, 0, "那边的人类"},
    {Cue::Boss, 0, keep, "来一决胜负吧"},
    {Cue::Player, 3, keep, "哦，果然奇怪的家伙出现了", "", Event::Title},
    {Cue::Boss, 2, keep, "初次见面就这么失礼", "绝对要打倒你"},
    {Cue::Player, 7, keep, "不是奇怪的家伙是笨蛋狸猫吗"},
    {Cue::Boss, 0, keep, "不是笨蛋狸猫是妖怪狸猫啦"},
    {Cue::Player, 1, keep, "对了，能告诉我一些关于那片海的事吗？"},
    {Cue::Boss, 1, keep, "赢过我就告诉你", "不骗你"},
    {Cue::Player, 0, keep, "这样吗，好啊"},
    {Cue::Boss, 2, keep, "还真从容啊", "我劝你还是做好心理准备哦？", Event::None, 2},
    {Cue::Exit},
};

inline constexpr Line sanae_before[]{
    {Cue::Player, 0, 2, "神奈子大人吩咐我到海里去……"},
    {Cue::Player, 0, keep, "那里到底有什么呢"},
    {Cue::Wait, 0, keep, "", "", Event::Stage1, 0, true},
    {Cue::Boss, 0, 0, "等下"},
    {Cue::Boss, 0, keep, "来玩嘛"},
    {Cue::Player, 1, keep, "万万没想到，竟然是这种貉降的雨啊", "", Event::Title},
    {Cue::Boss, 1, keep, "不是貉是狸啦", "而且降雨不是很容易吗"},
    {Cue::Player, 7, keep, "诶，是吗", "说谎草稿请打得好一点"},
    {Cue::Boss, 2, keep, "我是狸猫这是真的啊"},
    {Cue::Player, 2, keep, "也就是说降雨是撒谎咯"},
    {Cue::Boss, 0, keep, "好，我降给你看看", "先在那个山顶点个火……"},
    {Cue::Player, 6, keep, "喂，给我住手", "妖怪果然很危险呢"},
    {Cue::Boss, 2, keep, "在雨水淅沥的白天里……", "", Event::None, 2},
    {Cue::Boss, 0, keep, "在雨水淅沥的白天里……", "小心狸猫会变身哦！"},
    {Cue::Exit},
};

inline constexpr Line reimu_after[]{
    {Cue::Player, 7, 0, "果然绿色是不成熟呢", "无论人或狸"},
    {Cue::Exit},
};

inline constexpr Line marisa_after[]{
    {Cue::Player, 1, 1, "我早就做好了胜利的觉悟"},
    {Cue::Exit},
};

inline constexpr Line sanae_after[]{
    {Cue::Player, 3, 2, "起风了呢", "是我们的胜利"},
    {Cue::Exit},
};
}
