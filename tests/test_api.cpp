#include <gtest/gtest.h>
#include <httplib.h>

#include <thread>

#include "api/server.hpp"

namespace {

void expect_error(const httplib::Result& response, int status,
                  const std::string& code, const std::string& message) {
  ASSERT_TRUE(response) << "Sin respuesta del servidor";
  EXPECT_EQ(response->status, status);
  EXPECT_EQ(response->get_header_value("Content-Type"), "application/json");
  EXPECT_EQ(response->body, "{\"error\":{\"code\":\"" + code +
                                "\",\"message\":\"" + message + "\"}}");
}

// Arranca el servidor real con todas las rutas en un puerto libre de
// 127.0.0.1 y lo para al terminar cada test.
class ApiTest : public ::testing::Test {
 protected:
  void SetUp() override {
    bench::api::register_routes(server_);
    port_ = server_.bind_to_any_port("127.0.0.1");
    ASSERT_GT(port_, 0) << "No se pudo reservar un puerto para el servidor";
    thread_ = std::thread([this]() { server_.listen_after_bind(); });
    server_.wait_until_ready();
  }

  void TearDown() override {
    server_.stop();
    if (thread_.joinable()) thread_.join();
  }

  httplib::Client client() const { return httplib::Client("127.0.0.1", port_); }

 private:
  httplib::Server server_;
  std::thread thread_;
  int port_ = -1;
};

}  // namespace

TEST_F(ApiTest, HealthReturnsUp) {
  auto res = client().Get("/health");

  ASSERT_TRUE(res) << "Sin respuesta del servidor";
  EXPECT_EQ(res->status, 200);
  EXPECT_EQ(res->get_header_value("Content-Type"), "application/json");
  EXPECT_EQ(res->body, R"({"status":"UP"})");
}

TEST_F(ApiTest, UnknownRouteReturnsJson404) {
  auto res = client().Get("/no-existe");

  expect_error(res, 404, "NOT_FOUND", "route not found");
}

TEST_F(ApiTest, AlgorithmsReturnsImplementedAlgorithms) {
  auto res = client().Get("/api/v1/algorithms");

  ASSERT_TRUE(res) << "Sin respuesta del servidor";
  EXPECT_EQ(res->status, 200);
  EXPECT_EQ(res->get_header_value("Content-Type"), "application/json");
  EXPECT_EQ(res->body, R"({"algorithms":["mergesort","quicksort","matmul"]})");
}

TEST_F(ApiTest, BenchmarkReturnsMedianForMergesort) {
  auto res = client().Post("/api/v1/benchmark",
                           R"({"algorithm":"mergesort","size":1000})",
                           "application/json");

  ASSERT_TRUE(res) << "Sin respuesta del servidor";
  EXPECT_EQ(res->status, 200);
  EXPECT_EQ(res->get_header_value("Content-Type"), "application/json");
  EXPECT_NE(res->body.find(R"("language":"cpp")"), std::string::npos);
  EXPECT_NE(res->body.find(R"("algorithm":"mergesort")"), std::string::npos);
  EXPECT_NE(res->body.find(R"("size":1000)"), std::string::npos);
  EXPECT_NE(res->body.find(R"("timeMs":)"), std::string::npos);
  EXPECT_NE(res->body.find(R"("runs":5)"), std::string::npos);
}

TEST_F(ApiTest, BenchmarkReturnsMedianForQuicksort) {
  auto res = client().Post("/api/v1/benchmark",
                           R"({"algorithm":"quicksort","size":1000})",
                           "application/json");

  ASSERT_TRUE(res) << "Sin respuesta del servidor";
  EXPECT_EQ(res->status, 200);
  EXPECT_EQ(res->get_header_value("Content-Type"), "application/json");
  EXPECT_NE(res->body.find(R"("language":"cpp")"), std::string::npos);
  EXPECT_NE(res->body.find(R"("algorithm":"quicksort")"), std::string::npos);
  EXPECT_NE(res->body.find(R"("size":1000)"), std::string::npos);
  EXPECT_NE(res->body.find(R"("timeMs":)"), std::string::npos);
  EXPECT_NE(res->body.find(R"("runs":5)"), std::string::npos);
}

TEST_F(ApiTest, BenchmarkReturnsMedianForMatmul) {
  auto res =
      client().Post("/api/v1/benchmark", R"({"algorithm":"matmul","size":100})",
                    "application/json");

  ASSERT_TRUE(res) << "Sin respuesta del servidor";
  EXPECT_EQ(res->status, 200);
  EXPECT_EQ(res->get_header_value("Content-Type"), "application/json");
  EXPECT_NE(res->body.find(R"("language":"cpp")"), std::string::npos);
  EXPECT_NE(res->body.find(R"("algorithm":"matmul")"), std::string::npos);
  EXPECT_NE(res->body.find(R"("size":100)"), std::string::npos);
  EXPECT_NE(res->body.find(R"("timeMs":)"), std::string::npos);
  EXPECT_NE(res->body.find(R"("runs":5)"), std::string::npos);
}

TEST_F(ApiTest, BenchmarkRejectsInvalidJson) {
  auto res = client().Post("/api/v1/benchmark", R"({"algorithm":)",
                           "application/json");

  expect_error(res, 400, "INVALID_JSON",
               "request body must be a valid JSON object");
}

TEST_F(ApiTest, BenchmarkRejectsUnknownAlgorithm) {
  auto res =
      client().Post("/api/v1/benchmark", R"({"algorithm":"bogus","size":10})",
                    "application/json");

  expect_error(res, 400, "INVALID_ALGORITHM",
               "algorithm must be one of: mergesort, quicksort, insertionsort, "
               "selectionsort, fibonacci, matmul");
}

TEST_F(ApiTest, BenchmarkRejectsOutOfRangeSize) {
  auto res = client().Post("/api/v1/benchmark",
                           R"({"algorithm":"mergesort","size":0})",
                           "application/json");

  expect_error(res, 400, "INVALID_SIZE",
               "size must be an integer between 1 and 1000000");
}

TEST_F(ApiTest, BenchmarkRejectsNonIntegerSize) {
  auto res = client().Post("/api/v1/benchmark",
                           R"({"algorithm":"mergesort","size":1.5})",
                           "application/json");

  expect_error(res, 400, "INVALID_SIZE",
               "size must be an integer between 1 and 1000000");
}

TEST_F(ApiTest, BenchmarkRejectsOutOfRangeSizeForQuicksort) {
  auto res = client().Post("/api/v1/benchmark",
                           R"({"algorithm":"quicksort","size":1000001})",
                           "application/json");

  expect_error(res, 400, "INVALID_SIZE",
               "size must be an integer between 1 and 1000000");
}

TEST_F(ApiTest, BenchmarkReportsRecognizedUnimplementedAlgorithm) {
  auto res = client().Post("/api/v1/benchmark",
                           R"({"algorithm":"insertionsort","size":10})",
                           "application/json");

  expect_error(res, 501, "ALGORITHM_NOT_IMPLEMENTED",
               "algorithm is not implemented in this service");
}

TEST_F(ApiTest, BenchmarkUsesPerAlgorithmSizeLimit) {
  auto res =
      client().Post("/api/v1/benchmark", R"({"algorithm":"matmul","size":501})",
                    "application/json");

  expect_error(res, 400, "INVALID_SIZE",
               "size must be an integer between 1 and 500");
}
