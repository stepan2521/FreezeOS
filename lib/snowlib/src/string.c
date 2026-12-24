#include "../include/string.h"

size_t strlen(const char *str) {
    const char *s = str;
    while (*s != '\0') {
        s++;
    }
    return s - str;
}

int strcmp(const char *str1, const char *str2) {
    while (*str1 && (*str1 == *str2)) {
        str1++;
        str2++;
    }
    return *(const unsigned char *) str1 - *(const unsigned char *) str2;
}

int strncmp(const char *str1, const char *str2, size_t count) {
    while (count > 0 && *str1 && (*str1 == *str2)) {
        str1++;
        str2++;
        count--;
    }
    if (count == 0) {
        return 0;
    }
    return *(const unsigned char *) str1 - *(const unsigned char *) str2;
}

char *strcpy(char *destination, const char *source) {
    char *original = destination;
    while ((*destination++ = *source++) != '\0') {
        ;
    }
    return original;
}

char *strncpy(char *destination, const char *source, size_t count) {
    size_t i;
    for (i = 0; i < count && source[i] != '\0'; i++) {
        destination[i] = source[i];
    }
    for (; i < count; i++) {
        destination[i] = '\0';
    }
    return destination;
}

char *strcat(char *destination, const char *source) {
    char *original = destination;
    while (*destination != '\0') {
        destination++;
    }
    while ((*destination++ = *source++) != '\0') {
        ;
    }
    return original;
}

char *strncat(char *destination, const char *source, size_t count) {
    char *original = destination;
    while (*destination != '\0') {
        destination++;
    }
    size_t i;
    for (i = 0; i < count && source[i] != '\0'; i++) {
        destination[i] = source[i];
    }
    destination[i] = '\0';
    return original;
}

char *strchr(const char *str, int character) {
    unsigned char ch = (unsigned char) character;

    while (*str != '\0') {
        if ((unsigned char) *str == ch) {
            return (char *) str;
        }

        str++;
    }

    if (ch == '\0') {
        return (char *) str;
    }

    return NULL;
}

char *strrchr(const char *str, int character) {
    unsigned char ch = (unsigned char) character;
    const char *last = NULL;

    while (*str != '\0') {
        if ((unsigned char) *str == ch) {
            last = str;
        }

        str++;
    }

    if (ch == '\0') {
        return (char *) str;
    }

    return (char *) last;
}

char *strstr(const char *str, const char *substring) {
    if (*substring == '\0') {
        return (char *) str;
    }
    for (; *str != '\0'; str++) {
        const char *s = str;
        const char *sub = substring;
        while (*s != '\0' && *sub != '\0' && *s == *sub) {
            s++;
            sub++;
        }
        if (*sub == '\0') {
            return (char *) str;
        }
    }
    return NULL;
}

void *memcpy(void *dest, const void *src, size_t n) {
    size_t i = 0;
    unsigned char *_dest = (unsigned char *) dest;
    const unsigned char *_src = (const unsigned char *) src;
    while (i < n) {
        _dest[i] = _src[i];
        i++;
    }
    return dest;
}

void *memmove(void *dest, const void *src, size_t n) {
    unsigned char *_dest = (unsigned char *) dest;
    const unsigned char *_src = (const unsigned char *) src;
    while (n > 0) {
        n--;
        _dest[n] = _src[n];
    }
    return dest;
}
