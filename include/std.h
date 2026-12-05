#ifndef INCLUDE_STD_H
#define INCLUDE_STD_H

#if defined(__cplusplus)
#  error "std.h is a C header and cannot be compiled as C++."
#endif

#if defined(__STDC_HOSTED__) && (__STDC_HOSTED__ == 0)
#  error "std.h requires a hosted C implementation."
#endif

#if defined(__clang__)              /* clang, Apple clang, clang-cl, ICX */
#  define STD_CC_CLANG 1
#  define STD_CC_GCC   0
#  define STD_CC_MSVC  0
#elif defined(__GNUC__)             /* GCC (and compilers that mimic it) */
#  define STD_CC_CLANG 0
#  define STD_CC_GCC   1
#  define STD_CC_MSVC  0
#elif defined(_MSC_VER)
#  define STD_CC_CLANG 0
#  define STD_CC_GCC   0
#  define STD_CC_MSVC  1
#else
#  define STD_CC_CLANG 0
#  define STD_CC_GCC   0
#  define STD_CC_MSVC  0
#endif

#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <limits.h>
#include <locale.h>
#include <math.h>
#include <setjmp.h>
#include <signal.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199409L
#   include <iso646.h>
#   include <wchar.h>
#   include <wctype.h>
#endif

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
#   if !defined(__STDC_NO_COMPLEX__)
#       include <complex.h>
#   endif

#   include <fenv.h>
#   include <inttypes.h>
#   include <stdbool.h>
#   include <stdint.h>
#   include <tgmath.h>
#endif

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#   if !defined(__STDC_NO_ATOMICS__)
#       include <stdatomic.h>
#   endif

#   if !defined(__STDC_NO_THREADS__)
#       include <threads.h>
#   endif

#   include <stdalign.h>
#   include <stdnoreturn.h>
#   include <uchar.h>
#endif

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#    include <stdbit.h>
#    include <stdckdint.h>
#endif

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

#endif /* INCLUDE_STD_H */
