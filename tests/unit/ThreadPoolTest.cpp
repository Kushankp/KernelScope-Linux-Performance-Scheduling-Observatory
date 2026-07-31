#include "kernelscope/utils/ThreadPool.h"

#include <gtest/gtest.h>

#include <atomic>
#include <vector>

TEST(ThreadPoolTest, RunsSubmittedWork) {
  kernelscope::utils::ThreadPool pool(4);
  std::atomic<int> counter = 0;
  std::vector<std::future<int>> futures;

  for (int index = 0; index < 16; ++index) {
    futures.push_back(pool.submit([&counter] {
      counter.fetch_add(1);
      return 7;
    }));
  }

  for (auto& future : futures) {
    EXPECT_EQ(future.get(), 7);
  }
  EXPECT_EQ(counter.load(), 16);
}
