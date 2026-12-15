#pragma once
#include "simulation/dialogue/Script.hpp"

namespace kaikeidou::dialogue::stage5 {
inline constexpr Line reimu_mid[]{
    {Cue::Boss, 0, 5, "啊拉，你是哪位？"},
    {Cue::Player, 7, 0, "前来打倒你们的巫女哦"},
    {Cue::Boss, 0, keep, "这样啊。请回吧？"},
    {Cue::Exit},
};

inline constexpr Line marisa_mid[]{
    {Cue::Boss, 0, 5, "啊拉，你是哪位？"},
    {Cue::Player, 7, 1, "普通的魔法使，雾雨魔理沙！"},
    {Cue::Boss, 0, keep, "这样啊。请回吧？"},
    {Cue::Exit},
};

inline constexpr Line sanae_mid[]{
    {Cue::Boss, 0, 5, "啊拉，你是哪位？"},
    {Cue::Player, 7, 2, "山上的神明！东风谷早苗哦！"},
    {Cue::Boss, 0, keep, "这样啊。请回吧？"},
    {Cue::Exit},
};

inline constexpr Line reimu_before[]{
    {Cue::Boss, 0, 5, "侵入住宅罪"},
    {Cue::Player, 3, 0, "啊，这里是家吗", "你是哪位？", Event::Title},
    {Cue::Boss, 0, keep, "在海惠堂工作的妹抖哦"},
    {Cue::Player, 0, keep, "妹抖？好像在哪里听过呢"},
    {Cue::Boss, 1, keep, "因为侍奉母亲大人所以被称呼为「Mermaid」", "（美人鱼）"},
    {Cue::Player, 4, keep, "妈妈的妹抖叫Mermaid？", "那么，恶魔的妹抖是？"},
    {Cue::Boss, 3, keep, "「魔-妹抖」？"},
    {Cue::Player, 7, keep, "你能够让时间停止或者减慢吗？"},
    {Cue::Boss, 0, keep, "你现在走进的回廊，能让游泳者的时间", "向前推进"},
    {Cue::Boss, 0, keep, "母亲大人创造的妖精，通过这回廊后", "就可以独当一面了呢"},
    {Cue::Player, 7, keep, "大人身子小孩脑袋的笨蛋妖精吗？"},
    {Cue::Boss, 0, keep, "不不不，只是在这廊下（Rouka）学习", "世界的残酷哦"},
    {Cue::Boss, 1, keep, "老化,嚧迦(皆读若Rouka)，亦即时间与空间，于", "廊下可知也"},
    {Cue::Player, 0, keep, "哎呀，是那么聪明的妖精吗"},
    {Cue::Player, 2, keep, "不过妖精什么的，为了氧气和水我打倒了许多。", "海里没法呼吸呢"},
    {Cue::Boss, 2, keep, "这次是杀人罪？", "连深海也危险了……"},
    {Cue::Player, 5, keep, "危险的是你吧？", "我听说创造这片海的人是这个家的首领呢"},
    {Cue::Player, 0, keep, "是「母亲大人」吧？", "她现在在哪里呀"},
    {Cue::Boss, 3, keep, "咦，她不是一直在那里吗"},
    {Cue::Player, 6, keep, "所以，快告诉我那里是哪里啊！"},
    {Cue::Boss, 0, keep, "随意对待生命，也不爱大海，这样的人类比起海", "更适合冥土（Meido）呢", Event::None, 10},
    {Cue::Boss, 0, keep, "在诅咒的歌声中向地下沉去，化作虚幻的泡沫被", "上天召去，你要哪个？"},
    {Cue::Exit},
};

inline constexpr Line marisa_before[]{
    {Cue::Boss, 0, 5, "不要在别人家里乱闹啊"},
    {Cue::Player, 3, 1, "妖精掉落水和空气真是有趣呢"},
    {Cue::Boss, 0, keep, "你明明是魔法使，却不能在水里呼吸呢"},
    {Cue::Player, 0, keep, "但我可以在空中飞啊"},
    {Cue::Player, 0, keep, "那么，你是谁？", "", Event::Title},
    {Cue::Boss, 1, keep, "在海惠堂工作的海之妹抖", "简称「Mermaid」哦"},
    {Cue::Player, 4, keep, "刚刚那个家伙称呼为大小姐的家伙吗？", "总觉得和想象中不一样呢"},
    {Cue::Boss, 0, keep, "真抱歉呢", "再怎么说我也是妹抖的领导呀"},
    {Cue::Player, 0, keep, "那个紫蜗牛也是妹抖的一员吗？"},
    {Cue::Boss, 3, keep, "香澄？", "香澄不是妹抖。她无职(Mushoku)"},
    {Cue::Player, 0, keep, "无色(Mushoku)啊.确实透明"},
    {Cue::Player, 1, keep, "那么，创造这片海的也是你吗？"},
    {Cue::Boss, 0, keep, "是母亲大人和公主大人", "嘛，不过我也帮了忙"},
    {Cue::Player, 1, keep, "告诉我创造大海的方法吧？", "盐我有"},
    {Cue::Boss, 0, keep, "商业机密"},
    {Cue::Boss, 3, keep, "为什么你会想创造大海呢"},
    {Cue::Player, 3, keep, "你不觉得在海里游泳很有趣吗？"},
    {Cue::Boss, 2, keep, "不要开玩笑好么？"},
    {Cue::Boss, 2, keep, "我们有着明确的目的欸！"},
    {Cue::Boss, 0, keep, "带着半是玩闹的想法创造大海，母亲大人和我", "是绝对不会允许的！", Event::None, 10},
    {Cue::Boss, 0, keep, "在人生最后的盛大舞台上，竭力舞蹈吧！"},
    {Cue::Exit},
};

inline constexpr Line sanae_before[]{
    {Cue::Boss, 0, 5, "你从刚才开始就在一个劲儿地打倒妖精吧", "就这也好意思自称神明？"},
    {Cue::Player, 3, 2, "代替氧气瓶不错呢", "幻想乡里的海最适合潜水了", Event::Title},
    {Cue::Boss, 0, keep, "只呼吸氧气的话很快就会氧中毒的哦"},
    {Cue::Player, 3, keep, "还从妖精桑那里得到了水哦", "在海里喝淡水真是奢侈"},
    {Cue::Boss, 3, keep, "哎呀，你觉得那是水吗？"},
    {Cue::Player, 4, keep, "那么，是开水？"},
    {Cue::Boss, 3, keep, "一氧化二氢。是剧毒呢。"},
    {Cue::Boss, 3, keep, "眼看你的身体就要生锈风化了"},
    {Cue::Player, 4, keep, "毒…？"},
    {Cue::Player, 2, keep, "这么一说，好像有点胸闷"},
    {Cue::Player, 2, keep, "创造有毒的妖精什么的……", "难道这大海和大雨也有毒？"},
    {Cue::Boss, 1, keep, "谁知道呢", "至少对我们来说是天堂哦"},
    {Cue::Player, 7, keep, "有毒也好没毒也罢，雨和海很让人困扰", "请马上让这片大水消失！"},
    {Cue::Boss, 0, keep, "大海是我们的母亲哦", "蔑视它是绝对不行的"},
    {Cue::Boss, 3, keep, "你也是爹生娘养的吧？"},
    {Cue::Player, 7, keep, "只是不是海呢"},
    {Cue::Boss, 3, keep, "天与地…要是这样倒挺有趣"},
    {Cue::Player, 0, keep, "…"},
    {Cue::Player, 0, keep, "…", "不能一直这么扯下去了"},
    {Cue::Player, 0, keep, "停止大雨，还天空鲜红的阳光！", "干涸大海，还大地翠绿的草木！"},
    {Cue::Boss, 0, keep, "那么，我就让你的脸色变成比大海更美丽的", "铁青色吧", Event::None, 10},
    {Cue::Boss, 0, keep, "厌恶大海的人类，就在冰冷的岩石上干涸", "而终吧！"},
    {Cue::Exit},
};

inline constexpr Line reimu_after[]{
    {Cue::Player, 0, 0, "那么，快点带我去见你的「母亲大人」吧"},
    {Cue::Boss, 4, 5, "呜，再来一次！再来一次嘛！"},
    {Cue::Player, 6, keep, "说什么蠢话！"},
    {Cue::Boss, 4, keep, "好好！是那边！那边！", "快点去吧！"},
    {Cue::Player, 1, keep, "那么多谢啦，输掉的小妹抖"},
    {Cue::Boss, 4, keep, "……"},
    {Cue::Boss, 4, keep, "……我一定会报仇的"},
    {Cue::Exit},
};

inline constexpr Line marisa_after[]{
    {Cue::Player, 0, 1, "那么，告诉我创造大海的方法"},
    {Cue::Boss, 4, 5, "为什么我会输给了这样的人啊？"},
    {Cue::Boss, 4, keep, "为什么……"},
    {Cue::Player, 0, keep, "说起来，你的「母亲大人」在哪里呢？"},
    {Cue::Player, 1, keep, "总之先沿着回廊前进吧"},
    {Cue::Boss, 4, keep, "母亲大人,公主大人,给我个报仇的机会…"},
    {Cue::Exit},
};

inline constexpr Line sanae_after[]{
    {Cue::Player, 1, 2, "被泡泡包着，总觉得更有精神了呢"},
    {Cue::Boss, 4, 5, "竟然输给了这样的人……"},
    {Cue::Boss, 4, keep, "好不甘…"},
    {Cue::Player, 0, keep, "啊，对了，还没找到犯人呢"},
    {Cue::Player, 0, keep, "好像不是这只人鱼，再往那边看看吧"},
    {Cue::Boss, 4, keep, "我总有一天要雪耻……"},
    {Cue::Exit},
};

inline constexpr Line interlude20[]{
    {Cue::Bubble, 0, keep, "快点进泡泡里啦！", "出了泡泡就会死哦！"},
    {Cue::Bubble, 0, keep, "泡泡外面没有空气，你知道的吧？", "快点进泡泡里啦！"},
    {Cue::Bubble, 0, keep, "泡泡外面没有空气，你知道的吧？", "快点进泡泡里啦！"},
};

inline constexpr Line interlude21[]{
    {Cue::Bubble, 0, keep, "快点进泡泡里啦！", "你还在等什么呀！"},
    {Cue::Bubble, 0, keep, "没什么可怕的呀？", "快点进泡泡里啦！"},
    {Cue::Bubble, 0, keep, "没什么可怕的呀？", "快点进泡泡里啦！"},
};

inline constexpr Line interlude22[]{
    {Cue::Bubble, 0, keep, "快点进泡泡里啦！", "休息什么的真卑鄙！0"},
    {Cue::Bubble, 0, keep, "莫非是对水流看醉了吗？", "泡泡里面更好玩，快进来吧！"},
    {Cue::Bubble, 0, keep, "莫非是对水流看醉了吗？", "泡泡里面更好玩，快进来吧！"},
};

inline constexpr Line interlude23[]{
    {Cue::Bubble, 0, keep, "快点进泡泡里啦！", "我可要自己开始了哦？"},
    {Cue::Bubble, 0, keep, "泡泡外面就像是宇宙一样", "不想死的话就赶紧进泡泡里面！"},
    {Cue::Bubble, 0, keep, "泡泡外面就像是宇宙一样", "不想死的话就赶紧进泡泡里面！"},
};
}
