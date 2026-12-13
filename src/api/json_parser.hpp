#pragma once

#include <string>
#include <string_view>

namespace bench::api {

struct JsonField {
  enum class Type { string, integer, other };

  Type type = Type::other;
  std::string value;
};

struct BenchmarkJson {
  JsonField algorithm;
  JsonField size;
};

// Analiza un objeto JSON y extrae los campos de una petición de benchmark.
bool parse_benchmark_json(std::string_view input, BenchmarkJson& result);

}  // namespace bench::api
