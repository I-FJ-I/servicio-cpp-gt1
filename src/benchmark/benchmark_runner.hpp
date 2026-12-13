#pragma once

#include <vector>

namespace bench::benchmark {

inline constexpr int kBenchmarkRunCount = 5;

using SortFunction = void (*)(std::vector<int>&);

double benchmark_integer_sort(int size, SortFunction sort_function);

}  // namespace bench::benchmark
