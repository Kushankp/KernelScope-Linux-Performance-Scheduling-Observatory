# API Reference

## Collector

- `IMetricsCollector::collect()` returns `Result<MetricSnapshot>`.
- `ProcfsMetricsCollector` reads aggregate CPU, load, memory, context-switch, process-creation, and network counters from procfs.

## Core

- `MetricSnapshot` stores normalized kernel metrics.
- `memory_utilization_percent()` and `cpu_total_jiffies()` provide reusable calculations.
- `Result<T>` models expected runtime failures without exceptions in the collector path.

## Process

- `ProcessTableScanner` scans `/proc/[pid]/status`.
- `ProcessTable::total_threads()` supports thread explosion detection.
- `ProcessTable::zombie_count()` supports dead-process diagnostics.

## Analysis

- `SystemAnalyzer` classifies memory pressure, scheduler load, and context-switch spikes.
- `SchedulerAnalyzer` derives runnable-task saturation signals.
- `RegressionDetector` compares baseline and candidate snapshots.
- `AlertEngine` converts findings into alert records.

## Storage and Reports

- `InMemoryTimeline` stores bounded historical snapshots behind a shared mutex.
- `write_snapshot_json()`, `write_snapshot_csv()`, and `write_markdown_summary()` export reports.

## Runtime Utilities

- `BenchmarkRunner` measures operation throughput and latency.
- `ThreadPool` runs submitted work on a bounded worker set.
- `PluginRegistry` records extension descriptors for exporters and analyzers.
