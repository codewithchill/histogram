#include <plt.h>
#include <std.h>

#include "config.h"

int main(void) {
  srand(time(NULL));

  f32 data[SAMPLE_COUNT];
  for (usize i = 0; i < SAMPLE_COUNT; i++) {
    f32 d = (rand() * 1.0) / (RAND_MAX * 1.0);
    data[i] = sqrtf(d);
    // data[i] = (d);
  }
  print_histogram(data, SAMPLE_COUNT, ROWS, COLS);
  return 0;
}
