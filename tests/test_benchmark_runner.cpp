#include <gtest/gtest.h>

#include "benchmark/benchmark_runner.hpp"

TEST(BenchmarkRunner, RunsPrepareAndRunOncePerMeasurement) {
  int prepared = 0;
  int ran = 0;

  const double median =
      bench::benchmark::measure_median_ms([&] { ++prepared; }, [&] { ++ran; });

  EXPECT_EQ(prepared, bench::benchmark::kBenchmarkRunCount);
  EXPECT_EQ(ran, bench::benchmark::kBenchmarkRunCount);
  EXPECT_GE(median, 0.0);
}