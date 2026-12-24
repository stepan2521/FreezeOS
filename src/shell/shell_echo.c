#include <freezeos/vga.h>
#include <freezeos/shell_commands.h>

void shell_echo(const char *text) {
    vga_write(text);
    vga_putc('\n');
}