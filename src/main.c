#include <std.h>

#define SAMPLE_COUNT 150
#define COLS 10

void print_histogram(usize *restrict buckets, const usize b_len, usize max) {
  usize total = 0;
  printf("\n     ");
  for (usize i = 0; i < b_len; i++) {
    total += buckets[i];
    printf(" %2zu   ", buckets[i]);
  }
  printf("= %03zu\n   ┏", total);
  for (usize i = 0; i < b_len; i++) {
    printf("━━━━━━");
  }
  printf("━┓\n");
  for (usize i = max; i > 0; i--) {
    printf("%02zu ┃ ", i);
    for (usize j = 0; j < b_len; j++) {
      if (buckets[j] == max) {
        buckets[j]--;
        printf("█████ ");
      } else
        printf("      ");
    }
    max--;
    printf("┃\n");
    if (i == 1) {
      printf("00 ┗━");
      for (usize i = 0; i < COLS; i++)
        printf("━━━━━━");
      printf("┛");
    }
  }
  printf("\n");
}

int main(void) {
  srand(time(NULL));
  f32 data[SAMPLE_COUNT];
  for (usize i = 0; i < SAMPLE_COUNT; i++) {
    data[i] = (rand() * 1.0) / (RAND_MAX * 1.0);
    // printf("[%.2f] ", (double)data[i]);
  }
  // printf("\n");

  usize max = 0;
  usize b_len = COLS;
  usize buckets[COLS] = {0};
  for (usize i = 0; i < SAMPLE_COUNT; i++) {
    usize bucket_idx = data[i] * 10;
    if (bucket_idx >= COLS)
      bucket_idx = COLS - 1;
    buckets[bucket_idx]++;
    max = max >= buckets[bucket_idx] ? max : buckets[bucket_idx];
  }
  usize min = SIZE_MAX;
  for (usize i = 0; i < COLS; i++) {
    if (buckets[i] < min)
      min = buckets[i];
  }
  print_histogram(buckets, b_len, max);
  return 0;
}
