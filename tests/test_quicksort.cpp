#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <random>
#include <vector>

#include "algorithms/quicksort.hpp"

using bench::algorithms::quick_sort;

namespace {

// Comprueba que quick_sort ordena `input` y conserva exactamente sus elementos
// (mismo resultado que std::sort sobre una copia).
void expect_sorted_permutation(std::vector<int> input) {
  std::vector<int> expected = input;
  std::sort(expected.begin(), expected.end());

  quick_sort(input);

  EXPECT_TRUE(std::is_sorted(input.begin(), input.end()));
  EXPECT_EQ(input, expected);
}

std::vector<int> random_vector(std::size_t size, unsigned seed) {
  std::mt19937 generator(seed);
  std::uniform_int_distribution<int> distribution(-1'000'000, 1'000'000);
  std::vector<int> values(size);
  for (int& value : values) value = distribution(generator);
  return values;
}

std::vector<int> sorted_vector(std::size_t size) {
  std::vector<int> values(size);
  for (std::size_t i = 0; i < size; ++i) values[i] = static_cast<int>(i);
  return values;
}

}  // namespace

TEST(QuickSort, EmptyVectorStaysEmpty) {
  std::vector<int> data;
  quick_sort(data);
  EXPECT_TRUE(data.empty());
}

TEST(QuickSort, SingleElementIsUnchanged) {
  std::vector<int> data{42};
  quick_sort(data);
  EXPECT_EQ(data, std::vector<int>{42});
}

TEST(QuickSort, AlreadySortedInputIsUnchanged) {
  expect_sorted_permutation({1, 2, 3, 4, 5, 6, 7, 8});
}

TEST(QuickSort, LargeSortedInputDoesNotDegrade) {
  expect_sorted_permutation(sorted_vector(100'000));
}

TEST(QuickSort, ReverseSortedInputIsSorted) {
  expect_sorted_permutation({9, 8, 7, 6, 5, 4, 3, 2, 1, 0});
}

TEST(QuickSort, KeepsAllDuplicates) {
  expect_sorted_permutation({5, 1, 5, 3, 1, 5, 3, 3, 1});
}

TEST(QuickSort, HandlesAllEqualElements) {
  expect_sorted_permutation(std::vector<int>(10'000, 7));
}

TEST(QuickSort, HandlesNegativeNumbers) {
  expect_sorted_permutation({3, -1, 0, -7, 12, -1, 5});
}

TEST(QuickSort, SortsOddAndEvenSizes) {
  expect_sorted_permutation(random_vector(7, 1));
  expect_sorted_permutation(random_vector(8, 2));
}

TEST(QuickSort, SortsLargeRandomInput) {
  expect_sorted_permutation(random_vector(100'000, 12345));
}
