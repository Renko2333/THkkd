#pragma once
#include "simulation/dialogue/Script.hpp"

namespace kaikeidou::dialogue::stage2 {
inline constexpr Line reimu_before[]{
    {Cue::Player, 3, 0, "这就是海啊", "感觉挺舒服的呢"},
    {Cue::Wait, 0, keep, "", "", Event::Stage2, 0, true},
    {Cue::Boss, 3, 1, "哎呀，红鱼真是好久不见"},
    {Cue::Boss, 2, keep, "刚才的弹幕里也掺了虾吧", "好棒好棒"},
    {Cue::Player, 2, keep, "我可姑且还想继续做人类呢", "", Event::Title},
    {Cue::Boss, 0, keep, "我没怎么吃过人类呢", "你，好吃吗？"},
    {Cue::Player, 2, keep, "我的味道也就一般般吧", "某个人类魔法使好像很好吃的样子"},
    {Cue::Player, 7, keep, "听说绿发的人类相当美味", "这附近是不是有一个？"},
    {Cue::Boss, 2, keep, "总觉得按捺不住了", "我可以尝尝你吗？"},
    {Cue::Player, 3, keep, "那么我告辞了啊", "再见～"},
    {Cue::Boss, 0, keep, "既然逃跑了，你果然很好吃吧"},
    {Cue::Player, 6, keep, "我才不是逃跑", "我是不得不去海里一趟呀"},
    {Cue::Boss, 2, keep, "那么我来帮你！", "", Event::None, 4},
    {Cue::Boss, 2, keep, "欢迎来到深海漩涡大卖场～"},
    {Cue::Exit},
};

inline constexpr Line marisa_before[]{
    {Cue::Player, 0, 1, "宁静的海……", "暴风雨前的宁静吗"},
    {Cue::Wait, 0, keep, "", "", Event::Stage2, 0, true},
    {Cue::Boss, 0, 1, "你呀，着蓝衣飞在碧海上，很难看清呢", "", Event::Title},
    {Cue::Boss, 2, keep, "虽然我也穿着蓝色的衣服就是了"},
    {Cue::Player, 3, keep, "啊，我平常穿的都是黑色的衣服", "蓝色的话比较有那个感觉对吧？"},
    {Cue::Player, 0, keep, "等下，这种事怎样都好", "你知不知道这片海的秘密？"},
    {Cue::Boss, 0, keep, "我想想……"},
    {Cue::Boss, 2, keep, "其实，我有8个姐妹呢"},
    {Cue::Player, 5, keep, "不是想知道关于你的事情", "怎么说呢，我想知道能做很厉害的事的妖怪啥的"},
    {Cue::Boss, 0, keep, "我就是吧，给你看看"},
    {Cue::Player, 2, keep, "你看来就不像能做出啥事来，还是算了"},
    {Cue::Boss, 1, keep, "你都这么说了我就只好给你看看了呢", "", Event::None, 4},
    {Cue::Boss, 2, keep, "一旦被卷入就结束了", "欢迎来到海中的无限楼梯！"},
    {Cue::Exit},
};

inline constexpr Line sanae_before[]{
    {Cue::Player, 0, 2, "终于到大海了", "这里潜藏着怎样的妖怪呢"},
    {Cue::Wait, 0, keep, "", "", Event::Stage2, 0, true},
    {Cue::Boss, 2, 1, "这样的妖怪哦～"},
    {Cue::Player, 5, keep, "嗯，好一般……"},
    {Cue::Player, 5, keep, "没有显眼的饰物，", "发型也像个笨蛋一样"},
    {Cue::Player, 3, keep, "相貌平平找不到要表扬哪里呢", "", Event::Title},
    {Cue::Boss, 1, keep, "哈哈……是吗？", "我很喜欢这样呢……"},
    {Cue::Player, 7, keep, "要更注意仪容仪表啊"},
    {Cue::Boss, 1, keep, "啊，嗯"},
    {Cue::Player, 0, keep, "那么失陪了"},
    {Cue::Boss, 3, keep, "等下，出口伤人之后", "就想开溜？", Event::None, 4},
    {Cue::Boss, 2, keep, "就在弹幕中看看", "我这愤怒的涡卷吧！"},
    {Cue::Exit},
};

inline constexpr Line reimu_after[]{
    {Cue::Player, 2, 0, "被卷入漩涡是不是会更舒服呢"},
    {Cue::Exit},
};

inline constexpr Line marisa_after[]{
    {Cue::Player, 2, 1, "海里难道没有厉害的家伙吗", "有点可惜"},
    {Cue::Exit},
};

inline constexpr Line sanae_after[]{
    {Cue::Player, 0, 2, "那么，向海面更远处去看看吧"},
    {Cue::Exit},
};
}
