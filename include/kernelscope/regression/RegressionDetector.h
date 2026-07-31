#pragma once

#include "kernelscope/analysis/SystemAnalyzer.h"
#include "kernelscope/core/MetricSnapshot.h"

#include <vector>

namespace kernelscope::regression {

struct RegressionConfig final {
  double memory_growth_percent = 10.0;
  double load_growth_percent = 25.0;
  double context_switch_growth_percent = 50.0;
};

class RegressionDetector final {
 public:
  explicit RegressionDetector(RegressionConfig config = {});

  [[nodiscard]] std::vector<analysis::Finding> detect(
      const core::MetricSnapshot& baseline, const core::MetricSnapshot& candidate) const;

 private:
  RegressionConfig config_;
};

}  // namespace kernelscope::regression
