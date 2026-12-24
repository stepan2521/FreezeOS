
#include <freezeos/fs.h>
#include <freezeos/fs_ram.h>
#include <freezeos/keyboard.h>
#include <freezeos/shell.h>
#include <freezeos/users.h>
#include <freezeos/vga.h>

void kernel_main(void) {
    vga_initialize();
    keyboard_initialize();

    fs_storage_t storage;

    if (fs_ram_initialize(&storage) != 0) {
        vga_write("FreezeFS: RAM storage initialization failed.\n");

        while (1) {
        }
    }

    fs_initialize();

    if (fs_mount(&storage) != 0) {
        vga_write("FreezeFS: storage mount failed.\n");

        while (1) {
        }
    }

    while (1) {
        vga_clear();

        users_login();

        shell_initialize();
        shell_run();
    }
}
