#include "benchmark/runners/matmul.hpp"

#include <cstddef>
#include <random>
#include <vector>

#include "algorithms/matmul.hpp"
#include "benchmark/benchmark_runner.hpp"

namespace bench::benchmark {
namespace {

// Matriz size x size con valores pseudoaleatorios en [-1, 1].
std::vector<double> make_matrix(int size, std::mt19937& generator) {
  std::uniform_real_distribution<double> distribution(-1.0, 1.0);
  std::vector<double> matrix(static_cast<std::size_t>(size) *
                             static_cast<std::size_t>(size));
  for (double& value : matrix) value = distribution(generator);
  return matrix;
}

}  // namespace

double benchmark_matmul(int size) {
  // Las matrices se generan una sola vez, fuera de la medición.
  std::mt19937 generator(42);
  const std::vector<double> a = make_matrix(size, generator);
  const std::vector<double> b = make_matrix(size, generator);

  return measure_median_ms(
      [] {},
      [&] {
        keep_result(bench::algorithms::multiply_matrices(a, b, size)[0]);
      });
}

}  // namespace bench::benchmark
