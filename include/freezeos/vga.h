#ifndef FREEZEOS_VGA_H
#define FREEZEOS_VGA_H

void vga_initialize(void);
void vga_clear(void);
void vga_write(const char *text);
void vga_putc(char c);
void vga_backspace(void);

unsigned short vga_get_cursor_position(void);
void vga_set_cursor_position(unsigned short position);

#endif