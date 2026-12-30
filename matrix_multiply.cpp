#include "matrix_multiply.h"

#include <cstring>

/*
 * Cache lines of B per result element (i-j-k order)
 *
 * For result[i][j], each element in column j of matrix B is read
 *
 * Flat array, so each element is 512 floats apart in memory
 * Each float is 4 bytes, so 512 * 4 B = 2048 bytes between reads
 *
 * x86: 64-byte cache lines
 * Apple M2: 128-byte cache lines
 *
 * No two reads could ever land on the same cache line
 * Therefore, 512 cache reads per result element
 */

/*
 * Due to potential aliasing between our result and two matrices,
 * the compiler will not reorder sums written to result directly
 *
 * Using an intermediate sum rules out aliasing and allows the
 * compiler to safely reorder with -ffast-math
 */

void multiply_ijk(const float* left, const float* right, float* result,
                  size_t matrix_size) {
  for (size_t i = 0; i < matrix_size; i++) {
    for (size_t j = 0; j < matrix_size; j++) {
      float intermediate_sum = 0.0f;
      for (size_t k = 0; k < matrix_size; k++) {
        intermediate_sum +=
            left[(i * matrix_size) + k] * right[j + (k * matrix_size)];
      }
      result[(i * matrix_size) + j] = intermediate_sum;
    }
  }
}

/*
 * Cache speedup (i-k-j order)
 *
 * Instead of traversing down a column as in naive i-j-k order,
 * summing in i-k-j order allows us to make better use of caching
 *
 * For each pass of the inner loop, read 512 floats across one row
 * in matrix B
 *
 * Since we are reading in row order, all floats will be next to each
 * other in memory
 *
 * 512 * 4 B = 2048 B read per pass with 0 bytes between reads
 *
 * x86: 2048 B / 64 B lines = 32 cache lines per pass
 * Apple M2: 2048 B / 128 B lines = 16 cache lines per pass
 */

void multiply_ikj(const float* left, const float* right, float* result,
                  size_t matrix_size) {
  std::memset(result, 0, sizeof(float) * matrix_size * matrix_size);

  for (size_t i = 0; i < matrix_size; i++) {
    for (size_t k = 0; k < matrix_size; k++) {
      const float left_element = left[(i * matrix_size) + k];
      for (size_t j = 0; j < matrix_size; j++) {
        result[(i * matrix_size) + j] +=
            left_element * right[j + (k * matrix_size)];
      }
    }
  }
}
