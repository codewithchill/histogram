#include <std.h>

#define SAMPLE_COUNT 16

int main(void) {
  f32 data[SAMPLE_COUNT];
  for (usize i = 0; i < SAMPLE_COUNT; i++) {
    data[i] = (rand() * 1.0) / RAND_MAX;
    printf("[%.2f] ", (double)data[i]);
  }
    printf("\n");
  return 0;
}
