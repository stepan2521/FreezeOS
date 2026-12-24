#include <freezeos/vga.h>
#include <freezeos/shell_utility.h>
#include <freezeos/shell_commands.h>

void shell_reboot(void) {
    vga_write("Rebooting FreezeOS...\n");

    __asm__ volatile("cli");

    while (shell_inb(0x64) & 0x02) {
    }

    shell_outb(0x64, 0xFE);

    for (;;) {
        __asm__ volatile("hlt");
    }
}