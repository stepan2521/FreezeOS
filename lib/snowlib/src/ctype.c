#include "../include/ctype.h"

int isalnum(int n) {
    return (n >= '0' && n <= '9') || (n >= 'A' && n <= 'Z') || (n >= 'a' && n <= 'z');
}

int isalpha(int n) {
    return (n >= 'A' && n <= 'Z') || (n >= 'a' && n <= 'z');
}

int isblank(int n) {
    return n == ' ' || n == '\t';
}
int iscntrl(int n) {
    return (n >= 0x00 && n <= 0x1F) || n == 0x7F;
}
int isdigit(int n) {
    return n >= '0' && n <= '9';
}
int isgraph(int n) {
    return n >= 0x21 && n <= 0x7E;
}
int islower(int n) {
    return n >= 'a' && n <= 'z';
}
int isupper(int n) {
    return n >= 'A' && n <= 'Z';
}
int isprint(int n) {
    return n >= 0x20 && n <= 0x7E;
}
int ispunct(int n) {
    return isgraph(n) && !isalnum(n);
}
int isspace(int n) {
    return n == ' ' || (unsigned) n - '\t' < 5;
}

int isxdigit(int n) {
    return (n >= '0' && n <= '9') || (n >= 'A' && n <= 'F') || (n >= 'a' && n <= 'f');
}

int tolower(int n) {
    if (n >= 'A' && n <= 'Z') return n + 32;
    return n;
}

int toupper(int n) {
    if (n >= 'a' && n <= 'z') return n - 32;
    return n;
}
