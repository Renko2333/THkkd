#include "ending.h"
#include "../graphics-wrappers/graphics.h"
#include <DxLib.h>
#include <string.h>

void drawEndingStory()
{
    if(CheckStatePadOrKey(configpad.shot)==1)
    {
        ending.frame=0;
        ending.line++;
    }
    if(ending.frame++==0)
    {
        switch(ending.storyKind)
        {
        case 0:
            switch(ending.line)
            {
            case 0:
                strcpy(ending.text[0],"博霊神社。");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 1:
                strcpy(ending.text[1],"幻想郷の東にひっそりと佇む小さな神社である。");
                ending.color[1]=GetColor(8,8,8);
                break;
            case 2:
                strcpy(ending.text[2],"ちゃっかりと海の家としても営業中である。");
                ending.color[2]=GetColor(8,8,8);
                break;
            case 3:
                strcpy(ending.text[0],"霊夢　「くそう、なかなか売れないわね。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(230,50,50);
                break;
            case 4:
                strcpy(ending.text[1],"　　　　ちょっと海から遠すぎたかしら」");
                ending.color[1]=GetColor(230,50,50);
                break;
            case 5:
                strcpy(ending.text[0],"霊夢　「なんとか河童達から原価分は奪わないと。");
                strcpy(ending.text[1],"");
                break;
            case 6:
                strcpy(ending.text[1],"　　　　いらっしゃーい、いろいろあるから何か買ってー。");
                break;
            case 7:
                strcpy(ending.text[2],"　　　　料金はそのままお賽銭箱へー」");
                ending.color[2]=GetColor(230,50,50);
                break;
            case 8:
                strcpy(ending.text[0],"あの後、海は減少、幻想郷の容量オーバーは免れ、");
                strcpy(ending.text[1],"膨らんでいた結界は元の大きさに戻った。");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(8,8,8);
                ending.color[1]=GetColor(8,8,8);
                break;
            case 9:
                strcpy(ending.text[2],"そして海は湖程度の大きさとなった（深さは別）。");
                ending.color[2]=GetColor(8,8,8);
                break;
            case 10:
                ending.picture++;
                strcpy(ending.text[0],"恵　　「あら、こんな離れた所で何やってるの？」");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(240,120,10);
                break;
            case 11:
                strcpy(ending.text[1],"霊夢　「魚に売るものなんて無いわよ。");
                ending.color[1]=GetColor(230,50,50);
                break;
            case 12:
                strcpy(ending.text[2],"　　　　それともあんた浮き輪食べるの？」");
                ending.color[2]=GetColor(230,50,50);
                break;
            case 13:
                strcpy(ending.text[3],"恵　　「そんなわけ無いでしょ、海の反逆者共の生活の下見よ」");
                ending.color[3]=GetColor(240,120,10);
                break;
            case 14:
                strcpy(ending.text[0],"霊夢　「反逆者って…」");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(230,50,50);
                break;
            case 15:
                strcpy(ending.text[1],"恵　　「そうでしょう？母なる海を捨てた者達。だから反逆者」");
                ending.color[1]=GetColor(240,120,10);
                break;
            case 16:
                strcpy(ending.text[2],"霊夢　「あんた池でもずっと地上の生物を憎んでいたのね。");
                ending.color[2]=GetColor(230,50,50);
                break;
            case 17:
                strcpy(ending.text[3],"　　　　それで海になったからちょっと鼻が高くなったと」");
                ending.color[3]=GetColor(230,50,50);
                break;
            case 18:
                strcpy(ending.text[0],"霊夢　「ところで海が減少した理由って知ってる？");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(230,50,50);
                break;
            case 19:
                strcpy(ending.text[1],"　　　　雨にもならないで水かさだけ減っていったわ。」");
                ending.color[1]=GetColor(230,50,50);
                break;
            case 20:
                strcpy(ending.text[0],"恵　　「お母様のご友人が海を減らしましたの。");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(240,120,10);
                break;
            case 21:
                strcpy(ending.text[1],"　　　　その方にかかれば物を消したり増やしたり、");
                strcpy(ending.text[2],"　　　　鉱脈や温泉を掘り当てる事だって出来るわ」");
                ending.color[1]=GetColor(240,120,10);
                ending.color[2]=GetColor(240,120,10);
                break;
            case 22:
                ending.picture++;
                strcpy(ending.text[0],"霊夢　「ちょっと待って！増やしたり出来るって！？それに鉱脈！？");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(230,50,50);
                break;
            case 23:
                strcpy(ending.text[1],"　　　　もしかしてお金とかお酒とか増やし放題なんじゃない！？」");
                ending.color[1]=GetColor(230,50,50);
                break;
            case 24:
                strcpy(ending.text[2],"恵　　「造作も無いわね」");
                ending.color[2]=GetColor(240,120,10);
                break;
            case 25:
                strcpy(ending.text[3],"霊夢　「行くわよ！その人に会いに！さぁ！案内頼むわよ！」 ");
                ending.color[3]=GetColor(230,50,50);
                break;
            case 26:
                strcpy(ending.text[0],"海が出来た原因より金と酒に目のくらんだ霊夢は、");
                strcpy(ending.text[1],"また暗い黒い海へと潜っていく。");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(8,8,8);
                ending.color[1]=GetColor(8,8,8);
                break;
            case 27:
                strcpy(ending.text[2],"強欲な者は大抵ひどい目に会う。");
                ending.color[2]=GetColor(8,8,8);
                break;
            case 28:
                strcpy(ending.text[3],"霊夢はその内の一人となるのだろうか。");
                ending.color[3]=GetColor(8,8,8);
                break;
            case 29:
                strcpy(ending.text[0],"恵はいやいや案内役を受け入れたが、");
                strcpy(ending.text[1],"本人自体暇だったので実のところ結構楽しんでいたりする。");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(8,8,8);
                ending.color[1]=GetColor(8,8,8);
                break;
            case 30:
                strcpy(ending.text[2],"　GOOD ENDING 強欲は金に溺れる");
                strcpy(ending.text[3],"　おめでとう！　霊夢クリア　(EXモードもどうぞ)");
                ending.color[2]=GetColor(40,160,10);
                ending.color[3]=GetColor(40,160,10);
                break;
            case 31:
                ending.fade=1;
                break;
            }
            break;
        case 1:
            switch(ending.line)
            {
            case 0:
                strcpy(ending.text[0],"夕暮れの博霊神社");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 1:
                strcpy(ending.text[1],"やっとの事で陸地にたどり着いた霊夢は満身創痍だった。");
                ending.color[1]=GetColor(8,8,8);
                break;
            case 2:
                strcpy(ending.text[0],"雨は止み多少は結界の崩壊は峠を越えたが、まだ危険値だった。");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 3:
                strcpy(ending.text[0],"霊夢　「あー、駄目ね。やっぱり空と海とじゃ勝手が違うわね。");
                ending.color[0]=GetColor(230,50,50);
                break;
            case 4:
                strcpy(ending.text[1],"　　　　まずは足からイメージトレーニングね」");
                ending.color[1]=GetColor(230,50,50);
                break;
            case 5:
                ending.picture++;
                strcpy(ending.text[0],"水桶を水に浸しながらそのまま霊夢は後ろに倒れた。");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 6:
                strcpy(ending.text[0],"霊夢　「あと海の底は冷たくて寒かったからアイスもあればいいわね」");
                ending.color[0]=GetColor(230,50,50);
                break;
            case 7:
                strcpy(ending.text[0],"隣で見ていた紫も呆れ顔でどこかへ行ってしまった。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 8:
                strcpy(ending.text[1],"しかし霊夢は、だらけながらもちゃんと策略は練っていた。");
                ending.color[1]=GetColor(8,8,8);
                break;
            case 9:
                strcpy(ending.text[2],"　BAD ENDING");
                strcpy(ending.text[3],"　次はコンテニューしないでクリアしてみよう！");
                ending.color[2]=GetColor(40,160,10);
                ending.color[3]=GetColor(40,160,10);
                break;
            case 10:
                ending.fade=1;
                break;
            }
            break;
        case 2:
            switch(ending.line)
            {
            case 0:
                strcpy(ending.text[0],"海恵堂。");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 1:
                strcpy(ending.text[1],"深い海の底にある立派なお屋敷。");
                ending.color[1]=GetColor(8,8,8);
                break;
            case 2:
                strcpy(ending.text[2],"ここまでは太陽光が届かず、ネオンのような発光体が怪しく本殿を彩る。");
                ending.color[2]=GetColor(8,8,8);
                break;
            case 3:
                strcpy(ending.text[0],"魔理沙「いやー、広いけど窮屈だなここは。息苦しいぜ。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(50,50,240);
                break;
            case 4:
                strcpy(ending.text[1],"　　　　海について知りたいなら海にいる者に聞け、ってね。");
                ending.color[1]=GetColor(50,50,240);
                break;
            case 5:
                strcpy(ending.text[2],"　　　　おーい誰かいるかー？」");
                ending.color[2]=GetColor(50,50,240);
                break;
            case 6:
                strcpy(ending.text[0],"香澄　「門の前で叫ばないでくれるかしら。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(200,60,220);
                break;
            case 7:
                strcpy(ending.text[1],"　　　　横にベルがあるのが分からないの？」");
                ending.color[1]=GetColor(200,60,220);
                break;
            case 8:
                strcpy(ending.text[2],"魔理沙「水中のベルなんて何か聞こえやすそうに細工してあるんだろ？");
                ending.color[2]=GetColor(50,50,240);
                break;
            case 9:
                strcpy(ending.text[3],"　　　　そうじゃなかったら使い物にならないしな」");
                ending.color[3]=GetColor(50,50,240);
                break;
            case 10:
                strcpy(ending.text[0],"香澄　「その通り。");
                strcpy(ending.text[1],"　　　　これを鳴らすと超音波がこの海恵堂に響き渡るわ」");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(200,60,220);
                ending.color[1]=GetColor(200,60,220);
                break;
            case 11:
                ending.picture++;
                strcpy(ending.text[0],"魔理沙「じゃあ尚更だ。このベルは使えないね。");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(50,50,240);
                break;
            case 12:
                strcpy(ending.text[1],"　　　　私はちょいと海についての資料を借りにきたんだからな。」");
                ending.color[1]=GetColor(50,50,240);
                break;
            case 13:
                strcpy(ending.text[0],"香澄　「まるで泥棒ね。しかも堂々と。");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(200,60,220);
                break;
            case 14:
                strcpy(ending.text[1],"　　　　けどこの中には海に関する資料なんて無いわ。");
                ending.color[1]=GetColor(200,60,220);
                break;
            case 15:
                strcpy(ending.text[2],"　　　　知識は私の頭に全て入ってる」");
                ending.color[2]=GetColor(200,60,220);
                break;
            case 16:
                strcpy(ending.text[0],"魔理沙「そりゃ盗めないぜ。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(50,50,240);
                break;
            case 17:
                strcpy(ending.text[1],"　　　　じゃあまずは海について教えてくれ。");
                ending.color[1]=GetColor(50,50,240);
                break;
            case 18:
                strcpy(ending.text[2],"　　　　海を見るのは初めてなもんでな」");
                ending.color[2]=GetColor(50,50,240);
                break;
            case 19:
                strcpy(ending.text[0],"香澄は海についてある程度教えた。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 20:
                strcpy(ending.text[1],"塩のでき方、全ての生命は海から生まれたこと。");
                ending.color[1]=GetColor(8,8,8);
                break;
            case 21:
                strcpy(ending.text[2],"そしてこの海は塩を吐く石臼が現れたおかげで海の基盤ができ、");
                strcpy(ending.text[3],"より生命が繁栄したこと。");
                ending.color[2]=GetColor(8,8,8);
                ending.color[3]=GetColor(8,8,8);
                break;
            case 22:
                strcpy(ending.text[0],"特に魔理沙の興味を引いたのは塩についての話だった。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 23:
                strcpy(ending.text[1],"幻想郷では岩塩が主流だったからだ。");
                ending.color[1]=GetColor(8,8,8);
                break;
            case 24:
                ending.picture++;
                strcpy(ending.text[0],"魔理沙「ふむふむ、塩か･･･考えてもみなかったな。");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(50,50,240);
                break;
            case 25:
                strcpy(ending.text[1],"　　　　甘い弾幕もしょっぱくすれば");
                strcpy(ending.text[2],"　　　　もっとパンチの効いた威力が出るかもしれない」");
                ending.color[1]=GetColor(50,50,240);
                ending.color[2]=GetColor(50,50,240);
                break;
            case 26:
                strcpy(ending.text[0],"魔理沙「それに塩素がどうとかで");
                strcpy(ending.text[1],"　　　　塩は生命の粉みたいなもんらしいしな。");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(50,50,240);
                ending.color[1]=GetColor(50,50,240);
                break;
            case 27:
                strcpy(ending.text[2],"　　　　家の水槽に入れれば魚たちも元気になるのかな？」");
                ending.color[2]=GetColor(50,50,240);
                break;
            case 28:
                strcpy(ending.text[0],"あやうし淡水魚！");
                strcpy(ending.text[1],"池で釣った魚にとっては海水は生命を脅かすものにしかならない。");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(8,8,8);
                ending.color[1]=GetColor(8,8,8);
                break;
            case 29:
                strcpy(ending.text[2],"なぜこのような事態を生んでしまったのか？");
                ending.color[2]=GetColor(8,8,8);
                break;
            case 30:
                strcpy(ending.text[3],"それは香澄が海水と淡水の違いを知らないからだ。");
                ending.color[3]=GetColor(8,8,8);
                break;
            case 31:
                strcpy(ending.text[0],"香澄は湖で海琴と暮らしていたが、もともとは外界の海にいた。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 32:
                strcpy(ending.text[1],"海から湖に直接渡って来たため、");
                strcpy(ending.text[2],"海と湖には詳しいが海水と淡水の違いはよく分かっていなかった。");
                ending.color[1]=GetColor(8,8,8);
                ending.color[2]=GetColor(8,8,8);
                break;
            case 33:
                strcpy(ending.text[0],"海水と淡水が同時に存在せず、比較する対象が無かったからである。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 34:
                strcpy(ending.text[1],"だから淡水魚も海水に適応するだろうと勘違いをしていた。");
                ending.color[1]=GetColor(8,8,8);
                break;
            case 35:
                strcpy(ending.text[0],"この後水面付近で苦しがっている魚を発見し、");
                strcpy(ending.text[1],"海琴と香澄が大慌てで近くの池に移したのは言うまでもない。");
                ending.color[0]=GetColor(8,8,8);
                ending.color[1]=GetColor(8,8,8);
                break;
            case 36:
                strcpy(ending.text[2],"　GOOD ENDING 魚が腹を見せて泳いだら要注意！");
                strcpy(ending.text[3],"　おめでとう！　魔理沙クリア　(EXモードもどうぞ)");
                ending.color[2]=GetColor(40,160,10);
                ending.color[3]=GetColor(40,160,10);
                break;
            case 37:
                ending.fade=1;
                break;
            }
            break;
        case 3:
            switch(ending.line)
            {
            case 0:
                strcpy(ending.text[0],"幻想郷の西に出来た大きな海。");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 1:
                strcpy(ending.text[1],"海の拡大は落ち着いたが、");
                strcpy(ending.text[2],"やはり幻想郷の何割かを占めている程の大きさだった。");
                ending.color[1]=GetColor(8,8,8);
                ending.color[2]=GetColor(8,8,8);
                break;
            case 2:
                strcpy(ending.text[3],"遊び半分な気持ちで海に入った魔理沙はしょっぱい思いをした。");
                ending.color[3]=GetColor(8,8,8);
                break;
            case 3:
                strcpy(ending.text[0],"魔理沙「ちくしょう、海はしょっぱいな。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(50,50,240);
                break;
            case 4:
                strcpy(ending.text[1],"　　　　それに海って動いているんだな。");
                ending.color[1]=GetColor(50,50,240);
                break;
            case 5:
                strcpy(ending.text[2],"　　　　下に巨大な生物がいて波を作っているのかもしれない」");
                ending.color[2]=GetColor(50,50,240);
                break;
            case 6:
                strcpy(ending.text[0],"魔理沙「これはその怪物を退治しないといけないな。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(50,50,240);
                break;
            case 7:
                strcpy(ending.text[1],"　　　　こんなに涼しい物を独り占めなんてさせないぜ」");
                ending.color[1]=GetColor(50,50,240);
                break;
            case 8:
                ending.picture++;
                strcpy(ending.text[0],"魔理沙「まずはこの波から克服だな。");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(50,50,240);
                break;
            case 9:
                strcpy(ending.text[1],"　　　　波で足を取られてたら弾幕なんて話にならない。");
                ending.color[1]=GetColor(50,50,240);
                break;
            case 10:
                strcpy(ending.text[2],"　　　　波が引いたら同じ速度で私も後ろ、波が来たら私も前へ。");
                strcpy(ending.text[3],"　　　　こんな感じだな！」");
                ending.color[2]=GetColor(50,50,240);
                ending.color[3]=GetColor(50,50,240);
                break;
            case 11:
                strcpy(ending.text[0],"端から見れば遊んでいるようにも見えるが、");
                strcpy(ending.text[1],"これは魔理沙なりの特訓である。邪魔をしてはならない。");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(8,8,8);
                ending.color[1]=GetColor(8,8,8);
                break;
            case 12:
                strcpy(ending.text[2],"　BAD ENDING");
                strcpy(ending.text[3],"　次はコンテニューしないでクリアしてみよう！");
                ending.color[2]=GetColor(40,160,10);
                ending.color[3]=GetColor(40,160,10);
                break;
            case 13:
                ending.fade=1;
                break;
            }
            break;
        case 4:
            switch(ending.line)
            {
            case 0:
                strcpy(ending.text[0],"守矢神社。");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 1:
                strcpy(ending.text[1],"妖怪の山にある大きく構えた神社である。");
                ending.color[1]=GetColor(8,8,8);
                break;
            case 2:
                strcpy(ending.text[0],"早苗　「ただいまもどりました」");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(50,220,50);
                break;
            case 3:
                strcpy(ending.text[1],"神奈子「おお、早苗。原因分かった？」");
                ending.color[1]=GetColor(30,140,220);
                break;
            case 4:
                strcpy(ending.text[2],"早苗　「え？」");
                ending.color[2]=GetColor(50,220,50);
                break;
            case 5:
                strcpy(ending.text[3],"神奈子「え？」");
                ending.color[3]=GetColor(30,140,220);
                break;
            case 6:
                strcpy(ending.text[0],"諏訪子「雨を降らせる原因突き止めに行ったんでしょ？」");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(160,190,30);
                break;
            case 7:
                strcpy(ending.text[1],"早苗　「あ…」");
                ending.color[1]=GetColor(50,220,50);
                break;
            case 8:
                strcpy(ending.text[0],"神奈子「すごく満足そうに帰ってきたじゃないか。");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(30,140,220);
                break;
            case 9:
                strcpy(ending.text[1],"　　　　何か分かったことくらいはあるんじゃないか？」");
                ending.color[1]=GetColor(30,140,220);
                break;
            case 10:
                strcpy(ending.text[2],"早苗　「鯛やヒラメが踊ってて楽しかった…です…」");
                strcpy(ending.text[3],"");
                ending.color[2]=GetColor(50,220,50);
                break;
            case 11:
                ending.picture++;
                strcpy(ending.text[0],"諏訪子「あちゃー。こうなりゃ私達で行くか」");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(160,190,30);
                break;
            case 12:
                strcpy(ending.text[1],"神奈子「はぁー。仕方ないな。でも良かった、");
                strcpy(ending.text[2],"　　　　早苗が帰ってくるのは３００年後かと思ってたよ」");
                ending.color[1]=GetColor(30,140,220);
                ending.color[2]=GetColor(30,140,220);
                break;
            case 13:
                strcpy(ending.text[0],"早苗　「浦島太郎みたいなこと言わないでください！");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(50,220,50);
                break;
            case 14:
                strcpy(ending.text[1],"　　　　そんな事思いながら私を向かわせたんですか！？」");
                ending.color[1]=GetColor(50,220,50);
                break;
            case 15:
                strcpy(ending.text[2],"神奈子「いやいやほんの数％の可能性」");
                ending.color[2]=GetColor(30,140,220);
                break;
            case 16:
                strcpy(ending.text[0],"早苗　「まったくもう、");
                strcpy(ending.text[1],"　　　　用件忘れて帰ってきた申し訳なさが薄れてきました。");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(50,220,50);
                break;
            case 17:
                strcpy(ending.text[2],"　　　　でももう一度私が行ってきます。");
                ending.color[2]=GetColor(50,220,50);
                break;
            case 18:
                strcpy(ending.text[3],"　　　　犯人を捕まえなければ私の気分は晴れませんし」");
                ending.color[3]=GetColor(50,220,50);
                break;
            case 19:
                strcpy(ending.text[0],"諏訪子「海は息苦しくなかったかい？");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(160,190,30);
                break;
            case 20:
                strcpy(ending.text[1],"　　　　今度は河童に頼んでエアタンクと水かきとゴーグルと…」");
                ending.color[1]=GetColor(160,190,30);
                break;
            case 21:
                strcpy(ending.text[2],"早苗　「軽装で十分です！」");
                ending.color[2]=GetColor(50,220,50);
                break;
            case 22:
                ending.picture++;
                strcpy(ending.text[0],"海琴　「あのーすみません。");
                strcpy(ending.text[1],"　　　　先程の方はいらっしゃいますでしょうか？」");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(30,40,255);
                ending.color[1]=GetColor(30,40,255);
                break;
            case 23:
                strcpy(ending.text[2],"諏訪子「お前が雨を降らせた犯人ね！");
                ending.color[2]=GetColor(160,190,30);
                break;
            case 24:
                strcpy(ending.text[3],"　　　　神奈子！早苗！やっちゃっておしまい！」");
                ending.color[3]=GetColor(160,190,30);
                break;
            case 25:
                strcpy(ending.text[0],"海琴　「雨を降らせた…？あぁ私の友人の事ですね。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(30,40,255);
                break;
            case 26:
                strcpy(ending.text[1],"　　　　緑の方と入れ違いになって今は本堂にいらっしゃいますよ。");
                ending.color[1]=GetColor(30,40,255);
                break;
            case 27:
                strcpy(ending.text[2],"　　　　それより、あまりにも急に帰ってしまうので");
                strcpy(ending.text[3],"　　　　渡しそびれた品ですが、良かったらどうぞ」");
                ending.color[2]=GetColor(30,40,255);
                ending.color[3]=GetColor(30,40,255);
                break;
            case 28:
                strcpy(ending.text[0],"早苗　「ぎゃー！玉手箱！私をおばあさんにしてしまう気ね！");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(50,220,50);
                break;
            case 29:
                strcpy(ending.text[1],"　　　　神奈子様！諏訪子様！やっちゃってください！」");
                ending.color[1]=GetColor(50,220,50);
                break;
            case 30:
                strcpy(ending.text[0],"海琴　「いえいえ、そんな物騒なものではありませんよ。");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(30,40,255);
                break;
            case 31:
                strcpy(ending.text[1],"　　　　それに海の中と地上とでは時間の進み方は");
                strcpy(ending.text[2],"　　　　今の所少しか差が無いので、ただの海鮮玉手箱です」");
                ending.color[1]=GetColor(30,40,255);
                ending.color[2]=GetColor(30,40,255);
                break;
            case 32:
                strcpy(ending.text[3],"早苗　「少し？どれくらい？」");
                ending.color[3]=GetColor(50,220,50);
                break;
            case 33:
                strcpy(ending.text[0],"海琴　「あなたが過ごしたのは１日、地上では３日くらい経過してますね。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(30,40,255);
                break;
            case 34:
                strcpy(ending.text[1],"　　　　でもご安心を、本堂では時の流れは一定ではありませんので、");
                strcpy(ending.text[2],"　　　　次お越しになる時は時を逆向きにして差し上げますよ」");
                ending.color[1]=GetColor(30,40,255);
                ending.color[2]=GetColor(30,40,255);
                break;
            case 35:
                strcpy(ending.text[3],"緑の早苗の顔が赤くなったり青くなったりの守矢神社だった。");
                ending.color[3]=GetColor(8,8,8);
                break;
            case 36:
                strcpy(ending.text[0],"まだ早苗の冒険は終わってはいない！");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 37:
                strcpy(ending.text[1],"さぁ！立て！早苗！若さの秘訣は目の前だ！");
                ending.color[1]=GetColor(8,8,8);
                break;
            case 38:
                strcpy(ending.text[2],"　GOOD ENDING ところで用件なんだっけ？");
                strcpy(ending.text[3],"　おめでとう！　早苗クリア　(EXモードもどうぞ)");
                ending.color[2]=GetColor(40,160,10);
                ending.color[3]=GetColor(40,160,10);
                break;
            case 39:
                ending.fade=1;
                break;
            }
            break;
        case 5:
            switch(ending.line)
            {
            case 0:
                strcpy(ending.text[0],"守矢神社。");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 1:
                strcpy(ending.text[1],"結局海から逃げ出してきた早苗は、とりあえず家に戻ってきた。");
                ending.color[1]=GetColor(8,8,8);
                break;
            case 2:
                strcpy(ending.text[2],"海の拡大は落ち着いたが、根本的な雨の問題はまだ解決していない。");
                ending.color[2]=GetColor(8,8,8);
                break;
            case 3:
                strcpy(ending.text[0],"早苗　「雨は止んでるみたいですよ？」");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                ending.color[0]=GetColor(50,220,50);
                break;
            case 4:
                strcpy(ending.text[1],"神奈子「いや、止んでるだけじゃ意味が無い。引き寄せないと」");
                ending.color[1]=GetColor(30,140,220);
                break;
            case 5:
                strcpy(ending.text[0],"早苗　「それはつまり？」");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(50,220,50);
                break;
            case 6:
                strcpy(ending.text[1],"神奈子「その犯人をこっちで使うことができれば、");
                strcpy(ending.text[2],"　　　　常温核融合炉に何かしらトラブルが起きた際に役立つかもしれない」");
                ending.color[1]=GetColor(30,140,220);
                ending.color[2]=GetColor(30,140,220);
                break;
            case 7:
                strcpy(ending.text[3],"早苗　「あ、やっぱり利用するんですか」");
                ending.color[3]=GetColor(50,220,50);
                break;
            case 8:
                ending.picture++;
                strcpy(ending.text[0],"早苗　「しかし海を侮っていました。");
                strcpy(ending.text[1],"");
                strcpy(ending.text[2],"");
                strcpy(ending.text[3],"");
                ending.color[0]=GetColor(50,220,50);
                break;
            case 9:
                strcpy(ending.text[1],"　　　　久々の海だったので少々手間取ってしまいました」");
                ending.color[1]=GetColor(50,220,50);
                break;
            case 10:
                strcpy(ending.text[0],"まさかあんなに妖怪が出るとは思っても見なかった。");
                strcpy(ending.text[1],"");
                ending.color[0]=GetColor(8,8,8);
                break;
            case 11:
                strcpy(ending.text[1],"外とは勝手が違うことを再認識した早苗だった。");
                ending.color[1]=GetColor(8,8,8);
                break;
            case 12:
                strcpy(ending.text[2],"　BAD ENDING");
                strcpy(ending.text[3],"　次はコンテニューしないでクリアしてみよう！");
                ending.color[2]=GetColor(40,160,10);
                ending.color[3]=GetColor(40,160,10);
                break;
            case 13:
                ending.fade=1;
                break;
            }
            break;
        }
    }
    drawFieldRotaGraph(288.0,224.0,1.0,0.0,endingGraphs[playerCharacter][ending.picture],TRUE,FALSE);
    DrawStringToHandle(58,375,ending.text[0],GetColor(255,255,255),storyFont,0,FALSE);
    DrawStringToHandle(57,374,ending.text[0],ending.color[0],storyFont,0,FALSE);
    DrawStringToHandle(58,395,ending.text[1],GetColor(255,255,255),storyFont,0,FALSE);
    DrawStringToHandle(57,394,ending.text[1],ending.color[1],storyFont,0,FALSE);
    DrawStringToHandle(58,415,ending.text[2],GetColor(255,255,255),storyFont,0,FALSE);
    DrawStringToHandle(57,414,ending.text[2],ending.color[2],storyFont,0,FALSE);
    DrawStringToHandle(58,435,ending.text[3],GetColor(255,255,255),storyFont,0,FALSE);
    DrawStringToHandle(57,434,ending.text[3],ending.color[3],storyFont,0,FALSE);
    if(ending.fade>=1 && ending.fade<=260)
    {
        SetDrawBlendMode(3,ending.fade);
        DrawBox(0,0,640,480,GetColor(255,255,255),TRUE);
        SetDrawBlendMode(0,255);
        ending.fade+=2;
        if(ending.fade>=255)
        {
            scene=102;
            playMusic(16,1);
            ending.frame=0;
            sceneGraphs[0]=LoadGraph("dat/img/ending/staff00.png",0);
            sceneGraphs[1]=LoadGraph("dat/img/ending/staff01.png",0);
            sceneGraphs[2]=LoadGraph("dat/img/ending/staff02.png",0);
            sceneGraphs[3]=LoadGraph("dat/img/ending/staff03.png",0);
            sceneGraphs[4]=LoadGraph("dat/img/ending/staff04.png",0);
            sceneGraphs[5]=LoadGraph("dat/img/ending/staff05.png",0);
            sceneGraphs[6]=LoadGraph("dat/img/ending/staff06.png",0);
            sceneGraphs[7]=LoadGraph("dat/img/ending/staff07.png",0);
        }
    }
}

void drawStaffRoll()
{
    drawFieldRotaGraph(288.0,ending.frame*0.1+124.0,1.0,0.0,overlayGraphs[7],TRUE,FALSE);
    SetDrawBlendMode(3,64);
    DrawBox(0,0,640,480,GetColor(255,255,255),TRUE);
    SetDrawBlendMode(0,255);
    if(ending.frame>=100 && ending.frame<772)
        drawFieldRotaGraph(288.0,576-ending.frame+100,1.0,0.0,sceneGraphs[0],TRUE,FALSE);
    if(ending.frame>=600 && ending.frame<1272)
        drawFieldRotaGraph(288.0,576-ending.frame+600,1.0,0.0,sceneGraphs[1],TRUE,FALSE);
    if(ending.frame>=1100 && ending.frame<1772)
        drawFieldRotaGraph(288.0,576-ending.frame+1100,1.0,0.0,sceneGraphs[2],TRUE,FALSE);
    if(ending.frame>=1500 && ending.frame<2172)
        drawFieldRotaGraph(288.0,576-ending.frame+1500,1.0,0.0,sceneGraphs[3],TRUE,FALSE);
    if(ending.frame>=2000 && ending.frame<2672)
    {
        drawFieldRotaGraph(288.0,576-ending.frame+2000,1.0,0.0,sceneGraphs[4],TRUE,FALSE);
        if(ending.frame<=2030)
        {
            sceneGraphs[0]=LoadGraph("dat/img/ending/staff08.png",0);
            sceneGraphs[1]=LoadGraph("dat/img/ending/staff09.png",0);
        }
    }
    if(ending.frame>=2400 && ending.frame<3072)
        drawFieldRotaGraph(288.0,576-ending.frame+2400,1.0,0.0,sceneGraphs[5],TRUE,FALSE);
    if(ending.frame>=2800 && ending.frame<3472)
        drawFieldRotaGraph(288.0,576-ending.frame+2800,1.0,0.0,sceneGraphs[6],TRUE,FALSE);
    if(ending.frame>=3200 && ending.frame<3872)
        drawFieldRotaGraph(288.0,576-ending.frame+3200,1.0,0.0,sceneGraphs[7],TRUE,FALSE);
    if(ending.frame>=3600 && ending.frame<4272)
        drawFieldRotaGraph(288.0,576-ending.frame+3600,1.0,0.0,sceneGraphs[0],TRUE,FALSE);
    if(ending.frame>=4200 && ending.frame<4872)
        drawFieldRotaGraph(288.0,576-ending.frame+4200,1.0,0.0,sceneGraphs[1],TRUE,FALSE);
    if(CheckStatePadOrKey(configpad.skip)>=1)ending.frame+=9;
    if(ending.frame++>=5000)
    {
        stopMusic();
        scene=10;
        returnToTitle();
        initializeTitle();
    }
}

