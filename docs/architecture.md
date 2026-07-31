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
  Snapshot --> Analysis[Analysis Engines]
  Snapshot --> Timeline[Timeline Store]
  Analysis --> Alerts[Alert Engine]
  Analysis --> Reports[Reports]
  Timeline --> Dashboard[Python Dashboard]
```

## Milestone 1 Boundaries

Milestone 1 implements:

- `kernelscope::collector::IMetricsCollector`
- `kernelscope::collector::ProcfsMetricsCollector`
- `kernelscope::core::MetricSnapshot`
- CLI command registration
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
  CLI-->>User: JSON summary
```
