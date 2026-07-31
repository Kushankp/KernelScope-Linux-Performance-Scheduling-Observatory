#pragma once

#include "kernelscope/collector/IMetricsCollector.h"

#include <filesystem>

namespace kernelscope::collector {

class ProcfsMetricsCollector final : public IMetricsCollector {
 public:
  explicit ProcfsMetricsCollector(std::filesystem::path proc_root = "/proc");

  [[nodiscard]] core::Result<core::MetricSnapshot> collect() const override;

 private:
  std::filesystem::path proc_root_;
};

}  // namespace kernelscope::collector
