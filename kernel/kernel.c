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
static void draw_dashboard(int page, const char *line, const char *output) {
    int w=(int)fb_width, h=(int)fb_height;
    rect(0,0,w,h,0x070D16);
    gradient(0,0,w,190,0x10243A,0x070D16);
    for(int gx=0;gx<w;gx+=40) vline(gx,0,h,0x0A1521);
    for(int gy=0;gy<h;gy+=40) hline(0,gy,w,0x0A1521);

    rect(0,0,w,62,0x091522); hline(0,61,w,0x24445A);
    rect(24,16,30,30,0x123A50); circle(39,31,10,CYAN); dot(39,31,3,WHITE);
    text(68,18,"DESEMBARC",WHITE,2);
    text(68,42,"OS  /  INDEPENDENT DESKTOP PREVIEW",MUTED,1);
    dot(w-245,30,4,GREEN); text(w-232,25,"KERNEL ONLINE",GREEN,1);
    vline(w-130,15,32,0x294052); text(w-112,25,"0.4",CYAN,1);

    rect(0,62,196,h-62,0x091522); vline(195,62,h-62,0x20384C);
    text(24,91,"WORKSPACE",MUTED,1);
    const char *nav[5]={"OVERVIEW","APPLICATIONS","FILES","SETTINGS","TERMINAL"};
    for(int i=0;i<5;i++) {
        int ny=116+i*46;
        if(page==i) { rect(12,ny,170,36,0x123149); rect(12,ny,3,36,CYAN); }
        text(30,ny+12,nav[i],page==i?WHITE:MUTED,1);
    }
    hline(22,366,150,0x20384C);
    text(24,390,"SESSION",MUTED,1);
    dot(29,425,4,GREEN); text(44,420,"BOOTED",GREEN,1);
    dot(29,457,4,CYAN); text(44,452,"FRAMEBUFFER",CYAN,1);
    rect(18,h-86,160,60,0x10263A);
    text(30,h-69,"DESEMBARC OS",WHITE,1);
    text(30,h-48,"PREVIEW 0.4",MUTED,1);

    int x=220, cw=w-244;
    if(page==0) {
        text(x,91,"WELCOME BACK",MUTED,1);
        text(x,120,"YOUR DIGITAL WORKSPACE",WHITE,2);
        text(x,158,"A NEW INDEPENDENT DESKTOP, BUILT FROM THE KERNEL UP.",MUTED,1);
        int gap=14, card=(cw-2*gap)/3, y=198;
        outline_panel(x,y,card,124,CYAN);
        text(x+18,y+20,"DISPLAY MODE",MUTED,1);
        text(x+18,y+54,"1024 X 768",WHITE,2);
        text(x+18,y+92,"32-BIT FRAMEBUFFER",CYAN,1);
        outline_panel(x+card+gap,y,card,124,BLUE);
        text(x+card+gap+18,y+20,"BOOT PROTOCOL",MUTED,1);
        text(x+card+gap+18,y+54,"MULTIBOOT2",WHITE,2);
        text(x+card+gap+18,y+92,"GRUB HANDOFF",BLUE,1);
        outline_panel(x+2*(card+gap),y,card,124,GREEN);
        text(x+2*(card+gap)+18,y+20,"INPUT",MUTED,1);
        text(x+2*(card+gap)+18,y+54,"PS/2 KEYBOARD",WHITE,2);
        text(x+2*(card+gap)+18,y+92,"POLLING MODE",GREEN,1);
        outline_panel(x,346,cw,230,CYAN);
        text(x+24,372,"SYSTEM CONSOLE",WHITE,1);
        text(x+24,406,"THE CORE IS RUNNING",GREEN,2);
        text(x+24,448,"USE THE NUMBER KEYS 1 TO 5 TO EXPLORE THE DESKTOP.",MUTED,1);
        text(x+24,476,"PRESS 5 TO OPEN THE BUILT-IN COMMAND CONSOLE.",MUTED,1);
        text(x+24,526,"THIS IS AN EARLY OS PREVIEW - NOT A FINISHED DESKTOP.",AMBER,1);
    } else if(page==1) {
        text(x,91,"APPLICATION CENTER",MUTED,1);
        text(x,120,"BUILT-IN TOOLS",WHITE,2);
        text(x,158,"EARLY PREVIEW - THESE PANELS ARE PLACEHOLDERS, NOT LAUNCHABLE APPS.",MUTED,1);
        const char *names[4]={"SYSTEM MONITOR","FILE BROWSER","DISPLAY TEST","COMMAND CONSOLE"};
        const char *desc[4]={"HARDWARE METRICS - PLANNED","LOCAL STORAGE - PLANNED","FRAMEBUFFER OUTPUT ACTIVE","BASIC COMMANDS AVAILABLE"};
        for(int i=0;i<4;i++) {
            int tx=x+(i%2)*(cw/2), ty=204+(i/2)*164, tw=cw/2-12;
            outline_panel(tx,ty,tw,140,i==0?CYAN:(i==1?BLUE:(i==2?GREEN:AMBER)));
            text(tx+20,ty+24,names[i],WHITE,1);
            text(tx+20,ty+68,desc[i],MUTED,1);
            text(tx+20,ty+108,i==3?"PRESS 5 TO OPEN":"COMING SOON",CYAN,1);
        }
    } else if(page==2) {
        text(x,91,"FILE SPACE",MUTED,1);
        text(x,120,"STORAGE EXPLORER",WHITE,2);
        text(x,158,"FILESYSTEM SUPPORT IS NOT IMPLEMENTED YET.",MUTED,1);
        outline_panel(x,204,cw,350,BLUE);
        text(x+24,232,"VIRTUAL DIRECTORY PREVIEW",WHITE,1);
        hline(x+24,262,cw-48,0x20384C);
        text(x+34,290,"/  ROOT",CYAN,1);
        text(x+60,330,"BOOT/       BOOTLOADER ASSETS",MUTED,1);
        text(x+60,370,"KERNEL/     KERNEL SOURCE",MUTED,1);
        text(x+60,410,"ISO/        IMAGE CONFIGURATION",MUTED,1);
        text(x+60,450,"BUILD/      GENERATED OUTPUT",MUTED,1);
        text(x+24,514,"THIS IS A REPOSITORY MAP, NOT A MOUNTED DISK.",AMBER,1);
    } else if(page==3) {
        text(x,91,"CONTROL CENTER",MUTED,1);
        text(x,120,"SYSTEM INFORMATION",WHITE,2);
        text(x,158,"READ-ONLY HARDWARE AND BUILD DETAILS.",MUTED,1);
        outline_panel(x,204,cw,350,GREEN);
        text(x+24,236,"KERNEL",CYAN,1); text(x+280,236,"32-BIT FREESTANDING C",WHITE,1);
        hline(x+24,266,cw-48,0x20384C);
        text(x+24,292,"BOOT",CYAN,1); text(x+280,292,"GRUB / MULTIBOOT2",WHITE,1);
        hline(x+24,322,cw-48,0x20384C);
        text(x+24,348,"VIDEO",CYAN,1); text(x+280,348,"RGB FRAMEBUFFER",WHITE,1);
        hline(x+24,378,cw-48,0x20384C);
        text(x+24,404,"INPUT",CYAN,1); text(x+280,404,"PS/2 POLLED KEYBOARD",WHITE,1);
        hline(x+24,434,cw-48,0x20384C);
        text(x+24,460,"STORAGE",CYAN,1); text(x+280,460,"NOT IMPLEMENTED",AMBER,1);
        text(x+24,514,"NO SETTINGS ARE SAVED IN THIS PREVIEW.",MUTED,1);
    } else {
        text(x,91,"DESEMBARC TERMINAL",MUTED,1);
        text(x,120,"COMMAND CONSOLE",WHITE,2);
        text(x,158,"TYPE HELP, ABOUT, VERSION, STATUS OR CLEAR. ENTER TO RUN.",MUTED,1);
        outline_panel(x,204,cw,350,CYAN);
        text(x+24,234,"DESEMBARC OS [PREVIEW] - SAFE LOCAL CONSOLE",GREEN,1);
        hline(x+24,264,cw-48,0x20384C);
        text(x+24,292,"OUTPUT:",MUTED,1);
        text(x+24,322,output,WHITE,1);
        text(x+24,392,"ROOT@DESEMBARC:",CYAN,1);
        text(x+24,422,">",GREEN,1);
        text(x+42,422,line,WHITE,1);
        text(x+24,500,"KEYBOARD INPUT ENABLED  /  COMMANDS RUN IN MEMORY ONLY",MUTED,1);
    }
    outline_panel(x, h-92, cw, 54, GREEN);
    text(x+18,h-72,"READY",GREEN,1);
    text(x+120,h-72,"1-5 NAVIGATE  /  ESC HOME",MUTED,1);
}
static char key_ascii(uint8_t sc) {
    static const char keys[58]={
        0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b',
        0,'Q','W','E','R','T','Y','U','I','O','P','[',']','\n',0,
        'A','S','D','F','G','H','J','K','L',';','\'', '`',0,'\\',
        'Z','X','C','V','B','N','M',',','.','/',0,'*',0,' '
    };
    return sc<58?keys[sc]:0;
}
static uint8_t inb(uint16_t port) {
    uint8_t value;
    __asm__ volatile("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}
static int keyboard_read(void) {
    uint8_t status=inb(0x64);
    /* Status bit 5 marks auxiliary (mouse) data; never steal it here. */
    if((status&1) && !(status&0x20)) return (int)inb(0x60);
    return -1;
}
 
static void outb(uint16_t port,uint8_t value) {
    __asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}
static int wait_input_clear(void) {
    for(int i=0;i<100000;i++) if((inb(0x64)&2)==0) return 1;
    return 0;
}
static int wait_output_full(void) {
    for(int i=0;i<100000;i++) if(inb(0x64)&1) return 1;
    return 0;
}
static int mouse_write(uint8_t value) {
    if(!wait_input_clear()) return 0;
    outb(0x64,0xD4);
    if(!wait_input_clear()) return 0;
    outb(0x60,value);
    return wait_output_full() && inb(0x60)==0xFA;
}
static int mouse_init(void) {
    if(!wait_input_clear()) return 0;
    outb(0x64,0xA8);
    if(!mouse_write(0xF6)) return 0;
    return mouse_write(0xF4);
}
static int mouse_packet_index;
static uint8_t mouse_packet[3];
static int mouse_poll(int *dx,int *dy,int *buttons) {
    if((inb(0x64)&0x21)!=0x21) return 0;
    uint8_t value=inb(0x60);
    if(mouse_packet_index==0 && !(value&0x08)) return 0;
    mouse_packet[mouse_packet_index++]=value;
    if(mouse_packet_index<3) return 0;
    mouse_packet_index=0;
    if(mouse_packet[0]&0xC0) return 0;
    *dx=(int)(int8_t)mouse_packet[1];
    *dy=-(int)(int8_t)mouse_packet[2];
    *buttons=mouse_packet[0]&7;
    return 1;
}
static void draw_cursor(int x,int y) {
    for(int i=0;i<14;i++) {
        for(int j=0;j<=i/2;j++) {
            pixel(x+j,y+i,0xF4FBFF);
            if(j==0 || j==i/2) pixel(x+j,y+i,0x10243A);
        }
    }
}

static void copy_string(char *dst,const char *src) { while((*dst++=*src++)!=0) {} }
static void run_command(char *line,char *output) {
    if(line[0]=='H'&&line[1]=='E'&&line[2]=='L'&&line[3]=='P'&&line[4]==0)
        copy_string(output,"HELP ABOUT VERSION STATUS CLEAR");
    else if(line[0]=='A'&&line[1]=='B'&&line[2]=='O'&&line[3]=='U'&&line[4]=='T'&&line[5]==0)
        copy_string(output,"DESEMBARC IS AN INDEPENDENT OS PROTOTYPE.");
    else if(line[0]=='V'&&line[1]=='E'&&line[2]=='R'&&line[3]=='S'&&line[4]=='I'&&line[5]=='O'&&line[6]=='N'&&line[7]==0)
        copy_string(output,"DESEMBARC OS PREVIEW 0.4");
    else if(line[0]=='S'&&line[1]=='T'&&line[2]=='A'&&line[3]=='T'&&line[4]=='U'&&line[5]=='S'&&line[6]==0)
        copy_string(output,"KERNEL OK - VIDEO OK - STORAGE NOT READY");
    else if(line[0]=='C'&&line[1]=='L'&&line[2]=='E'&&line[3]=='A'&&line[4]=='R'&&line[5]==0)
        copy_string(output,"CONSOLE CLEARED. TYPE HELP.");
    else
        copy_string(output,"UNKNOWN COMMAND. TYPE HELP.");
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
                    if(fb_width>=800 && fb_height>=600) {
                        int page=0, redraw=1;
                        int mouse_x=(int)fb_width/2, mouse_y=(int)fb_height/2;
                        int previous_buttons=0;
                        int mouse_available=mouse_init();
                        char command[48]={0};
                        char output[80]="TYPE HELP TO SEE AVAILABLE COMMANDS.";
                        for(;;) {
                            if(redraw) { draw_dashboard(page,command,output); redraw=0; }
                            if(mouse_available) {
                                int dx=0,dy=0,buttons=0;
                                if(mouse_poll(&dx,&dy,&buttons)) {
                                    mouse_x+=dx; mouse_y+=dy;
                                    if(mouse_x<0) mouse_x=0;
                                    if(mouse_y<0) mouse_y=0;
                                    if(mouse_x>=(int)fb_width) mouse_x=(int)fb_width-1;
                                    if(mouse_y>=(int)fb_height) mouse_y=(int)fb_height-1;
                                    if((buttons&1) && !(previous_buttons&1)) {
                                        if(mouse_x>=12 && mouse_x<=182 && mouse_y>=116 && mouse_y<346) {
                                            int selected=(mouse_y-116)/46;
                                            if(selected>=0 && selected<5) { page=selected; redraw=1; }
                                        }
                                    }
                                    previous_buttons=buttons;
                                    redraw=1;
                                }
                            }
                            if(redraw) { draw_dashboard(page,command,output); redraw=0; }
                            draw_cursor(mouse_x,mouse_y);
                            int sc=keyboard_read();
                            if(sc<0) continue;
                            if(sc&0x80) continue;
                            if(sc==0x01) { page=0; redraw=1; continue; }
                            if(sc>=0x02&&sc<=0x06) { page=sc-0x02; redraw=1; continue; }
                            if(page!=4) continue;
                            char ch=key_ascii((uint8_t)sc);
                            if(ch=='\b') {
                                size_t n=0; while(command[n]) n++;
                                if(n) command[n-1]=0;
                                redraw=1;
                            } else if(ch=='\n') {
                                run_command(command,output);
                                command[0]=0;
                                redraw=1;
                            } else if(ch>=' '&&ch<='Z') {
                                size_t n=0; while(command[n]&&n<47) n++;
                                if(n<47) { command[n]=ch; command[n+1]=0; redraw=1; }
                            }
                        }
                    }
                }
            }
            if(tag->type==0) break;
            if(tag->size<8) break;
            off=(off+tag->size+7u)&~7u;
        }
    }
    fallback_text();
    for(;;)__asm__ volatile("hlt");
}
