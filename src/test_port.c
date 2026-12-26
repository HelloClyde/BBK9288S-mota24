/* Native-size input, arithmetic, UI and rendered layout regression. */
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mota24.c"
static unsigned int screen_gray(int x,int y){
    unsigned int shift=(x&1)?0:4;
    return (screen[y*PITCH+x/2]>>shift)&15;
}
static void check_title(void){
    const int destinations[]={OPENING,SLOTS,HELP,ABOUT,TITLE};
    initialize_game();
    for(int i=0;i<5;i++){
        assert(selection==i && mode==TITLE);
        render();
        for(int j=0;j<5;j++)
            assert(screen_gray(50,127+j*18)==(i==j?WHITE_GRAY:BLACK));
        for(int y=0;y<TITLE_HEIGHT;y++){
            for(int x=0;x<WIDTH;x++){
                if(x>=25 && x<39 && y>=79 && y<93)continue; /* Hero */
                int shift=6-2*(x%4);
                assert(screen_gray(x,y)==((title_scene[y][x/4]>>shift)&3u)*5);
            }
        }
        action(2);
    }
    assert(selection==0);
    for(int i=0;i<5;i++){
        initialize_game();
        touch_at(80,128+i*18);
        assert(mode==destinations[i] && quit_requested==(i==4));
    }
    puts("PASS title: panorama pixels, five highlights, navigation and touch destinations");
}
static void snapshot(const char *name){
    char path[128];int x,y;FILE *f;
    snprintf(path,sizeof(path),"build/screenshots/%s.pgm",name);f=fopen(path,"wb");assert(f);
    render();fprintf(f,"P5\n%d %d\n255\n",WIDTH,HEIGHT);
    for(y=0;y<HEIGHT;y++)for(x=0;x<WIDTH;x++)fputc(screen_gray(x,y)*17,f);
    fclose(f);
}
/* Verify both the packed LCD bytes and the back buffer against a full render. */
static u8 lcd[sizeof(screen)];
static void check_frame(void){
    /* Menus intentionally keep static icon poses between user actions. */
    if(!dirty&&mode!=PLAY)return;
    if(dirty)draw_frame(lcd,0);
    assert(!memcmp(lcd,screen,sizeof(screen)));
    dirty=0;
    render();
    assert(!memcmp(lcd,screen,sizeof(screen)));
}
static void sample(u32 now,u32 keys){
    update(now,keys);
    check_frame();
}
static void check_walk(void){
    enum { RIGHT=1, LEFT=2, DOWN=4, UP=8 };
    initialize_game();mode=PLAY;displayed_floor=-1;
    g.x=1;g.y=5;
    for(int i=0;i<121;i++)g.map[0][i]=0;
    set(0,2,5,21);set(0,3,5,81);set(0,5,5,82);
    check_frame();
    sample(0,RIGHT);
    assert(g.x==2&&g.keys[0]==1&&hero_frame&&*notice);
    update(0,RIGHT);assert(!dirty&&g.x==2);
    sample(3,RIGHT);assert(g.x==2&&!hero_frame);
    sample(7,RIGHT);assert(g.x==2);
    sample(8,RIGHT);assert(g.x==3&&!g.keys[0]&&!strcmp(notice,"门已打开"));
    sample(13,RIGHT);assert(g.x==4&&*notice);
    sample(18,RIGHT);assert(g.x==4&&!strcmp(notice,"缺少对应颜色钥匙"));
    update(19,RIGHT);assert(!dirty);
    sample(19,RIGHT|UP);assert(g.x==4&&g.y==4&&hero_frame&&*notice);
    sample(20,UP);assert(g.y==4);
    sample(21,UP|LEFT);assert(g.x==3&&g.y==4&&hero_frame);
    sample(21,0);sample(21,LEFT);assert(g.x==2);
    sample(21,0);sample(50,0);assert(g.x==2&&!hero_frame);
    sample(106,0);assert(!*notice);
    sample(107,DOWN);assert(g.y==5);
    sample(147,DOWN);assert(g.y==6); /* no backlog of moves after a stall */
    sample(147,0);
    notice="获得圣光徽，可在菜单查看怪物手册";dirty=1;check_frame();
    for(u32 t=148;t<=310;t++)sample(t,0);
    assert(!*notice);
    mode=MENU;dirty=1;sample(311,UP);sample(350,UP);
    action(4);sample(351,UP);assert(mode==PLAY&&g.y==6);
    sample(352,0);sample(353,UP);assert(g.y==5);
    sample(354,0);sample(UINT_MAX-3,UP);assert(g.y==4);
    sample(3,UP);assert(g.y==4);
    sample(4,UP);assert(g.y==3);
    sample(5,0);
    puts("PASS walking: first press, overlap, release, turn mid-stride, repeat across doors, notices, menu and tick wrap");
}
static void check_display(void){
    initialize_game();mode=PLAY;displayed_floor=-1;
    for(g.floor=0;g.floor<FLOORS;g.floor++){
        for(int f=0;f<16;f++){
            animation_frame=f&1;hero_frame=f%4;hero_direction=f/4;
            g.x=f%11;g.y=(f*7)%11;
            dirty=1;check_frame();
        }
    }
    g.floor=0;
    memset(lcd,0,sizeof(lcd));draw_frame(lcd,1);check_frame();
    puts("PASS partial LCD updates match full redraws across 27 maps and all hero poses");
}
int main(void){
    unsigned int n=0x12345678u,i;
    assert(PITCH==80&&sizeof(screen)==19200);
    for(i=0;i<16;i++)pixel(i,0,i);
    for(i=0;i<8;i++)assert(screen[i]==((2*i<<4)|(2*i+1)));
    for(i=0;i<16;i++)assert(screen_gray(i,0)==i);
    pixel(WIDTH-2,HEIGHT-1,12);
    pixel(WIDTH-1,HEIGHT-1,7);
    assert(screen[sizeof(screen)-1]==0xc7);
    /* Map and status bar both show the three key silhouettes on white. */
    rect(0,0,WIDTH,HEIGHT,5);sprite(0,0,0);
    assert(screen_gray(0,0)==15);
    for(i=0;i<3;i++){
        draw_sprite(0,0,21+i,1,1);assert(screen_gray(0,0)==15);
        sprite(0,0,21+i);assert(screen_gray(0,0)==15);
    }
    rect(0,0,SPRITE_SIZE,SPRITE_SIZE,10);
    draw_sprite(0,0,300,1,1);assert(screen_gray(0,0)==10);
    rect(0,0,WIDTH,HEIGHT,15);text(0,0,"A",0);
    {int black=0,white=0;for(i=0;i<12*12;i++){
        int x=i%12,y=i/12,c=screen_gray(x,y);
        black+=c==0;white+=c==15;
    }assert(black>0&&white>0);}
    puts("PASS palette: 16 packed gray shades, white map and HUD key backgrounds, hero overlay and black text");
    initialize_game();
    mode=PLAY;
    g.hp=100000000;g.atk=g.def=1000000;g.gold=g.exp=INT_MAX;
    for(i=0;i<3;i++)g.keys[i]=1000000;
    render();
    /* Both extreme digits of every field must fit inside the cell. */
    assert(screen_gray(63,5)==15&&screen_gray(96,5)==15);
    assert(screen_gray(118,5)==15&&screen_gray(156,5)==15);
    for(i=0;i<3;i++){
        int x=HUD_KEY_X+i*HUD_KEY_STEP;
        assert(screen_gray(x+(i==2?10:23),21)==BLACK&&screen_gray(x+48,21)==BLACK);
        assert(screen_gray(x+20,36)==BLACK&&screen_gray(x+45,36)==BLACK);
    }
    g.x=0;g.y=1;set(g.floor,0,0,0);
    touch_at(MAP_X+SPRITE_SIZE/2,MAP_Y);
    assert(g.x==0&&g.y==0);
    puts("PASS compact status fits max save values; top map row responds to touch");
    for(i=0;i<100000;i++){
        unsigned int d,q,r;n=n*1664525u+1013904223u;d=(n^0xa5555555u)|1;
        q=__udivsi3(n,d);r=__umodsi3(n,d);assert(q==n/d&&r==n%d);
        {int a=(int)n,b=(int)(d>>2)+1;assert(__divsi3(a,b)==a/b&&__modsi3(a,b)==a%b);}
    }
    assert(__udivsi3(0xffffffffu,1)==0xffffffffu&&__umodsi3(0xffffffffu,1)==0);
    check_title();
    initialize_game();snapshot("title");touch_at(70,125);assert(mode==OPENING);snapshot("opening");
    action(4);assert(mode==PLAY);snapshot("game");
    touch_at(80,230);assert(mode==MENU);snapshot("menu");action(4);
    input_now=100;action(3);assert(mode==DIALOG&&dialog_count==PAGE_COUNT(fairy_first));snapshot("dialogue");
    for(i=0;i<PAGE_COUNT(fairy_first);i++)action(5);assert(mode==PLAY);
    assert(g.keys[0]==1&&g.keys[1]==1&&g.keys[2]==1);
    for(i=0;i<9;i++)action(3);
    assert(g.floor==1 && !*notice);
    touch_at(80,ACTION_BAR_Y+1);assert(mode==MENU);action(4);
    notice="门已打开";render();update(input_now+90,0);assert(!*notice);
    g.flags|=BOOKFLAG|FLYFLAG;g.floor=1;book();snapshot("book");action(4);fly();snapshot("fly");action(4);
    open_shop(0);snapshot("shop");action(4);
    g.x=5;g.y=5;g.map[1][5*11+6]=201;g.atk=50;g.def=20;
    input_now=200;action(0);assert(mode==BATTLE);snapshot("battle");
    update(206,0);update(212,0);action(5);assert(mode==PLAY&&g.x==6);
    mode=MENU;open_storage(1,PLAY);snapshot("save-slots");action(5);snapshot("save-confirm");action(4);action(4);
    mode=ABOUT;snapshot("about");mode=HELP;snapshot("help");mode=WIN;snapshot("ending");
    for(i=0;i<27;i++){g.floor=i;mode=PLAY;render();}
    check_walk();check_display();
    puts("PASS portrait input, 100000 arithmetic cases, battle, dialogue, 27 floors and 14 rendered screens");
    return 0;
}
