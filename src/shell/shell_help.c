#include <freezeos/shell_commands.h>
#include <freezeos/vga.h>


void shell_help(void) {
    vga_write("Available commands:\n");
    vga_write("help       - Show this help\n");
    vga_write("clear, cls - Clear screen\n");
    vga_write("echo       - Print text\n");
    vga_write("about      - About FreezeOS\n");
    vga_write("version    - Show OS version\n");
    vga_write("reboot     - Restart FreezeOS\n");
    vga_write("shutdown   - Shut down FreezeOS\n");
    vga_write("whoami     - Show current user\n");
    vga_write("logout     - Log out current user\n");
}