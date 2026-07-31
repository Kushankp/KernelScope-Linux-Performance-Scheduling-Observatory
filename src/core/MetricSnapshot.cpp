#include "kernelscope/core/MetricSnapshot.h"

namespace kernelscope::core {

double memory_utilization_percent(const MemoryInfo& memory) noexcept {
  if (memory.total_kib == 0) {
    return 0.0;
  }
  const auto used = memory.total_kib > memory.available_kib
                        ? memory.total_kib - memory.available_kib
                        : std::uint64_t{0};
  return (static_cast<double>(used) / static_cast<double>(memory.total_kib)) * 100.0;
}

std::uint64_t cpu_total_jiffies(const CpuTimes& cpu) noexcept {
  return cpu.user + cpu.nice + cpu.system + cpu.idle + cpu.iowait + cpu.irq +
         cpu.softirq + cpu.steal;
}

}  // namespace kernelscope::core
