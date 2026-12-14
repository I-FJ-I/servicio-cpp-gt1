#include "api/benchmark_endpoint.hpp"

#include <charconv>
#include <exception>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

#include "api/error_response.hpp"
#include "api/json_parser.hpp"
#include "benchmark/algorithm_registry.hpp"
#include "benchmark/benchmark_runner.hpp"

namespace bench::api {
namespace {

bool parse_size(const JsonField& field, int max_size, int& size) {
  if (field.type != JsonField::Type::integer) return false;

  const auto conversion = std::from_chars(
      field.value.data(), field.value.data() + field.value.size(), size);
  return conversion.ec == std::errc{} &&
         conversion.ptr == field.value.data() + field.value.size() &&
         size >= 1 && size <= max_size;
  ;
}

void handle_benchmark(const httplib::Request& request,
                      httplib::Response& response) {
  try {
    BenchmarkJson body;
    if (!parse_benchmark_json(request.body, body)) {
      set_error_response(response, 400, "INVALID_JSON",
                         "request body must be a valid JSON object");
      return;
    }

    const benchmark::Algorithm* algorithm =
        body.algorithm.type == JsonField::Type::string
            ? benchmark::find_algorithm(body.algorithm.value)
            : nullptr;
    if (algorithm == nullptr) {
      set_error_response(response, 400, "INVALID_ALGORITHM",
                         "algorithm must be one of: " +
                             benchmark::supported_algorithm_names());
      return;
    }

    int size = 0;
    if (!parse_size(body.size, algorithm->max_size, size)) {
      set_error_response(response, 400, "INVALID_SIZE",
                         "size must be an integer between 1 and " +
                             std::to_string(algorithm->max_size));
      return;
    }

    if (algorithm->run == nullptr) {
      set_error_response(response, 501, "ALGORITHM_NOT_IMPLEMENTED",
                         "algorithm is not implemented in this service");
      return;
    }

    const nlohmann::json result = {
        {"language", "cpp"},
        {"algorithm", std::string(algorithm->name)},
        {"size", size},
        {"timeMs", algorithm->run(size)},
        {"runs", benchmark::kBenchmarkRunCount},
    };
    response.set_content(result.dump(), "application/json");
  } catch (const std::exception& error) {
    std::cerr << "Benchmark failed: " << error.what() << '\n';
    set_error_response(response, 500, "INTERNAL_SERVER_ERROR",
                       "internal server error");
  } catch (...) {
    std::cerr << "Benchmark failed with an unknown exception\n";
    set_error_response(response, 500, "INTERNAL_SERVER_ERROR",
                       "internal server error");
  }
}

}  // namespace

void register_benchmark_route(httplib::Server& server) {
  server.Post("/api/v1/benchmark", handle_benchmark);
}

}  // namespace bench::api
