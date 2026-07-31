#pragma once

#include "kernelscope/core/MetricSnapshot.h"

#include <cstdint>
#include <string>
#include <vector>

namespace kernelscope::analysis {

enum class Severity { info, warning, critical };

struct Finding final {
  Severity severity = Severity::info;
  std::string category;
  std::string message;
  double observed_value = 0.0;
  double threshold = 0.0;
};

struct AnalysisConfig final {
  double memory_warning_percent = 85.0;
  double memory_critical_percent = 95.0;
  double load_per_cpu_warning = 1.5;
  std::uint64_t context_switch_warning_delta = 100000;
};

struct SnapshotDelta final {
  std::uint64_t context_switch_delta = 0;
  std::uint64_t process_creation_delta = 0;
  std::uint64_t cpu_jiffies_delta = 0;
};

[[nodiscard]] SnapshotDelta diff_snapshots(const core::MetricSnapshot& previous,
                                           const core::MetricSnapshot& current) noexcept;

class SystemAnalyzer final {
 public:
  explicit SystemAnalyzer(AnalysisConfig config = {});

  [[nodiscard]] std::vector<Finding> analyze(const core::MetricSnapshot& snapshot,
                                             std::uint32_t cpu_count) const;
  [[nodiscard]] std::vector<Finding> analyze_delta(const SnapshotDelta& delta) const;

 private:
  AnalysisConfig config_;
};

[[nodiscard]] const char* to_string(Severity severity) noexcept;

}  // namespace kernelscope::analysis
