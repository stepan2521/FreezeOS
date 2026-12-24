#include "../include/stdint.h"

_Static_assert(sizeof(uint8_t) == 1, "uint8_t size error");
_Static_assert(sizeof(int8_t) == 1, "int8_t size error");

_Static_assert(sizeof(uint16_t) == 2, "uint16_t size error");
_Static_assert(sizeof(int16_t) == 2, "int16_t size error");

_Static_assert(sizeof(uint32_t) == 4, "uint32_t size error");
_Static_assert(sizeof(int32_t) == 4, "int32_t size error");

_Static_assert(sizeof(uint64_t) == 8, "uint64_t size error");
_Static_assert(sizeof(int64_t) == 8, "int64_t size error");

_Static_assert(sizeof(intptr_t) == 4, "intptr_t size error");
_Static_assert(sizeof(uintptr_t) == 4, "uintptr_t size error");

_Static_assert(UINT8_MAX == 255, "UINT8_MAX error");
_Static_assert(UINT16_MAX == 65535, "UINT16_MAX error");
_Static_assert(UINT32_MAX == 4294967295U, "UINT32_MAX error");
_Static_assert(UINT64_MAX == 18446744073709551615ULL, "UINT64_MAX error");

_Static_assert(INT8_MIN == -128, "INT8_MIN error");
_Static_assert(INT8_MAX == 127, "INT8_MAX error");

_Static_assert(INT16_MIN == -32768, "INT16_MIN error");
_Static_assert(INT16_MAX == 32767, "INT16_MAX error");

_Static_assert(INT32_MIN == (-2147483647 - 1), "INT32_MIN error");
_Static_assert(INT32_MAX == 2147483647, "INT32_MAX error");

_Static_assert(INT64_MAX == 9223372036854775807LL, "INT64_MAX error");
_Static_assert(INT64_MIN == (-9223372036854775807LL - 1), "INT64_MIN error");

_Static_assert(sizeof(intmax_t) == 8, "intmax_t size error");
_Static_assert(sizeof(uintmax_t) == 8, "uintmax_t size error");

_Static_assert(INTPTR_WIDTH == 32, "INTPTR_WIDTH error");
_Static_assert(UINTPTR_WIDTH == 32, "UINTPTR_WIDTH error");

_Static_assert(INTMAX_WIDTH == 64, "INTMAX_WIDTH error");
_Static_assert(UINTMAX_WIDTH == 64, "UINTMAX_WIDTH error");

_Static_assert(INT8_C(10) == 10, "INT8_C error");
_Static_assert(UINT8_C(10) == 10U, "UINT8_C error");

_Static_assert(INT16_C(100) == 100, "INT16_C error");
_Static_assert(UINT16_C(100) == 100U, "UINT16_C error");

_Static_assert(INT32_C(1000) == 1000, "INT32_C error");
_Static_assert(UINT32_C(1000) == 1000U, "UINT32_C error");

_Static_assert(INT64_C(100000) == 100000LL, "INT64_C error");
_Static_assert(UINT64_C(100000) == 100000ULL, "UINT64_C error");

_Static_assert(INTMAX_C(100000) == 100000LL, "INTMAX_C error");
_Static_assert(UINTMAX_C(100000) == 100000ULL, "UINTMAX_C error");

int main(void) {
    return 0;
}