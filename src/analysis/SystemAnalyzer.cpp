#include "kernelscope/analysis/SystemAnalyzer.h"

#include "kernelscope/core/MetricSnapshot.h"

namespace kernelscope::analysis {

SnapshotDelta diff_snapshots(const core::MetricSnapshot& previous,
                             const core::MetricSnapshot& current) noexcept {
  return SnapshotDelta{
      .context_switch_delta = current.context_switches > previous.context_switches
                                  ? current.context_switches - previous.context_switches
                                  : 0,
      .process_creation_delta = current.processes_created > previous.processes_created
                                    ? current.processes_created - previous.processes_created
                                    : 0,
      .cpu_jiffies_delta = core::cpu_total_jiffies(current.aggregate_cpu) >
                                   core::cpu_total_jiffies(previous.aggregate_cpu)
                               ? core::cpu_total_jiffies(current.aggregate_cpu) -
                                     core::cpu_total_jiffies(previous.aggregate_cpu)
                               : 0,
  };
}

SystemAnalyzer::SystemAnalyzer(AnalysisConfig config) : config_(config) {}

std::vector<Finding> SystemAnalyzer::analyze(const core::MetricSnapshot& snapshot,
                                             std::uint32_t cpu_count) const {
  std::vector<Finding> findings;
  const auto memory_percent = core::memory_utilization_percent(snapshot.memory);
  if (memory_percent >= config_.memory_critical_percent) {
    findings.push_back(Finding{.severity = Severity::critical,
                               .category = "memory",
                               .message = "memory pressure is critical",
                               .observed_value = memory_percent,
                               .threshold = config_.memory_critical_percent});
  } else if (memory_percent >= config_.memory_warning_percent) {
    findings.push_back(Finding{.severity = Severity::warning,
                               .category = "memory",
                               .message = "memory utilization is elevated",
                               .observed_value = memory_percent,
                               .threshold = config_.memory_warning_percent});
  }

  const auto normalized_load =
      cpu_count == 0 ? snapshot.load.one_minute : snapshot.load.one_minute / cpu_count;
  if (normalized_load >= config_.load_per_cpu_warning) {
    findings.push_back(Finding{.severity = Severity::warning,
                               .category = "scheduler",
                               .message = "load average exceeds configured per-cpu threshold",
                               .observed_value = normalized_load,
                               .threshold = config_.load_per_cpu_warning});
  }

  return findings;
}

std::vector<Finding> SystemAnalyzer::analyze_delta(const SnapshotDelta& delta) const {
  std::vector<Finding> findings;
  if (delta.context_switch_delta >= config_.context_switch_warning_delta) {
    findings.push_back(Finding{
        .severity = Severity::warning,
        .category = "scheduler",
        .message = "context switch volume increased sharply",
        .observed_value = static_cast<double>(delta.context_switch_delta),
        .threshold = static_cast<double>(config_.context_switch_warning_delta)});
  }
  return findings;
}

const char* to_string(Severity severity) noexcept {
  switch (severity) {
    case Severity::info:
      return "info";
    case Severity::warning:
      return "warning";
    case Severity::critical:
      return "critical";
  }
  return "unknown";
}

}  // namespace kernelscope::analysis
