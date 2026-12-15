#pragma once
#include "simulation/dialogue/Script.hpp"

namespace kaikeidou::dialogue::stage4 {
inline constexpr Line reimu_before[]{
    {Cue::Player, 0, 0, "那个，这是哪里？"},
    {Cue::Wait, 0, keep, "", "", Event::Stage4, 0, true},
    {Cue::Boss, 0, 4, "这里是那里"},
    {Cue::Player, 0, keep, "啊，那里啊"},
    {Cue::Player, 0, keep, "降下大量的雨的是你吗？", "希望你能停下来", Event::Title},
    {Cue::Boss, 1, keep, "雨？是说这片海吗？", "那样的话，是家母大人她们创造的呢"},
    {Cue::Player, 4, keep, "谁啊那是", "在哪里啊"},
    {Cue::Boss, 0, keep, "一直、在那里哦"},
    {Cue::Player, 0, keep, "啊，在那里吗"},
    {Cue::Player, 0, keep, "给我说说她们，对这片大水做点什么啊"},
    {Cue::Boss, 2, keep, "你的意思，是做点什么呢？", "想要它再扩大一点吗？"},
    {Cue::Player, 6, keep, "说快让这片海消失！"},
    {Cue::Boss, 2, keep, "为什么呢。明明创造了如此美妙的深世海"},
    {Cue::Boss, 4, keep, "还孕育出了这么多光辉的生命"},
    {Cue::Player, 6, keep, "你不觉得除了水妖怪也都满得溢出来了吗？"},
    {Cue::Player, 6, keep, "你们到底是什么目的呀", "难道是侵略？"},
    {Cue::Boss, 0, keep, "家母大人是心胸宽广如海的人", "她是决不会做什么加害他人的事情的"},
    {Cue::Player, 6, keep, "你知道这一大片水给多少人添了大麻烦吗？"},
    {Cue::Boss, 0, keep, "大海怎么会给人添麻烦呢", "理解不了"},
    {Cue::Player, 6, keep, "够了！", "我要直接见她，解决这件事！"},
    {Cue::Boss, 0, keep, "你是永远见不到家母大人的", "", Event::None, 8},
    {Cue::Boss, 0, keep, "请在这如梦的深海中永远地彷徨吧"},
    {Cue::Exit},
};

inline constexpr Line marisa_before[]{
    {Cue::Player, 0, 1, "终于到海底了"},
    {Cue::Player, 2, keep, "可是好暗，不知道有什么东西在"},
    {Cue::Wait, 0, keep, "", "", Event::Stage4, 0, true},
    {Cue::Boss, 0, 4, "什么都看不到就是什么都没有"},
    {Cue::Boss, 0, keep, "什么都没有却觉得有什么存在", "", Event::Title},
    {Cue::Boss, 4, keep, "真实是现实的话幻想也是现实", "对真实追根寻底，就能够看到幻想"},
    {Cue::Player, 4, keep, "什么什么？", "自言自语吗？没看见我吗？"},
    {Cue::Boss, 2, keep, "你能看见我吗？"},
    {Cue::Player, 3, keep, "啊，看到了漂亮的蜗牛", "听力好像很好呢"},
    {Cue::Boss, 4, keep, "我可以听见别人听不见的声音", "幻听力世海第一呢"},
    {Cue::Player, 0, keep, "海底没有什么有趣的家伙吗？", "没有的话可就麻烦咯"},
    {Cue::Boss, 0, keep, "喂，我看起来不有趣吗？"},
    {Cue::Player, 3, keep, "要说脸白脸黑，果然还是脸黑吧"},
    {Cue::Boss, 0, keep, "要说颜色的话还是紫色最好", "不觉得它高贵而富于幻想吗？"},
    {Cue::Player, 2, keep, "我不喜欢像紫色这样不祥的颜色"},
    {Cue::Player, 0, keep, "好像没人在，要去更深处看看吗"},
    {Cue::Boss, 0, keep, "前面……", "不能进去"},
    {Cue::Boss, 0, keep, "你会给家母大人和大小姐添麻烦的"},
    {Cue::Player, 4, keep, "哦哦？那些家伙似乎有点意思嘛", "我越来越想进去了诶"},
    {Cue::Boss, 0, keep, "用不着大小姐使用能力", "我来将你击退", Event::None, 8},
    {Cue::Boss, 0, keep, "你，能看见幻之弹幕吗？"},
    {Cue::Exit},
};

inline constexpr Line sanae_before[]{
    {Cue::Player, 2, 2, "到深海了。好黑。好可怕。"},
    {Cue::Player, 0, keep, "但神明是不会为之动摇的"},
    {Cue::Player, 3, keep, "更坦荡点吧！", "更坚强点吧！"},
    {Cue::Wait, 0, keep, "", "", Event::Stage4, 0, true},
    {Cue::Boss, 0, 4, "这儿居然有人类"},
    {Cue::Player, 0, keep, "出现了！", "那个妖怪，和我一战！", Event::Title},
    {Cue::Boss, 2, keep, "又来一个好战的人类呢", "还是说妖怪？"},
    {Cue::Player, 0, keep, "我是神明东风谷早苗！", "前来打倒大雨的犯人！"},
    {Cue::Boss, 1, keep, "大雨…"},
    {Cue::Player, 0, keep, "神奈子大人说犯人在深海里", "也就是说，你就是犯人呢！"},
    {Cue::Boss, 0, keep, "……没错", "我就是降下大雨的罪魁祸首"},
    {Cue::Boss, 0, keep, "你把我打倒是要做什么？"},
    {Cue::Player, 0, keep, "现在马上停止降雨，然后让海消失掉！"},
    {Cue::Boss, 0, keep, "那我做不到"},
    {Cue::Player, 6, keep, "为什么？知道反抗身为神明的我的话会怎样吗？"},
    {Cue::Boss, 1, keep, "怎样？"},
    {Cue::Player, 3, keep, "那样的话，直到死后都会遭到作祟哦"},
    {Cue::Boss, 4, keep, "我好怕怕", "但是呢，我的幻觉好像更可怕呢", Event::None, 8},
    {Cue::Player, 7, keep, "用神明的力量取胜！早苗！"},
    {Cue::Boss, 0, keep, "隔着海面，两边有两个你", "你能知道，哪边是真的吗？"},
    {Cue::Exit},
};

inline constexpr Line reimu_after[]{
    {Cue::Player, 4, 0, "魔理沙和早苗？还有我？", "我是不是做梦了"},
    {Cue::Boss, 3, 4, "我把我创造的幻之弹幕放进了你的梦里哦"},
    {Cue::Player, 7, keep, "真是不嫌麻烦", "因此你才弱呀"},
    {Cue::Boss, 3, keep, "你很强呢", "或许可以成为大小姐的玩伴"},
    {Cue::Boss, 3, keep, "让我带你到海惠堂里去吧"},
    {Cue::Player, 2, keep, "我不是来玩的"},
    {Cue::Exit},
};

inline constexpr Line marisa_after[]{
    {Cue::Player, 4, 1, "灵梦和早苗袭过来了啊"},
    {Cue::Boss, 3, 4, "我通过你的星幽体让你看见了幻觉呢"},
    {Cue::Boss, 3, keep, "你很强呢", "足够做大小姐的对手了"},
    {Cue::Boss, 3, keep, "我带你去海惠堂吧", "来，这边请"},
    {Cue::Player, 1, keep, "是怎样的家伙呢，好期待"},
    {Cue::Exit},
};

inline constexpr Line sanae_after[]{
    {Cue::Player, 3, 2, "我眼前有第二、第三个我！", "终于学会分灵了！"},
    {Cue::Boss, 3, 4, "将幻想映在镜中，就能看见现实", "虽说有点模糊"},
    {Cue::Boss, 3, keep, "不过你很强……", "真的是神明啊"},
    {Cue::Player, 0, keep, "是的我就是神", "快，让雨和海消失吧！"},
    {Cue::Boss, 3, keep, "……其实呢，创造大海的不是我"},
    {Cue::Player, 4, keep, "诶？"},
    {Cue::Boss, 3, keep, "容让我向你介绍家母大人。你既然是神明，", "还是直接跟她对话比较好吧"},
    {Cue::Player, 3, keep, "犯人另有其人呢", "正合我意！"},
    {Cue::Exit},
};
}
