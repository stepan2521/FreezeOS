#ifndef FREEZEOS_VGA_H
#define FREEZEOS_VGA_H

void vga_initialize(void);
void vga_clear(void);
void vga_write(const char *text);
void vga_putc(char c);
void vga_backspace(void);

#endif