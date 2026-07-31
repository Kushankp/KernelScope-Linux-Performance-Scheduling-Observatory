#include "kernelscope/scheduler/SchedulerAnalyzer.h"

namespace kernelscope::scheduler {

SchedulerAnalyzer::SchedulerAnalyzer(double runnable_ratio_threshold)
    : runnable_ratio_threshold_(runnable_ratio_threshold) {}

SchedulerSignals SchedulerAnalyzer::analyze(const core::MetricSnapshot& snapshot,
                                            const analysis::SnapshotDelta& delta) const noexcept {
  const auto runnable_ratio = snapshot.load.total_tasks == 0
                                  ? 0.0
                                  : static_cast<double>(snapshot.load.runnable_tasks) /
                                        static_cast<double>(snapshot.load.total_tasks);
  return SchedulerSignals{
      .runnable_ratio = runnable_ratio,
      .context_switch_delta = delta.context_switch_delta,
      .saturated = runnable_ratio >= runnable_ratio_threshold_,
  };
}

}  // namespace kernelscope::scheduler
