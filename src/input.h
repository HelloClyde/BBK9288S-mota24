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
/* K5 bits are right, left, down, up. Only a fresh press starts movement.
 * Never wait for the previous key to come up, or for a step to finish. */
enum { WALK_DELAY=8, WALK_PERIOD=5 };
static void poll_walk(u32 now,u32 held){
    u32 pressed=held&~direction_keys;
    direction_keys=held;
    if(mode!=PLAY){repeat_direction=0;return;}
    if(pressed){
        repeat_direction=pressed&-pressed;
        repeat_due=now+WALK_DELAY;
    }else{
        if(!(repeat_direction&held)){repeat_direction=0;return;}
        if((s32)(now-repeat_due)<0)return;
        repeat_due=now+WALK_PERIOD;
    }
    for(int k=0;k<4;k++)if(repeat_direction==(1u<<k)){
        int x=g.x,y=g.y,f=g.floor;
        action(k);
        /* Holding against a wall or a locked door must not retrigger its hint. */
        if(mode!=PLAY||(x==g.x&&y==g.y&&f==g.floor))repeat_direction=0;
        break;
    }
}
/* Sample even between 25 ms ticks so a quick release/repress is not lost. */
static void update(u32 now,u32 held){
    input_now=now;
    poll_walk(now,held&15u);
    animate_hero(now);advance_battle(now);
    if(now-animation_tick>=16){animation_tick=now;animation_frame^=1;if(mode==PLAY)dirty=1;}
    if(notice&&*notice&&(mode==PLAY||mode==SLOTS||mode==SHOP)){
        u32 elapsed=now-notice_started;
        if(notice!=last_notice)dirty=1;
        else if(mode==PLAY&&elapsed>=(u32)(notice_width>156?100+notice_width-156:88)){
            notice="";last_notice=0;dirty=1;
        }else if(message_offset(elapsed)!=notice_offset)dirty=1;
    }
}
static void initialize_game(void){
    new_game();mode=TITLE;selection=story_page=0;notice="";help_return=PLAY;hero_direction=3;
    hero_frame=hero_stride=animation_frame=shop_explained=0;animation_tick=input_now=repeat_direction=repeat_due=0;
    direction_keys=0;active_slot=quit_requested=0;last_notice=0;dirty=1;
}
