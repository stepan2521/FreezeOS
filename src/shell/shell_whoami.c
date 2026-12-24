#include <freezeos/shell_commands.h>
#include <freezeos/users.h>
#include <freezeos/vga.h>

void shell_whoami(void) {
    vga_write("Username: ");
    vga_write(users_get_name());
    vga_putc('\n');

    vga_write("Role: ");

    if (users_get_role() == USER_ROLE_ROOT) {
        vga_write("root\n");
    } else {
        vga_write("user\n");
    }
}