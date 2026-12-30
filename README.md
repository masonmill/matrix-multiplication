# Matrix multiplication, part 1 of 2

Compute `result = A x B` for 512x512 `float` matrices in two loop orders, and explain the speed difference. Allow about 45 minutes.

## Setup

- Use C++17, with no AI or autocomplete.
- Write your code in `matrix_multiply.cpp`, and keep the two function signatures. `left` is A and `right` is B.
- Each matrix is one flat, row-major array, so row `i`, column `j` is at `i * matrix_size + j`.

## Build (35 min)

1. **Design (5 min).** Predict which order is faster, and by how much.
2. **Write `multiply_ijk`,** the naive version.
3. **Write `multiply_ikj`,** the reordered version.
4. **Run** `make test`, then `make benchmark` and `make fast_math`. Compare the timings with your prediction.

`i` is the row of A, `j` is the column of B, and `k` is the position along that row and column.

## Requirements

- **Correctness:** both functions give the right product, and at `-O2` their results are identical
- **Old values:** `result` may already hold data when your function is called
- **Speed:** `multiply_ikj` runs in under 60 ms at `-O2` on an M2; `multiply_ijk` has no limit
- **Memory:** neither function allocates

## Follow-ups (10 min, answered aloud)

1. How many cache lines of B does `multiply_ijk` touch while computing one result element? Answer for 128-byte lines (M2) and 64-byte lines (most x86).
2. What change to the code or the build would make the two results differ?
3. What does `-ffast-math` allow the compiler to do, and why can that change the results?

## Commands

| Command | What it does |
|---|---|
| `make test` | Checks correctness, with address and undefined behavior sanitizers |
| `make benchmark` | Times both orders at `-O2` and checks that their results are identical |
| `make fast_math` | Runs the same benchmark with `-ffast-math`, where the results may differ |
| `make assembly` | Writes the assembly with and without `-ffast-math` |
| `make clean` | Removes build output |

This kit is set up for macOS on Apple Silicon and uses Apple's `clang++`. If it's missing, run `xcode-select --install`.

For steadier timings, plug in your Mac, turn off Low Power Mode and close heavy apps.

## Files

| File | Purpose |
|---|---|
| `matrix_multiply.cpp` | **Your code goes here** |
| `matrix_multiply.h` | The function declarations and the matrix layout |
| `test_matrix_multiply.cpp` | Correctness tests |
| `benchmark_matrix_multiply.cpp` | Timing against the 60 ms limit |
