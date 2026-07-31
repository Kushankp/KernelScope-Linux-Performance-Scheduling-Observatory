#include "kernelscope/process/ProcessTable.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <string>
#include <system_error>
#include <utility>

namespace kernelscope::process {
namespace {

bool is_pid_directory(const std::filesystem::directory_entry& entry) {
  if (!entry.is_directory()) {
    return false;
  }
  const auto name = entry.path().filename().string();
  return !name.empty() &&
         std::all_of(name.begin(), name.end(),
                     [](unsigned char character) { return std::isdigit(character) != 0; });
}

ProcessInfo parse_status(std::int32_t pid, const std::filesystem::path& status_path) {
  std::ifstream input(status_path);
  ProcessInfo info{.pid = pid};
  for (std::string line; std::getline(input, line);) {
    if (line.rfind("Name:", 0) == 0) {
      std::istringstream stream(line.substr(5));
      stream >> info.name;
    } else if (line.rfind("State:", 0) == 0) {
      std::istringstream stream(line.substr(6));
      char state = '?';
      stream >> state;
      info.state = parse_process_state(state);
    } else if (line.rfind("Threads:", 0) == 0) {
      std::istringstream stream(line.substr(8));
      stream >> info.threads;
    }
  }
  return info;
}

}  // namespace

std::uint64_t ProcessTable::total_threads() const noexcept {
  std::uint64_t total = 0;
  for (const auto& process : processes) {
    total += process.threads;
  }
  return total;
}

std::uint64_t ProcessTable::zombie_count() const noexcept {
  return static_cast<std::uint64_t>(std::count_if(
      processes.begin(), processes.end(),
      [](const ProcessInfo& process) { return process.state == ProcessState::zombie; }));
}

ProcessTableScanner::ProcessTableScanner(std::filesystem::path proc_root)
    : proc_root_(std::move(proc_root)) {}

core::Result<ProcessTable> ProcessTableScanner::scan() const {
  std::error_code error;
  if (!std::filesystem::is_directory(proc_root_, error)) {
    return core::Result<ProcessTable>::failure("proc root is not a directory: " +
                                               proc_root_.string());
  }

  ProcessTable table;
  for (const auto& entry : std::filesystem::directory_iterator(proc_root_, error)) {
    if (error) {
      return core::Result<ProcessTable>::failure("unable to iterate proc root: " +
                                                 error.message());
    }
    if (!is_pid_directory(entry)) {
      continue;
    }
    const auto pid = static_cast<std::int32_t>(std::stoi(entry.path().filename().string()));
    table.processes.push_back(parse_status(pid, entry.path() / "status"));
  }
  return core::Result<ProcessTable>::success(std::move(table));
}

ProcessState parse_process_state(char state) noexcept {
  switch (state) {
    case 'R':
      return ProcessState::running;
    case 'S':
    case 'D':
    case 'I':
      return ProcessState::sleeping;
    case 'T':
    case 't':
      return ProcessState::stopped;
    case 'Z':
      return ProcessState::zombie;
    default:
      return ProcessState::unknown;
  }
}

}  // namespace kernelscope::process
