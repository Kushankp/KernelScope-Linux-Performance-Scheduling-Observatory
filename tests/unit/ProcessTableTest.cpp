#include "kernelscope/process/ProcessTable.h"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

namespace {

class ProcessTableFixture : public ::testing::Test {
 protected:
  void SetUp() override {
    root_ = std::filesystem::temp_directory_path() / "kernelscope-process-test";
    std::filesystem::remove_all(root_);
    std::filesystem::create_directories(root_ / "100");
    std::filesystem::create_directories(root_ / "200");
    write(root_ / "100" / "status", "Name:\tworker\nState:\tR (running)\nThreads:\t4\n");
    write(root_ / "200" / "status", "Name:\tzombie\nState:\tZ (zombie)\nThreads:\t1\n");
  }

  void TearDown() override { std::filesystem::remove_all(root_); }

  static void write(const std::filesystem::path& path, const std::string& content) {
    std::ofstream output(path);
    output << content;
  }

  std::filesystem::path root_;
};

}  // namespace

TEST_F(ProcessTableFixture, ScansProcessesAndThreadCounts) {
  const kernelscope::process::ProcessTableScanner scanner(root_);

  const auto result = scanner.scan();

  ASSERT_TRUE(result.ok()) << result.error();
  EXPECT_EQ(result.value().processes.size(), 2U);
  EXPECT_EQ(result.value().total_threads(), 5U);
  EXPECT_EQ(result.value().zombie_count(), 1U);
}
