#include "kernelscope/collector/ProcfsMetricsCollector.h"

#include <charconv>
#include <fstream>
#include <sstream>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

namespace kernelscope::collector {
namespace {

template <typename T>
bool parse_number(std::string_view input, T& output) {
  const auto* begin = input.data();
  const auto* end = begin + input.size();
  const auto [ptr, ec] = std::from_chars(begin, end, output);
  return ec == std::errc{} && ptr == end;
}

core::Result<std::string> read_file(const std::filesystem::path& path) {
  std::ifstream input(path);
  if (!input) {
    return core::Result<std::string>::failure("unable to open " + path.string());
  }
  std::ostringstream buffer;
  buffer << input.rdbuf();
  return core::Result<std::string>::success(buffer.str());
}

void parse_stat_line(const std::string& line, core::MetricSnapshot& snapshot) {
  std::istringstream stream(line);
  std::string tag;
  stream >> tag;
  if (tag == "cpu") {
    stream >> snapshot.aggregate_cpu.user >> snapshot.aggregate_cpu.nice >>
        snapshot.aggregate_cpu.system >> snapshot.aggregate_cpu.idle >>
        snapshot.aggregate_cpu.iowait >> snapshot.aggregate_cpu.irq >>
        snapshot.aggregate_cpu.softirq >> snapshot.aggregate_cpu.steal;
  } else if (tag == "ctxt") {
    stream >> snapshot.context_switches;
  } else if (tag == "processes") {
    stream >> snapshot.processes_created;
  }
}

void parse_meminfo_line(const std::string& line, core::MemoryInfo& memory) {
  std::istringstream stream(line);
  std::string key;
  std::uint64_t value = 0;
  std::string unit;
  stream >> key >> value >> unit;
  if (key == "MemTotal:") {
    memory.total_kib = value;
  } else if (key == "MemAvailable:") {
    memory.available_kib = value;
  } else if (key == "MemFree:") {
    memory.free_kib = value;
  } else if (key == "SwapTotal:") {
    memory.swap_total_kib = value;
  } else if (key == "SwapFree:") {
    memory.swap_free_kib = value;
  }
}

}  // namespace

ProcfsMetricsCollector::ProcfsMetricsCollector(std::filesystem::path proc_root)
    : proc_root_(std::move(proc_root)) {}

core::Result<core::MetricSnapshot> ProcfsMetricsCollector::collect() const {
  core::MetricSnapshot snapshot{};
  snapshot.collected_at = std::chrono::steady_clock::now();

  const auto stat = read_file(proc_root_ / "stat");
  if (!stat.ok()) {
    return core::Result<core::MetricSnapshot>::failure(stat.error());
  }
  std::istringstream stat_stream(stat.value());
  for (std::string line; std::getline(stat_stream, line);) {
    parse_stat_line(line, snapshot);
  }

  const auto loadavg = read_file(proc_root_ / "loadavg");
  if (!loadavg.ok()) {
    return core::Result<core::MetricSnapshot>::failure(loadavg.error());
  }
  {
    std::istringstream stream(loadavg.value());
    std::string task_counts;
    std::string last_pid;
    stream >> snapshot.load.one_minute >> snapshot.load.five_minutes >>
        snapshot.load.fifteen_minutes >> task_counts >> last_pid;
    const auto slash = task_counts.find('/');
    if (slash != std::string::npos) {
      auto runnable = task_counts.substr(0, slash);
      auto total = task_counts.substr(slash + 1);
      parse_number(runnable, snapshot.load.runnable_tasks);
      parse_number(total, snapshot.load.total_tasks);
    }
  }

  const auto meminfo = read_file(proc_root_ / "meminfo");
  if (!meminfo.ok()) {
    return core::Result<core::MetricSnapshot>::failure(meminfo.error());
  }
  std::istringstream meminfo_stream(meminfo.value());
  for (std::string line; std::getline(meminfo_stream, line);) {
    parse_meminfo_line(line, snapshot.memory);
  }

  const auto netdev = read_file(proc_root_ / "net/dev");
  if (netdev.ok()) {
    std::istringstream net_stream(netdev.value());
    std::string line;
    std::getline(net_stream, line);
    std::getline(net_stream, line);
    while (std::getline(net_stream, line)) {
      const auto colon = line.find(':');
      if (colon == std::string::npos) {
        continue;
      }
      auto name = line.substr(0, colon);
      name.erase(0, name.find_first_not_of(" \t"));
      const auto last_name_character = name.find_last_not_of(" \t");
      if (last_name_character == std::string::npos) {
        continue;
      }
      name.erase(last_name_character + 1);
      std::istringstream counters(line.substr(colon + 1));
      core::NetworkInterfaceCounters iface;
      iface.name = std::move(name);
      counters >> iface.rx_bytes >> iface.rx_packets;
      std::uint64_t ignored = 0;
      for (int index = 0; index < 6; ++index) {
        counters >> ignored;
      }
      counters >> iface.tx_bytes >> iface.tx_packets;
      snapshot.network_interfaces.push_back(std::move(iface));
    }
  }

  return core::Result<core::MetricSnapshot>::success(std::move(snapshot));
}

}  // namespace kernelscope::collector
