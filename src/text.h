static void text(int x,int y,const char *s,u16 c){
    while(*s){unsigned int ch=(u8)*s++;int lo=0,hi=(int)(sizeof(glyphs)/sizeof(glyphs[0]))-1,j,k;
        if(ch>=224){ch=((ch&15)<<12)|(((u8)s[0]&63)<<6)|((u8)s[1]&63);s+=2;}
        else if(ch>=192){ch=((ch&31)<<6)|((u8)*s++&63);}
        while(lo<=hi){int m=(lo+hi)/2;if(glyphs[m].code<ch)lo=m+1;else if(glyphs[m].code>ch)hi=m-1;else {for(j=0;j<12;j++)for(k=0;k<12;k++)if(glyphs[m].rows[j]&(1<<(11-k)))pixel(x+k,y+j,c);break;}}
        x+=ch<128?6:12;
    }
}
static void number(int x,int y,int v,u16 c){char b[16];int i=14;if(v<0){text(x,y,"无法破防",BLACK);return;}b[15]=0;do{b[i--]=(char)('0'+v%10);v/=10;}while(v&&i>=0);text(x,y,b+i+1,c);}
static void right_number(int right,int y,int v,u16 c){int n=v,digits=1;while(n>=10){n/=10;digits++;}number(right-digits*6,y,v,c);}
