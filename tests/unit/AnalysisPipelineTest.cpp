#include "kernelscope/alerts/AlertEngine.h"
#include "kernelscope/analysis/SystemAnalyzer.h"
#include "kernelscope/benchmark/BenchmarkRunner.h"
#include "kernelscope/plugin/PluginRegistry.h"
#include "kernelscope/profiling/Profiler.h"
#include "kernelscope/regression/RegressionDetector.h"
#include "kernelscope/report/ReportWriter.h"
#include "kernelscope/scheduler/SchedulerAnalyzer.h"
#include "kernelscope/timeline/InMemoryTimeline.h"

#include <gtest/gtest.h>

namespace {

kernelscope::core::MetricSnapshot snapshot_with(double load, std::uint64_t context_switches,
                                                std::uint64_t available_memory) {
  kernelscope::core::MetricSnapshot snapshot;
  snapshot.load.one_minute = load;
  snapshot.load.runnable_tasks = 20;
  snapshot.load.total_tasks = 100;
  snapshot.context_switches = context_switches;
  snapshot.memory.total_kib = 1000;
  snapshot.memory.available_kib = available_memory;
  return snapshot;
}

}  // namespace

TEST(AnalysisPipelineTest, DetectsMemoryAndLoadFindings) {
  const kernelscope::analysis::SystemAnalyzer analyzer;
  const auto snapshot = snapshot_with(8.0, 100, 100);

  const auto findings = analyzer.analyze(snapshot, 4);

  ASSERT_GE(findings.size(), 2U);
  EXPECT_EQ(findings.front().severity, kernelscope::analysis::Severity::warning);
}

TEST(AnalysisPipelineTest, ComputesSnapshotDelta) {
  const auto previous = snapshot_with(1.0, 100, 900);
  const auto current = snapshot_with(1.0, 250, 900);

  const auto delta = kernelscope::analysis::diff_snapshots(previous, current);

  EXPECT_EQ(delta.context_switch_delta, 150U);
}

TEST(AnalysisPipelineTest, DetectsRegressions) {
  const kernelscope::regression::RegressionDetector detector;
  const auto baseline = snapshot_with(1.0, 100, 900);
  const auto candidate = snapshot_with(2.0, 1000, 500);

  const auto findings = detector.detect(baseline, candidate);

  EXPECT_GE(findings.size(), 2U);
}

TEST(AnalysisPipelineTest, ConvertsFindingsToAlerts) {
  const kernelscope::alerts::AlertEngine engine;
  const std::vector<kernelscope::analysis::Finding> findings{
      {.severity = kernelscope::analysis::Severity::critical,
       .category = "scheduler",
       .message = "context switch spike",
       .observed_value = 10.0,
       .threshold = 5.0}};

  const auto alerts = engine.evaluate(findings);

  ASSERT_EQ(alerts.size(), 1U);
  EXPECT_EQ(alerts.front().severity, kernelscope::analysis::Severity::critical);
}

TEST(AnalysisPipelineTest, ReportsSnapshot) {
  const auto snapshot = snapshot_with(1.0, 42, 750);

  const auto json = kernelscope::report::write_snapshot_json(snapshot);
  const auto csv = kernelscope::report::write_snapshot_csv(snapshot);

  EXPECT_NE(json.find("context_switches"), std::string::npos);
  EXPECT_NE(csv.find("cpu_total_jiffies"), std::string::npos);
}

TEST(AnalysisPipelineTest, KeepsTimelineCapacity) {
  kernelscope::timeline::InMemoryTimeline timeline(2);
  timeline.append(snapshot_with(1.0, 1, 900));
  timeline.append(snapshot_with(1.0, 2, 900));
  timeline.append(snapshot_with(1.0, 3, 900));

  EXPECT_EQ(timeline.size(), 2U);
  ASSERT_TRUE(timeline.latest().has_value());
  EXPECT_EQ(timeline.latest()->context_switches, 3U);
}

TEST(AnalysisPipelineTest, AnalyzesSchedulerSignals) {
  const kernelscope::scheduler::SchedulerAnalyzer analyzer(0.10);
  const auto snapshot = snapshot_with(1.0, 100, 900);
  const kernelscope::analysis::SnapshotDelta delta{.context_switch_delta = 25};

  const auto signals = analyzer.analyze(snapshot, delta);

  EXPECT_TRUE(signals.saturated);
  EXPECT_EQ(signals.context_switch_delta, 25U);
}

TEST(AnalysisPipelineTest, RegistersPlugins) {
  kernelscope::plugin::PluginRegistry registry;

  EXPECT_TRUE(registry.register_plugin(
      {.name = "sqlite-export", .version = "0.1.0", .capability = "export"}));
  EXPECT_FALSE(registry.register_plugin(
      {.name = "sqlite-export", .version = "0.1.0", .capability = "export"}));
  EXPECT_TRUE(registry.contains("sqlite-export"));
}

TEST(AnalysisPipelineTest, ProfilesSnapshot) {
  const kernelscope::profiling::Profiler profiler;
  const auto summary = profiler.summarize("synthetic-load", snapshot_with(1.5, 77, 700));

  EXPECT_EQ(summary.workload, "synthetic-load");
  EXPECT_EQ(summary.context_switches, 77U);
}

TEST(AnalysisPipelineTest, RunsBenchmark) {
  const kernelscope::benchmark::BenchmarkRunner runner;
  int value = 0;

  const auto result = runner.run("increment", 10, [&value] { ++value; });

  EXPECT_EQ(value, 10);
  EXPECT_EQ(result.iterations, 10U);
}
