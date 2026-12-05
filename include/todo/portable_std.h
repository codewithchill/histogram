#ifndef PORTABLE_STD_H_INCLUDED
#define PORTABLE_STD_H_INCLUDED

/* __STDC_VERSION__ is absent in C90 mode. */
#if defined(__STDC_VERSION__)
#  define PORTABLE_STD_C_VERSION __STDC_VERSION__
#else
#  define PORTABLE_STD_C_VERSION 199000L
#endif

/* Optional CMake-generated feature results. */
#if defined(PORTABLE_STD_USE_CMAKE_CONFIG)
#  include "portable_std_config.h"
#endif

/* This project deliberately requires 8-bit C bytes. */
#include <limits.h>
#if CHAR_BIT != 8
#  error "portable_std.h requires CHAR_BIT == 8."
#endif

#if PORTABLE_STD_C_VERSION >= 199409L
#  include <iso646.h>
#  include <wchar.h>
#  include <wctype.h>
#endif

/* ------------------------------------------------------------------------- */
/* C99                                                                         */
/* ------------------------------------------------------------------------- */
#if PORTABLE_STD_C_VERSION >= 199901L
#  include <fenv.h>
#  include <inttypes.h>
#  include <stdbool.h>
#  include <stdint.h>

/* Complex arithmetic became optional in C11, but was required in C99. */
#  if PORTABLE_STD_C_VERSION < 201112L
#    include <complex.h>
#    define PORTABLE_STD_HAS_COMPLEX 1
#  else
#    if defined(PORTABLE_STD_USE_CMAKE_CONFIG)
#      if PORTABLE_STD_CMAKE_HAS_COMPLEX
#        include <complex.h>
#        define PORTABLE_STD_HAS_COMPLEX 1
#      else
#        define PORTABLE_STD_HAS_COMPLEX 0
#      endif
#    elif defined(__STDC_NO_COMPLEX__)
#      define PORTABLE_STD_HAS_COMPLEX 0
#    else
#      include <complex.h>
#      define PORTABLE_STD_HAS_COMPLEX 1
#    endif
#  endif

#  include <tgmath.h>

/* Exact-width integer typedefs are optional in the C standard.
   The corresponding limit macros indicate whether each typedef exists. */
#  if defined(INT8_MAX)
typedef int8_t i8;
#    define PORTABLE_STD_HAS_I8 1
#  else
#    define PORTABLE_STD_HAS_I8 0
#  endif

#  if defined(UINT8_MAX)
typedef uint8_t u8;
#    define PORTABLE_STD_HAS_U8 1
#  else
#    define PORTABLE_STD_HAS_U8 0
#  endif

#  if defined(INT16_MAX)
typedef int16_t i16;
#    define PORTABLE_STD_HAS_I16 1
#  else
#    define PORTABLE_STD_HAS_I16 0
#  endif

#  if defined(UINT16_MAX)
typedef uint16_t u16;
#    define PORTABLE_STD_HAS_U16 1
#  else
#    define PORTABLE_STD_HAS_U16 0
#  endif

#  if defined(INT32_MAX)
typedef int32_t i32;
#    define PORTABLE_STD_HAS_I32 1
#  else
#    define PORTABLE_STD_HAS_I32 0
#  endif

#  if defined(UINT32_MAX)
typedef uint32_t u32;
#    define PORTABLE_STD_HAS_U32 1
#  else
#    define PORTABLE_STD_HAS_U32 0
#  endif

#  if defined(INT64_MAX)
typedef int64_t i64;
#    define PORTABLE_STD_HAS_I64 1
#  else
#    define PORTABLE_STD_HAS_I64 0
#  endif

#  if defined(UINT64_MAX)
typedef uint64_t u64;
#    define PORTABLE_STD_HAS_U64 1
#  else
#    define PORTABLE_STD_HAS_U64 0
#  endif

#  if !(PORTABLE_STD_HAS_I8 && PORTABLE_STD_HAS_U8 && \
        PORTABLE_STD_HAS_I16 && PORTABLE_STD_HAS_U16 && \
        PORTABLE_STD_HAS_I32 && PORTABLE_STD_HAS_U32 && \
        PORTABLE_STD_HAS_I64 && PORTABLE_STD_HAS_U64)
#    if !defined(PORTABLE_STD_USE_CMAKE_CONFIG)
#      pragma message("portable_std.h: one or more exact-width integer types are unavailable; the corresponding aliases are omitted.")
#    endif
#  endif
#else
#  define PORTABLE_STD_HAS_COMPLEX 0
#  define PORTABLE_STD_HAS_I8 0
#  define PORTABLE_STD_HAS_U8 0
#  define PORTABLE_STD_HAS_I16 0
#  define PORTABLE_STD_HAS_U16 0
#  define PORTABLE_STD_HAS_I32 0
#  define PORTABLE_STD_HAS_U32 0
#  define PORTABLE_STD_HAS_I64 0
#  define PORTABLE_STD_HAS_U64 0
#endif

/* Available in every hosted C version through <stddef.h>. */
typedef size_t usize;

/* Floating-point aliases name the native C types. */
typedef float f32;
typedef double f64;
typedef long double fext;

/* f128 is provided only when long double has binary128 characteristics. */
#if (FLT_RADIX == 2) && (LDBL_MANT_DIG == 113) && \
    (LDBL_MIN_EXP == -16381) && (LDBL_MAX_EXP == 16384)
typedef long double f128;
#  define PORTABLE_STD_HAS_F128 1
#else
#  define PORTABLE_STD_HAS_F128 0
#endif

/* ------------------------------------------------------------------------- */
/* C11                                                                         */
/* ------------------------------------------------------------------------- */
#if PORTABLE_STD_C_VERSION >= 201112L

#  include <uchar.h>

/* C23 makes alignas/alignof keywords and obsoletes these compatibility
   headers/macros. Keep the headers for C11 and C17 only. */
#  if PORTABLE_STD_C_VERSION < 202000L
#    include <stdalign.h>
#    include <stdnoreturn.h>
#  endif

/* Atomics are optional. A CMake compile-and-link probe takes precedence over
   __STDC_NO_ATOMICS__, which some compilers may define even when an
   experimental implementation can be enabled with compiler options. */
#  if defined(PORTABLE_STD_USE_CMAKE_CONFIG)
#    if PORTABLE_STD_CMAKE_HAS_ATOMICS
#      include <stdatomic.h>
#      define PORTABLE_STD_HAS_ATOMICS 1
#    else
#      define PORTABLE_STD_HAS_ATOMICS 0
#    endif
#  elif defined(__STDC_NO_ATOMICS__)
#    define PORTABLE_STD_HAS_ATOMICS 0
#  else
#    include <stdatomic.h>
#    define PORTABLE_STD_HAS_ATOMICS 1
#  endif

/* C11 threads are optional too. */
#  if defined(PORTABLE_STD_USE_CMAKE_CONFIG)
#    if PORTABLE_STD_CMAKE_HAS_THREADS
#      include <threads.h>
#      define PORTABLE_STD_HAS_THREADS 1
#    else
#      define PORTABLE_STD_HAS_THREADS 0
#    endif
#  elif defined(__STDC_NO_THREADS__)
#    define PORTABLE_STD_HAS_THREADS 0
#  else
#    include <threads.h>
#    define PORTABLE_STD_HAS_THREADS 1
#  endif

/* These are optional language facilities, not optional headers. */
#  if defined(__STDC_NO_VLA__)
#    define PORTABLE_STD_HAS_VLA 0
#  else
#    define PORTABLE_STD_HAS_VLA 1
#  endif

#  if defined(__STDC_NO_UTF16__)
#    define PORTABLE_STD_HAS_UTF16 0
#  else
#    define PORTABLE_STD_HAS_UTF16 1
#  endif

#  if defined(__STDC_NO_UTF32__)
#    define PORTABLE_STD_HAS_UTF32 0
#  else
#    define PORTABLE_STD_HAS_UTF32 1
#  endif

#  if !PORTABLE_STD_HAS_ATOMICS && !defined(PORTABLE_STD_USE_CMAKE_CONFIG)
#    pragma message("portable_std.h: C11 atomics are unavailable; <stdatomic.h> was not included.")
#  endif
#  if !PORTABLE_STD_HAS_THREADS && !defined(PORTABLE_STD_USE_CMAKE_CONFIG)
#    pragma message("portable_std.h: C11 threads are unavailable; <threads.h> was not included.")
#  endif
#  if !PORTABLE_STD_HAS_VLA
#    pragma message("portable_std.h: variable-length arrays are unavailable (__STDC_NO_VLA__ is defined).")
#  endif
#  if !PORTABLE_STD_HAS_UTF16
#    pragma message("portable_std.h: UTF-16 character encoding support is unavailable.")
#  endif
#  if !PORTABLE_STD_HAS_UTF32
#    pragma message("portable_std.h: UTF-32 character encoding support is unavailable.")
#  endif

#else
#  define PORTABLE_STD_HAS_ATOMICS 0
#  define PORTABLE_STD_HAS_THREADS 0
#  define PORTABLE_STD_HAS_VLA 0
#  define PORTABLE_STD_HAS_UTF16 0
#  define PORTABLE_STD_HAS_UTF32 0
#endif

/* ------------------------------------------------------------------------- */
/* C23                                                                         */
/* ------------------------------------------------------------------------- */
#define PORTABLE_STD_HAS_STDBIT 0
#define PORTABLE_STD_HAS_CHECKED_INT 0

#if PORTABLE_STD_C_VERSION >= 202311L
/* These headers are required by a conforming hosted C23 implementation. */
#  include <stdbit.h>
#  include <stdckdint.h>
#  undef PORTABLE_STD_HAS_STDBIT
#  undef PORTABLE_STD_HAS_CHECKED_INT
#  define PORTABLE_STD_HAS_STDBIT 1
#  define PORTABLE_STD_HAS_CHECKED_INT 1
#elif PORTABLE_STD_C_VERSION >= 202000L
/* Draft C2x modes may not yet ship the final C23 headers. */
#  if defined(__has_include)
#    if __has_include(<stdbit.h>)
#      include <stdbit.h>
#      undef PORTABLE_STD_HAS_STDBIT
#      define PORTABLE_STD_HAS_STDBIT 1
#    else
#      pragma message("portable_std.h: draft C2x mode detected, but <stdbit.h> is unavailable.")
#    endif
#    if __has_include(<stdckdint.h>)
#      include <stdckdint.h>
#      undef PORTABLE_STD_HAS_CHECKED_INT
#      define PORTABLE_STD_HAS_CHECKED_INT 1
#    else
#      pragma message("portable_std.h: draft C2x mode detected, but <stdckdint.h> is unavailable.")
#    endif
#  else
#    pragma message("portable_std.h: draft C2x mode detected, but this compiler cannot probe for C23 headers.")
#  endif
#endif

/* ------------------------------------------------------------------------- */
/* Compile-time ABI requirements                                               */
/* ------------------------------------------------------------------------- */
#if PORTABLE_STD_C_VERSION >= 202311L
#  define PORTABLE_STD_STATIC_ASSERT(expression, message) \
      static_assert((expression), message)
#  define PORTABLE_STD_HAS_STATIC_ASSERT 1
#elif PORTABLE_STD_C_VERSION >= 201112L
#  define PORTABLE_STD_STATIC_ASSERT(expression, message) \
      _Static_assert((expression), message)
#  define PORTABLE_STD_HAS_STATIC_ASSERT 1
#  ifndef static_assert
#    define static_assert _Static_assert
#  endif
#else
#  define PORTABLE_STD_HAS_STATIC_ASSERT 0
#endif

#if PORTABLE_STD_HAS_STATIC_ASSERT
PORTABLE_STD_STATIC_ASSERT(
    sizeof(float) * CHAR_BIT == 32 && FLT_RADIX == 2 &&
        FLT_MANT_DIG == 24 && FLT_MIN_EXP == -125 && FLT_MAX_EXP == 128,
    "This project requires float with binary32 size, precision and range.");

PORTABLE_STD_STATIC_ASSERT(
    sizeof(double) * CHAR_BIT == 64 && FLT_RADIX == 2 &&
        DBL_MANT_DIG == 53 && DBL_MIN_EXP == -1021 && DBL_MAX_EXP == 1024,
    "This project requires double with binary64 size, precision and range.");
#else
/* C90/C99 fallback: negative array bounds diagnose a failed requirement. */
typedef char portable_std_require_binary32[
    (sizeof(float) * CHAR_BIT == 32 && FLT_RADIX == 2 &&
     FLT_MANT_DIG == 24 && FLT_MIN_EXP == -125 && FLT_MAX_EXP == 128)
        ? 1 : -1];
typedef char portable_std_require_binary64[
    (sizeof(double) * CHAR_BIT == 64 && FLT_RADIX == 2 &&
     DBL_MANT_DIG == 53 && DBL_MIN_EXP == -1021 && DBL_MAX_EXP == 1024)
        ? 1 : -1];
#endif

/* sleep_ms() is intentionally available only when C11 threads are usable.
   The argument is evaluated once. Returns 0 on success, -1 if the requested
   number of seconds cannot be represented by time_t. */
#if PORTABLE_STD_HAS_THREADS
static inline int portable_std_sleep_ms(unsigned long long milliseconds)
{
    struct timespec request;
    struct timespec remaining;
    unsigned long long seconds = milliseconds / 1000ULL;

    request.tv_sec = (time_t)seconds;
    if ((unsigned long long)request.tv_sec != seconds) {
        return -1;
    }

    request.tv_nsec = (long)((milliseconds % 1000ULL) * 1000000ULL);

    while (thrd_sleep(&request, &remaining) == -1) {
        request = remaining;
    }

    return 0;
}

#  define sleep_ms(milliseconds) \
      portable_std_sleep_ms((unsigned long long)(milliseconds))
#  define PORTABLE_STD_HAS_SLEEP_MS 1
#else
#  define PORTABLE_STD_HAS_SLEEP_MS 0
#  if PORTABLE_STD_C_VERSION >= 201112L && \
      !defined(PORTABLE_STD_USE_CMAKE_CONFIG)
#    pragma message("portable_std.h: sleep_ms() is unavailable because C11 threads are unavailable.")
#  endif
#endif

#endif /* PORTABLE_STD_H_INCLUDED */
