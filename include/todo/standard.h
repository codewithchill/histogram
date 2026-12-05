/*
 * std.h - portable umbrella header for HOSTED C (C99 ... C23)
 *
 * What it does
 *   1. Detects which C standard the compiler is *actually* running in
 *      (whatever CMake passed as -std=cNN or /std:cNN) and includes every
 *      standard header up to and including that revision. Newer layers
 *      automatically contain the older ones.
 *   2. REQUIRED things (a hosted implementation, C99 or newer, 8-bit bytes,
 *      IEEE-754 float/double, exact-width integers)  -> #error, build stops.
 *   3. OPTIONAL things (complex, atomics, threads, <uchar.h>, <stdbit.h>, ...)
 *      -> a compiler warning, the matching STD_HAS_xxx macro becomes 0,
 *      and the header is simply not included. The build continues.
 *   4. Works with GCC, Clang (incl. clang-cl, Apple Clang) and MSVC.
 *
 * Knobs (define before including, or pass with -D / target_compile_definitions)
 *   STD_REQUIRED_C_VER   1999 | 2011 | 2017 | 2023   minimum standard (default 1999)
 *   STD_QUIET            silence all "optional feature missing" warnings
 *   STD_DISABLE_COMPLEX / _ATOMICS / _THREADS / _TGMATH
 *                        deliberately skip that feature (no warning)
 *
 * Feature macros you can test in your own code (always defined, 0 or 1):
 *   STD_C99 STD_C11 STD_C17 STD_C23       "at least this standard"
 *   STD_HAS_COMPLEX STD_HAS_TGMATH STD_HAS_ATOMICS STD_HAS_THREADS
 *   STD_HAS_UCHAR STD_HAS_STDBIT STD_HAS_STDCKDINT STD_HAS_VLA
 *   STD_HAS_F16 STD_HAS_F128
 */

#ifndef STD_H_INCLUDED
#define STD_H_INCLUDED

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

/* ========================================================================== *
 * 2. Portable "warning" (the preprocessor has no standard #warning before C23,
 *    and GCC's #warning becomes an error under -pedantic-errors).
 *    Usage, on its own line, NO trailing semicolon:   STD_WARN("text")
 * ========================================================================== */

#define STD_PRV_STR(x)  #x
#define STD_PRV_XSTR(x) STD_PRV_STR(x)

#if defined(STD_QUIET)
#  define STD_WARN(msg)
#elif STD_CC_CLANG || (STD_CC_GCC && (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 8)))
#  define STD_PRV_PRAGMA(x) _Pragma(STD_PRV_STR(x))
#  define STD_WARN(msg)     STD_PRV_PRAGMA(GCC warning msg)
#elif STD_CC_MSVC
#  define STD_WARN(msg)     __pragma(message("warning: " msg))
#else
#  define STD_PRV_PRAGMA(x) _Pragma(STD_PRV_STR(x))
#  define STD_WARN(msg)     STD_PRV_PRAGMA(message(msg))
#endif

/* ========================================================================== *
 * 3. Which C standard are we compiling as?
 *
 *    STD_C_VER = 1989 | 1995 | 1999 | 2011 | 2017 | 2023
 *
 *    - MSVC only defines __STDC_VERSION__ when given /std:c11, /std:c17 or
 *      /std:clatest. Without it, it is in a legacy C89-ish mode.
 *    - GCC/Clang report 202000L for -std=c2x before C23 was final, so C23 is
 *      detected with >= 202000L.
 *    - C17 has no new headers or library features over C11 (it is a bug-fix
 *      revision); its layer exists only so the version is reported correctly.
 * ========================================================================== */

#if defined(__STDC_VERSION__)
#  if   __STDC_VERSION__ >= 202000L
#    define STD_C_VER 2023
#  elif __STDC_VERSION__ >= 201710L
#    define STD_C_VER 2017
#  elif __STDC_VERSION__ >= 201112L
#    define STD_C_VER 2011
#  elif __STDC_VERSION__ >= 199901L
#    define STD_C_VER 1999
#  else
#    define STD_C_VER 1995
#  endif
#else
#  define STD_C_VER 1989
#endif

#define STD_C95 (STD_C_VER >= 1995)
#define STD_C99 (STD_C_VER >= 1999)
#define STD_C11 (STD_C_VER >= 2011)
#define STD_C17 (STD_C_VER >= 2017)
#define STD_C23 (STD_C_VER >= 2023)

/* ========================================================================== *
 * 4. REQUIRED checks -> hard errors
 *
 *    The floor is C99 because everything below (stdint.h, stdbool.h, the
 *    i8..u64 typedefs) needs it. Going lower would need polyfills.
 * ========================================================================== */

#if defined(STD_REQUIRED_C_VER)
#  define STD_PRV_REQ_VER STD_REQUIRED_C_VER
#else
#  define STD_PRV_REQ_VER 1999
#endif

#if (STD_PRV_REQ_VER != 1999) && (STD_PRV_REQ_VER != 2011) && \
    (STD_PRV_REQ_VER != 2017) && (STD_PRV_REQ_VER != 2023)
#  error "std.h: STD_REQUIRED_C_VER must be 1999, 2011, 2017 or 2023."
#endif

#if STD_C_VER < STD_PRV_REQ_VER
#  if STD_CC_MSVC && !defined(__STDC_VERSION__)
#    error "std.h: MSVC is in legacy C mode. Compile with /std:c11 or /std:c17 (CMake: set(CMAKE_C_STANDARD 11))."
#  else
#    error "std.h: the compiler is running an older C standard than required. Raise it with -std=cNN (CMake: CMAKE_C_STANDARD) or lower STD_REQUIRED_C_VER."
#  endif
#endif

/* Only an explicit 0 is an error: not every compiler defines the macro. */
#if defined(__STDC_HOSTED__) && !__STDC_HOSTED__
#  error "std.h: freestanding implementations are not supported (hosted only)."
#endif

/* ========================================================================== *
 * 5. OPTIONAL features -> detection only (no includes yet)
 *
 *    The standard's __STDC_NO_xxx__ macros are NOT enough: they describe the
 *    compiler, not the C library. <threads.h> is missing on macOS, MinGW and
 *    old glibc even though GCC/Clang never define __STDC_NO_THREADS__, so we
 *    also ask __has_include. (Nested #if on purpose: compilers without
 *    __has_include cannot even parse it in the same expression.)
 * ========================================================================== */

/* ---- <complex.h>: mandatory in C99, optional from C11 ------------------- */
#if !defined(STD_DISABLE_COMPLEX) && !defined(__STDC_NO_COMPLEX__)
#  if defined(__has_include)
#    if __has_include(<complex.h>)
#      define STD_HAS_COMPLEX 1
#    else
#      define STD_HAS_COMPLEX 0
#    endif
#  else
#    define STD_HAS_COMPLEX 1
#  endif
#else
#  define STD_HAS_COMPLEX 0
#endif

/* ---- <tgmath.h>: DEPENDS on complex (it dispatches to cabs, csqrt, ...) -- */
#if STD_HAS_COMPLEX && !defined(STD_DISABLE_TGMATH)
#  if defined(__has_include)
#    if __has_include(<tgmath.h>)
#      define STD_HAS_TGMATH 1
#    else
#      define STD_HAS_TGMATH 0
#    endif
#  else
#    define STD_HAS_TGMATH 1
#  endif
#else
#  define STD_HAS_TGMATH 0
#endif

/* ---- <stdatomic.h>: optional, C11 ---------------------------------------- */
#if STD_C11 && !defined(STD_DISABLE_ATOMICS) && !defined(__STDC_NO_ATOMICS__)
#  if defined(__has_include)
#    if __has_include(<stdatomic.h>)
#      define STD_HAS_ATOMICS 1
#    else
#      define STD_HAS_ATOMICS 0
#    endif
#  else
#    define STD_HAS_ATOMICS 1
#  endif
#else
#  define STD_HAS_ATOMICS 0
#endif

/* ---- <threads.h>: optional, C11 ------------------------------------------ */
#if STD_C11 && !defined(STD_DISABLE_THREADS) && !defined(__STDC_NO_THREADS__)
#  if defined(__has_include)
#    if __has_include(<threads.h>)
#      define STD_HAS_THREADS 1
#    else
#      define STD_HAS_THREADS 0
#    endif
#  else
#    define STD_HAS_THREADS 1
#  endif
#else
#  define STD_HAS_THREADS 0
#endif

/* ---- <uchar.h>: mandated by C11 but absent on e.g. macOS -> soft --------- */
#if STD_C11
#  if defined(__has_include)
#    if __has_include(<uchar.h>)
#      define STD_HAS_UCHAR 1
#    else
#      define STD_HAS_UCHAR 0
#    endif
#  else
#    define STD_HAS_UCHAR 1
#  endif
#else
#  define STD_HAS_UCHAR 0
#endif

/* ---- <stdbit.h>, <stdckdint.h>: C23, libc/compiler support still patchy -- */
#if STD_C23
#  if defined(__has_include)
#    if __has_include(<stdbit.h>)
#      define STD_HAS_STDBIT 1
#    else
#      define STD_HAS_STDBIT 0
#    endif
#    if __has_include(<stdckdint.h>)
#      define STD_HAS_STDCKDINT 1
#    else
#      define STD_HAS_STDCKDINT 0
#    endif
#  else
#    define STD_HAS_STDBIT    1
#    define STD_HAS_STDCKDINT 1
#  endif
#else
#  define STD_HAS_STDBIT    0
#  define STD_HAS_STDCKDINT 0
#endif

/* ---- Variable-length arrays: mandatory C99, optional C11/C17, mandatory
 *      again C23. Language feature (no header), so only a flag. ----------- */
#if defined(__STDC_NO_VLA__)
#  define STD_HAS_VLA 0
#else
#  define STD_HAS_VLA 1
#endif

/* Optional IEC 60559 extended types. Must be requested before <float.h>. */
#if !defined(__STDC_WANT_IEC_60559_TYPES_EXT__)
#  define __STDC_WANT_IEC_60559_TYPES_EXT__ 1
#endif

/* ========================================================================== *
 * 6. Includes - cumulative: each layer sits on top of the previous ones
 * ========================================================================== */

/* ---- C89 / C90 (always) -------------------------------------------------- */
#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include <float.h>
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

#include <limits.h>
#if CHAR_BIT != 8
#  error "std.h requires CHAR_BIT == 8."
#endif

/* ---- C95 ------------------------------------------------------------------ */
#if STD_C95
#  include <iso646.h>
#  include <wchar.h>
#  include <wctype.h>
#endif

/* ---- C99 ------------------------------------------------------------------ */
#if STD_C99
#  include <fenv.h>
#  include <stdint.h>
#  include <inttypes.h>   /* pulls in stdint.h itself, order kept for clarity */
#  include <stdbool.h>

#  if STD_HAS_COMPLEX
#    include <complex.h>
#  elif !defined(STD_DISABLE_COMPLEX)
STD_WARN("std.h: <complex.h> is unavailable; complex numbers and <tgmath.h> are disabled (STD_HAS_COMPLEX=0).")
#  endif

#  if STD_HAS_TGMATH
#    include <tgmath.h>
#  elif STD_HAS_COMPLEX && !defined(STD_DISABLE_TGMATH)
STD_WARN("std.h: <tgmath.h> is unavailable (STD_HAS_TGMATH=0).")
#  endif
#endif

/* ---- C11 ------------------------------------------------------------------ */
#if STD_C11
#  include <stdalign.h>

#  if !STD_C23
#    include <stdnoreturn.h>   /* obsolescent in C23: noreturn became an attribute */
#  endif

#  if STD_HAS_UCHAR
#    include <uchar.h>
#  else
STD_WARN("std.h: <uchar.h> is unavailable on this platform (STD_HAS_UCHAR=0).")
#  endif

#  if STD_HAS_ATOMICS
#    include <stdatomic.h>
#  elif !defined(STD_DISABLE_ATOMICS)
STD_WARN("std.h: C11 atomics are unavailable (__STDC_NO_ATOMICS__ or no <stdatomic.h>); STD_HAS_ATOMICS=0.")
#  endif

#  if STD_HAS_THREADS
#    include <threads.h>
#  elif !defined(STD_DISABLE_THREADS)
STD_WARN("std.h: C11 threads are unavailable (__STDC_NO_THREADS__ or no <threads.h>); STD_HAS_THREADS=0.")
#  endif
#endif

/* ---- C17: no new headers; nothing to add --------------------------------- */

/* ---- C23 ------------------------------------------------------------------ */
#if STD_C23
#  if STD_HAS_STDBIT
#    include <stdbit.h>
#  else
STD_WARN("std.h: <stdbit.h> is unavailable in this C library (STD_HAS_STDBIT=0).")
#  endif

#  if STD_HAS_STDCKDINT
#    include <stdckdint.h>
#  else
STD_WARN("std.h: <stdckdint.h> is unavailable in this compiler (STD_HAS_STDCKDINT=0).")
#  endif
#endif

/* ========================================================================== *
 * 7. Language helpers
 * ========================================================================== */

/* STD_STATIC_ASSERT(cond, "message");   (always needs the trailing ';')
 * C11+ : real _Static_assert (also valid spelling in C23).
 * C99  : negative-array-size typedef; the message is lost but the build fails. */
#if STD_C11
#  define STD_STATIC_ASSERT(cond, msg) _Static_assert(cond, msg)
#else
#  define STD_PRV_CAT_(a, b) a##b
#  define STD_PRV_CAT(a, b)  STD_PRV_CAT_(a, b)
#  define STD_STATIC_ASSERT(cond, msg) \
     typedef char STD_PRV_CAT(std_static_assert_, __LINE__)[(cond) ? 1 : -1]
#endif

/* STD_NORETURN void f(void);   works in every supported mode and compiler */
#if STD_C23
#  define STD_NORETURN [[noreturn]]
#elif STD_C11
#  define STD_NORETURN _Noreturn
#elif STD_CC_GCC || STD_CC_CLANG
#  define STD_NORETURN __attribute__((noreturn))
#elif STD_CC_MSVC
#  define STD_NORETURN __declspec(noreturn)
#else
#  define STD_NORETURN
#endif

/* ========================================================================== *
 * 8. Platform sanity checks (these come AFTER the includes: they need
 *    <limits.h>, <float.h>, <stdint.h>)  -> hard errors
 * ========================================================================== */


/* IEEE-754 binary32/binary64 are checked by mantissa size, which is stricter
 * (and more meaningful) than checking sizeof alone. */
STD_STATIC_ASSERT(FLT_RADIX == 2 && FLT_MANT_DIG == 24 && sizeof(float) == 4,
                  "std.h: 'float' must be IEEE-754 binary32.");
STD_STATIC_ASSERT(DBL_MANT_DIG == 53 && sizeof(double) == 8,
                  "std.h: 'double' must be IEEE-754 binary64.");

/* Exact-width integers are OPTIONAL in the standard; the typedefs below need
 * them, so their absence is a hard error. (Defined iff the type exists.) */
#if !defined(INT8_MAX)  || !defined(INT16_MAX)  || \
    !defined(INT32_MAX) || !defined(INT64_MAX)  || \
    !defined(UINT8_MAX) || !defined(UINT16_MAX) || \
    !defined(UINT32_MAX) || !defined(UINT64_MAX)
#  error "std.h: exact-width integer types int8_t..uint64_t are required."
#endif

/* ========================================================================== *
 * 9. Short type names
 * ========================================================================== */

typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;
typedef int64_t  i64;

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float    f32;
typedef double   f64;

typedef size_t    usize;
typedef ptrdiff_t isize;

/* intptr_t / uintptr_t are optional in the standard. */
#if defined(INTPTR_MAX) && defined(UINTPTR_MAX)
typedef intptr_t  iptr;
typedef uintptr_t uptr;
#  define STD_HAS_INTPTR 1
#else
#  define STD_HAS_INTPTR 0
#endif

/* Optional IEC 60559 types (C23 Annex H / GCC / Clang). Deliberately NOT
 * aliased to 'long double': that is 64-bit on MSVC and Apple Silicon, 80-bit
 * x87 on x86, 128-bit double-double on PowerPC. */
#if STD_CC_GCC || STD_CC_CLANG
#  define STD_PRV_EXT __extension__   /* silences -Wpedantic before C23 */
#else
#  define STD_PRV_EXT
#endif

#if defined(FLT16_MAX)
STD_PRV_EXT typedef _Float16 f16;
#  define STD_HAS_F16 1
#else
#  define STD_HAS_F16 0
#endif

#if defined(FLT128_MAX)
STD_PRV_EXT typedef _Float128 f128;
#  define STD_HAS_F128 1
#else
#  define STD_HAS_F128 0
#endif

/* ========================================================================== *
 * 10. sleep_ms(u32): best available backend, picked at compile time
 * ========================================================================== */

#if STD_HAS_THREADS

static inline void sleep_ms(u32 ms)
{
    struct timespec d;
    d.tv_sec  = (time_t)(ms / 1000u);
    d.tv_nsec = (long)(ms % 1000u) * 1000000L;
    (void)thrd_sleep(&d, NULL);
}

#elif defined(_WIN32)

#  if !defined(WIN32_LEAN_AND_MEAN)
#    define WIN32_LEAN_AND_MEAN
#  endif
#  if !defined(NOMINMAX)
#    define NOMINMAX
#  endif
#  include <windows.h>

static inline void sleep_ms(u32 ms)
{
    Sleep((DWORD)ms);
}

#elif (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 199309L) || defined(__APPLE__)

static inline void sleep_ms(u32 ms)
{
    struct timespec d;
    d.tv_sec  = (time_t)(ms / 1000u);
    d.tv_nsec = (long)(ms % 1000u) * 1000000L;
    (void)nanosleep(&d, NULL);
}

#else
STD_WARN("std.h: no sleep backend found (no <threads.h>, not Windows, nanosleep not exposed); sleep_ms() is not defined. For strict -std=cNN on POSIX add -D_POSIX_C_SOURCE=199309L.")
#endif

#endif /* STD_H_INCLUDED */
