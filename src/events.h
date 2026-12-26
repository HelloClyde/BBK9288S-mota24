static int animation_frame,hero_direction;
static int story_page,help_return;
static u32 animation_tick;
static int hero_frame,hero_stride;
static u32 hero_step_tick;
static const StoryPage *dialog_pages;
static int dialog_page,dialog_count,dialog_return,shop_explained;
static const StoryPage *next_pages;
static int next_count;
static void begin_dialog(const StoryPage *pages,int count){
    next_pages=0;dialog_return=PLAY;dialog_pages=pages;dialog_count=count;dialog_page=0;mode=DIALOG;hero_frame=0;repeat_direction=0;
}
#define SHOW_PAGES(seq) begin_dialog(seq,PAGE_COUNT(seq))
#define FOLLOW_WITH(seq) do { next_pages=(seq);next_count=PAGE_COUNT(seq); } while(0)
/* Presentation advances independently; the deterministic core commits once. */
static Enemy battle_enemy;
static int battle_id,battle_dx,battle_dy,battle_hp,battle_hero_hp;
static int battle_phase,battle_round,battle_last,battle_amount,battle_special;
static u32 battle_due;
static void finish_battle(void){
    if(mode!=BATTLE)return;
    mode=PLAY;move(battle_dx,battle_dy);hero_frame=0;repeat_direction=0;
    if(mode==WIN)story_page=0;
    if(g.floor==19&&g.x==5&&g.y==6&&battle_id==208) {
        SHOW_PAGES(demon_retreat);
    }else if(g.floor==21&&g.x==5&&g.y==1&&battle_id==208) {
        int after=mode;
        SHOW_PAGES(demon_defeat);
        dialog_return=after;
    }
    dirty=1;
}
static int begin_battle(int dx,int dy,int id){
    int loss=damage(id);
    if(loss<0||loss>=g.hp)return 0;
    battle_enemy=enemy(id);battle_id=id;battle_dx=dx;battle_dy=dy;
    battle_hp=battle_enemy.hp;battle_hero_hp=g.hp;
    battle_special=special_damage(battle_enemy);
    battle_phase=battle_special?0:1;battle_round=0;battle_last=3;battle_amount=0;
    battle_due=input_now+6;mode=BATTLE;repeat_direction=0;hero_frame=0;dirty=1;return 1;
}
static void advance_battle(u32 now){
    if(mode!=BATTLE||(s32)(now-battle_due)<0)return;
    dirty=1;battle_due=now+6;
    if(battle_phase==0){battle_hero_hp-=battle_special;battle_amount=battle_special;battle_last=2;battle_phase=1;}
    else if(battle_phase==1){
        int hit=g.atk-battle_enemy.def;
        battle_round++;battle_amount=hit<battle_hp?hit:battle_hp;
        battle_hp-=battle_amount;battle_last=0;
        battle_phase=battle_hp?2:3;if(!battle_hp)battle_due=now+12;
    }else if(battle_phase==2){
        battle_amount=max(0,battle_enemy.atk-g.def);battle_hero_hp-=battle_amount;
        battle_last=1;battle_phase=1;
    }else finish_battle();
}
/* Keep scripted conversations separate from short item and movement feedback. */
static void npc_dialog(int t,int floor,u32 flags,int paid){
    if(mode==SHOP){
        if(shop<2&&!shop_explained){
            shop_explained=1;
            SHOW_PAGES(shop_intro);
            next_pages=&shop_offers[shop];next_count=1;
        }else begin_dialog(&shop_offers[shop],1);
        dialog_return=SHOP;
    }else if(floor==0){
        if(!(flags&INTRO))SHOW_PAGES(fairy_first);
        else if(flags&ICE)SHOW_PAGES(fairy_ice);
        else if(flags&CROSS)begin_dialog(fairy_bless,PAGE_COUNT(fairy_bless)-!(flags&SECRET));
        else SHOW_PAGES(fairy_reminder);
    }else if(floor==2){
        if(t==121)SHOW_PAGES(sage_free);else SHOW_PAGES(merchant_free);
    }else if(t==123){
        if(!(flags&THIEF))SHOW_PAGES(thief_first);
        else if(flags&HAMMER)SHOW_PAGES(thief_done);
        else SHOW_PAGES(thief_wait);
    }else if(floor==15){
        if(t==121){
            SHOW_PAGES(sage_offer);
            if(paid)FOLLOW_WITH(sage_sold);else FOLLOW_WITH(sage_later);
        }else{
            SHOW_PAGES(merchant_offer);
            if(paid)FOLLOW_WITH(merchant_sold);else FOLLOW_WITH(merchant_later);
        }
    }else if(floor==16){
        if(g.flags&ICE)SHOW_PAGES(elder_secret);
        else notice="";
    }else if(t==132){
        if(flags&PRINCESS)begin_dialog(&princess_dialog[PAGE_COUNT(princess_dialog)-1],1);
        else SHOW_PAGES(princess_dialog);
    }else if(floor==22){
        if((flags&(FIRE|HEART))==(FIRE|HEART))SHOW_PAGES(fairy_unseal);
        else SHOW_PAGES(fairy_hidden);
    }
    if(mode==DIALOG)notice="";
}
static void walk(int dx,int dy){
    int x=g.x,y=g.y,floor=g.floor,t=tile(g.floor,g.x+dx,g.y+dy);u32 flags=g.flags;
    /* Keep feedback readable as the player walks on. A new event replaces it. */
    if(t!=0){notice="";last_notice=0;}
    if(mode==PLAY&&t>=201&&t<300&&enemy_base[t].hp&&
       !(floor==20&&x+dx==5&&y+dy==7)&&
       !(floor==18&&x+dx==10&&y+dy==10&&!(g.flags&PRINCESS))&&
       !(floor==21&&x+dx==5&&y+dy==0&&!(g.flags&BOSS21))&&begin_battle(dx,dy,t)){
        if(floor==16&&t==245&&x+dx==5&&y+dy==5)SHOW_PAGES(red_challenge);
        if(floor==19&&t==208&&x+dx==5&&y+dy==6)SHOW_PAGES(demon_challenge);
        if(mode==DIALOG)dialog_return=BATTLE;
        return;
    }
    move(dx,dy);if(mode==WIN)story_page=0;
    if((mode==PLAY||mode==SHOP)&&((t>=121&&t<=124)||t==131||t==132))
        npc_dialog(t,floor,flags,tile(floor,x+dx,y+dy)==0);
    if(g.x!=x||g.y!=y||g.floor!=floor){hero_stride^=1;hero_frame=hero_stride?1:3;hero_step_tick=input_now;}
}
static void animate_hero(u32 now){
    if(hero_frame&&now-hero_step_tick>=3){hero_frame=0;dirty=1;}
}
static void book(void){if(g.flags&BOOKFLAG){mode=BOOK;bookpage=0;}else notice="先找到一层圣光徽";}
static void fly(void){if((g.flags&FLYFLAG)&&g.floor<21){mode=FLY;selection=g.floor;}else notice="需要风之罗盘，21层起无法传送";}
static void action(int key){
    dirty=1;
    if(mode==SLOTS){
        int count=storage_saving?SAVE_SLOTS:SAVE_SLOTS+1;
        if(key==4){mode=storage_return;selection=mode==TITLE?1:0;notice="";return;}
        if(key==2)selection=(selection+1)%count;if(key==3)selection=(selection+count-1)%count;
        if(key==5){if(!storage_saving&&!slot_valid[selection]){notice="此位置没有有效存档";return;}confirm_yes=0;mode=SAVE_CONFIRM;notice="";}return;
    }
    if(mode==SAVE_CONFIRM){
        if(key==4){mode=SLOTS;return;}
        if(key<4)confirm_yes=!confirm_yes;
        if(key==5){
            if(!confirm_yes){mode=SLOTS;return;}
            if(storage_saving){if(save_slot(selection)){if(storage_after<0){quit_requested=1;mode=PLAY;}else {mode=storage_after;if(mode==TITLE){selection=1;notice="";}}}else {scan_slots();mode=SLOTS;}}
            else if(read_slot(selection,&save_buffer)){g=save_buffer;if(selection<SAVE_SLOTS)active_slot=selection;mode=PLAY;notice=selection==SAVE_SLOTS?"旧档已读取，请保存到新目录":"进度已读取";hero_frame=0;repeat_direction=0;}
            else {mode=SLOTS;notice="读取失败，当前进度保留";scan_slots();}
        }return;
    }
    if(mode==BATTLE){if(key==5)finish_battle();return;}
    if(mode==ABOUT){if(key==4||key==5){mode=TITLE;selection=3;}return;}
    if(mode==DIALOG){
        if(key==5&&++dialog_page>=dialog_count){
            if(next_pages){
                dialog_pages=next_pages;dialog_count=next_count;dialog_page=0;next_pages=0;
            }else{
                mode=dialog_return;selection=0;repeat_direction=0;
                if(mode==BATTLE)battle_due=input_now+6;
            }
        }
        return;
    }
    if(mode==TITLE){
        if(key==2)selection=(selection+1)%5;if(key==3)selection=(selection+4)%5;
        if(key==5){if(selection==0){new_game();shop_explained=hero_frame=hero_stride=story_page=0;hero_direction=3;mode=OPENING;}
            else if(selection==1)open_storage(0,PLAY);
            else if(selection==2){help_return=TITLE;mode=HELP;}
            else if(selection==3)mode=ABOUT;else quit_requested=1;}
        return;
    }
    if(mode==OPENING){if(key==4||(key==5&&++story_page>=PAGE_COUNT(opening_pages))){mode=PLAY;notice="";}return;}
    if(mode==WIN){if(key==5){if(++story_page>PAGE_COUNT(ending_pages)){mode=TITLE;selection=0;notice="";}}return;}
    if(mode==HELP&&(key==4||key==5)){mode=help_return;return;}
    if(key==4){if(mode==PLAY){mode=MENU;selection=0;}else mode=PLAY;return;}
    if(mode==PLAY){if(key<4){static const int dirs[]={2,1,0,3};hero_direction=dirs[key];}if(key==0)walk(1,0);if(key==1)walk(-1,0);if(key==2)walk(0,1);if(key==3)walk(0,-1);if(key==5){mode=MENU;selection=0;}return;}
    if(mode==MENU){if(key==2)selection=(selection+1)%9;if(key==3)selection=(selection+8)%9;if(key==5){switch(selection){case 0:mode=PLAY;break;case 1:book();break;case 2:fly();break;case 3:open_storage(1,PLAY);break;case 4:open_storage(0,PLAY);break;case 5:help_return=PLAY;mode=HELP;break;case 6:mode=RESTART;break;case 7:open_storage(1,TITLE);break;case 8:open_storage(1,-1);break;}}return;}
    if(mode==SHOP){if(key==2)selection=(selection+1)%3;if(key==3)selection=(selection+2)%3;if(key==5)buy(selection);return;}
    if(mode==BOOK){int seen[300],i,n=0;for(i=0;i<300;i++)seen[i]=0;for(i=0;i<121;i++){int t=g.map[g.floor][i];if(t>=201&&t<300&&enemy_base[t].hp)seen[t]=1;}for(i=201;i<300;i++)n+=seen[i];if((key==0||key==2)&&(bookpage+1)*3<n)bookpage++;if((key==1||key==3)&&bookpage>0)bookpage--;if(key==5)mode=PLAY;return;}
    if(mode==FLY){if(key==2||key==3){int d=key==3?1:-1,i=selection+d;while(i>=0&&i<21){if(g.visited&(1u<<i)){selection=i;break;}i+=d;}}if(key==5){if(fly_to(selection)){mode=PLAY;hero_frame=0;repeat_direction=0;}else notice="无法传送到该位置";}return;}
    if(key==5){if(mode==RESTART){new_game();shop_explained=hero_frame=hero_stride=story_page=0;hero_direction=3;mode=OPENING;}else if(mode==WIN){mode=MENU;selection=0;}else mode=PLAY;}
}
