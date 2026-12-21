#include <freezeos/shell.h>
#include <freezeos/vga.h>
#include <freezeos/keyboard.h>

#define COMMAND_BUFFER_SIZE 128

static char command[COMMAND_BUFFER_SIZE];

static void shell_prompt(void) {
    vga_write("> ");
}

static void shell_process_command(void) {
    command[0] = '\0';
}

void shell_initialize(void) {
    vga_write("Welcome to FreezeOS!\n");
    vga_write("Type help to see available commands.\n\n");
}

void shell_run(void) {
    while (1) {
        unsigned int position = 0;

        shell_prompt();

        while (1) {
            char c = keyboard_getchar();

            if (c == '\b') {
                if (position > 0) {
                    position--;
                    command[position] = '\0';
                    vga_backspace();
                }

                continue;
            }

            if (c == '\n') {
                vga_putc('\n');

                command[position] = '\0';
                shell_process_command();

                break;
            }

            if (position < COMMAND_BUFFER_SIZE - 1) {
                command[position] = c;
                position++;

                vga_putc(c);
            }
        }
    }
}