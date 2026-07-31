#pragma once

#include "kernelscope/analysis/SystemAnalyzer.h"
#include "kernelscope/core/MetricSnapshot.h"

#include <cstdint>

namespace kernelscope::scheduler {

struct SchedulerSignals final {
  double runnable_ratio = 0.0;
  std::uint64_t context_switch_delta = 0;
  bool saturated = false;
};

class SchedulerAnalyzer final {
 public:
  explicit SchedulerAnalyzer(double runnable_ratio_threshold = 0.25);

  [[nodiscard]] SchedulerSignals analyze(const core::MetricSnapshot& snapshot,
                                         const analysis::SnapshotDelta& delta) const noexcept;

 private:
  double runnable_ratio_threshold_;
};

}  // namespace kernelscope::scheduler
