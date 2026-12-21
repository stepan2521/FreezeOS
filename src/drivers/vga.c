#include <freezeos/vga.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

#define VGA_MEMORY 0xB8000

static unsigned short *video = (unsigned short *) VGA_MEMORY;

static unsigned short row = 0;
static unsigned short column = 0;

static unsigned short color = 0x0F;

void vga_initialize(void) {
    row = 0;
    column = 0;
    color = 0x0F;
}

void vga_clear(void) {
    for (unsigned int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        video[i] = (unsigned short) ((color << 8) | ' ');
    }

    row = 0;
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
        row = 0;
    }
}

void vga_write(const char *text) {
    for (unsigned int i = 0; text[i] != '\0'; i++) {
        vga_putc(text[i]);
    }
}

void vga_backspace(void) {
    if (column > 0) { column--; }
    else if (row > 0) {
        row--;
        column = VGA_WIDTH - 1;
    } else { return; }

    unsigned int index = row * VGA_WIDTH + column;

    video[index] = (unsigned short)((color << 8) | ' ');
}