#include "kernelscope/core/MetricSnapshot.h"

#include <gtest/gtest.h>

namespace kernelscope::core {

TEST(MetricSnapshotTest, ComputesMemoryUtilization) {
  const MemoryInfo memory{
      .total_kib = 1000,
      .available_kib = 250,
      .free_kib = 200,
      .swap_total_kib = 0,
      .swap_free_kib = 0,
  };

  EXPECT_DOUBLE_EQ(memory_utilization_percent(memory), 75.0);
}

TEST(MetricSnapshotTest, HandlesUnknownMemoryCapacity) {
  EXPECT_DOUBLE_EQ(memory_utilization_percent(MemoryInfo{}), 0.0);
}

TEST(MetricSnapshotTest, SumsCpuJiffies) {
  const CpuTimes cpu{.user = 1, .nice = 2, .system = 3, .idle = 4,
                     .iowait = 5, .irq = 6, .softirq = 7, .steal = 8};

  EXPECT_EQ(cpu_total_jiffies(cpu), 36U);
}

}  // namespace kernelscope::core
