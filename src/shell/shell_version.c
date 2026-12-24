#include <freezeos/shell_commands.h>
#include <freezeos/vga.h>

void shell_version(void) {
    vga_write("FreezeOS version 0.1.0\n");
}