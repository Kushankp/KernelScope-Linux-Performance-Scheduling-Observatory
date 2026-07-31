#pragma once

#include "kernelscope/core/MetricSnapshot.h"
#include "kernelscope/core/Result.h"

namespace kernelscope::collector {

class IMetricsCollector {
 public:
  virtual ~IMetricsCollector() = default;

  [[nodiscard]] virtual core::Result<core::MetricSnapshot> collect() const = 0;
};

}  // namespace kernelscope::collector
