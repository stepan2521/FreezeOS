#include <freezeos/keyboard.h>
#include <freezeos/users.h>
#include <freezeos/vga.h>

#define USERNAME_BUFFER_SIZE 32
#define PASSWORD_BUFFER_SIZE 32

typedef unsigned int uint;

typedef struct {
    const char *name;
    const char *password;
    user_role_t role;
} user_account_t;

static const user_account_t accounts[] = {{"stepan", "stepan1111", USER_ROLE_USER},
                                          {"root", "1234@", USER_ROLE_ROOT}};

#define USER_ACCOUNT_COUNT (sizeof(accounts) / sizeof(accounts[0]))

static char current_name[USERNAME_BUFFER_SIZE];
static user_role_t current_role;

static int users_equals(const char *a, const char *b) {
    uint i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }

        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}

static void users_copy(char *destination, const char *source, uint size) {
    uint i = 0;

    while (i < size - 1 && source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }

    destination[i] = '\0';
}

static void users_read_line(char *buffer, unsigned int size, int hide_input) {
    unsigned int position = 0;

    while (1) {
        char c = keyboard_getchar();

        if (c == '\b') {
            if (position > 0) {
                position--;
                buffer[position] = '\0';
                vga_backspace();

                if (hide_input) {
                    vga_putc(' ');
                    vga_backspace();
                }
            }

            continue;
        }

        if (c == '\n') {
            buffer[position] = '\0';
            vga_putc('\n');
            return;
        }

        if (c >= 32 && c <= 126 && position < size - 1) {
            buffer[position] = c;
            position++;

            vga_putc(hide_input ? '*' : c);
        }
    }
}

static const user_account_t *users_find(const char *name, const char *password) {
    unsigned int i;

    for (i = 0; i < USER_ACCOUNT_COUNT; i++) {
        if (users_equals(name, accounts[i].name) && users_equals(password, accounts[i].password)) {
            return &accounts[i];
        }
    }

    return 0;
}

void users_login(void) {
    char username[USERNAME_BUFFER_SIZE];
    char password[PASSWORD_BUFFER_SIZE];

    while (1) {
        vga_write("==============================\n");
        vga_write("       Welcome to FreezeOS\n");
        vga_write("==============================\n\n");

        vga_write("Login: ");
        users_read_line(username, sizeof(username), 0);

        vga_write("Password: ");
        users_read_line(password, sizeof(password), 1);

        const user_account_t *account = users_find(username, password);

        if (account != 0) {
            users_copy(current_name, account->name, sizeof(current_name));
            current_role = account->role;

            vga_write("\nAuthentication successful.\n");
            vga_write("Welcome, ");
            vga_write(current_name);
            vga_write("!\n\n");

            return;
        }

        vga_write("\nAuthentication failed. Try again.\n\n");
    }
}

const char *users_get_name(void) {
    return current_name;
}

user_role_t users_get_role(void) {
    return current_role;
}

int users_is_root(void) {
    return current_role == USER_ROLE_ROOT;
}