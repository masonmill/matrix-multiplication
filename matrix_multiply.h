#pragma once

#include <cstddef>

// Both functions compute result = left * right (A x B in the README) for square matrices.
//
// Each matrix is one flat array of matrix_size * matrix_size floats, stored row-major:
// row i, column j is at index i * matrix_size + j.
//
// result may hold old values when the function is called, and must be completely overwritten.
// The three arrays never overlap. Neither function may allocate memory.

// i = row of left, j = column of right, k = position along that row and column.
void multiply_ijk(const float* left, const float* right, float* result, size_t matrix_size);
void multiply_ikj(const float* left, const float* right, float* result, size_t matrix_size);
