#pragma once

#include <chrono>
#include <cstddef>
#include <functional>
#include <string>

namespace kernelscope::benchmark {

struct BenchmarkResult final {
  std::string name;
  std::size_t iterations = 0;
  std::chrono::nanoseconds elapsed{0};
  double operations_per_second = 0.0;
};

class BenchmarkRunner final {
 public:
  [[nodiscard]] BenchmarkResult run(const std::string& name, std::size_t iterations,
                                    const std::function<void()>& operation) const;
};

}  // namespace kernelscope::benchmark
