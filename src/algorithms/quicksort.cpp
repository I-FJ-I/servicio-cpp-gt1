#include "algorithms/quicksort.hpp"

#include <cstddef>
#include <utility>

namespace bench::algorithms {
namespace {

// Devuelve la mediana de data[lo], data[mid] y data[hi]. Con entradas ya
// ordenadas o en orden inverso el pivote queda en el centro y la partición es
// equilibrada, evitando el peor caso O(n^2).
int median_of_three(const std::vector<int>& data, std::size_t lo,
                    std::size_t mid, std::size_t hi) {
  const int a = data[lo];
  const int b = data[mid];
  const int c = data[hi];
  if (a > b) {
    if (b > c) return b;
    return a > c ? c : a;
  }
  if (a > c) return a;
  return b > c ? c : b;
}

// Partición de Hoare: deja los elementos <= `pivot` a la izquierda y los >=
// `pivot` a la derecha, y devuelve el último índice de la partición izquierda.
// Reparte los elementos iguales al pivote entre ambas mitades, por lo que no
// degenera con muchos duplicados.
std::size_t partition(std::vector<int>& data, std::size_t lo, std::size_t hi,
                      int pivot) {
  std::size_t left = lo;
  std::size_t right = hi;
  while (true) {
    while (data[left] < pivot) ++left;
    while (data[right] > pivot) --right;
    if (left >= right) return right;
    std::swap(data[left], data[right]);
    ++left;
    --right;
  }
}

void sort_range(std::vector<int>& data, std::size_t lo, std::size_t hi) {
  while (lo < hi) {
    const std::size_t mid = lo + (hi - lo) / 2;
    const int pivot = median_of_three(data, lo, mid, hi);
    const std::size_t split = partition(data, lo, hi, pivot);
    // Se ordena recursivamente la partición más pequeña y la grande se deja
    // para la siguiente iteración: la profundidad de la pila es O(log n).
    if (split - lo < hi - split) {
      sort_range(data, lo, split);
      lo = split + 1;
    } else {
      sort_range(data, split + 1, hi);
      hi = split;
    }
  }
}

}  // namespace

void quick_sort(std::vector<int>& data) {
  if (data.size() < 2) return;
  sort_range(data, 0, data.size() - 1);
}

}  // namespace bench::algorithms
