#ifndef FREEZEOS_SHELL_UTIL
#define FREEZEOS_SHELL_UTIL

void shell_outb(unsigned short port, unsigned char value);
unsigned char shell_inb(unsigned short port);
void shell_outw(unsigned short port, unsigned short value);

#endif