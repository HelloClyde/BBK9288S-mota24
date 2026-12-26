/* Dialogue transcribed from the supplied Mota24.swf. Numbers refer to Flash
   text outlines. Consecutive lines are repaginated for the portrait LCD. */
typedef struct { const char *speaker,*body; int portrait; } StoryPage;
#define PAGE_COUNT(a) ((int)(sizeof(a)/sizeof((a)[0])))
#define HERO_SAYS(s) {"勇士",s,300}
#define FAIRY(s) {"仙子",s,124}
#define SAGE(s) {"神秘老人",s,121}
#define DEALER(s) {"商人",s,122}
#define JACK(s) {"小偷",s,123}
#define PRINCESS_SAYS(s) {"公主",s,132}
#define DEMON(s) {"冥灵魔王",s,208}

/* 849 */
static const StoryPage opening_pages[]={
    {"序章","这是一个很古老的故事\n在很久很久以前，在遥远的西方大地上，有着这样一个王国，王国虽小但全国的人们都生活得非常幸福和快乐。",0},
    {"序章","突然有一天，从天空飞来一群可怕的怪物，它们来到皇宫，抢走了国王唯一的女儿。",132},
    {"序章","第二天，国王便向全国下达了紧急令，只要谁能将公主给找回来，他便将王位让给他。",0},
    {"序章","于是，全国的勇士们都出发了。他们的足迹走遍了全国的各个角落，可一点儿线索都没有找到，时间很快就过去了一个月。",300},
    {"序章","终于，在国王命令下达的第三十一天，一个从远方归来的人告诉国王，说在海边的一座小岛上，曾看到一群怪物出现过。",121},
    {"序章","勇士们又出发了，可是，却没有一个人可以回来，有幸回来的，都再也不敢去了。\n而我们的故事，便是从这里开始……",300}
};

/* 495–525 */
static const StoryPage fairy_first[]={
    FAIRY("你醒了！"),
    HERO_SAYS("……\n你是谁？我在哪里？"),
    FAIRY("我是这里的仙子，刚才你被这里的小怪打昏了。"),
    HERO_SAYS("……\n剑，剑，我的剑呢？"),
    FAIRY("你的剑被他们抢走了，我只来得及将你救出来。"),
    HERO_SAYS("那，公主呢？我是来救公主的。"),
    FAIRY("公主还在里面，你这样进去是打不过里面的小怪的。"),
    HERO_SAYS("那我怎么办，我答应了国王一定要把公主救出来的，那我现在应该怎么办呢？"),
    FAIRY("放心吧，我把我的力量借给你，你就可以打赢那些小怪了。不过，你的先帮我去找一样东西，找到了再来这里找我。"),
    HERO_SAYS("找东西？找什么东西？"),
    FAIRY("是一个十字架，中间有一颗红色的宝石。"),
    HERO_SAYS("那个东西有什么用吗？"),
    FAIRY("我本是这座塔守护者，可不久前，从北方来了一批恶魔，他们占领了这座塔，并将我的魔力封在了这个十字架里面，如果你能将它带出塔来，那我的魔力便会慢慢地恢复，到那时我便可以把力量借给你去救出公主了。"),
    FAIRY("要记住：只有用我的魔力才可以打开二十一层的门。"),
    HERO_SAYS("……\n好吧，我试试看。"),
    FAIRY("刚才我去看过了，你的剑被放在三楼，你的盾在五楼上，而那个十字架被放在七楼。要到七楼，你的先取回你的剑和盾。"),
    FAIRY("另外，在塔里的其它楼层上，还有一些存放了好几百年的宝剑和宝物，如果得到它们，对于你对付这里面的怪物将有很大的帮助。"),
    HERO_SAYS("……\n可是，我怎么进去呢？"),
    FAIRY("我这里有三把钥匙，你先拿去，在塔里面还有很多这样的钥匙，你一定要珍惜使用。\n勇敢的去吧，勇士！")
};
/* Repeat the original clue without awarding the keys again. */
static const StoryPage fairy_reminder[]={
    FAIRY("刚才我去看过了，你的剑被放在三楼，你的盾在五楼上，而那个十字架被放在七楼。要到七楼，你的先取回你的剑和盾。")
};
/* 526–531 and 553, the additional line on the staff route. */
static const StoryPage fairy_bless[]={
    HERO_SAYS("仙子，我已经将那个十字架找到了。"),
    FAIRY("你做得很好。\n那么，现在我就开始授与你更强的力量！\n咪啦哆咪哗……"),
    FAIRY("好了，我已经将你现在的能力提升了！"),
    FAIRY("记住：如果你没有足够的实力的话，不要去第二十一层！在那一层里，你所有宝物的法力都会失去作用！"),
    FAIRY("快走吧，杀死魔王后，来第二十二层上找我！")
};
/* 532–552 */
static const StoryPage fairy_ice[]={
    FAIRY("嗯？！你手里的那个东西是什么？"),
    HERO_SAYS("这个？这是一个老人交给我的，是他叫我带它来找你的。他说你知道它的来历和作用。"),
    FAIRY("这个东西是仙界的圣物名叫“灵之杖”，是很久以前的一个圣者留下的。\n它们一共有三个，分别镶着红、绿、蓝三种颜色的宝石。"),
    FAIRY("你现在拿着的是一颗镶有蓝宝石的“冰之灵杖”应该还有一个镶有绿宝石的“心之灵杖”和镶有红宝石的“炎之灵杖”。"),
    FAIRY("在这座塔的下面，封印着一只魔界的世兽，名叫“血影”，这三把“灵之杖”就是封印的钥匙。"),
    HERO_SAYS("封印钥匙？"),
    FAIRY("每一个“灵之杖”里面都有着很强的魔法力量，如果被恶魔得到了将会使它的力量倍增。\n如果被恶魔将它们三个找齐的话。那么“血影”的封印便会解除！"),
    FAIRY("勇士，你还是快去把我要的东西找来吧，等我恢复了魔力，我就可以帮你将“灵之杖”中的魔力都开放出来！"),
    FAIRY("记住：如果你没有足够的实力的话，不要去第二十一层！在那一层里，你所有宝物的法力都会失去作用！")
};
/* 554–567 */
static const StoryPage fairy_hidden[]={
    FAIRY("做得很好。现在你已经将那个可恶的冥灵魔王给杀了，快去找另外的两个“灵杖”吧，找齐了以后再来找我！"),
    FAIRY("要记住，如果我不把封印解开的话，最底层的怪物你是杀不了的！")
};
static const StoryPage fairy_unseal[]={
    HERO_SAYS("快看，我全部都找到了，我找齐所有了！"),
    FAIRY("嗯，不错，现在我们可以解除这里面的封印了！"),
    FAIRY("那就让我们开始吧！\n神之“灵杖”呀，放射出你们的魔力吧！\n哈哩咪哆唏咪啦~~~~~~~~~"),
    HERO_SAYS("……\n（又来了！）"),
    FAIRY("……\n好了，我已经将它们三个“灵之杖”的魔力都开放出来了！"),
    FAIRY("公主就由我来救出去，你快去最底层杀了那个大魔头吧！要记住，如果没有万分的把握，一定不要去开最后那扇花形门！一但进去了，你将不能再回来！")
};

/* 672–694 and 696–713 */
static const StoryPage sage_free[]={
    HERO_SAYS("您已经得救了！"),
    SAGE("哦，我的孩子，真是太感谢你了！\n这个地方又脏又坏，我真的是快呆不下去了。"),
    HERO_SAYS("快走吧，我还的走救被关在这里的公主。"),
    SAGE("哦，你是来救公主的，为了表示对你的感谢，这个东西就送给你吧，这还是我年青的时候用过的。\n拿着它去解救公主吧！")
};
static const StoryPage sage_offer[]={
    SAGE("你好，勇敢的孩子，你终于来到这里了。"),
    SAGE("我将给你一个非常好的宝物，它可以使你的攻击力提升 120 点，但这必须的用你的 500 点经验来进行交换，考虑一下子吧！")
};
static const StoryPage sage_later[]={
    HERO_SAYS("这，可我现在还没有那么多的经验。"), SAGE("那等你的经验够了而且想要的时候再来吧！")
};
static const StoryPage sage_sold[]={
    HERO_SAYS("好吧，那就将那把剑给我吧！"), SAGE("那好吧，这把剑就给你了！")
};
static const StoryPage elder_secret[]={
    SAGE("年青人，你终于来了！"), HERO_SAYS("您怎么了？"),
    SAGE("我已经快封不住它了，请你将这个东西交给彩蝶仙子，她会告诉你这是什么东西，有什么用的！\n快去吧，再迟就来不及了！")
};
static const StoryPage merchant_free[]={
    HERO_SAYS("您已经得救了！"),
    DEALER("哦，是嘛！真是太感谢你了！\n我是个商人，不知为什么被抓到这里来了。"),
    HERO_SAYS("快走吧，现现您已经自由了。"),
    DEALER("哦，对对对，我已经自由了。\n那这个东西就给你吧，本来我是准备卖钱的。\n相信它对你一定很有帮助！")
};
static const StoryPage merchant_offer[]={
    DEALER("啊哈，欢迎你的到来！\n我这里有一件对你来说非常好的宝物，只要你出得起钱，我就卖给你。"),
    HERO_SAYS("什么宝物？要多少钱？"),
    DEALER("是这个游戏是最好的盾牌，防御值可以增加 120 点，而你只要出 500 个金币就可以买下。\n怎么样？你有 500 个金币吗？")
};
static const StoryPage merchant_later[]={
    HERO_SAYS("……\n现在还没有。"), DEALER("那等你有了而且想要的时候再来找我吧！")
};
static const StoryPage merchant_sold[]={
    HERO_SAYS("我有 500 个金币。"), DEALER("好，成交！")
};

/* 726–744 */
static const StoryPage thief_first[]={
    HERO_SAYS("你已经得救了！"),
    JACK("啊，那真是太好了，我又可以在这里面寻宝了！"),
    JACK("哦，还没有自我介绍，我叫杰克，是这附近有名的小偷，什么金银财宝我样样都偷过。\n不过这次运气可不是太好，刚进来就被抓了。"),
    JACK("现在你帮我打开了门，那我就帮你做一件事吧。"),
    HERO_SAYS("快走吧，外面还有很多怪物，我可能顾不上你。"),
    JACK("不，不，不会有事的。快说吧，叫我做什么？"),
    HERO_SAYS("……\n你会开门吗？"),
    JACK("那当然。"),
    HERO_SAYS("那就请你帮我打开第二层的门吧！"),
    JACK("那个简单，不过，如果你能帮我找到一把嵌了红宝石的铁锒头的话，我还帮你打通第十八层的路。"),
    HERO_SAYS("嵌了红宝石的铁锒头？好吧，我帮你找找。"),
    JACK("非常地感谢。一会我便会将第二层的门打开。\n如果你找到那个铁锒头的话，还是来这里找我！")
};
static const StoryPage thief_wait[]={JACK("如果你找到那个铁锒头的话，还是来这里找我！")};
static const StoryPage thief_done[]={
    HERO_SAYS("哈，快看，我找到了什么！"),
    JACK("太好了，这个东西果然是在这里。\n好吧，我这就去帮你修好第十八层的路面。")
};
/* 751–769 */
static const StoryPage princess_dialog[]={
    HERO_SAYS("公主！你得救了！"), PRINCESS_SAYS("啊，你是来救我的吗？"),
    HERO_SAYS("是的，我的奉国王的命令来救你的。\n请你快随我出去吧！"),
    PRINCESS_SAYS("不，我还不想走。"), HERO_SAYS("为什么？这里面到处都是恶魔。"),
    PRINCESS_SAYS("正是因为这里面到处都是恶魔，所以才不可以就这样出去，我要看着那个恶魔被杀死！"),
    PRINCESS_SAYS("英雄的勇士，如果你能够将那个大恶魔杀死，我就和你一起出去！"),
    HERO_SAYS("大恶魔？我已经杀死了一个魔王！"),
    PRINCESS_SAYS("大恶魔在这座塔的最顶层，你杀死的可能是一个小队长之类的恶魔"),
    HERO_SAYS("好，那你等着，等我杀了那个恶魔再来这里找你！"),
    PRINCESS_SAYS("大恶魔比你刚才杀死的那个厉害多了。\n而且他还会变身，变身后的魔王他的攻击力和防御力都会提升至少一半以上，你的小心！"),
    PRINCESS_SAYS("请一定要杀死大魔王！")
};
/* 776–779 and 786–794 */
static const StoryPage red_challenge[]={
    HERO_SAYS("……"), {"红衣魔王","停止吧！愚蠢的人类！",245},
    HERO_SAYS("该停止的是你！魔王。\n快说，公主关在哪里？"), {"红衣魔王","等你打赢我再说吧！",245}
};
static const StoryPage demon_challenge[]={
    HERO_SAYS("大魔头，你的死期到了！"),
    DEMON("哈哈哈……\n你也真是有意思，别以为蝶仙那家伙给了你力量你就可以打败我，想打败我你还早着呢！"),
    HERO_SAYS("废话少说，去死吧！")
};
static const StoryPage demon_retreat[]={DEMON("看不出你还有两下子，有本领的话来 21 楼。\n在那你，你就可以见识到我真正的实力了！")};
static const StoryPage demon_defeat[]={DEMON("啊……\n怎么可能，我怎么可能会被你打败呢！\n不，不要这样…………")};

/* 643, 649, 651, 658, 660, 668, 670. The hardware-specific controls are adapted. */
static const StoryPage shop_intro[]={
    {"商店老板","嗨，你好，英雄的勇士，这里是怪物商店，这里先告诉你一些操作方法：\n使用方向键上下选择，按确定键确认你的选择！",131},
    {"商店老板","同时，在商人或神秘老人处进行交易也是一样的操作方法！\n知道了吗？勇士！",131}
};
static const StoryPage shop_offers[]={
    {"商店老板","想要增加你的能力吗？\n如果你有 25 个金币，你可以任意选择一项：",131},
    {"商店老板","想要增加你的能力吗？\n如果你有 100 个金币，你可以任意选择一项：",131},
    SAGE("你好，英雄的人类，只要你有足够的经验，我就可以让你变得更强大："),
    SAGE("你好，英雄的人类，只要你有足够的经验，我就可以让你变得更强大："),
    DEALER("相信你一定有特殊的需要，只要你有金币，我就可以帮你："),
    DEALER("哦，欢迎你的到来。如果你手里缺少金币，我可以帮你：")
};
/* 862 */
static const StoryPage ending_pages[]={
    {"尾声","大魔头被杀死了，公主也被救出了塔，蝶仙的精力也恢复了。\n当勇士和公主一起走出塔来的时候，国王也带着军队来到了岛外。\n一切都是那么的平常。",124},
    {"尾声","回国后，国王为勇士和公主举行了隆重而且盛大的婚礼，并且宣布由勇士在继承国王的位置。从此以后，勇士和公主就幸福的生活在一起了。",132}
};
#undef HERO_SAYS
#undef FAIRY
#undef SAGE
#undef DEALER
#undef JACK
#undef PRINCESS_SAYS
#undef DEMON
