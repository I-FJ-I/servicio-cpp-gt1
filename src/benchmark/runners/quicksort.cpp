#include "benchmark/runners/quicksort.hpp"

#include "algorithms/quicksort.hpp"
#include "benchmark/benchmark_runner.hpp"

namespace bench::benchmark {

double benchmark_quicksort(int size) {
  return benchmark_integer_sort(size, bench::algorithms::quick_sort);
}

}  // namespace bench::benchmark
