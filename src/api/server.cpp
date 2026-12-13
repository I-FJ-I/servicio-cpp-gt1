#include "api/server.hpp"

#include <nlohmann/json.hpp>

#include "api/benchmark_endpoint.hpp"
#include "api/error_response.hpp"
#include "benchmark/algorithm_registry.hpp"

namespace bench::api {

void register_routes(httplib::Server& server) {
  server.Get("/health",
             [](const httplib::Request&, httplib::Response& response) {
               response.set_content(R"({"status":"UP"})", "application/json");
             });

  register_benchmark_route(server);

  server.Get("/api/v1/algorithms",
             [](const httplib::Request&, httplib::Response& response) {
               const nlohmann::json result = {
                   {"algorithms", benchmark::implemented_algorithm_names()}};
               response.set_content(result.dump(), "application/json");
             });

  server.set_error_handler([](const httplib::Request&, httplib::Response& res) {
    if (res.status == 404) {
      set_error_response(res, 404, "NOT_FOUND", "route not found");
    }
  });
}

}  // namespace bench::api
