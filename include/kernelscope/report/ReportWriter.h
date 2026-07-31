#pragma once

#include "kernelscope/alerts/AlertEngine.h"
#include "kernelscope/core/MetricSnapshot.h"

#include <string>
#include <vector>

namespace kernelscope::report {

[[nodiscard]] std::string write_snapshot_json(const core::MetricSnapshot& snapshot);
[[nodiscard]] std::string write_snapshot_csv(const core::MetricSnapshot& snapshot);
[[nodiscard]] std::string write_markdown_summary(const core::MetricSnapshot& snapshot,
                                                 const std::vector<alerts::Alert>& alerts);

}  // namespace kernelscope::report
