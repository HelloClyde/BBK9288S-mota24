/* Walk into the actual map objects and drive each conversation through input. */
#include <assert.h>
#include <stdio.h>
#include "mota24.c"

enum { RIGHT, LEFT, DOWN, UP, BACK, OK };

static void approach(int floor,int x,int y,int direction){
    assert(mode==PLAY);
    arrive(floor,x,y);
    action(direction);
}

static void read_pages(const StoryPage *pages,int count,int after){
    int i;
    assert(mode==DIALOG&&dialog_pages==pages&&dialog_count==count);
    action(BACK);action(UP);
    for(i=0;i<count;i++){
        assert(mode==DIALOG&&dialog_page==i&&pages[i].body[0]);
        assert(lines_at(pages[i].body,-1)<=10);
        render();
        if(i%2)touch_at(80,210);else action(OK);
    }
    assert(mode==after);
}
#define READ(sequence,after) read_pages(sequence,PAGE_COUNT(sequence),after)

static void encounters(void){
    int i;
    initialize_game();action(OK);
    for(i=0;i<PAGE_COUNT(opening_pages);i++){
        assert(mode==OPENING&&story_page==i);
        assert(lines_at(opening_pages[i].body,-1)<=9);render();action(OK);
    }
    assert(mode==PLAY&&!*notice);
    action(UP);READ(fairy_first,PLAY);
    action(UP);action(LEFT);READ(fairy_reminder,PLAY);
    assert(g.keys[0]==1&&g.keys[1]==1&&g.keys[2]==1);

    approach(2,7,9,DOWN);READ(sage_free,PLAY);
    approach(2,9,9,DOWN);READ(merchant_free,PLAY);
    assert(g.atk==80&&g.def==40);
    approach(4,5,1,UP);READ(thief_first,PLAY);
    action(UP);READ(thief_wait,PLAY);
    approach(12,9,0,RIGHT);
    approach(4,5,1,UP);READ(thief_done,PLAY);
    assert(!tile(18,5,8)&&!tile(18,5,9)&&!tile(4,5,0));

    g.gold=g.exp=499;
    approach(15,4,4,UP);READ(sage_offer,DIALOG);READ(sage_later,PLAY);
    approach(15,6,4,UP);READ(merchant_offer,DIALOG);READ(merchant_later,PLAY);
    assert(g.gold==499&&g.exp==499&&g.atk==80&&g.def==40);
    g.gold=g.exp=500;
    approach(15,4,4,UP);READ(sage_offer,DIALOG);READ(sage_sold,PLAY);
    approach(15,6,4,UP);READ(merchant_offer,DIALOG);READ(merchant_sold,PLAY);
    assert(!g.gold&&!g.exp&&g.atk==200&&g.def==160);
    assert(!tile(15,4,3)&&!tile(15,6,3));

    approach(18,5,5,UP);READ(princess_dialog,PLAY);
    assert(g.flags&PRINCESS);
    action(UP);read_pages(&princess_dialog[PAGE_COUNT(princess_dialog)-1],1,PLAY);
}

static void shops(void){
    static const int visits[][4]={{3,5,1,UP},{11,5,9,UP},{5,0,7,RIGHT},
                                  {13,3,6,RIGHT},{5,9,3,RIGHT},{12,1,0,LEFT}};
    int i;
    initialize_game();action(OK);action(BACK);
    g.gold=25;
    for(i=0;i<6;i++){
        const int *v=visits[i];
        approach(v[0],v[1],v[2],v[3]);
        if(i==0)READ(shop_intro,DIALOG);
        read_pages(&shop_offers[i],1,SHOP);
        assert(shop==i&&selection==0);
        if(i==0){action(DOWN);action(OK);assert(!g.gold&&g.atk==14);}
        action(BACK);assert(mode==PLAY);
    }
}

static void final_route(int secret){
    int i,gold,exp;
    Enemy e;
    initialize_game();action(OK);action(BACK);
    action(UP);READ(fairy_first,PLAY);
    g.seconds=secret?1499:1500;
    approach(16,5,4,LEFT);
    if(secret){
        READ(elder_secret,PLAY);assert(g.flags&ICE);
        approach(0,5,8,LEFT);READ(fairy_ice,PLAY);
        assert((g.flags&(ICE|SECRET))==SECRET);
    }else assert(mode==PLAY&&!(g.flags&ICE));
    approach(7,4,4,RIGHT);
    approach(0,5,8,LEFT);
    read_pages(fairy_bless,PAGE_COUNT(fairy_bless)-!secret,PLAY);
    assert((g.flags&BLESS)&&g.hp==1333);

    approach(16,5,6,UP);assert(mode==PLAY&&!(g.flags&BOSS16));
    g.atk=g.def=100000;
    action(UP);READ(red_challenge,BATTLE);
    action(OK);assert(mode==PLAY&&(g.flags&BOSS16));
    e=enemy(208);gold=g.gold;exp=g.exp;
    approach(19,5,7,UP);
    update(100,0);assert(mode==DIALOG&&battle_round==0);
    READ(demon_challenge,BATTLE);
    update(105,0);assert(!battle_round);
    update(106,0);assert(battle_round==1&&g.gold==gold);
    update(118,0);READ(demon_retreat,PLAY);
    finish_battle();update(140,0);
    assert((g.flags&BOSS19)&&g.gold==gold+e.gold&&g.exp==exp+e.exp&&!tile(19,5,6));
    approach(21,5,2,UP);assert(mode==BATTLE);touch_at(80,210);
    READ(demon_defeat,secret?PLAY:WIN);assert(g.flags&BOSS21);
    if(secret){
        action(UP);assert(g.floor==22);
        approach(22,5,2,RIGHT);READ(fairy_hidden,PLAY);
        assert(tile(26,5,3)==257);
        approach(23,3,5,RIGHT);approach(24,7,5,LEFT);
        approach(22,5,2,RIGHT);READ(fairy_unseal,PLAY);
        assert((g.flags&BLOOD)&&tile(26,5,3)==258);
        approach(26,5,4,UP);assert(mode==BATTLE);action(OK);
    }
    for(i=0;i<=PAGE_COUNT(ending_pages);i++){
        assert(mode==WIN&&story_page==i);
        if(i<PAGE_COUNT(ending_pages))assert(lines_at(ending_pages[i].body,-1)<=9);
        render();action(OK);
    }
    assert(mode==TITLE&&selection==0);
}

int main(void){
    encounters();shops();final_route(0);final_route(1);
    puts("PASS story: NPC branches, six shops, battle dialogue, rewards and both endings");
    return 0;
}
