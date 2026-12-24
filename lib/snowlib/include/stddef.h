#ifndef SNOWLIB_STDDEF_H
#define SNOWLIB_STDDEF_H

typedef unsigned int size_t; // Unsigned type for object sizes
typedef signed int ptrdiff_t; // Signed type for pointer differences

#define NULL ((void *) 0) // Null pointer constant
#define offsetof(type, member) __builtin_offsetof(type, member)

#endif