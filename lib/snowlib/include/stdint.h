#ifndef SNOWLIB_STDINT_H
#define SNOWLIB_STDINT_H

// uint8_t (8 bit)
typedef unsigned char       uint8_t;
typedef signed char         int8_t;

// uint16_t (16 bit)
typedef unsigned short      uint16_t;
typedef signed short        int16_t;

// uint32_t (32 bit)
typedef unsigned int        uint32_t;
typedef signed int          int32_t;

// uint64_t (64 bit)
typedef unsigned long long  uint64_t;
typedef signed long long    int64_t;

// intptr_t (Pointer-sized signed integer)
typedef signed int intptr_t;
// uintptr_t (Pointer-sized unsigned integer)
typedef unsigned int uintptr_t;

typedef signed long long    intmax_t;
typedef unsigned long long  uintmax_t;


#define UINT8_MAX 255
#define UINT16_MAX 65535
#define UINT32_MAX 4294967295U
#define UINT64_MAX 18446744073709551615ULL

#define INT8_MIN (-128)
#define INT8_MAX 127

#define INT16_MIN (-32768)
#define INT16_MAX 32767

#define INT32_MIN (-2147483647 - 1)
#define INT32_MAX 2147483647

#define INT64_MAX 9223372036854775807LL
#define INT64_MIN (-9223372036854775807LL - 1)

#define INTMAX_MIN INT64_MIN
#define INTMAX_MAX INT64_MAX
#define UINTMAX_MAX UINT64_MAX

#define INTPTR_MIN INT32_MIN
#define INTPTR_MAX INT32_MAX
#define UINTPTR_MAX UINT32_MAX

#define INT8_WIDTH 8
#define UINT8_WIDTH 8

#define INT16_WIDTH 16
#define UINT16_WIDTH 16

#define INT32_WIDTH 32
#define UINT32_WIDTH 32

#define INT64_WIDTH 64
#define UINT64_WIDTH 64

#define INTPTR_WIDTH 32
#define UINTPTR_WIDTH 32

#define INTMAX_WIDTH 64
#define UINTMAX_WIDTH 64


#define INT8_C(value) value
#define UINT8_C(value) value##U

#define INT16_C(value) value
#define UINT16_C(value) value##U

#define INT32_C(value) value
#define UINT32_C(value) value##U

#define INT64_C(value) value##LL
#define UINT64_C(value) value##ULL

#define INTMAX_C(value) value##LL
#define UINTMAX_C(value) value##ULL

#endif