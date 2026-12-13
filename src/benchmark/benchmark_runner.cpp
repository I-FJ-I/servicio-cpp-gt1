#include "benchmark/benchmark_runner.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <random>
#include <vector>

namespace bench::benchmark {
namespace {

std::vector<int> make_input(int size) {
  std::mt19937 generator(42);
  std::uniform_int_distribution<int> distribution(-1'000'000, 1'000'000);

  std::vector<int> input(static_cast<std::size_t>(size));
  for (int& value : input) value = distribution(generator);
  return input;
}

double measure_median(const std::vector<int>& input,
                      SortFunction sort_function) {
  std::array<double, kBenchmarkRunCount> durations{};
  for (double& duration : durations) {
    std::vector<int> data = input;
    const auto start = std::chrono::steady_clock::now();
    sort_function(data);
    const auto end = std::chrono::steady_clock::now();
    duration = std::chrono::duration<double, std::milli>(end - start).count();
  }

  std::sort(durations.begin(), durations.end());
  return durations[durations.size() / 2];
}

}  // namespace

double benchmark_integer_sort(int size, SortFunction sort_function) {
  const std::vector<int> input = make_input(size);
  return measure_median(input, sort_function);
}

}  // namespace bench::benchmark
