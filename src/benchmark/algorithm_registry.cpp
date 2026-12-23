#include "benchmark/algorithm_registry.hpp"

#include <array>
#include <sstream>

#include "benchmark/runners/matmul.hpp"
#include "benchmark/runners/mergesort.hpp"
#include "benchmark/runners/quicksort.hpp"

namespace bench::benchmark {
namespace {

constexpr std::array kAlgorithms{
    Algorithm{"mergesort", benchmark_mergesort, 1'000'000},
    Algorithm{"quicksort", benchmark_quicksort, 1'000'000},
    Algorithm{"insertionsort", nullptr, 50'000},
    Algorithm{"selectionsort", nullptr, 50'000},
    Algorithm{"fibonacci", nullptr, 1'000'000},
    Algorithm{"matmul", benchmark_matmul, 500},
};

std::vector<std::string> collect_algorithm_names(bool only_implemented) {
  std::vector<std::string> names;
  for (const Algorithm& algorithm : kAlgorithms) {
    if (!only_implemented || algorithm.run != nullptr) {
      names.emplace_back(algorithm.name);
    }
  }
  return names;
}

}  // namespace

const Algorithm* find_algorithm(std::string_view name) {
  for (const Algorithm& algorithm : kAlgorithms) {
    if (algorithm.name == name) return &algorithm;
  }
  return nullptr;
}

std::vector<std::string> implemented_algorithm_names() {
  return collect_algorithm_names(true);
}

std::string supported_algorithm_names() {
  const std::vector<std::string> algorithm_names =
      collect_algorithm_names(false);
  std::ostringstream formatted_names;
  for (std::size_t i = 0; i < algorithm_names.size(); ++i) {
    if (i > 0) formatted_names << ", ";
    formatted_names << algorithm_names[i];
  }
  return formatted_names.str();
}

}  // namespace bench::benchmark
