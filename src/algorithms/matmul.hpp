#pragma once

#include <vector>

namespace bench::algorithms {

// Multiplica dos matrices cuadradas n x n guardadas por filas (el elemento
// (i, j) está en i * n + j) con el algoritmo clásico O(n³). Devuelve A · B.
std::vector<double> multiply_matrices(const std::vector<double>& a,
                                      const std::vector<double>& b, int n);

}  // namespace bench::algorithms
