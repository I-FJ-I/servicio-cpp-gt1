#pragma once

#include <httplib.h>

#include <string_view>

namespace bench::api {

void set_error_response(httplib::Response& response, int status,
                        std::string_view code, std::string_view message);

}  // namespace bench::api
