#ifndef CONFIG_H
#define CONFIG_H

#include <std.h>

const usize SAMPLE_COUNT = 89998;
const usize ROWS = 15;
const usize TTY_COL = 20;

// #if (SAMPLE_COUNT <= 1000)
// #   define SAMPLE_CHAR_SPACE 5
// #else
// #   define SAMPLE_CHAR_SPACE (SAMPLE_COUNT / 5500)
// #endif
// #define COLS ((TTY_COL / 4) - SAMPLE_CHAR_SPACE)
const usize COLS = TTY_COL;

#endif
