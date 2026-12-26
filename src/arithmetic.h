/* S1C33 has no hardware divide; provide the freestanding LLVM helpers. */
static u32 divide_unsigned(u32 n,u32 d,u32 *remainder){
    u32 bit=1,q=0;
    if(!d){if(remainder)*remainder=n;return 0;}
    while(d<n&&!(d&0x80000000u)){d<<=1;bit<<=1;}
    while(bit){if(n>=d){n-=d;q|=bit;}d>>=1;bit>>=1;}
    if(remainder)*remainder=n;return q;
}
u32 __udivsi3(u32 n,u32 d){return divide_unsigned(n,d,0);}
u32 __umodsi3(u32 n,u32 d){u32 r;divide_unsigned(n,d,&r);return r;}
int __divsi3(int n,int d){u32 q=divide_unsigned(n<0?0u-(u32)n:(u32)n,d<0?0u-(u32)d:(u32)d,0);return (n<0)^(d<0)?(int)(0u-q):(int)q;}
int __modsi3(int n,int d){u32 r;divide_unsigned(n<0?0u-(u32)n:(u32)n,d<0?0u-(u32)d:(u32)d,&r);return n<0?(int)(0u-r):(int)r;}
