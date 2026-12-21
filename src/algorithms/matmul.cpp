#include "algorithms/matmul.hpp"

#include <cstddef>

namespace bench::algorithms {

std::vector<double> multiply_matrices(const std::vector<double>& a,
                                      const std::vector<double>& b, int n) {
  const std::size_t size = static_cast<std::size_t>(n);
  std::vector<double> result(size * size, 0.0);

  // Orden i-k-j: el bucle interno recorre filas de B y de C de forma contigua,
  // lo que aprovecha mejor la caché que el orden i-j-k.
  for (std::size_t i = 0; i < size; ++i) {
    for (std::size_t k = 0; k < size; ++k) {
      const double a_ik = a[i * size + k];
      for (std::size_t j = 0; j < size; ++j) {
        result[i * size + j] += a_ik * b[k * size + j];
      }
    }
  }
  return result;
}

}  // namespace bench::algorithms
