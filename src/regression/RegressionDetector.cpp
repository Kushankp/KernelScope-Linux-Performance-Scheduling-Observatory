#include "kernelscope/regression/RegressionDetector.h"

#include "kernelscope/core/MetricSnapshot.h"

namespace kernelscope::regression {
namespace {

bool grew_by(double baseline, double candidate, double threshold_percent) {
  if (baseline <= 0.0) {
    return candidate > 0.0;
  }
  return ((candidate - baseline) / baseline) * 100.0 >= threshold_percent;
}

}  // namespace

RegressionDetector::RegressionDetector(RegressionConfig config) : config_(config) {}

std::vector<analysis::Finding> RegressionDetector::detect(
    const core::MetricSnapshot& baseline, const core::MetricSnapshot& candidate) const {
  std::vector<analysis::Finding> findings;

  const auto baseline_memory = core::memory_utilization_percent(baseline.memory);
  const auto candidate_memory = core::memory_utilization_percent(candidate.memory);
  if (grew_by(baseline_memory, candidate_memory, config_.memory_growth_percent)) {
    findings.push_back(analysis::Finding{.severity = analysis::Severity::warning,
                                         .category = "memory",
                                         .message = "memory utilization regressed",
                                         .observed_value = candidate_memory,
                                         .threshold = baseline_memory});
  }

  if (grew_by(baseline.load.one_minute, candidate.load.one_minute, config_.load_growth_percent)) {
    findings.push_back(analysis::Finding{.severity = analysis::Severity::warning,
                                         .category = "scheduler",
                                         .message = "load average regressed",
                                         .observed_value = candidate.load.one_minute,
                                         .threshold = baseline.load.one_minute});
  }

  if (grew_by(static_cast<double>(baseline.context_switches),
              static_cast<double>(candidate.context_switches),
              config_.context_switch_growth_percent)) {
    findings.push_back(analysis::Finding{.severity = analysis::Severity::critical,
                                         .category = "scheduler",
                                         .message = "context switch count regressed",
                                         .observed_value =
                                             static_cast<double>(candidate.context_switches),
                                         .threshold =
                                             static_cast<double>(baseline.context_switches)});
  }

  return findings;
}

}  // namespace kernelscope::regression
