#include "kernelscope/benchmark/BenchmarkRunner.h"

#include <chrono>

namespace kernelscope::benchmark {

BenchmarkResult BenchmarkRunner::run(const std::string& name, std::size_t iterations,
                                     const std::function<void()>& operation) const {
  const auto start = std::chrono::steady_clock::now();
  for (std::size_t index = 0; index < iterations; ++index) {
    operation();
  }
  const auto elapsed = std::chrono::steady_clock::now() - start;
  const auto seconds = std::chrono::duration<double>(elapsed).count();
  return BenchmarkResult{.name = name,
                         .iterations = iterations,
                         .elapsed = elapsed,
                         .operations_per_second =
                             seconds == 0.0 ? 0.0 : static_cast<double>(iterations) / seconds};
}

}  // namespace kernelscope::benchmark
