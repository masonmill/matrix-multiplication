#include "matrix_multiply.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>

using MultiplyFunction = void (*)(const float*, const float*, float*, size_t);

static const size_t matrix_size = 512;
static const int run_count = 7;
static const double budget_milliseconds = 60.0;

// The compiler defines __FAST_MATH__ when -ffast-math is on. Only then may the results differ.
#ifdef __FAST_MATH__
static const bool results_must_be_identical = false;
#else
static const bool results_must_be_identical = true;
#endif

static double median_time(MultiplyFunction multiply_function, const std::vector<float>& left,
                          const std::vector<float>& right, std::vector<float>& result) {
    std::vector<double> run_times;
    for (int run_index = 0; run_index < run_count; run_index++) {
        auto start_time = std::chrono::steady_clock::now();
        multiply_function(left.data(), right.data(), result.data(), matrix_size);
        std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start_time;
        run_times.push_back(elapsed.count());
    }
    std::sort(run_times.begin(), run_times.end());
    return run_times[run_times.size() / 2];
}

int main() {
    std::printf("%zux%zu floats, %.0f ms budget for i-k-j, median of %d runs%s\n\n", matrix_size, matrix_size,
                budget_milliseconds, run_count, results_must_be_identical ? "" : ", with -ffast-math");

    std::mt19937 random_generator(12345);
    std::uniform_real_distribution<float> random_element(-1.0f, 1.0f);
    std::vector<float> left(matrix_size * matrix_size);
    std::vector<float> right(matrix_size * matrix_size);
    for (float& element : left) {
        element = random_element(random_generator);
    }
    for (float& element : right) {
        element = random_element(random_generator);
    }

    std::vector<float> ijk_result(matrix_size * matrix_size, 0.0f);
    std::vector<float> ikj_result(matrix_size * matrix_size, 0.0f);
    double ijk_time = median_time(multiply_ijk, left, right, ijk_result);
    double ikj_time = median_time(multiply_ikj, left, right, ikj_result);

    if (ijk_result[0] == 0.0f || ikj_result[0] == 0.0f) {
        std::printf("The result is still zero. Get `make test` passing first.\n");
        return 1;
    }

    float largest_difference = 0.0f;
    size_t different_element_count = 0;
    for (size_t element_index = 0; element_index < ijk_result.size(); element_index++) {
        float difference = std::fabs(ijk_result[element_index] - ikj_result[element_index]);
        largest_difference = std::max(largest_difference, difference);
        if (difference != 0.0f) {
            different_element_count++;
        }
    }

    bool fast_enough = ikj_time < budget_milliseconds;
    std::printf("i-j-k  %8.2f ms\n", ijk_time);
    std::printf("i-k-j  %8.2f ms  (%.1fx as fast)   %s\n\n", ikj_time, ijk_time / ikj_time,
                fast_enough ? "PASS" : "FAIL");
    std::printf("elements that differ  %zu of %zu", different_element_count, ijk_result.size());
    if (results_must_be_identical) {
        std::printf("   %s", different_element_count == 0 ? "PASS" : "FAIL");
    }
    std::printf("\nlargest difference    %g\n", largest_difference);

    bool results_accepted = different_element_count == 0 || !results_must_be_identical;
    return results_accepted && fast_enough ? 0 : 1;
}
