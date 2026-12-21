#include <gtest/gtest.h>

#include <vector>

#include "algorithms/matmul.hpp"

using bench::algorithms::multiply_matrices;

namespace {

std::vector<double> identity(int n) {
  std::vector<double> matrix(static_cast<std::size_t>(n * n), 0.0);
  for (int i = 0; i < n; ++i) matrix[static_cast<std::size_t>(i * n + i)] = 1.0;
  return matrix;
}

}  // namespace

TEST(MatMul, MultipliesOneByOne) {
  EXPECT_EQ(multiply_matrices({3.0}, {-4.0}, 1), std::vector<double>{-12.0});
}

TEST(MatMul, MultipliesTwoByTwoByHand) {
  // [1 2]   [5 6]   [1*5 + 2*7  1*6 + 2*8]   [19 22]
  // [3 4] · [7 8] = [3*5 + 4*7  3*6 + 4*8] = [43 50]
  const std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  const std::vector<double> b{5.0, 6.0, 7.0, 8.0};

  EXPECT_EQ(multiply_matrices(a, b, 2),
            (std::vector<double>{19.0, 22.0, 43.0, 50.0}));
}

TEST(MatMul, IsNotCommutative) {
  const std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  const std::vector<double> b{5.0, 6.0, 7.0, 8.0};

  EXPECT_EQ(multiply_matrices(b, a, 2),
            (std::vector<double>{23.0, 34.0, 31.0, 46.0}));
}

TEST(MatMul, MultiplyingByIdentityKeepsMatrix) {
  const std::vector<double> a{2.0, -1.0, 0.0, 4.0, 3.0, 5.0, -2.0, 7.0, 1.0};

  EXPECT_EQ(multiply_matrices(a, identity(3), 3), a);
  EXPECT_EQ(multiply_matrices(identity(3), a, 3), a);
}

TEST(MatMul, MultiplyingByZeroMatrixGivesZero) {
  const std::vector<double> a{1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  const std::vector<double> zero(9, 0.0);

  EXPECT_EQ(multiply_matrices(a, zero, 3), zero);
  EXPECT_EQ(multiply_matrices(zero, a, 3), zero);
}

TEST(MatMul, MultipliesNonSymmetricThreeByThree) {
  const std::vector<double> a{1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  const std::vector<double> b{9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0};

  EXPECT_EQ(multiply_matrices(a, b, 3),
            (std::vector<double>{30.0, 24.0, 18.0, 84.0, 69.0, 54.0, 138.0,
                                 114.0, 90.0}));
}
