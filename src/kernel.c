#include <freezeos/vga.h>

void kernel_main(void) {
    vga_initialize();
    vga_clear();

    vga_write("Welcome to FreezeOS!");
    vga_putc('\n');

    vga_write("VGA driver initialized successfully.");

    while (1) {
        __asm__ volatile("hlt");
    }
}