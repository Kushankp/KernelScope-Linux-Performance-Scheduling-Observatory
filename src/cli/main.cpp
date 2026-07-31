#include "kernelscope/collector/ProcfsMetricsCollector.h"
#include "kernelscope/core/MetricSnapshot.h"
#include "kernelscope/utils/Logger.h"

#include <CLI/CLI.hpp>
#include <spdlog/spdlog.h>

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

int run_snapshot(const std::string& proc_root) {
  const kernelscope::collector::ProcfsMetricsCollector collector(proc_root);
  const auto snapshot = collector.collect();
  if (!snapshot.ok()) {
    spdlog::error("snapshot collection failed: {}", snapshot.error());
    return EXIT_FAILURE;
  }

  const auto& metrics = snapshot.value();
  std::cout << "{\n"
            << "  \"cpu_total_jiffies\": "
            << kernelscope::core::cpu_total_jiffies(metrics.aggregate_cpu) << ",\n"
            << "  \"context_switches\": " << metrics.context_switches << ",\n"
            << "  \"processes_created\": " << metrics.processes_created << ",\n"
            << "  \"load_1m\": " << metrics.load.one_minute << ",\n"
            << "  \"memory_utilization_percent\": "
            << kernelscope::core::memory_utilization_percent(metrics.memory) << ",\n"
            << "  \"network_interfaces\": " << metrics.network_interfaces.size() << "\n"
            << "}\n";
  return EXIT_SUCCESS;
}

int command_not_implemented(const std::string& command_name) {
  spdlog::info("{} command is registered for Milestone 1 and will be expanded in a later milestone",
               command_name);
  return EXIT_SUCCESS;
}

}  // namespace

int main(int argc, char** argv) {
  CLI::App app{"KernelScope - Linux Performance and Scheduling Observatory"};
  argv = app.ensure_utf8(argv);
  app.require_subcommand(1);

  bool verbose = false;
  std::string proc_root = "/proc";
  app.add_flag("-v,--verbose", verbose, "Enable verbose diagnostic logging");
  app.add_option("--proc-root", proc_root, "Alternate procfs root for tests and replay");

  auto* monitor = app.add_subcommand("monitor", "Continuously observe system metrics");
  auto* snapshot = app.add_subcommand("snapshot", "Collect a point-in-time metrics snapshot");
  auto* benchmark = app.add_subcommand("benchmark", "Measure collector and analysis overhead");
  auto* analyze = app.add_subcommand("analyze", "Analyze historical metrics");
  auto* report = app.add_subcommand("report", "Generate reports");
  auto* alerts = app.add_subcommand("alerts", "Evaluate alert policies");
  auto* compare = app.add_subcommand("compare", "Compare performance sessions");
  auto* profile = app.add_subcommand("profile", "Profile a workload");
  auto* validate = app.add_subcommand("validate", "Validate configuration and environment");
  auto* version = app.add_subcommand("version", "Print KernelScope version");

  CLI11_PARSE(app, argc, argv);
  kernelscope::utils::configure_logging(verbose);

  if (*snapshot) {
    return run_snapshot(proc_root);
  }
  if (*version) {
    std::cout << "KernelScope 0.1.0\n";
    return EXIT_SUCCESS;
  }
  if (*monitor) {
    return command_not_implemented("monitor");
  }
  if (*benchmark) {
    return command_not_implemented("benchmark");
  }
  if (*analyze) {
    return command_not_implemented("analyze");
  }
  if (*report) {
    return command_not_implemented("report");
  }
  if (*alerts) {
    return command_not_implemented("alerts");
  }
  if (*compare) {
    return command_not_implemented("compare");
  }
  if (*profile) {
    return command_not_implemented("profile");
  }
  if (*validate) {
    return command_not_implemented("validate");
  }

  return EXIT_SUCCESS;
}
