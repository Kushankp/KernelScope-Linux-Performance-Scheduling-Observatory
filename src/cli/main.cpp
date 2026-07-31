#include "kernelscope/alerts/AlertEngine.h"
#include "kernelscope/analysis/SystemAnalyzer.h"
#include "kernelscope/benchmark/BenchmarkRunner.h"
#include "kernelscope/collector/ProcfsMetricsCollector.h"
#include "kernelscope/core/MetricSnapshot.h"
#include "kernelscope/profiling/Profiler.h"
#include "kernelscope/regression/RegressionDetector.h"
#include "kernelscope/report/ReportWriter.h"
#include "kernelscope/scheduler/SchedulerAnalyzer.h"
#include "kernelscope/timeline/InMemoryTimeline.h"
#include "kernelscope/utils/Logger.h"

#include <CLI/CLI.hpp>
#include <spdlog/spdlog.h>

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <stdexcept>
#include <thread>
#include <utility>

namespace {

kernelscope::core::Result<kernelscope::core::MetricSnapshot> collect_snapshot(
    const std::string& proc_root) {
  const kernelscope::collector::ProcfsMetricsCollector collector(proc_root);
  return collector.collect();
}

int run_snapshot(const std::string& proc_root) {
  const auto snapshot = collect_snapshot(proc_root);
  if (!snapshot.ok()) {
    spdlog::error("snapshot collection failed: {}", snapshot.error());
    return EXIT_FAILURE;
  }

  std::cout << kernelscope::report::write_snapshot_json(snapshot.value()) << '\n';
  return EXIT_SUCCESS;
}

int run_monitor(const std::string& proc_root, int samples, int interval_ms) {
  const auto sample_count = samples <= 0 ? 1 : samples;
  const auto sleep_ms = interval_ms < 0 ? 0 : interval_ms;
  kernelscope::timeline::InMemoryTimeline timeline(static_cast<std::size_t>(sample_count));
  for (int index = 0; index < sample_count; ++index) {
    auto snapshot = collect_snapshot(proc_root);
    if (!snapshot.ok()) {
      spdlog::error("monitor collection failed: {}", snapshot.error());
      return EXIT_FAILURE;
    }
    timeline.append(std::move(snapshot).value());
    std::cout << kernelscope::report::write_snapshot_json(*timeline.latest()) << '\n';
    if (index + 1 < sample_count) {
      std::this_thread::sleep_for(std::chrono::milliseconds(sleep_ms));
    }
  }
  return EXIT_SUCCESS;
}

int run_analyze(const std::string& proc_root) {
  const auto snapshot = collect_snapshot(proc_root);
  if (!snapshot.ok()) {
    spdlog::error("analysis collection failed: {}", snapshot.error());
    return EXIT_FAILURE;
  }
  const kernelscope::analysis::SystemAnalyzer analyzer;
  const auto cpu_count = std::thread::hardware_concurrency();
  const auto findings = analyzer.analyze(snapshot.value(), cpu_count);
  for (const auto& finding : findings) {
    std::cout << kernelscope::analysis::to_string(finding.severity) << ','
              << finding.category << ',' << finding.message << ',' << finding.observed_value
              << ',' << finding.threshold << '\n';
  }
  return EXIT_SUCCESS;
}

int run_alerts(const std::string& proc_root) {
  const auto snapshot = collect_snapshot(proc_root);
  if (!snapshot.ok()) {
    spdlog::error("alert collection failed: {}", snapshot.error());
    return EXIT_FAILURE;
  }
  const kernelscope::analysis::SystemAnalyzer analyzer;
  const kernelscope::alerts::AlertEngine engine;
  const auto findings = analyzer.analyze(snapshot.value(), std::thread::hardware_concurrency());
  const auto alerts = engine.evaluate(findings);
  for (const auto& alert : alerts) {
    std::cout << kernelscope::analysis::to_string(alert.severity) << ',' << alert.category << ','
              << alert.title << ',' << alert.detail << '\n';
  }
  return EXIT_SUCCESS;
}

int run_report(const std::string& proc_root) {
  const auto snapshot = collect_snapshot(proc_root);
  if (!snapshot.ok()) {
    spdlog::error("report collection failed: {}", snapshot.error());
    return EXIT_FAILURE;
  }
  const kernelscope::analysis::SystemAnalyzer analyzer;
  const kernelscope::alerts::AlertEngine engine;
  const auto alerts =
      engine.evaluate(analyzer.analyze(snapshot.value(), std::thread::hardware_concurrency()));
  std::cout << kernelscope::report::write_markdown_summary(snapshot.value(), alerts);
  return EXIT_SUCCESS;
}

int run_benchmark(const std::string& proc_root, int iterations) {
  const auto iteration_count = iterations <= 0 ? 1 : iterations;
  const kernelscope::collector::ProcfsMetricsCollector collector(proc_root);
  const kernelscope::benchmark::BenchmarkRunner runner;
  const auto result = runner.run("procfs-collector", static_cast<std::size_t>(iteration_count), [&] {
    const auto snapshot = collector.collect();
    if (!snapshot.ok()) {
      throw std::runtime_error(snapshot.error());
    }
  });
  std::cout << result.name << ',' << result.iterations << ','
            << result.elapsed.count() << ',' << result.operations_per_second << '\n';
  return EXIT_SUCCESS;
}

int run_compare(const std::string& proc_root) {
  const auto baseline = collect_snapshot(proc_root);
  std::this_thread::sleep_for(std::chrono::milliseconds(100));
  const auto candidate = collect_snapshot(proc_root);
  if (!baseline.ok() || !candidate.ok()) {
    spdlog::error("comparison collection failed");
    return EXIT_FAILURE;
  }
  const kernelscope::regression::RegressionDetector detector;
  const auto findings = detector.detect(baseline.value(), candidate.value());
  for (const auto& finding : findings) {
    std::cout << kernelscope::analysis::to_string(finding.severity) << ','
              << finding.category << ',' << finding.message << '\n';
  }
  return EXIT_SUCCESS;
}

int run_profile(const std::string& proc_root, const std::string& workload) {
  const auto snapshot = collect_snapshot(proc_root);
  if (!snapshot.ok()) {
    spdlog::error("profile collection failed: {}", snapshot.error());
    return EXIT_FAILURE;
  }
  const kernelscope::profiling::Profiler profiler;
  const auto summary = profiler.summarize(workload, snapshot.value());
  std::cout << summary.workload << ',' << summary.load_1m << ',' << summary.memory_percent << ','
            << summary.context_switches << '\n';
  return EXIT_SUCCESS;
}

int run_validate(const std::string& proc_root) {
  const auto snapshot = collect_snapshot(proc_root);
  if (!snapshot.ok()) {
    spdlog::error("validation failed: {}", snapshot.error());
    return EXIT_FAILURE;
  }
  std::cout << "validation_ok\n";
  return EXIT_SUCCESS;
}

}  // namespace

int main(int argc, char** argv) {
  CLI::App app{"KernelScope - Linux Performance and Scheduling Observatory"};
  argv = app.ensure_utf8(argv);
  app.require_subcommand(1);

  bool verbose = false;
  std::string proc_root = "/proc";
  int samples = 5;
  int interval_ms = 1000;
  int benchmark_iterations = 25;
  std::string workload = "system";
  app.add_flag("-v,--verbose", verbose, "Enable verbose diagnostic logging");
  app.add_option("--proc-root", proc_root, "Alternate procfs root for tests and replay");
  app.add_option("--samples", samples, "Number of monitor samples");
  app.add_option("--interval-ms", interval_ms, "Sampling interval in milliseconds");
  app.add_option("--iterations", benchmark_iterations, "Benchmark iterations");
  app.add_option("--workload", workload, "Workload label for profile summaries");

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
    return run_monitor(proc_root, samples, interval_ms);
  }
  if (*benchmark) {
    return run_benchmark(proc_root, benchmark_iterations);
  }
  if (*analyze) {
    return run_analyze(proc_root);
  }
  if (*report) {
    return run_report(proc_root);
  }
  if (*alerts) {
    return run_alerts(proc_root);
  }
  if (*compare) {
    return run_compare(proc_root);
  }
  if (*profile) {
    return run_profile(proc_root, workload);
  }
  if (*validate) {
    return run_validate(proc_root);
  }

  return EXIT_SUCCESS;
}
