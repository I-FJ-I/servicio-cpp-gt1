#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace bench::benchmark {

using BenchmarkRunner = double (*)(int size);

struct Algorithm {
  std::string_view name;
  // Nulo indica que el nombre se reconoce, pero aún no tiene implementación.
  BenchmarkRunner run;
  // Mayor `size` aceptado: acota el tiempo de las ejecuciones.
  int max_size;
};

const Algorithm* find_algorithm(std::string_view name);
std::string supported_algorithm_names();
std::vector<std::string> implemented_algorithm_names();

}  // namespace bench::benchmark
