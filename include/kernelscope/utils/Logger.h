#pragma once

#include <memory>

namespace spdlog {
class logger;
}

namespace kernelscope::utils {

std::shared_ptr<spdlog::logger> create_logger();
void configure_logging(bool verbose);

}  // namespace kernelscope::utils
