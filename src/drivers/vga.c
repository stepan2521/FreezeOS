#include <freezeos/vga.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

#define VGA_MEMORY 0xB8000

#define VGA_INDEX_PORT 0x3D4
#define VGA_DATA_PORT 0x3D5

static inline void outb(unsigned short port, unsigned char value) {
    __asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

static unsigned short *video = (unsigned short *) VGA_MEMORY;

static unsigned short row = 0;
static unsigned short column = 0;

static unsigned short color = 0x0F;

static void vga_update_cursor(void) {
    unsigned short position = row * VGA_WIDTH + column;

    outb(VGA_INDEX_PORT, 0x0A);
    outb(VGA_DATA_PORT, 0x0E);

    outb(VGA_INDEX_PORT, 0x0B);
    outb(VGA_DATA_PORT, 0x0F);

    outb(VGA_INDEX_PORT, 0x0F);
    outb(VGA_DATA_PORT, position & 0xFF);

    outb(VGA_INDEX_PORT, 0x0E);
    outb(VGA_DATA_PORT, (position >> 8) & 0xFF);
}

void vga_initialize(void) {
    row = 0;
    column = 0;
    color = 0x0F;
    vga_update_cursor();
}

void vga_clear(void) {
    for (unsigned int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        video[i] = (unsigned short) ((color << 8) | ' ');
    }

    row = 0;
    column = 0;
    vga_update_cursor();
}

static void vga_scroll(void) {
    for (unsigned int y = 1; y < VGA_HEIGHT; y++) {
        for (unsigned int x = 0; x < VGA_WIDTH; x++) {
            video[(y - 1) * VGA_WIDTH + x] = video[y * VGA_WIDTH + x];
        }
    }

    for (unsigned int x = 0; x < VGA_WIDTH; x++) {
        video[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = (unsigned short) ((color << 8) | ' ');
    }

    row = VGA_HEIGHT - 1;
    column = 0;
}

void vga_putc(char c) {
    if (c == '\n') {
        column = 0;
        row++;
    } else {
        unsigned int index = row * VGA_WIDTH + column;
        video[index] = (unsigned short) ((color << 8) | c);
        column++;
    }

    if (column >= VGA_WIDTH) {
        column = 0;
        row++;
    }

    if (row >= VGA_HEIGHT) {
        vga_scroll();
    }

    vga_update_cursor();
}

void vga_write(const char *text) {
    for (unsigned int i = 0; text[i] != '\0'; i++) {
        vga_putc(text[i]);
    }
}

void vga_backspace(void) {
    if (column > 0) {
        column--;
    } else if (row > 0) {
        row--;
        column = VGA_WIDTH - 1;
    } else {
        return;
    }

    unsigned int index = row * VGA_WIDTH + column;

    video[index] = (unsigned short) ((color << 8) | ' ');

    vga_update_cursor();
}

unsigned short vga_get_cursor_position(void) {
    return row * VGA_WIDTH + column;
}

void vga_set_cursor_position(unsigned short position) {
    if (position >= VGA_WIDTH * VGA_HEIGHT) {
        position = VGA_WIDTH * VGA_HEIGHT - 1;
    }

    row = position / VGA_WIDTH;
    column = position % VGA_WIDTH;

    vga_update_cursor();
}