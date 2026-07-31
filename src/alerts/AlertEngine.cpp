#include "kernelscope/alerts/AlertEngine.h"

namespace kernelscope::alerts {

std::vector<Alert> AlertEngine::evaluate(const std::vector<analysis::Finding>& findings) const {
  std::vector<Alert> alerts;
  alerts.reserve(findings.size());
  for (const auto& finding : findings) {
    alerts.push_back(Alert{.severity = finding.severity,
                           .category = finding.category,
                           .title = finding.message,
                           .detail = "observed=" + std::to_string(finding.observed_value) +
                                     " threshold=" + std::to_string(finding.threshold)});
  }
  return alerts;
}

}  // namespace kernelscope::alerts
