#pragma once

#include <httplib.h>

namespace bench::api {

void register_benchmark_route(httplib::Server& server);

}  // namespace bench::api
