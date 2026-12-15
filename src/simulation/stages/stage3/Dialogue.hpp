#pragma once
#include "simulation/dialogue/Script.hpp"

namespace kaikeidou::dialogue::stage3 {
inline constexpr Line reimu_before[]{
    {Cue::Player, 0, 0, "差不多该潜到海里了……唔哇谁啊你"},
    {Cue::Boss, 0, 3, "那边的那位，赶快回去", "", Event::Title, 6},
    {Cue::Boss, 1, keep, "不久天就要黑了，海上也会一片白", "就算你穿着醒目的红衣服也没有用"},
    {Cue::Player, 7, keep, "在海里的话就没有关系了呢", "再见咯"},
    {Cue::Boss, 2, keep, "笨蛋", "那任务真的这么重要吗"},
    {Cue::Player, 0, keep, "不去的话会被那家伙训的哦", "况且，我本人也有点想试试看游泳呢"},
    {Cue::Boss, 0, keep, "为了减少增加过多的个体数而去自己送命", "这算聪明还是蠢呢"},
    {Cue::Player, 2, keep, "等下，我不是要去自杀什么的啊", "另外人类和妖怪都没有增加啊"},
    {Cue::Boss, 1, keep, "在陆地上的你当然不知道啦", "现在的幻想乡，迎来了婴儿潮"},
    {Cue::Boss, 1, keep, "海中充满了危险的妖怪之类", "不是人类该去的地方"},
    {Cue::Boss, 2, keep, "人类小孩就老实地待在地上乱爬吧！"},
    {Cue::Exit},
};

inline constexpr Line marisa_before[]{
    {Cue::Player, 3, 1, "呜呼——", "在海里游泳还是第一次"},
    {Cue::Boss, 1, 3, "停下", "", Event::None, 6},
    {Cue::Player, 4, keep, "嗯？", "怎么？", Event::Title},
    {Cue::Boss, 1, keep, "不久后会有暴雨与巨浪向你袭来", "趁现在撤退吧"},
    {Cue::Player, 6, keep, "你可够自以为是的啊", "天空这么晴朗没问题的吧"},
    {Cue::Boss, 0, keep, "有多少生命是被我的预知拯救的……", "我可没数过呢"},
    {Cue::Player, 0, keep, "我要潜进海里去了", "所以雨或浪都无关紧要"},
    {Cue::Player, 7, keep, "证毕，预言没实现呢"},
    {Cue::Boss, 2, keep, "…"},
    {Cue::Boss, 2, keep, "…", "那么，就让我代替海浪袭击你吧！"},
    {Cue::Boss, 2, keep, "不要太小看浪涛啊！"},
    {Cue::Exit},
};

inline constexpr Line sanae_before[]{
    {Cue::Player, 0, 2, "说起来穿着泳装来就好了"},
    {Cue::Boss, 1, 3, "不要在海里游泳", "", Event::Title, 6},
    {Cue::Boss, 0, keep, "你会遭遇猛烈的暴风雨的", "还有大海啸"},
    {Cue::Player, 3, keep, "现在天不是晴着嘛", "晴天里是不会遇上骤雨的"},
    {Cue::Player, 7, keep, "而且我是山上的神明", "无论是风是雨都不会输的"},
    {Cue::Boss, 1, keep, "……随你喜欢吧", "如果被大量妖怪袭击也无所谓的话"},
    {Cue::Player, 4, keep, "水母妖怪吗", "那倒是挺痛的"},
    {Cue::Boss, 0, keep, "现在的海底，正不断地滋生着妖怪", "原因不明"},
    {Cue::Player, 3, keep, "妖怪退治的话请交给我吧", "顺带把你一道打倒"},
    {Cue::Boss, 2, keep, "山上的人类", "不要太小看海为好！"},
    {Cue::Player, 3, keep, "你才是，不要小看山上的神明！"},
    {Cue::Exit},
};

inline constexpr Line reimu_after[]{
    {Cue::Player, 0, 0, "咦，放晴了呢", "刚才的那是犯人吗？不会吧"},
    {Cue::Exit},
};

inline constexpr Line marisa_after[]{
    {Cue::Player, 3, 1, "噢噢，浪涛确实不甜呢", "刚才的弹幕也好咸"},
    {Cue::Exit},
};

inline constexpr Line sanae_after[]{
    {Cue::Player, 0, 2, "海尝起来真咸", "也滋生了很多乌贼妖怪吧"},
    {Cue::Player, 0, keep, "…"},
    {Cue::Player, 2, keep, "…", "有点可怕呢"},
    {Cue::Exit},
};

inline constexpr Line midboss[]{
    {Cue::Boss, 0, 2, "嗯…"},
    {Cue::Boss, 0, keep, "海上的藻屑？"},
    {Cue::Exit},
};
}
