/* Compact, native-pixel controls shared by all screens. */
static int text_width(const char *s){
    int width=0;
    while(*s){
        int n=(u8)*s>=224?3:(u8)*s>=192?2:1;
        width+=n==1?6:12;s+=n;
    }
    return width;
}
static void centred(int cx,int y,const char *s,int ink){
    text(cx-text_width(s)/2,y,s,ink);
}
static int digits(int n){
    int len=1;while(n>=10){n/=10;len++;}return len;
}
static void diamond(int x,int y,int c){
    rect(x-2,y,5,1,c);rect(x-1,y-1,3,3,c);rect(x,y-2,1,5,c);
}
static void rule(int x,int y,int w){
    rect(x+4,y,w-8,1,LIGHT_GRAY);
    diamond(x+2,y,DARK_GRAY);diamond(x+w-3,y,DARK_GRAY);
}
static void page(const char *title){
    int w=text_width(title);
    rect(0,0,160,240,15);
    border(0,0,160,240,0);
    rect(0,0,160,23,0);
    rect(1,24,158,1,5);
    rule(7,11,65-w/2);rule(88+w/2,11,65-w/2);
    centred(80,5,title,15);
}
static void footer(const char *s){
    rect(1,219,158,1,5);rect(0,221,160,19,0);centred(80,224,s,15);
}
static void highlight(int x,int y,int w,int h){
    rect(x,y,w,h,10);border(x,y,w,h,0);
    rect(x,y,3,h,0);rect(x+w-3,y,3,h,0);
}
static void arrow(int x,int y,int dir,int ink){
    int i;for(i=0;i<4;i++)rect(x+i*dir,y+i,1,7-i*2,ink);
}
static int message_offset(u32 elapsed){
    if(notice_width<=156||elapsed<=50)return 0;
    u32 steps=(notice_width-156+5)/6,phase=elapsed%(100+steps*6);
    u32 pos=phase>50?(phase-50)/6:0;
    return (int)(pos>steps?steps:pos)*6;
}
static void message_text(const char *s){
    int skip,x,y=mode==PLAY?205:203;
    if(!s||!*s)return;
    if(s!=last_notice){
        last_notice=s;notice_started=input_now;notice_width=text_width(s);
    }
    x=notice_width>156?2:(160-notice_width)/2;
    skip=notice_offset=message_offset(input_now-notice_started);
    while(*s){
        int n=(u8)*s>=224?3:(u8)*s>=192?2:1,w=n==1?6:12,i;char ch[4];
        if(skip>0){s+=n;skip-=w;continue;}
        if(x+w>159)break;
        for(i=0;i<n;i++)ch[i]=*s++;
        ch[n]=0;text(x,y,ch,0);x+=w;
    }
}

/* Normal numerals and a 3x7 face for the longest legal save values. */
static void counter(int left,int right,int y,int v,int ink){
    static const u8 narrow[10][7]={
        {7,5,5,5,5,5,7},{2,6,2,2,2,2,7},{7,1,1,7,4,4,7},{7,1,1,7,1,1,7},{5,5,5,7,1,1,1},
        {7,4,4,7,1,1,7},{7,4,4,7,5,5,7},{7,1,1,2,2,2,2},{7,5,5,7,5,5,7},{7,5,5,7,1,1,7}
    };
    int x=right,row,col;
    if(digits(v)*6<=right-left){right_number(right,y,v,ink);return;}
    do{
        const u8 *glyph=narrow[v%10];x-=4;
        for(row=0;row<7;row++)for(col=0;col<3;col++)
            if(glyph[row]&(4>>col))pixel(x+col,y+3+row,ink);
        v/=10;
    }while(v&&x>=left+4);
}
enum { ICON_TOWER, ICON_HP, ICON_GOLD, ICON_XP, ICON_BOOK, ICON_MENU, ICON_FLY };
static void icon(int x,int y,int shape,int ink){
    static const u16 bits[][11]={
        {0x666,0x666,0x7fe,0x3fc,0x198,0x198,0x1f8,0x1b8,0x198,0x198,0x3fc},
        {0,0x18c,0x3de,0x7ff,0x6ff,0x7ff,0x3fe,0x1fc,0xf8,0x70,0x20},
        {0xf8,0x306,0x602,0x4f9,0x489,0x489,0x489,0x4f9,0x203,0x186,0xf8},
        {0x20,0x70,0x70,0x7ff,0x222,0x104,0x88,0x88,0x154,0x18c,0x104},
        {0,0x39c,0x463,0x421,0x421,0x421,0x421,0x421,0x79f,0xe4,0x38},
        {0,0x5ff,0x5ff,0,0x5ff,0x5ff,0,0x5ff,0x5ff,0,0},
        {0xf8,0x104,0x20a,0x419,0x439,0x451,0x4e1,0x581,0x282,0x104,0xf8}
    };
    int j,i;
    for(j=0;j<11;j++)for(i=0;i<11;i++)if(bits[shape][j]&(1024>>i))pixel(x+i,y+j,ink);
}
static void render_status(void){
    static const char *const stat[]={"攻","防","经"};
    static const char *const colour[]={"黄","蓝","红"};
    int f=floor_number(g.floor),i,x,v;
    rect(0,0,160,16,0);
    icon(3,2,ICON_TOWER,15);
    if(!f)text(17,2,"序章",15);
    else if(g.floor==26)text(17,2,"地下",15);
    else {right_number(29,2,f,15);text(29,2,"层",15);}
    rect(43,3,1,10,5);rect(101,3,1,10,5);
    icon(47,2,ICON_HP,15);counter(60,98,2,g.hp,15);
    icon(105,2,ICON_GOLD,15);counter(117,158,2,g.gold,15);
    for(i=0;i<3;i++){
        x=HUD_KEY_X+i*HUD_KEY_STEP;
        v=i==0?g.atk:i==1?g.def:g.exp;
        if(i)rect(x-2,18,1,27,10);
        if(digits(v)<=5){
            if(i==2)icon(x+2,18,ICON_XP,0);
            else sprite(x,17,i?36:35);
            if(v<1000)text(x+15,18,stat[i],5);
            counter(x+16,x+47,18,v,0);
        }else{
            text(x-1,18,stat[i],5);counter(x+10,x+50,18,v,0);
        }
        sprite(x,HUD_KEY_Y,21+i);
        if(g.keys[i]<100000){
            if(g.keys[i]<1000)text(x+15,33,colour[i],5);
            counter(x+16,x+47,33,g.keys[i],0);
        }else counter(x+15,x+47,33,g.keys[i],0);
    }
}
static void controls(void){
    static const char *const labels[]={"手册","菜单","传送"};
    int i,compact=notice&&*notice;
    if(compact)message_text(notice);
    for(i=0;i<3;i++){
        int x=2+53*i,y=compact?220:ACTION_BAR_Y,w=50,h=238-y,c=i==1?15:0;
        rect(x,y,w,h,15-c);border(x,y,w,h,0);
        rect(x+1,y+h-2,w-2,1,i==1?5:10);
        icon(x+5,y+(h-11)/2,ICON_BOOK+i,c);
        text(x+20,y+(h-12)/2,labels[i],c);
    }
}

#include "title_scene.h"

/* Only the panorama is stored. Expand four 2-bit samples to two LCD bytes. */
static void title_panorama(void){
    static const u8 pair[16]={0x00,0x05,0x0a,0x0f,0x50,0x55,0x5a,0x5f,
                              0xa0,0xa5,0xaa,0xaf,0xf0,0xf5,0xfa,0xff};
    int y,x;
    for(y=0;y<TITLE_HEIGHT;y++){
        u8 *dst=screen+y*PITCH;
        for(x=0;x<WIDTH/4;x++){
            u8 t=title_scene[y][x];
            *dst++=pair[t>>4];*dst++=pair[t&15];
        }
    }
    rect(0,TITLE_HEIGHT,WIDTH,HEIGHT-TITLE_HEIGHT,BLACK);
    draw_sprite(25,79,302,1,1);
}

/* The tip, fuller and crossguard are reflected about the two menu edges. */
static void title_ornaments(void){
    int i;
    for(i=0;i<2;i++){
        int x=i?148:11,j;
        diamond(x,123,LIGHT_GRAY);pixel(x,123,BLACK);
        rect(x,127,1,10,DARK_GRAY);
        for(j=0;j<3;j++)rect(x-1,128+3*j,3,1,LIGHT_GRAY);
        for(j=-6;j<=6;j++){
            int d=j<0?-j:j;
            pixel(x+j,137+d/3,DARK_GRAY);
        }
        diamond(x,137,WHITE_GRAY);pixel(x,137,BLACK);
        diamond(x-7,140,DARK_GRAY);diamond(x+7,140,DARK_GRAY);
        rect(x-1,141,3,6,DARK_GRAY);
        rect(x-1,147,1,48,DARK_GRAY);rect(x+1,147,1,48,DARK_GRAY);
        rect(x,141,1,10,LIGHT_GRAY);
        rect(x,190,1,11,LIGHT_GRAY);pixel(x,201,WHITE_GRAY);
        pixel(x-1,155,LIGHT_GRAY);pixel(x+1,185,LIGHT_GRAY);
    }
}

static void draw_title(void){
    int i;
    title_panorama();
    title_ornaments();
    for(i=0;i<5;i++){
        int yy=119+i*18,sel=i==selection;
        if(sel){
            int j;
            for(j=0;j<9;j++){
                int inset=8-j;
                rect(23+inset,yy+j,114-inset*2,1,WHITE_GRAY);
                rect(23+inset,yy+17-j,114-inset*2,1,WHITE_GRAY);
            }
            arrow(40,yy+5,1,BLACK);arrow(119,yy+5,-1,BLACK);
            arrow(36,yy+5,1,LIGHT_GRAY);arrow(123,yy+5,-1,LIGHT_GRAY);
        }
        centred(80,yy+3,title_items[i],sel?BLACK:WHITE_GRAY);
    }
    if(notice&&*notice)centred(80,220,notice,WHITE_GRAY);
    else {
        rect(25,224,31,1,DARK_GRAY);rect(104,224,31,1,DARK_GRAY);
        diamond(57,224,LIGHT_GRAY);diamond(102,224,LIGHT_GRAY);
        centred(80,218,"9288S",LIGHT_GRAY);
    }
}
