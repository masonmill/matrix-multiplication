CXX = clang++
COMMON_FLAGS = -std=c++17 -Wall -Wextra -Wno-unused-parameter -g
TEST_FLAGS = $(COMMON_FLAGS) -O1 -fsanitize=address,undefined -fno-sanitize-recover=undefined
BENCHMARK_FLAGS = $(COMMON_FLAGS) -O2

.PHONY: all test benchmark fast_math assembly clean

all: test benchmark

# Correctness tests. Out-of-bounds access and undefined behavior stop the run with an error.
test: test_matrix_multiply
	./test_matrix_multiply

# Timing at -O2 against the 60 ms budget. The two results must be identical.
benchmark: benchmark_matrix_multiply
	./benchmark_matrix_multiply

# The same benchmark with -ffast-math added. The two results may differ.
fast_math: benchmark_fast_math
	./benchmark_fast_math

# Writes your functions' assembly to matrix_multiply.s and matrix_multiply_fast_math.s
assembly:
	$(CXX) $(BENCHMARK_FLAGS) -g0 -S matrix_multiply.cpp -o matrix_multiply.s
	$(CXX) $(BENCHMARK_FLAGS) -ffast-math -g0 -S matrix_multiply.cpp -o matrix_multiply_fast_math.s

test_matrix_multiply: test_matrix_multiply.cpp matrix_multiply.cpp matrix_multiply.h
	$(CXX) $(TEST_FLAGS) test_matrix_multiply.cpp matrix_multiply.cpp -o test_matrix_multiply

benchmark_matrix_multiply: benchmark_matrix_multiply.cpp matrix_multiply.cpp matrix_multiply.h
	$(CXX) $(BENCHMARK_FLAGS) benchmark_matrix_multiply.cpp matrix_multiply.cpp -o benchmark_matrix_multiply

benchmark_fast_math: benchmark_matrix_multiply.cpp matrix_multiply.cpp matrix_multiply.h
	$(CXX) $(BENCHMARK_FLAGS) -ffast-math benchmark_matrix_multiply.cpp matrix_multiply.cpp -o benchmark_fast_math

clean:
	rm -rf test_matrix_multiply benchmark_matrix_multiply benchmark_fast_math *.s *.dSYM
