#pragma once

#include "kernelscope/core/MetricSnapshot.h"

#include <cstdint>
#include <string>

namespace kernelscope::profiling {

struct ProfileSummary final {
  std::string workload;
  double memory_percent = 0.0;
  double load_1m = 0.0;
  std::uint64_t context_switches = 0;
};

class Profiler final {
 public:
  [[nodiscard]] ProfileSummary summarize(const std::string& workload,
                                         const core::MetricSnapshot& snapshot) const;
};

}  // namespace kernelscope::profiling
