#include "api/error_response.hpp"

#include <string>

namespace bench::api {

void set_error_response(httplib::Response& response, int status,
                        std::string_view code, std::string_view message) {
  response.status = status;
  response.set_content("{\"error\":{\"code\":\"" + std::string(code) +
                           "\",\"message\":\"" + std::string(message) + "\"}}",
                       "application/json");
}

}  // namespace bench::api
