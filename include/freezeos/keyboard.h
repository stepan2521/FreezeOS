#ifndef FREEZEOS_KEYBOARD_H
#define FREEZEOS_KEYBOARD_H

typedef enum {
    KEY_ARROW_LEFT = 256,
    KEY_ARROW_RIGHT,
    KEY_ARROW_UP,
    KEY_ARROW_DOWN
} keyboard_key_t;

void keyboard_initialize(void);
char keyboard_getchar(void);
int keyboard_getkey(void);

#endif