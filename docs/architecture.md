# Architecture

KernelScope is organized as a set of small systems components with clear ownership boundaries. The collector layer reads Linux kernel interfaces, the core layer stores normalized snapshots, and command handlers expose workflows through CLI and future JSON APIs.

## Components

```mermaid
flowchart LR
  CLI[CLI11 Commands] --> Collectors[Collector Interfaces]
  Collectors --> Procfs[/proc Collector]
  Collectors --> Sysfs[/sys Collector]
  Procfs --> Snapshot[MetricSnapshot]
  Sysfs --> Snapshot
  Snapshot --> Process[Process Table Scanner]
  Snapshot --> Analysis[Analysis Engines]
  Snapshot --> Timeline[Timeline Store]
  Analysis --> Alerts[Alert Engine]
  Analysis --> Regression[Regression Detector]
  Analysis --> Benchmark[Benchmark Runner]
  Analysis --> Reports[Reports]
  Timeline --> Dashboard[Python Dashboard]
```

## Implemented Boundaries

The platform implements:

- `kernelscope::collector::IMetricsCollector`
- `kernelscope::collector::ProcfsMetricsCollector`
- `kernelscope::process::ProcessTableScanner`
- `kernelscope::core::MetricSnapshot`
- `kernelscope::analysis::SystemAnalyzer`
- `kernelscope::scheduler::SchedulerAnalyzer`
- `kernelscope::regression::RegressionDetector`
- `kernelscope::alerts::AlertEngine`
- `kernelscope::timeline::InMemoryTimeline`
- `kernelscope::report` exporters
- `kernelscope::benchmark::BenchmarkRunner`
- `kernelscope::profiling::Profiler`
- `kernelscope::plugin::PluginRegistry`
- `kernelscope::utils::ThreadPool`
- CLI command workflows
- spdlog configuration
- GoogleTest build integration

The collector returns `Result<MetricSnapshot>` instead of throwing from expected environment failures such as missing procfs files. That keeps command handlers deterministic and makes replay fixtures straightforward.

## Sequence

```mermaid
sequenceDiagram
  participant User
  participant CLI
  participant Collector
  participant Procfs
  User->>CLI: kernelscope snapshot
  CLI->>Collector: collect()
  Collector->>Procfs: read /proc/stat
  Collector->>Procfs: read /proc/loadavg
  Collector->>Procfs: read /proc/meminfo
  Collector->>Procfs: read /proc/net/dev
  Collector-->>CLI: MetricSnapshot
  CLI->>Analysis: analyze(snapshot)
  Analysis->>Alerts: evaluate(findings)
  CLI-->>User: JSON, CSV, Markdown, or alert stream
```
