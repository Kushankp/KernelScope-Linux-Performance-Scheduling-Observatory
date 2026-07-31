#include "kernelscope/utils/Logger.h"

#include <spdlog/sinks/stderr_color_sinks.h>
#include <spdlog/spdlog.h>

namespace kernelscope::utils {

std::shared_ptr<spdlog::logger> create_logger() {
  auto logger = spdlog::stderr_color_mt("kernelscope");
  logger->set_pattern("%Y-%m-%dT%H:%M:%S.%e%z [%^%l%$] %v");
  return logger;
}

void configure_logging(bool verbose) {
  if (verbose) {
    spdlog::set_level(spdlog::level::debug);
  } else {
    spdlog::set_level(spdlog::level::info);
  }
}

}  // namespace kernelscope::utils
