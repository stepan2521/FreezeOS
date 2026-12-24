
#ifndef SNOWLIB_STRING_H
#define SNOWLIB_STRING_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

size_t strlen(const char *str);

int strcmp(const char *str1, const char *str2);
int strncmp(const char *str1, const char *str2, size_t count);

char *strcpy(char *destination, const char *source);
char *strncpy(char *destination, const char *source, size_t count);

char *strcat(char *destination, const char *source);
char *strncat(char *destination, const char *source, size_t count);

char *strchr(const char *str, int character);
char *strrchr(const char *str, int character);
char *strstr(const char *str, const char *substring);

#ifdef __cplusplus
}
#endif

#endif
