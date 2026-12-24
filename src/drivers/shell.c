
#include <freezeos/keyboard.h>
#include <freezeos/shell.h>
#include <freezeos/shell_commands.h>
#include <freezeos/shell_utility.h>
#include <freezeos/users.h>
#include <freezeos/vga.h>

#define COMMAND_BUFFER_SIZE 128
#define HISTORY_SIZE 10
#define HISTORY_LINE_SIZE 32

static char command[COMMAND_BUFFER_SIZE];

static char history[HISTORY_SIZE][HISTORY_LINE_SIZE];
static unsigned int history_start = 0;
static unsigned int history_count = 0;

static void shell_prompt(void) {
    vga_write("> ");
}

static int shell_equals(const char *a, const char *b) {
    unsigned int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }

        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}

static char *shell_skip_spaces(char *text) {
    while (*text == ' ') {
        text++;
    }

    return text;
}

static void shell_history_add(const char *text) {
    unsigned int index;
    unsigned int i = 0;

    if (text[0] == '\0') {
        return;
    }

    if (history_count < HISTORY_SIZE) {
        index = (history_start + history_count) % HISTORY_SIZE;
        history_count++;
    } else {
        index = history_start;
        history_start = (history_start + 1) % HISTORY_SIZE;
    }

    while (i < HISTORY_LINE_SIZE - 1 && text[i] != '\0') {
        history[index][i] = text[i];
        i++;
    }

    history[index][i] = '\0';
}

static const char *shell_history_get(unsigned int position) {
    unsigned int index = (history_start + position) % HISTORY_SIZE;

    return history[index];
}

static void shell_redraw_line(unsigned short start_position,
                              unsigned int length,
                              unsigned int cursor_position,
                              unsigned int previous_length) {
    unsigned int i;
    unsigned int redraw_length = length;

    if (previous_length > redraw_length) {
        redraw_length = previous_length;
    }

    vga_set_cursor_position(start_position);

    for (i = 0; i < redraw_length; i++) {
        if (i < length) {
            vga_putc(command[i]);
        } else {
            vga_putc(' ');
        }
    }

    vga_set_cursor_position(start_position + cursor_position);
}

static void shell_load_history(const char *text,
                               unsigned short start_position,
                               unsigned int *length,
                               unsigned int *cursor_position) {
    unsigned int previous_length = *length;
    unsigned int i = 0;

    while (i < COMMAND_BUFFER_SIZE - 1 && text[i] != '\0') {
        command[i] = text[i];
        i++;
    }

    command[i] = '\0';

    *length = i;
    *cursor_position = i;

    shell_redraw_line(start_position, *length, *cursor_position, previous_length);
}

static void shell_insert_character(unsigned short start_position,
                                   unsigned int *length,
                                   unsigned int *cursor_position,
                                   char c) {
    unsigned int i;
    unsigned int previous_length = *length;

    if (*length >= COMMAND_BUFFER_SIZE - 1) {
        return;
    }

    for (i = *length; i > *cursor_position; i--) {
        command[i] = command[i - 1];
    }

    command[*cursor_position] = c;

    (*length)++;
    (*cursor_position)++;

    command[*length] = '\0';

    shell_redraw_line(start_position, *length, *cursor_position, previous_length);
}

static void shell_delete_character(unsigned short start_position,
                                   unsigned int *length,
                                   unsigned int *cursor_position) {
    unsigned int i;
    unsigned int previous_length = *length;

    if (*cursor_position == 0) {
        return;
    }

    for (i = *cursor_position - 1; i < *length; i++) {
        command[i] = command[i + 1];
    }

    (*length)--;
    (*cursor_position)--;

    shell_redraw_line(start_position, *length, *cursor_position, previous_length);
}

static int shell_process_command(void) {
    char *name = shell_skip_spaces(command);
    char *args;

    if (*name == '\0') {
        return 0;
    }

    args = name;

    while (*args != '\0' && *args != ' ') {
        args++;
    }

    if (*args != '\0') {
        *args = '\0';
        args++;
        args = shell_skip_spaces(args);
    } else {
        args = "";
    }

    if (shell_equals(name, "help")) {
        shell_help();
    } else if (shell_equals(name, "clear") || shell_equals(name, "cls")) {
        vga_clear();
    } else if (shell_equals(name, "echo")) {
        shell_echo(args);
    } else if (shell_equals(name, "about")) {
        shell_about();
    } else if (shell_equals(name, "version") || shell_equals(name, "v")) {
        shell_version();
    } else if (shell_equals(name, "reboot")) {
        shell_reboot();
    } else if (shell_equals(name, "shutdown")) {
        shell_shutdown();
    } else if (shell_equals(name, "whoami")) {
        shell_whoami();
    } else if (shell_equals(name, "logout")) {
        vga_write("Logging out...\n");
        vga_clear();
        return 1;
    } else {
        vga_write("Unknown command: ");
        vga_write(name);
        vga_putc('\n');
        vga_write("Type 'help' to see available commands.\n");
    }

    return 0;
}

void shell_initialize(void) {
    vga_write("Welcome to FreezeOS!\n");
    vga_write("Type help to see available commands.\n\n");
}

void shell_run(void) {
    while (1) {
        unsigned int length = 0;
        unsigned int cursor_position = 0;
        unsigned int history_position = history_count;

        unsigned int draft_length = 0;
        unsigned int draft_cursor = 0;

        char draft[COMMAND_BUFFER_SIZE];

        unsigned short start_position;

        command[0] = '\0';

        shell_prompt();

        start_position = vga_get_cursor_position();

        while (1) {
            int key = keyboard_getkey();

            if (key == KEY_ARROW_LEFT) {
                if (cursor_position > 0) {
                    cursor_position--;
                    vga_set_cursor_position(start_position + cursor_position);
                }

                continue;
            }

            if (key == KEY_ARROW_RIGHT) {
                if (cursor_position < length) {
                    cursor_position++;
                    vga_set_cursor_position(start_position + cursor_position);
                }

                continue;
            }

            if (key == KEY_ARROW_UP) {
                if (history_count > 0 && history_position > 0) {
                    if (history_position == history_count) {
                        unsigned int i;

                        draft_length = length;
                        draft_cursor = cursor_position;

                        for (i = 0; i <= length; i++) {
                            draft[i] = command[i];
                        }
                    }

                    history_position--;

                    shell_load_history(shell_history_get(history_position),
                                       start_position,
                                       &length,
                                       &cursor_position);
                }

                continue;
            }

            if (key == KEY_ARROW_DOWN) {
                if (history_position < history_count) {
                    history_position++;

                    if (history_position == history_count) {
                        shell_load_history(draft, start_position, &length, &cursor_position);

                        cursor_position = draft_cursor;
                        vga_set_cursor_position(start_position + cursor_position);
                    } else {
                        shell_load_history(shell_history_get(history_position),
                                           start_position,
                                           &length,
                                           &cursor_position);
                    }
                }

                continue;
            }

            if (key == '\b') {
                shell_delete_character(start_position, &length, &cursor_position);

                continue;
            }

            if (key == '\n') {
                vga_set_cursor_position(start_position + length);
                vga_putc('\n');

                command[length] = '\0';

                shell_history_add(command);

                if (shell_process_command()) {
                    return;
                }

                break;
            }

            if (key >= 32 && key <= 126) {
                shell_insert_character(start_position, &length, &cursor_position, (char) key);
            }
        }
    }
}
