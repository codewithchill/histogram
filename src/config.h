#ifndef CONFIG_H
#define CONFIG_H

#define SAMPLE_COUNT 89998
#define ROWS 15
#define TTY_COL 20

// #if (SAMPLE_COUNT <= 1000)
// #   define SAMPLE_CHAR_SPACE 5
// #else
// #   define SAMPLE_CHAR_SPACE (SAMPLE_COUNT / 5500)
// #endif
// #define COLS ((TTY_COL / 4) - SAMPLE_CHAR_SPACE)
#define COLS TTY_COL

#endif
