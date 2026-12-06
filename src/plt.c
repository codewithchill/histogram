#include <plt.h>
#include <utils.h>

void print_histogram(const f32 *restrict data, const usize data_len,
                     const usize rows, const usize cols) {
  if (!data || data_len < 1)
    return;

  f32 data_max = 0;
  f32 data_min = SIZE_MAX;

  f32 *buckets = calloc(cols, sizeof(*buckets));
  if (!buckets)
    return;

  for (usize i = 0; i < data_len; i++) {
    data_max = max(data_max, data[i]);
    data_min = min(data_min, data[i]);
    usize bucket_idx = data[i] * cols;

    /* If data[i] == 1 => data[i]*cols => will overflow */
    if (bucket_idx >= cols)
      bucket_idx = cols - 1;
    buckets[bucket_idx]++;
  }

  f32 bucket_max = 0;
  f32 bucket_min = SIZE_MAX;
  for (usize i = 0; i < cols; i++) {
    bucket_max = max(bucket_max, buckets[i]);
    bucket_min = min(bucket_min, buckets[i]);
    // printf("%0.2f ", buckets[i]);
  }
  // printf("\n");
  // clang-format off
  const char *blocks[] = {
      " ",
      "\u2581",
      "\u2582",
      "\u2583",
      "\u2584",
      "\u2585",
      "\u2586",
      "\u2587",
      "\u2588",
  };
  // clang-format on
  const usize blocks_count = (sizeof(blocks) / sizeof(blocks[0]));
  const usize blocks_levels = blocks_count - 1;
  // usize total = 0;
  // printf("\n  ");
  // for (usize i = 0; i < cols; i++) {
  //   total += buckets[i];
  //   printf("%2.0f ", buckets[i]);
  // }
  // printf("= %02zu", total);
  printf("\n┏");
  for (usize i = 0; i < cols; i++)
    printf("━━━");
  printf("━┓\n");
  for (usize i = rows; i > 0; i--) {
    // printf("%02zu ┃ ", i);
    printf("┃ ");
    usize row_offset = (i - 1) * blocks_levels;
    for (usize j = 0; j < cols; j++) {
      usize scaled_height = 0;
      if (bucket_max > 0)
        scaled_height = (buckets[j] / bucket_max) * rows * blocks_levels;
      usize block_idx = 0;
      if (scaled_height > row_offset) {
        block_idx = scaled_height - row_offset;
        if (block_idx > blocks_levels)
          block_idx = blocks_levels;
      }
      printf("%s%s ", blocks[block_idx], blocks[block_idx]);
    }
    printf("┃\n");
    if (i == 1) {
      printf("┗━");
      for (usize i = 0; i < cols; i++)
        printf("━━━");
      printf("┛");
    }
  }
  printf("\n");
  printf("\n━ Data\t\tMin: %.3f\tMax: %.3f", data_min, data_max);
  printf("\n━ Bucket\tMin: %.0f\t\tMax: %.0f", bucket_min, bucket_max);
  printf("\n━ Rows: %zu\tCols: %zu\n", rows, cols);
  free(buckets);
}
