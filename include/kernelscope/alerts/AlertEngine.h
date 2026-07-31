#pragma once

#include "kernelscope/analysis/SystemAnalyzer.h"

#include <string>
#include <vector>

namespace kernelscope::alerts {

struct Alert final {
  analysis::Severity severity = analysis::Severity::info;
  std::string category;
  std::string title;
  std::string detail;
};

class AlertEngine final {
 public:
  [[nodiscard]] std::vector<Alert> evaluate(
      const std::vector<analysis::Finding>& findings) const;
};

}  // namespace kernelscope::alerts
