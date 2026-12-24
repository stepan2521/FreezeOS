#include <freezeos/vga.h>
#include <freezeos/shell_utility.h>
#include <freezeos/shell_commands.h>

void shell_shutdown(void) {
    vga_write("Shutting down FreezeOS...\n");

    __asm__ volatile("cli");

    shell_outw(0x604, 0x2000);

    for (;;) {
        __asm__ volatile("hlt");
    }
}