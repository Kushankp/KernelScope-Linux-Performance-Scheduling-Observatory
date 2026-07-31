#pragma once

#include <chrono>
#include <cstdint>
#include <string>
#include <vector>

namespace kernelscope::core {

using SteadyTimePoint = std::chrono::time_point<std::chrono::steady_clock>;

struct CpuTimes final {
  std::uint64_t user = 0;
  std::uint64_t nice = 0;
  std::uint64_t system = 0;
  std::uint64_t idle = 0;
  std::uint64_t iowait = 0;
  std::uint64_t irq = 0;
  std::uint64_t softirq = 0;
  std::uint64_t steal = 0;
};

struct LoadAverage final {
  double one_minute = 0.0;
  double five_minutes = 0.0;
  double fifteen_minutes = 0.0;
  std::uint32_t runnable_tasks = 0;
  std::uint32_t total_tasks = 0;
};

struct MemoryInfo final {
  std::uint64_t total_kib = 0;
  std::uint64_t available_kib = 0;
  std::uint64_t free_kib = 0;
  std::uint64_t swap_total_kib = 0;
  std::uint64_t swap_free_kib = 0;
};

struct NetworkInterfaceCounters final {
  std::string name;
  std::uint64_t rx_bytes = 0;
  std::uint64_t rx_packets = 0;
  std::uint64_t tx_bytes = 0;
  std::uint64_t tx_packets = 0;
};

struct MetricSnapshot final {
  SteadyTimePoint collected_at;
  CpuTimes aggregate_cpu;
  LoadAverage load;
  MemoryInfo memory;
  std::uint64_t context_switches = 0;
  std::uint64_t processes_created = 0;
  std::vector<NetworkInterfaceCounters> network_interfaces;
};

[[nodiscard]] double memory_utilization_percent(const MemoryInfo& memory) noexcept;
[[nodiscard]] std::uint64_t cpu_total_jiffies(const CpuTimes& cpu) noexcept;

}  // namespace kernelscope::core
