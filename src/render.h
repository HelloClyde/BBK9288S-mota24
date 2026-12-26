/* 12-pixel text and 14-pixel map tiles fit the entire 11x11 floor. */
static void draw_sprite(int x,int y,int tile,int scale,int on_map){
    int hero=tile>=300;
    int frame=hero?(tile-300)*4+hero_frame:sprite_index[tile]*2+animation_frame;
    const u8 *pixels=hero?hero_gray14[frame]:sprite_gray14[frame];
    const u8 *background=hero?hero_background[frame]:sprite_background[frame];
    for(int row=0;row<SPRITE_SIZE;row++){
        for(int col=0;col<SPRITE_SIZE;col++){
            unsigned offset=row*SPRITE_PITCH+col/2;
            const u8 *art=pixels;
            if(on_map&&(background[row*MASK_PITCH+col/8]&(0x80>>(col&7)))){
                if(hero)continue;
                art=sprite_gray14[0];
            }
            unsigned gray=(art[offset]>>((col&1)?0:4))&15;
            if(scale==1)pixel(x+col,y+row,gray);
            else rect(x+col*2,y+row*2,2,2,gray);
        }
    }
}
static void sprite(int x,int y,int tile){draw_sprite(x,y,tile,1,0);}
static void portrait(int x,int y,int tile){draw_sprite(x,y,tile,2,0);}
static int floor_number(int f){return f==26?24:f>=23?23:f;}
#include "interface.h"

static void draw_cell(int x,int y){
    int left=MAP_X+x*SPRITE_SIZE,top=MAP_Y+y*SPRITE_SIZE;
    draw_sprite(left,top,tile(g.floor,x,y),1,1);
    if(x==g.x&&y==g.y)draw_sprite(left,top,300+hero_direction,1,1);
}
static void draw_map(void){
    int x,y;
    rect(0,0,WIDTH,HEIGHT,15);
    render_status();
    border(MAP_X-1,MAP_Y-1,MAP_WIDTH+2,MAP_WIDTH+2,0);
    for(y=0;y<MAP_TILES;y++)for(x=0;x<MAP_TILES;x++)draw_cell(x,y);
}
static int char_bytes(const char *s){return (u8)*s>=224?3:(u8)*s>=192?2:1;}
static int closing_mark(const char *s){
    const char *marks="，。？：！、”）……";
    if(char_bytes(s)!=3)return 0;
    for(;*marks;marks+=3)
        if(s[0]==marks[0]&&s[1]==marks[1]&&s[2]==marks[2])return 1;
    return 0;
}
/* The measuring and drawing passes break at the same character. */
static int lines_at(const char *s,int y){
    int n=0,w=0,len=0;
    char line[49];
    while(*s){
        int k=char_bytes(s),dx=k==1?6:12,j;
        if(*s=='\n'||w+dx>144||(w+dx>132&&closing_mark(s+k)&&!closing_mark(s))){
            line[len]=0;
            if(y>=0)text(8,y+n*15,line,0);
            n++;w=len=0;
            if(*s=='\n'){s++;continue;}
        }
        for(j=0;j<k;j++)line[len++]=*s++;
        w+=dx;
    }
    if(len){line[len]=0;if(y>=0)text(8,y+15*n,line,0);n++;}
    return n;
}
static void story_panel(const StoryPage *p,int index,int count,int map){
    int n=lines_at(p->body,-1),top=map?174-15*n:29;
    if(map){
        rect(0,top-2,160,242-top,15);border(0,top,160,240-top,0);
    }
    if(p->portrait)portrait(8,top+5,p->portrait);
    else {sprite(10,top+12,1);sprite(24,top+12,87);}
    text(43,top+12,p->speaker,0);
    right_number(130,top+12,index+1,5);text(132,top+12,"/",5);number(139,top+12,count,5);
    rule(7,top+37,146);
    lines_at(p->body,top+44);
    footer(mode==OPENING?"确定继续    返回跳过":"确定 / 点击继续");
}
static void render_story(void){
    if(mode==TITLE){draw_title();return;}
    if(mode==OPENING){
        page("魔塔");
        story_panel(&opening_pages[story_page],story_page,PAGE_COUNT(opening_pages),0);
    }else if(story_page<PAGE_COUNT(ending_pages)){
        page("冒险完成");
        story_panel(&ending_pages[story_page],story_page,PAGE_COUNT(ending_pages),0);
    }else{
        page("冒险记录");portrait(66,40,300);rule(12,82,136);
        text(16,99,"最终生命",5);right_number(145,99,g.hp,0);
        text(16,122,"攻击",5);right_number(145,122,g.atk,0);
        text(16,145,"防御",5);right_number(145,145,g.def,0);
        text(16,168,"用时（分）",5);right_number(145,168,g.seconds/60,0);
        footer("确定返回标题");
    }
}
static void life_bar(int x,int y,int hp,int total){
    /* Scale both operands together before the multiply on large save files. */
    int w;
    while(total>10000000){total/=2;hp=(hp+1)/2;}
    w=total?hp*58/total:0;
    if(hp&&!w)w=1;
    border(x,y,62,8,0);rect(x+2,y+2,w,4,0);
}
static void draw_battle(void){
    page("战斗中");
    centred(40,38,"勇士",0);centred(120,38,battle_enemy.name,0);
    portrait(26,62,302);portrait(106,62,battle_id);
    diamond(80,75,0);rect(65,67,30,17,0);centred(80,69,"VS",15);
    life_bar(9,103,battle_hero_hp,g.hp);
    life_bar(89,103,battle_hp,battle_enemy.hp);
    number(40-digits(battle_hero_hp)*3,115,battle_hero_hp,0);
    number(120-digits(battle_hp)*3,115,battle_hp,0);
    rule(8,138,144);text(13,150,"回合",5);number(44,150,battle_round,0);
    if(!battle_hp){text(117,150,"胜利",0);}
    border(9,174,142,28,0);
    if(battle_last==3)centred(80,182,"准备交战",0);
    else{
        text(17,182,battle_last==0?"勇士攻击":battle_last==1?"怪物反击":battle_enemy.special==11?"战前吸血":"战前伤害",0);
        text(138-6*digits(battle_amount),182,"-",0);right_number(144,182,battle_amount,0);
    }
    footer("确定快速结束战斗");
}
static void draw_book(void){
    int i,n=0;
    u8 seen[300];
    page("怪物手册");
    for(i=0;i<300;i++)seen[i]=0;
    for(i=0;i<121;i++){int t=g.map[g.floor][i];if(t>=201&&t<300&&enemy_base[t].hp)seen[t]=1;}
    for(i=201;i<300;i++)if(seen[i]){
        if(n/3==bookpage){
            Enemy e=enemy(i);
            int yy=31+(n%3)*62,d=damage(i);
            portrait(7,yy+4,i);
            text(42,yy,e.name,0);
            text(42,yy+15,"生",5);number(55,yy+15,e.hp,0);
            text(42,yy+30,"攻",5);number(55,yy+30,e.atk,0);
            text(98,yy+30,"防",5);number(111,yy+30,e.def,0);
            text(98,yy+15,"损",5);
            if(d<0)text(111,yy+15,"--",0);else counter(111,155,yy+15,d,0);
            if(e.special==11)text(42,yy+44,e.drain_divisor==3?"战前吸血 1/3":"战前吸血 1/4",0);
            if(e.special==22){text(42,yy+44,"战前扣血",0);number(98,yy+44,e.extra,0);}
            if(n%3!=2)rect(6,yy+58,148,1,10);
        }
        n++;
    }
    if(!n)centred(80,100,"本层没有怪物",0);
    footer("左右翻页  返回关闭");
    if(n){
        rect(110,3,49,17,0);right_number(134,5,bookpage+1,15);
        text(135,5,"/",15);number(142,5,(n+2)/3,15);
    }
}
static void render(void){
    int i;
    if(mode==PLAY||mode==DIALOG){
        draw_map();
        if(mode==PLAY)controls();
        else story_panel(&dialog_pages[dialog_page],dialog_page,dialog_count,1);
        return;
    }
    if(mode==TITLE||mode==OPENING||mode==WIN){render_story();return;}
    if(mode==BATTLE){draw_battle();return;}
    if(mode==BOOK){draw_book();return;}
    if(mode==MENU){
        static const int symbols[]={300,45,46,0,0,121,87,88,83};
        page("冒险菜单");
        for(i=0;i<9;i++){
            int y=30+i*20;
            if(i==selection){highlight(5,y,150,19);arrow(145,y+6,1,0);}
            if(i==3||i==4){
                int j,dy=i==3?1:-1,mid=y+9;
                rect(14,y+2,14,14,15);border(14,y+2,14,14,0);
                rect(20,mid-5*dy,2,1,0);rect(20,mid-4,2,7,0);
                for(j=0;j<4;j++)rect(17+j,mid+(j-1)*dy,8-j*2,1,0);
                rect(16,mid+4*dy,10,1,0);
            }else sprite(14,y+2,symbols[i]);
            text(40,y+3,menu_items[i],0);
        }
        footer("上下选择    确定执行");return;
    }
    if(mode==SHOP){
        page(shop<2?"金币商店":shop<4?"经验商店":"钥匙商人");
        text(11,30,shop==2||shop==3?"当前经验":"当前金币",5);
        right_number(148,30,shop==2||shop==3?g.exp:g.gold,0);
        for(i=0;i<3;i++){
            int yy=50+i*44;
            if(selection==i)highlight(5,yy,150,39);
            sprite(12,yy+12,shop>=4?21+i:i==1?35:i==2?36:shop<2?31:50);
            text(32,yy+13,shop_lines[shop][i],0);
        }
        footer("确定交易    返回离开");message_text(notice);return;
    }
    if(mode==SLOTS||mode==SAVE_CONFIRM){
        page(storage_saving?"选择保存位置":"选择读取位置");
        if(mode==SLOTS){
            for(i=0;i<(storage_saving?6:7);i++){
                int yy=29+i*24;
                if(selection==i)highlight(5,yy,150,23);
                if(i==6)text(10,yy+5,"导入旧档",0);else{text(10,yy+5,"存档",0);number(37,yy+5,i+1,0);}
                if(slot_valid[i]){
                    right_number(77,yy+5,floor_number(slot_floor[i]),0);text(78,yy+5,"层",5);
                    counter(95,135,yy+5,slot_minutes[i],0);text(136,yy+5,"分",5);
                }else text(111,yy+5,"空",5);
            }
            footer("确定选择    返回取消");
        }else{
            centred(80,44,storage_saving?(slot_valid[selection]?"覆盖此存档？":"保存到此位置？"):"读取此存档？",0);
            rule(10,67,140);
            if(selection==6)text(15,82,"导入旧档",0);
            else {text(15,82,"存档",5);right_number(145,82,selection+1,0);}
            text(15,102,"生命",5);right_number(145,102,storage_saving?g.hp:slot_hp[selection],0);
            centred(80,135,storage_saving?"覆盖前保留一份备份":"未保存的进度将丢失",5);
            highlight(confirm_yes?87:9,173,64,24);text(29,179,"取消",0);text(106,179,"确定",0);
            footer("方向选择    确定执行");
        }
        message_text(notice);return;
    }
    if(mode==FLY){
        page("风之罗盘");portrait(66,32,46);
        centred(80,64,"上键升层",0);centred(80,91,"下键降层",0);rule(12,113,136);
        text(25,129,"前往楼层",5);right_number(128,129,selection,0);
        highlight(20,163,120,26);centred(80,170,"确定传送",0);
        footer("返回关闭");return;
    }
    if(mode==RESTART){
        page("重新开始？");portrait(66,50,300);centred(80,105,"未保存进度将丢失",0);
        centred(80,142,"确定开始新冒险",0);footer("确定开始    返回取消");return;
    }
    if(mode==ABOUT){
        page("关于");portrait(66,36,300);centred(80,77,"魔塔",0);
        centred(80,97,"原作  胖老鼠工作室",0);
        centred(80,117,"移植  HelloClyde",0);rule(10,140,140);
        centred(80,155,"感谢步步高电子词典",5);centred(80,175,"游戏群  QQ 830340878",5);
        footer("确定 / 返回主菜单");return;
    }
    if(mode==HELP){
        static const char *const help[]={"方向移动  确定菜单","罗盘  上升层 下降层","六个存档  保存需确认","隐藏路线","25分钟内到十六层","此前勿取七层十字架","冰杖先交仙子","再交十字架开启隐藏","隐藏通往22至24层"};
        page("操作说明");
        for(i=0;i<9;i++){
            int yy=34+i*20;
            if(i==3){rule(8,yy+6,144);rect(49,yy,62,12,15);}
            centred(80,yy,help[i],0);
        }
        footer("确定 / 返回关闭");
    }
}
