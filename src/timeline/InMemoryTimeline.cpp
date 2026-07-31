#include "kernelscope/timeline/InMemoryTimeline.h"

#include <algorithm>
#include <mutex>

namespace kernelscope::timeline {

InMemoryTimeline::InMemoryTimeline(std::size_t capacity) : capacity_(std::max<std::size_t>(1, capacity)) {
  snapshots_.reserve(capacity_);
}

void InMemoryTimeline::append(core::MetricSnapshot snapshot) {
  std::unique_lock lock(mutex_);
  if (snapshots_.size() == capacity_) {
    snapshots_.erase(snapshots_.begin());
  }
  snapshots_.push_back(std::move(snapshot));
}

std::vector<core::MetricSnapshot> InMemoryTimeline::snapshots() const {
  std::shared_lock lock(mutex_);
  return snapshots_;
}

std::optional<core::MetricSnapshot> InMemoryTimeline::latest() const {
  std::shared_lock lock(mutex_);
  if (snapshots_.empty()) {
    return std::nullopt;
  }
  return snapshots_.back();
}

std::size_t InMemoryTimeline::size() const {
  std::shared_lock lock(mutex_);
  return snapshots_.size();
}

}  // namespace kernelscope::timeline
