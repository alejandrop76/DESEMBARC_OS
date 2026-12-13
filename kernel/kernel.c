/* DESEMBARC OS - framebuffer-based graphical kernel prototype */
#include <stdint.h>
#include <stddef.h>

#define MB2_BOOT_MAGIC 0x36D76289u
#define MB2_TAG_FRAMEBUFFER 8u

typedef struct {
    uint32_t type, size;
} mb2_tag_t;

typedef struct {
    uint32_t type, size;
    uint64_t address;
    uint32_t pitch, width, height;
    uint8_t bpp, framebuffer_type;
    uint16_t reserved;
} mb2_framebuffer_tag_t;

static volatile uint32_t *fb;
static uint32_t fb_pitch, fb_width, fb_height;

static const uint32_t BG      = 0x070D18;
static const uint32_t PANEL   = 0x0D1928;
static const uint32_t PANEL2  = 0x102338;
static const uint32_t CYAN    = 0x31DFFF;
static const uint32_t BLUE    = 0x287BFF;
static const uint32_t WHITE   = 0xDDF7FF;
static const uint32_t MUTED   = 0x6E91A8;
static const uint32_t GREEN   = 0x35E0A1;
static const uint32_t AMBER   = 0xFFBD59;

static void pixel(int x, int y, uint32_t color) {
    if (fb && x >= 0 && y >= 0 && (uint32_t)x < fb_width && (uint32_t)y < fb_height)
        *(volatile uint32_t *)((uintptr_t)fb + (uintptr_t)y * fb_pitch + (uintptr_t)x * 4) = color;
}
static void rect(int x,int y,int w,int h,uint32_t c) {
    for(int yy=y; yy<y+h; ++yy) for(int xx=x; xx<x+w; ++xx) pixel(xx,yy,c);
}
static void hline(int x,int y,int w,uint32_t c) { rect(x,y,w,1,c); }
static void vline(int x,int y,int h,uint32_t c) { rect(x,y,1,h,c); }

static const uint8_t font[36][7] = {
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
 {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},
 {31,16,16,30,1,1,30},{6,8,16,30,17,17,14},
 {31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,2,12},
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},
 {14,17,16,16,16,17,14},{28,18,17,17,17,18,28},
 {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
 {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
 {14,4,4,4,4,4,14},{7,2,2,2,2,18,12},
 {17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},
 {14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
 {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
 {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},
 {17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31}
};
static int glyph_index(char c) {
    if(c>='0'&&c<='9') return c-'0';
    if(c>='A'&&c<='Z') return 10+c-'A';
    return -1;
}
static void draw_char(int x,int y,char c,uint32_t color,int scale) {
    int idx=glyph_index(c);
    if(idx>=0) {
        for(int row=0;row<7;row++) for(int col=0;col<5;col++)
            if(font[idx][row] & (1u<<(4-col))) rect(x+col*scale,y+row*scale,scale,scale,color);
    } else if(c=='-') rect(x,y+3*scale,4*scale,scale,color);
    else if(c=='.') rect(x+2*scale,y+6*scale,scale,scale,color);
    else if(c==':') { rect(x+2*scale,y+2*scale,scale,scale,color); rect(x+2*scale,y+5*scale,scale,scale,color); }
    else if(c=='/') { for(int i=0;i<6;i++) rect(x+(5-i)*scale,y+i*scale,scale,scale,color); }
}
static void text(int x,int y,const char *s,uint32_t color,int scale) {
    while(*s) { draw_char(x,y,*s++,color,scale); x+=6*scale; }
}
static void circle(int cx,int cy,int r,uint32_t color) {
    int x=r,y=0,err=1-r;
    while(x>=y) {
        pixel(cx+x,cy+y,color); pixel(cx+y,cy+x,color); pixel(cx-y,cy+x,color); pixel(cx-x,cy+y,color);
        pixel(cx-x,cy-y,color); pixel(cx-y,cy-x,color); pixel(cx+y,cy-x,color); pixel(cx+x,cy-y,color);
        y++; if(err<0) err+=2*y+1; else { x--; err+=2*(y-x)+1; }
    }
}
static void panel(int x,int y,int w,int h) {
    rect(x,y,w,h,PANEL); hline(x,y,w,PANEL2); vline(x,y,h,PANEL2);
    hline(x,y+h-1,w,PANEL2); vline(x+w-1,y,h,PANEL2);
    rect(x,y,3,22,CYAN);
}
static void bar(int x,int y,int w,int value,uint32_t color) {
    rect(x,y,w,5,PANEL2); rect(x,y,w*value/100,5,color);
}

static void gradient(int x,int y,int w,int h,uint32_t top,uint32_t bottom) {
    for(int yy=0;yy<h;yy++) {
        int r1=(top>>16)&255,g1=(top>>8)&255,b1=top&255;
        int r2=(bottom>>16)&255,g2=(bottom>>8)&255,b2=bottom&255;
        int rr=r1+(r2-r1)*yy/(h?h:1);
        int gg=g1+(g2-g1)*yy/(h?h:1);
        int bb=b1+(b2-b1)*yy/(h?h:1);
        hline(x,y+yy,w,((uint32_t)rr<<16)|((uint32_t)gg<<8)|(uint32_t)bb);
    }
}
static void dot(int cx,int cy,int r,uint32_t color) {
    for(int yy=-r;yy<=r;yy++) for(int xx=-r;xx<=r;xx++)
        if(xx*xx+yy*yy<=r*r) pixel(cx+xx,cy+yy,color);
}
static void outline_panel(int x,int y,int w,int h,uint32_t accent) {
    rect(x,y,w,h,0x0C1928);
    hline(x,y,w,0x20384C); vline(x,y,h,0x20384C);
    hline(x,y+h-1,w,0x20384C); vline(x+w-1,y,h,0x20384C);
    rect(x,y,3,h,accent);
}
static void mini_chart(int x,int y,int w,int h,uint32_t color,int seed) {
    int prev=y+h/2;
    for(int i=1;i<w;i++) {
        int wave=((i*17+seed*13)%31)-15;
        int next=y+h/2+wave*h/40;
        int lo=prev<next?prev:next, hi=prev>next?prev:next;
        vline(x+i,lo,hi-lo+1,color);
        prev=next;
    }
}
static void draw_dashboard(void) {
    int w=(int)fb_width, h=(int)fb_height;
    rect(0,0,w,h,0x070D16);
    gradient(0,0,w,190,0x10243A,0x070D16);
    for(int gx=0;gx<w;gx+=40) vline(gx,0,h,0x0A1521);
    for(int gy=0;gy<h;gy+=40) hline(0,gy,w,0x0A1521);

    /* Top command bar */
    rect(0,0,w,62,0x091522);
    hline(0,61,w,0x24445A);
    rect(24,16,30,30,0x123A50);
    circle(39,31,10,CYAN); dot(39,31,3,WHITE);
    text(68,18,"DESEMBARC",WHITE,2);
    text(68,42,"OS  /  PERSONAL COMPUTING",MUTED,1);
    text(w-292,25,"SYSTEM ONLINE",GREEN,1);
    dot(w-310,30,4,GREEN);
    vline(w-180,15,32,0x294052);
    text(w-160,25,"BUILD 0.3",CYAN,1);

    /* Navigation rail */
    rect(0,62,196,h-62,0x091522);
    vline(195,62,h-62,0x20384C);
    text(24,91,"WORKSPACE",MUTED,1);
    rect(12,116,170,38,0x123149);
    rect(12,116,3,38,CYAN);
    text(30,130,"OVERVIEW",WHITE,1);
    text(30,184,"APPLICATIONS",MUTED,1);
    text(30,226,"FILES",MUTED,1);
    text(30,268,"DEVICES",MUTED,1);
    text(30,310,"SETTINGS",MUTED,1);
    hline(22,366,150,0x20384C);
    text(24,390,"SYSTEM",MUTED,1);
    dot(29,425,4,GREEN); text(44,420,"KERNEL READY",GREEN,1);
    dot(29,457,4,CYAN); text(44,452,"DISPLAY READY",CYAN,1);
    rect(18,h-86,160,60,0x10263A);
    text(30,h-69,"DESEMBARC OS",WHITE,1);
    text(30,h-48,"PREVIEW EDITION",MUTED,1);

    /* Main workspace */
    int x=220, content=w-244;
    text(x,88,"GOOD DAY, OPERATOR",MUTED,1);
    text(x,116,"YOUR SYSTEM AT A GLANCE",WHITE,2);
    text(x,154,"A CLEANER, FASTER SPACE TO GET THINGS DONE.",MUTED,1);

    int gap=14, card=(content-2*gap)/3, y=184;
    outline_panel(x,y,card,112,CYAN);
    text(x+18,y+18,"PROCESSOR",MUTED,1);
    text(x+18,y+44,"23",WHITE,3);
    text(x+62,y+56,"PERCENT",CYAN,1);
    bar(x+18,y+84,card-36,23,CYAN);
    mini_chart(x+card-92,y+24,70,42,CYAN,2);

    outline_panel(x+card+gap,y,card,112,BLUE);
    text(x+card+gap+18,y+18,"MEMORY",MUTED,1);
    text(x+card+gap+18,y+44,"68",WHITE,3);
    text(x+card+gap+62,y+56,"PERCENT",BLUE,1);
    bar(x+card+gap+18,y+84,card-36,68,BLUE);
    mini_chart(x+card+gap+card-92,y+24,70,42,BLUE,5);

    outline_panel(x+2*(card+gap),y,card,112,GREEN);
    text(x+2*(card+gap)+18,y+18,"SYSTEM HEALTH",MUTED,1);
    text(x+2*(card+gap)+18,y+44,"GOOD",WHITE,2);
    text(x+2*(card+gap)+18,y+78,"ALL CORE SERVICES READY",GREEN,1);
    dot(x+card*3-18,y+34,8,GREEN);

    /* Main feature panel */
    int py=312, ph=254, leftw=(content*58)/100, rightx=x+leftw+gap, rightw=content-leftw-gap;
    outline_panel(x,py,leftw,ph,CYAN);
    text(x+22,py+20,"SYSTEM ACTIVITY",WHITE,1);
    text(x+22,py+48,"LIVE PERFORMANCE",MUTED,1);
    hline(x+22,py+78,leftw-44,0x20384C);
    int chartx=x+26, charty=py+105, chartw=leftw-52, charth=112;
    for(int i=0;i<4;i++) hline(chartx,charty+i*36,chartw,0x1B2F40);
    mini_chart(chartx,charty+4,chartw,charth-8,CYAN,7);
    text(x+22,py+218,"ACTIVITY DATA IS A PREVIEW",MUTED,1);

    outline_panel(rightx,py,rightw,ph,BLUE);
    text(rightx+20,py+20,"QUICK ACCESS",WHITE,1);
    int tilew=(rightw-54)/2;
    rect(rightx+18,py+58,tilew,70,0x10283A);
    rect(rightx+18,py+58,3,70,CYAN);
    text(rightx+32,py+76,"FILES",WHITE,1);
    text(rightx+32,py+100,"COMING SOON",MUTED,1);
    rect(rightx+30+tilew,py+58,tilew,70,0x10283A);
    rect(rightx+30+tilew,py+58,3,70,BLUE);
    text(rightx+44+tilew,py+76,"APPS",WHITE,1);
    text(rightx+44+tilew,py+100,"COMING SOON",MUTED,1);
    rect(rightx+18,py+140,rightw-36,82,0x10283A);
    text(rightx+32,py+156,"THE NEXT GENERATION STARTS HERE",CYAN,1);
    text(rightx+32,py+184,"INDEPENDENT. OPEN. YOURS.",WHITE,1);

    /* Bottom status strip */
    outline_panel(x,584,content,h-608,GREEN);
    text(x+20,606,"READY FOR THE NEXT STEP",GREEN,1);
    text(x+20,632,"CORE INITIALIZED  /  GRAPHICS ENABLED  /  SESSION ACTIVE",MUTED,1);
    rect(w-174,h-55,142,24,0x123149);
    text(w-160,h-47,"SYSTEM READY",GREEN,1);
}

static void fallback_text(void) {
    volatile uint16_t *vga=(volatile uint16_t*)0xB8000;
    const char *s="DESEMBARC OS - GRAPHICS FRAMEBUFFER NOT AVAILABLE";
    for(size_t i=0;i<80*25;i++) vga[i]=0x1F20;
    for(size_t i=0;s[i]&&i<80;i++) vga[12*80+14+i]=(uint16_t)s[i]|0x1F00;
}

void kernel_main(uint32_t magic,uint32_t mbi_addr) {
    if(magic==MB2_BOOT_MAGIC && mbi_addr) {
        uint8_t *base=(uint8_t*)(uintptr_t)mbi_addr;
        uint32_t total=*(uint32_t*)base;
        for(uint32_t off=8;off+8<=total;) {
            mb2_tag_t *tag=(mb2_tag_t*)(base+off);
            if(tag->type==MB2_TAG_FRAMEBUFFER && tag->size>=32) {
                mb2_framebuffer_tag_t *f=(mb2_framebuffer_tag_t*)tag;
                if(f->bpp==32 && f->framebuffer_type==1 && f->address<=0xFFFFFFFFu) {
                    fb=(volatile uint32_t*)(uintptr_t)f->address;
                    fb_pitch=f->pitch; fb_width=f->width; fb_height=f->height;
                    if(fb_width>=800 && fb_height>=600) { draw_dashboard(); for(;;)__asm__ volatile("hlt"); }
                }
            }
            if(tag->type==0) break;
            off=(off+tag->size+7u)&~7u;
        }
    }
    fallback_text();
    for(;;)__asm__ volatile("hlt");
}
