static T_GUI_HWND game_window;
static u32 held_keys,clock_last,clock_remainder,game_ticks,second_tick;
static int timer_running,tap_pressed,tap_x,tap_y,paint_pending,focused;

#define LCD_MODE0 (*(volatile u8 *)0x00380200u)
#define LCD_VRAM ((volatile u8 *)0x003c0000u)
/* Already configured by the firmware. K5.0..3 are active-low direction keys. */
static u32 read_directions(void){
    return ~(u32)*(volatile const u8 *)0x000402c1u&15u;
}
enum { LCD_BPP_MASK=0x07, LCD_BPP_4=0x02, LCD_LUT_PASS=0x10 };
static u8 saved_lcd_mode;

static int lcd_set_16_gray(void){
    const unsigned mask=LCD_BPP_MASK|LCD_LUT_PASS;
    const unsigned flags=LCD_BPP_4|LCD_LUT_PASS;
    u8 mode=LCD_MODE0;
    LCD_MODE0=(u8)((mode&~mask)|flags);
    return (LCD_MODE0&mask)==flags;
}

static void present(void){
    static const u16 anchors[]={0, PITCH*10+47, PITCH*54+39, PITCH*100+20, PITCH*120, sizeof(screen)-1};
    const unsigned mask=LCD_BPP_MASK|LCD_LUT_PASS;
    int restore=paint_pending;
    unsigned int i;

    if((LCD_MODE0&mask)!=(LCD_BPP_4|LCD_LUT_PASS)){
        if(!lcd_set_16_gray())return;
        restore=1;
    }
    /* MiniGUI may submit its 2-bpp backing surface after a paint or focus event. */
    for(i=0;!restore&&i<sizeof(anchors)/sizeof(anchors[0]);i++)
        restore=LCD_VRAM[anchors[i]]!=screen[anchors[i]];
    if(dirty)draw_frame(LCD_VRAM,restore);
    else if(restore)blit(LCD_VRAM,0,0,WIDTH,HEIGHT);
    dirty=paint_pending=0;
}

static int logical_key(unsigned int key){
    switch(key){
    case SCANCODE_CURSORRIGHT:case SCANCODE_CURSORBLOCKRIGHT:return 0;
    case SCANCODE_CURSORLEFT:case SCANCODE_CURSORBLOCKLEFT:return 1;
    case SCANCODE_CURSORDOWN:case SCANCODE_CURSORBLOCKDOWN:return 2;
    case SCANCODE_CURSORUP:case SCANCODE_CURSORBLOCKUP:return 3;
    case SCANCODE_ESCAPE:case SCANCODE_BACKSPACE:return 4;
    case SCANCODE_ENTER:case SCANCODE_KEYPADENTER:return 5;
    default:return -1;}
}
static void repaint(T_GUI_HWND window){
    T_GUI_HDC paint=tpDL_GUITable->BeginPaint(window);
    tpDL_GUITable->EndPaint(window,paint);
    paint_pending=1;
}
static void advance_clock(void){
    u32 tick=tpDL_GUITable->GetTickCount();
    /* Firmware counter units are 2.5 ms. Accumulate deltas across wrap. */
    clock_remainder+=tick-clock_last;clock_last=tick;
    game_ticks+=clock_remainder/10;clock_remainder%=10;
    if(mode==PLAY||mode==BATTLE)g.seconds+=(game_ticks-second_tick)/40;
    second_tick+=((game_ticks-second_tick)/40)*40;
    update(game_ticks,focused?read_directions():0);
}
static T_WORD window_proc(T_GUI_HWND window,T_WORD msg,T_GUI_WPARAM key,T_GUI_LPARAM data){
    if(msg==MSG_PAINT){repaint(window);return 0;}
    if(msg==MSG_ERASEBKGND)return 0;
    if(msg==MSG_TIMER&&key==1)return 0;
    else if(msg==MSG_KEYDOWN||msg==MSG_KEYUP){
        int k=logical_key(key);if(k<0)return 0;
        if(msg==MSG_KEYUP)held_keys&=~(1u<<k);
        else if(!(held_keys&(1u<<k))){
            held_keys|=1u<<k;
            /* Map directions come only from K5. A delayed MiniGUI key message
             * must never add another step or restart a released direction. */
            if(k>=4||mode!=PLAY)action(k);
        }
    }else if(msg==MSG_KILLFOCUS){
        focused=0;held_keys=direction_keys=repeat_direction=0;tap_pressed=0;
    }else if(msg==MSG_SETFOCUS){
        focused=1;direction_keys=read_directions();repeat_direction=0;
        return tpDL_GUITable->DefaultMainWinProc(window,msg,key,data);
    }
    else if(msg==MSG_LBUTTONDOWN){tap_pressed=1;tap_x=(short)(data&65535);tap_y=(short)((u32)data>>16);}
    else if(msg==MSG_LBUTTONUP){
        int x=(short)(data&65535),y=(short)((u32)data>>16),dx=x-tap_x,dy=y-tap_y;
        if(tap_pressed&&dx>=-6&&dx<=6&&dy>=-6&&dy<=6)touch_at(x,y);tap_pressed=0;
    }else if(msg==MSG_CLOSE){
        if(mode==TITLE||mode==ABOUT||mode==HELP)quit_requested=1;
        else{mode=MENU;selection=8;dirty=1;}
    }else return tpDL_GUITable->DefaultMainWinProc(window,msg,key,data);
    return 0;
}
T_WORD App_Main(void){
    T_GUI_MainWinCreate d;T_GUI_Msg msg;u8 *p=(u8*)&d;unsigned int i;T_WORD result=0;
    if(!tpDL_GUITable||!tpDL_FSTable)return -1;
    /* Reject incompatible LCD sizes instead of passing a short full-frame buffer. */
    if(tpDL_GUITable->GetScrWidth()!=WIDTH||tpDL_GUITable->GetScrHeight()!=HEIGHT)return -1;
    initialize_game();held_keys=clock_remainder=game_ticks=second_tick=0;tap_pressed=paint_pending=0;
    displayed_floor=-1;focused=1;
    saved_lcd_mode=LCD_MODE0;
    for(i=0;i<sizeof(d);i++)p[i]=0;
    d.dwStyle=WS_VISIBLE;d.dwExStyle=WS_EX_TOPMOST;d.spCaption=(const T_BYTE*)"MOTA24";
    d.MainWindowProc=window_proc;d.rx=WIDTH;d.by=HEIGHT;d.iBkColor=15;
    game_window=tpDL_GUITable->CreateMainWindow(&d);
    if(!game_window||game_window==HWND_INVALID)return -1;
    tpDL_GUITable->ShowStatusBarAndDesktop(FALSE,FALSE);
    tpDL_GUITable->ShowWindow(game_window,SW_SHOWNORMAL);tpDL_GUITable->SetActiveWindow(game_window);
    tpDL_GUITable->SetFocus(game_window);tpDL_GUITable->EnableKeyBoard();
    clock_last=tpDL_GUITable->GetTickCount();timer_running=tpDL_GUITable->SetTimer(game_window,1,1);
    if(!timer_running||!lcd_set_16_gray())result=-1;
    else{
        dirty=1;present();
        while(!quit_requested){
            if(tpDL_ROS33Table&&tpDL_ROS33Table->ros33_rot_rdq)bb9288_task_yield();
            if(tpDL_GUITable->GetMessage(&msg,0)<=0)break;
            if(msg.message!=MSG_IDLE){
                tpDL_GUITable->TranslateMessage(&msg);tpDL_GUITable->DispatchMessage(&msg);
            }
            if(!quit_requested){advance_clock();present();}
        }
        for(i=0;i<sizeof(screen);i++)LCD_VRAM[i]=0;
    }
    if(timer_running)tpDL_GUITable->KillTimer(game_window,1);
    held_keys=0;LCD_MODE0=saved_lcd_mode;
    tpDL_GUITable->DestroyMainWindow(game_window);
    tpDL_GUITable->ThrowAwayMessages(game_window);
    tpDL_GUITable->ShowStatusBarAndDesktop(TRUE,TRUE);
    tpDL_GUITable->MainWindowCleanup(game_window);return result;
}
