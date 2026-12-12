/* DESEMBARC OS - Minimal freestanding kernel */
#include <stdint.h>
#include <stddef.h>

static volatile uint16_t *const VGA = (uint16_t *)0xB8000;
static const size_t WIDTH = 80, HEIGHT = 25;

static uint16_t cell(char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

static void clear_screen(uint8_t color) {
    for (size_t i = 0; i < WIDTH * HEIGHT; ++i) VGA[i] = cell(' ', color);
}

static void write_at(size_t x, size_t y, const char *s, uint8_t color) {
    size_t i = y * WIDTH + x;
    while (*s && i < WIDTH * HEIGHT) VGA[i++] = cell(*s++, color);
}

void kernel_main(void) {
    clear_screen(0x1F);
    write_at(25, 4, "DESEMBARC OS", 0x1F);
    write_at(18, 7, "Sistema operativo independiente", 0x1F);
    write_at(24, 11, "Kernel iniciado correctamente", 0x1F);
    write_at(20, 15, "Primera compilacion arrancable", 0x1F);
    write_at(25, 20, "Bienvenido.", 0x1F);
    for (;;) __asm__ volatile ("hlt");
}
