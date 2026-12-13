#include "api/json_parser.hpp"

#include <nlohmann/json.hpp>

namespace bench::api {

bool parse_benchmark_json(std::string_view input, BenchmarkJson& result) {
  result = {};
  const auto json = nlohmann::json::parse(input, nullptr, false);
  if (json.is_discarded() || !json.is_object()) return false;

  const auto algorithm = json.find("algorithm");
  if (algorithm != json.end() && algorithm->is_string()) {
    result.algorithm.type = JsonField::Type::string;
    result.algorithm.value = algorithm->get<std::string>();
  }

  const auto size = json.find("size");
  if (size != json.end() && size->is_number_integer()) {
    result.size.type = JsonField::Type::integer;
    result.size.value = size->dump();
  }
  return true;
}

}  // namespace bench::api
