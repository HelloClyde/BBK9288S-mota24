/* Native 160x240 BBK9288S port with a packed 16-gray framebuffer. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
#include "arithmetic.h"
#include "core.c"
#include "font.h"
#include "sprites_gray.h"
#include "story.h"
#ifndef MOTA_HOST
#include "9288s_sdk.h"
/* Freestanding structure copies emitted by LLVM. */
void *memcpy(void *d,const void *s,unsigned int n){u8 *a=d;const u8 *b=s;while(n--)*a++=*b++;return d;}
void *memset(void *d,int v,unsigned int n){u8 *a=d;while(n--)*a++=(u8)v;return d;}
#endif
#define WIDTH 160
#define HEIGHT 240
#define PITCH (WIDTH/2)
enum { BLACK=0, DARK_GRAY=5, LIGHT_GRAY=10, WHITE_GRAY=15, GRAY_MAX=15, GRAY_STEP=17 };
enum { HUD_KEY_Y=32, HUD_KEY_X=3, HUD_KEY_STEP=52,
       MAP_X=3, MAP_Y=HUD_KEY_Y+SPRITE_SIZE+2, MAP_TILES=11, MAP_WIDTH=MAP_TILES*SPRITE_SIZE, ACTION_BAR_Y=204 };
static u8 screen[PITCH*HEIGHT];
static int dirty;
static u32 input_now,direction_keys,repeat_direction,repeat_due;
static const char *last_notice;
static u32 notice_started;
static int notice_width,notice_offset;
#include "storage_io.h"
#include "storage.h"
/* The left pixel occupies the high nibble. */
static void pixel(int x,int y,u16 c){
    u8 *p;unsigned shift;
    if((unsigned)x>=WIDTH||(unsigned)y>=HEIGHT)return;
    p=screen+y*PITCH+x/2;shift=(x&1)?0:4;
    *p=(u8)((*p&~(15u<<shift))|((c&15u)<<shift));
}
static void rect(int x,int y,int w,int h,u16 c){int a,b;for(b=y;b<y+h;b++)for(a=x;a<x+w;a++)pixel(a,b,c);}
static void border(int x,int y,int w,int h,u16 c){rect(x,y,w,1,c);rect(x,y+h-1,w,1,c);rect(x,y,1,h,c);rect(x+w-1,y,1,h,c);}
#include "text.h"
static void book(void);
static void fly(void);
#include "events.h"
#include "ui_strings.h"
#include "render.h"
#include "display.h"
#include "input.h"
#ifndef MOTA_HOST
#include "native.h"
#endif
