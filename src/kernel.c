#include <freezeos/vga.h>
#include <freezeos/shell.h>

void kernel_main(void) {
    vga_initialize();
    vga_clear();

    shell_initialize();
    shell_run();
}