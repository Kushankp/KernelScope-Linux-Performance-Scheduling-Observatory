#include "kernelscope/profiling/Profiler.h"

namespace kernelscope::profiling {

ProfileSummary Profiler::summarize(const std::string& workload,
                                   const core::MetricSnapshot& snapshot) const {
  return ProfileSummary{.workload = workload,
                        .memory_percent = core::memory_utilization_percent(snapshot.memory),
                        .load_1m = snapshot.load.one_minute,
                        .context_switches = snapshot.context_switches};
}

}  // namespace kernelscope::profiling
