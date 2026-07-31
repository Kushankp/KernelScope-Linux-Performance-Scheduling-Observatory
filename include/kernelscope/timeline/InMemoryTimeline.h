#pragma once

#include "kernelscope/core/MetricSnapshot.h"

#include <cstddef>
#include <optional>
#include <shared_mutex>
#include <vector>

namespace kernelscope::timeline {

class InMemoryTimeline final {
 public:
  explicit InMemoryTimeline(std::size_t capacity);

  void append(core::MetricSnapshot snapshot);
  [[nodiscard]] std::vector<core::MetricSnapshot> snapshots() const;
  [[nodiscard]] std::optional<core::MetricSnapshot> latest() const;
  [[nodiscard]] std::size_t size() const;

 private:
  std::size_t capacity_;
  mutable std::shared_mutex mutex_;
  std::vector<core::MetricSnapshot> snapshots_;
};

}  // namespace kernelscope::timeline
