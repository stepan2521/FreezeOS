#include <freezeos/shell_commands.h>
#include <freezeos/vga.h>

void shell_about(void) {
    vga_write("FreezeOS\n");
    vga_write("A hobby operating system.\n");
    vga_write("Architecture: x86 (32-bit)\n");
    vga_write("Kernel: FreezeOS Kernel\n");
}