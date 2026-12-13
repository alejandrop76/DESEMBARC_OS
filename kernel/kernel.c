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

static void draw_dashboard(void) {
    int w=(int)fb_width, h=(int)fb_height;
    rect(0,0,w,h,BG);
    for(int x=0;x<w;x+=32) vline(x,0,h,0x0B1725);
    for(int y=0;y<h;y+=32) hline(0,y,w,0x0B1725);

    rect(0,0,w,54,0x0A1422); hline(0,53,w,CYAN);
    text(28,18,"DESEMBARC OS",WHITE,2);
    text(w-250,21,"CORE ONLINE",GREEN,1);
    circle(w-267,24,4,GREEN);

    panel(24,76,220,h-100);
    text(44,100,"SYSTEM",CYAN,1);
    text(44,140,"OVERVIEW",WHITE,1);
    text(44,190,"KERNEL",MUTED,1);
    text(44,212,"ACTIVE",GREEN,1);
    text(44,258,"MEMORY",MUTED,1);
    bar(44,278,170,68,BLUE);
    text(44,316,"CPU LOAD",MUTED,1);
    bar(44,336,170,23,CYAN);
    text(44,374,"NETWORK",MUTED,1);
    text(44,396,"STANDBY",GREEN,1);
    hline(44,438,170,PANEL2);
    text(44,462,"BUILD 0.2",CYAN,1);
    text(44,486,"GRAPHICS MODE",MUTED,1);

    panel(264,76,w-288,112);
    text(290,100,"WELCOME TO YOUR DIGITAL ARMOR",CYAN,1);
    text(290,130,"DESEMBARC OS",WHITE,3);
    text(292,166,"INDEPENDENT SYSTEM  /  FUTURE INTERFACE",MUTED,1);

    int mainw=w-288;
    int left=264, top=208;
    int cardw=(mainw-32)/2;
    panel(left,top,cardw,220);
    text(left+24,top+24,"POWER SYSTEMS",CYAN,1);
    circle(left+cardw/2,top+128, 60, CYAN);
    text(left+24,top+184,"NOMINAL",GREEN,1);

    panel(left+cardw+16,top,cardw,220);
    text(left+cardw+40,top+24,"SENSOR ARRAY",CYAN,1);
    int cx=left+cardw+16+cardw/2, cy=top+125;
    circle(cx,cy,70,0x1B4963); circle(cx,cy,48,BLUE); circle(cx,cy,25,CYAN);
    hline(cx-82,cy,164,0x1B4963); vline(cx,cy-82,164,0x1B4963);
    rect(cx-3,cy-3,6,6,GREEN);
    text(left+cardw+40,top+184,"SCANNING",GREEN,1);

    panel(left,top+236,mainw, h-(top+236)-24);
    text(left+24,top+260,"SYSTEM STATUS",CYAN,1);
    text(left+24,top+298,"BOOT SEQUENCE COMPLETE",GREEN,1);
    text(left+24,top+326,"GRAPHICAL FRAMEBUFFER READY",WHITE,1);
    text(left+24,top+354,"WELCOME, OPERATOR",MUTED,1);
    rect(w-180,h-62,130,24,0x12334A);
    text(w-166,h-54,"ALL SYSTEMS OK",GREEN,1);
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
