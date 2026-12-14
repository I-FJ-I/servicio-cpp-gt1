#pragma once

#include <functional>
#include <vector>

namespace bench::benchmark {

inline constexpr int kBenchmarkRunCount = 5;

using SortFunction = void (*)(std::vector<int>&);

// Ejecuta kBenchmarkRunCount veces `prepare` (sin medir) y `run` (medido) y
// devuelve la mediana de los tiempos de `run` en milisegundos.
double measure_median_ms(const std::function<void()>& prepare,
                         const std::function<void()>& run);

double benchmark_integer_sort(int size, SortFunction sort_function);

// Evita que el optimizador elimine un cálculo cuyo resultado no se usa
template <typename T>
void keep_result(const T& value) {
  static volatile T sink;
  sink = value;
}
}  // namespace bench::benchmark
