/* Copy whole LCD bytes. A 14 px cell starts on an odd pixel, so its
 * bounding bytes also contain two unchanged pixels from the back buffer. */
static void blit(volatile u8 *lcd,int x,int y,int w,int h){
    int left=x/2,right=(x+w+1)/2;
    for(int row=y;row<y+h;row++){
        int offset=row*PITCH;
        for(int b=left;b<right;b++)lcd[offset+b]=screen[offset+b];
    }
}

/* Menus and transitions redraw in full. While walking, repaint only the
 * cells, counters and feedback whose visible state actually changed. */
static int displayed_floor=-1;
static void draw_frame(volatile u8 *lcd,int restore){
    static int stats[8],compact;
    static u32 cells[MAP_TILES*MAP_TILES];
    if(mode!=PLAY){
        displayed_floor=-1;
        render();
        blit(lcd,0,0,WIDTH,HEIGHT);
        return;
    }
    int full=restore||displayed_floor!=g.floor;
    int values[]={g.hp,g.gold,g.atk,g.def,g.exp,g.keys[0],g.keys[1],g.keys[2]};
    int hud=full;
    for(int i=0;i<8;i++){
        if(stats[i]!=values[i])hud=1;
        stats[i]=values[i];
    }
    if(full){
        displayed_floor=g.floor;
        render();
    }else if(hud){
        rect(0,0,WIDTH,MAP_Y-1,WHITE_GRAY);
        render_status();
        blit(lcd,0,0,WIDTH,MAP_Y-1);
    }
    for(int y=0;y<MAP_TILES;y++)for(int x=0;x<MAP_TILES;x++){
        int i=y*MAP_TILES+x,t=g.map[g.floor][i];
        /* Bits 0..8 identify the tile, bit 9 its animation, then the hero pose. */
        u32 code=t|((animation_frame&sprite_animated[t])<<9);
        if(x==g.x&&y==g.y)code|=(1+hero_direction*4+hero_frame)<<10;
        if(!full&&cells[i]!=code){
            draw_cell(x,y);
            blit(lcd,MAP_X+x*SPRITE_SIZE,MAP_Y+y*SPRITE_SIZE,SPRITE_SIZE,SPRITE_SIZE);
        }
        cells[i]=code;
    }
    int hint=notice&&*notice;
    if(full)blit(lcd,0,0,WIDTH,HEIGHT);
    else if(hint!=compact||(hint&&(notice!=last_notice||message_offset(input_now-notice_started)!=notice_offset))){
        rect(0,ACTION_BAR_Y,WIDTH,HEIGHT-ACTION_BAR_Y,WHITE_GRAY);
        controls();
        blit(lcd,0,ACTION_BAR_Y,WIDTH,HEIGHT-ACTION_BAR_Y);
    }
    compact=hint;
}
