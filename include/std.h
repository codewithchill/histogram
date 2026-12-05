#pragma once

#ifndef _STD_H_
#define _STD_H_

#include <assert.h>
#include <complex.h>
#include <ctype.h>
#include <errno.h>
#include <fenv.h>
#include <float.h>
#include <inttypes.h>
#include <iso646.h>
#include <limits.h>
#include <locale.h>
#include <math.h>
#include <setjmp.h>
#include <signal.h>
#include <stdalign.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stdbit.h>
#include <stdbool.h>
#include <stdckdint.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdnoreturn.h>
#include <string.h>
#include <tgmath.h>
#include <threads.h>
#include <time.h>
#include <uchar.h>
#include <wchar.h>
#include <wctype.h>

_Static_assert(CHAR_BIT == 8,
               "Cannot Compile for archtectures other that 1 byte = 8 bits!");
_Static_assert(sizeof(float) == 4, "`float` type must be of 32 bits!");
_Static_assert(sizeof(double) == 8, "`double` type must be of 64 bits!");
_Static_assert(sizeof(long double) == 16, "`long float` type must be of 128 bits!");

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

// typedef _Float16 f16;
// typedef _Float32 f32;
// typedef _Float64 f64;
// typedef _Float128 f128;

typedef float f32;
typedef double f64;
typedef long double f128;

/* TODO */
// typedef _Decimal64 d64;
// __int128 a = 0;

typedef size_t usize;

#define sleep_ms(x)                                                            \
  do {                                                                         \
    struct timespec duration = {.tv_sec = (x) / 1000,                          \
                                .tv_nsec = ((x) % 1000) * 1000000L};           \
    thrd_sleep(&duration, NULL);                                               \
  } while (0)

#endif
