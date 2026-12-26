/* Actions use the original logical keys: right,left,down,up,back,confirm. */
static void touch_at(int x,int y){
    if((unsigned)x>=WIDTH||(unsigned)y>=HEIGHT)return;
    if(mode==PLAY){
        if(y>=(notice&&*notice?220:ACTION_BAR_Y)){if(x<53)book();else if(x<106){mode=MENU;selection=0;}else fly();}
        else if(x>=MAP_X&&x<MAP_X+MAP_WIDTH&&y>=MAP_Y&&y<MAP_Y+MAP_WIDTH){
            int dx=(x-MAP_X)/SPRITE_SIZE-g.x,dy=(y-MAP_Y)/SPRITE_SIZE-g.y;
            if(dx*dx+dy*dy==1)action(dx>0?0:dx<0?1:dy>0?2:3);}
    }else if(mode==TITLE){if(x>=23&&x<137&&y>=119&&y<209){selection=(y-119)/18;action(5);}}
    else if(mode==MENU){if(y>=30&&y<210){selection=(y-30)/20;action(5);}else if(y>=220)action(4);}
    else if(mode==SHOP){if(y>=50&&y<182){selection=(y-50)/44;action(5);}else if(y>=205)action(4);}
    else if(mode==SLOTS){int count=storage_saving?6:7;if(y>=29&&y<29+24*count){selection=(y-29)/24;action(5);}else if(y>=220)action(4);}
    else if(mode==SAVE_CONFIRM){if(y>=173&&y<197){confirm_yes=x>=80;action(5);}else if(y>=220)action(4);}
    else if(mode==BOOK){if(y>=220)action(4);else action(x<80?1:0);}
    else if(mode==FLY){action(y<79?3:y<110?2:y<205?5:4);}
    else if(mode==DIALOG||mode==OPENING||mode==WIN||mode==BATTLE)action(5);
    else action(4);
    dirty=1;
}
/* Called with elapsed 25 ms ticks, also used by host and native CPU tests. */
static void update(u32 now,u32 held){
    u32 repeated;input_now=now;animate_hero(now);advance_battle(now);
    repeated=direction_repeat(held,now,mode==PLAY);
    if(repeated){int i;for(i=0;i<4;i++)if(repeated&(1u<<i)){action(i);break;}}
    if(now-animation_tick>=16){animation_tick=now;animation_frame^=1;if(mode==PLAY)dirty=1;}
    if(notice&&notice[0]&&(mode==PLAY||mode==SLOTS||mode==SHOP)){
        /* Let longer feedback scroll through once before restoring the controls. */
        if(mode==PLAY&&notice==last_notice){
            int extra=text_width(notice)-156;
            if(now-notice_started>=(u32)(extra>0?100+extra:88)){
                notice="";last_notice=0;
            }
        }
        dirty=1;
    }
}
static void initialize_game(void){
    new_game();mode=TITLE;selection=story_page=0;notice="";help_return=PLAY;hero_direction=3;
    hero_frame=hero_stride=animation_frame=shop_explained=0;animation_tick=input_now=repeat_direction=repeat_due=0;
    active_slot=quit_requested=0;last_notice=0;dirty=1;
}
