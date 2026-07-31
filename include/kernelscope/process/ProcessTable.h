#pragma once

#include "kernelscope/core/Result.h"

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace kernelscope::process {

enum class ProcessState { running, sleeping, stopped, zombie, unknown };

struct ProcessInfo final {
  std::int32_t pid = 0;
  std::string name;
  ProcessState state = ProcessState::unknown;
  std::uint32_t threads = 0;
};

struct ProcessTable final {
  std::vector<ProcessInfo> processes;

  [[nodiscard]] std::uint64_t total_threads() const noexcept;
  [[nodiscard]] std::uint64_t zombie_count() const noexcept;
};

class ProcessTableScanner final {
 public:
  explicit ProcessTableScanner(std::filesystem::path proc_root = "/proc");

  [[nodiscard]] core::Result<ProcessTable> scan() const;

 private:
  std::filesystem::path proc_root_;
};

[[nodiscard]] ProcessState parse_process_state(char state) noexcept;

}  // namespace kernelscope::process
