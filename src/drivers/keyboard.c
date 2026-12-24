#include <freezeos/keyboard.h>

#define KEYBOARD_DATA_PORT 0x60
#define KEYBOARD_STATUS_PORT 0x64

static const char keymap[128] = {
    [0x02] = '1', [0x03] = '2',  [0x04] = '3', [0x05] = '4', [0x06] = '5',  [0x07] = '6',
    [0x08] = '7', [0x09] = '8',  [0x0A] = '9', [0x0B] = '0', [0x0C] = '-',  [0x0D] = '=',

    [0x10] = 'q', [0x11] = 'w',  [0x12] = 'e', [0x13] = 'r', [0x14] = 't',  [0x15] = 'y',
    [0x16] = 'u', [0x17] = 'i',  [0x18] = 'o', [0x19] = 'p', [0x1A] = '[',  [0x1B] = ']',

    [0x1E] = 'a', [0x1F] = 's',  [0x20] = 'd', [0x21] = 'f', [0x22] = 'g',  [0x23] = 'h',
    [0x24] = 'j', [0x25] = 'k',  [0x26] = 'l', [0x27] = ';', [0x28] = '\'', [0x2B] = '\\',

    [0x2C] = 'z', [0x2D] = 'x',  [0x2E] = 'c', [0x2F] = 'v', [0x30] = 'b',  [0x31] = 'n',
    [0x32] = 'm', [0x33] = ',',  [0x34] = '.', [0x35] = '/',

    [0x39] = ' ', [0x1C] = '\n', [0x0E] = '\b'};

static const char shift_keymap[128] = {
    [0x02] = '!', [0x03] = '@', [0x04] = '#', [0x05] = '$', [0x06] = '%', [0x07] = '^',
    [0x08] = '&', [0x09] = '*', [0x0A] = '(', [0x0B] = ')', [0x0C] = '_', [0x0D] = '+',

    [0x10] = 'Q', [0x11] = 'W', [0x12] = 'E', [0x13] = 'R', [0x14] = 'T', [0x15] = 'Y',
    [0x16] = 'U', [0x17] = 'I', [0x18] = 'O', [0x19] = 'P', [0x1A] = '{', [0x1B] = '}',

    [0x1E] = 'A', [0x1F] = 'S', [0x20] = 'D', [0x21] = 'F', [0x22] = 'G', [0x23] = 'H',
    [0x24] = 'J', [0x25] = 'K', [0x26] = 'L', [0x27] = ':', [0x28] = '"', [0x2B] = '|',

    [0x2C] = 'Z', [0x2D] = 'X', [0x2E] = 'C', [0x2F] = 'V', [0x30] = 'B', [0x31] = 'N',
    [0x32] = 'M', [0x33] = '<', [0x34] = '>', [0x35] = '?'};

static int left_shift = 0;
static int right_shift = 0;
static int caps_lock = 0;
static int extended_scancode = 0;

void keyboard_initialize(void) {
    unsigned char status;

    __asm__ volatile("inb %1, %0" : "=a"(status) : "Nd"(KEYBOARD_STATUS_PORT));
}

int keyboard_getkey(void) {
    while (1) {
        unsigned char status;

        __asm__ volatile("inb %1, %0" : "=a"(status) : "Nd"(KEYBOARD_STATUS_PORT));

        if (status & 1) {
            unsigned char scancode;

            __asm__ volatile("inb %1, %0" : "=a"(scancode) : "Nd"(KEYBOARD_DATA_PORT));

            if (scancode == 0xE0) {
                extended_scancode = 1;
                continue;
            }

            if (scancode & 0x80) {
                scancode &= 0x7F;

                if (!extended_scancode) {
                    if (scancode == 0x2A) {
                        left_shift = 0;
                    }

                    if (scancode == 0x36) {
                        right_shift = 0;
                    }
                }

                extended_scancode = 0;
                continue;
            }

            if (extended_scancode) {
                extended_scancode = 0;

                switch (scancode) {
                case 0x4B:
                    return KEY_ARROW_LEFT;

                case 0x4D:
                    return KEY_ARROW_RIGHT;

                case 0x48:
                    return KEY_ARROW_UP;

                case 0x50:
                    return KEY_ARROW_DOWN;

                default:
                    continue;
                }
            }

            if (scancode == 0x2A) {
                left_shift = 1;
                continue;
            }

            if (scancode == 0x36) {
                right_shift = 1;
                continue;
            }

            if (scancode == 0x3A) {
                caps_lock = !caps_lock;
                continue;
            }

            if (scancode < 128) {
                char normal = keymap[scancode];
                char shifted = shift_keymap[scancode];

                int shift_active = left_shift || right_shift;

                if (caps_lock && normal >= 'a' && normal <= 'z') {
                    if (shift_active) {
                        return normal;
                    }

                    return shifted;
                }

                if (shift_active && shifted != 0) {
                    return shifted;
                }

                if (normal != 0) {
                    return normal;
                }
            }
        }
    }
}

char keyboard_getchar(void) {
    while (1) {
        int key = keyboard_getkey();

        if (key < 256) {
            return (char) key;
        }
    }
}