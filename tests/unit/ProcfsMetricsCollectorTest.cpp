#include "kernelscope/collector/ProcfsMetricsCollector.h"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

namespace kernelscope::collector {
namespace {

class ProcfsFixture : public ::testing::Test {
 protected:
  void SetUp() override {
    root_ = std::filesystem::temp_directory_path() / "kernelscope-procfs-test";
    std::filesystem::remove_all(root_);
    std::filesystem::create_directories(root_ / "net");
    write("stat",
          "cpu  10 20 30 40 5 6 7 8 0 0\n"
          "ctxt 12345\n"
          "processes 99\n");
    write("loadavg", "0.10 0.20 0.30 2/300 1234\n");
    write("meminfo",
          "MemTotal:       1000 kB\n"
          "MemFree:         100 kB\n"
          "MemAvailable:    250 kB\n"
          "SwapTotal:       500 kB\n"
          "SwapFree:        400 kB\n");
    write("net/dev",
          "Inter-|   Receive                                                |  Transmit\n"
          " face |bytes    packets errs drop fifo frame compressed multicast|bytes    packets errs drop fifo colls carrier compressed\n"
          "  eth0: 1000 10 0 0 0 0 0 0 2000 20 0 0 0 0 0 0\n");
  }

  void TearDown() override { std::filesystem::remove_all(root_); }

  void write(const std::filesystem::path& relative_path, const std::string& content) {
    std::ofstream output(root_ / relative_path);
    output << content;
  }

  std::filesystem::path root_;
};

}  // namespace

TEST_F(ProcfsFixture, CollectsCoreProcfsMetrics) {
  const ProcfsMetricsCollector collector(root_);

  const auto result = collector.collect();

  ASSERT_TRUE(result.ok()) << result.error();
  const auto& snapshot = result.value();
  EXPECT_EQ(snapshot.context_switches, 12345U);
  EXPECT_EQ(snapshot.processes_created, 99U);
  EXPECT_EQ(snapshot.aggregate_cpu.user, 10U);
  EXPECT_EQ(snapshot.load.runnable_tasks, 2U);
  EXPECT_EQ(snapshot.load.total_tasks, 300U);
  EXPECT_EQ(snapshot.memory.available_kib, 250U);
  ASSERT_EQ(snapshot.network_interfaces.size(), 1U);
  EXPECT_EQ(snapshot.network_interfaces.front().name, "eth0");
  EXPECT_EQ(snapshot.network_interfaces.front().rx_bytes, 1000U);
  EXPECT_EQ(snapshot.network_interfaces.front().tx_bytes, 2000U);
}

TEST(ProcfsMetricsCollectorTest, ReportsMissingProcRoot) {
  const ProcfsMetricsCollector collector("/path/that/does/not/exist");

  const auto result = collector.collect();

  EXPECT_FALSE(result.ok());
  EXPECT_NE(result.error().find("unable to open"), std::string::npos);
}

}  // namespace kernelscope::collector
