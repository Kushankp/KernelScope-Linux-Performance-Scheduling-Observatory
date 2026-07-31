#pragma once

#include <condition_variable>
#include <cstddef>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <queue>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

namespace kernelscope::utils {

class ThreadPool final {
 public:
  explicit ThreadPool(std::size_t workers);
  ~ThreadPool();

  ThreadPool(const ThreadPool&) = delete;
  ThreadPool& operator=(const ThreadPool&) = delete;

  template <typename Function>
  auto submit(Function&& function) -> std::future<std::invoke_result_t<Function>> {
    using ReturnType = std::invoke_result_t<Function>;
    auto task = std::make_shared<std::packaged_task<ReturnType()>>(std::forward<Function>(function));
    auto future = task->get_future();
    {
      std::lock_guard lock(mutex_);
      tasks_.push([task] { (*task)(); });
    }
    condition_.notify_one();
    return future;
  }

 private:
  void run();

  std::mutex mutex_;
  std::condition_variable condition_;
  bool stopping_ = false;
  std::queue<std::function<void()>> tasks_;
  std::vector<std::thread> workers_;
};

}  // namespace kernelscope::utils
