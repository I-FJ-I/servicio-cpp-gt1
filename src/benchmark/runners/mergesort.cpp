#include "benchmark/runners/mergesort.hpp"

#include "algorithms/mergesort.hpp"
#include "benchmark/benchmark_runner.hpp"

namespace bench::benchmark {

double benchmark_mergesort(int size) {
  return benchmark_integer_sort(size, bench::algorithms::merge_sort);
}

}  // namespace bench::benchmark
