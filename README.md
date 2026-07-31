# KernelScope

[![CI](https://github.com/Kushankp/KernelScope-Linux-Performance-Scheduling-Observatory/actions/workflows/ci.yml/badge.svg)](https://github.com/Kushankp/KernelScope-Linux-Performance-Scheduling-Observatory/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](CMakeLists.txt)

KernelScope is a Linux performance and scheduling observatory for systems engineers. It collects operating-system metrics directly from kernel interfaces, builds analyzable snapshots of scheduler and resource behavior, and provides the foundation for regression detection, alerting, benchmarking, reporting, and dashboard visualization.

This repository is structured as a production-grade open-source diagnostics platform, not a demo application. The current implementation includes collectors, process-table scanning, scheduler signal analysis, regression detection, alerts, timeline storage, reporting, benchmarking, profiling summaries, a plugin registry, a thread pool, C++ tests, Python dashboard tooling, CI, and documentation.

## Current Capabilities

- Modern CMake project with C++20 targets.
- Dependency management through CMake `FetchContent`.
- CLI11 command surface for the planned `kernelscope` workflows.
- spdlog-based diagnostic logging.
- RAII-oriented metrics collector interface.
- Linux procfs snapshot collector for `/proc/stat`, `/proc/loadavg`, `/proc/meminfo`, and `/proc/net/dev`.
- Process table scanner for `/proc/[pid]/status` metadata, thread counts, and zombie detection.
- Scheduler analyzer for runnable-task saturation and context-switch deltas.
- Regression detector for memory, load, and context-switch regressions.
- Alert engine with severity mapping.
- In-memory timeline with bounded retention and thread-safe access.
- JSON, CSV, and Markdown report writers.
- Benchmark runner for collector throughput and latency measurements.
- Profiling summary API for workload snapshots.
- Plugin registry for future exporters and analysis extensions.
- Thread pool for concurrent collection, analysis, reporting, and benchmarking work.
- Python dashboard renderer for JSONL session playback with Plotly charts.
- GoogleTest unit test setup with procfs fixture coverage.
- GitHub Actions CI for configure, build, and tests.
- Documentation skeleton for architecture and developer workflows.

## Architecture

KernelScope separates collection, analysis, reporting, and presentation behind narrow interfaces:

```text
CLI/API
  |
  v
Application Commands
  |
  v
Collector Interfaces ---> Kernel Interfaces (/proc, /sys, schedstat, PSI)
  |
  v
Metric Snapshots
  |
  +--> Scheduler Analysis
  +--> Regression Detection
  +--> Alert Evaluation
  +--> Timeline Storage
  +--> Benchmarking
  +--> Reports and Dashboards
```

The collector contract and concrete procfs/process scanners feed value-type snapshots. Analysis modules operate on those snapshots, keeping live kernel access isolated from diagnostics logic.

## Repository Layout

```text
.
├── CMakeLists.txt
├── cmake/
├── config/
├── docs/
├── include/kernelscope/
├── python/dashboard/
├── sample_data/
├── scripts/
├── src/
├── tests/
└── .github/
```

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## CLI

```bash
./build/kernelscope version
./build/kernelscope snapshot
./build/kernelscope analyze
./build/kernelscope alerts
./build/kernelscope report
./build/kernelscope benchmark --iterations 100
./build/kernelscope monitor --samples 5 --interval-ms 1000
```

The `snapshot` command returns a JSON summary of collected kernel metrics. Report and alert commands derive higher-level diagnostics from the same snapshot pipeline.

## Dashboard

```bash
cd python/dashboard
python3 -m kernelscope_dashboard ../../sample_data/session.jsonl dashboard.html
python3 -m pytest
```

## Development Standards

- C++20 with RAII, const correctness, move-aware APIs, and explicit ownership.
- No global mutable state in core code.
- Dependency injection through interfaces for collectors and future analyzers.
- GoogleTest for C++ unit and integration tests.
- pytest is reserved for Python dashboard and reporting components in later milestones.
- clang-format and clang-tidy configuration are included for consistent review.

## Documentation

- [Architecture](docs/architecture.md)
- [Developer Guide](docs/developer-guide.md)
- [User Guide](docs/user-guide.md)
- [API Reference](docs/api-reference.md)
- [Benchmark Report](docs/benchmark-report.md)
- [Performance Report](docs/performance-report.md)
- [Roadmap](docs/roadmap.md)
- [Contributing](CONTRIBUTING.md)

## License

KernelScope is released under the MIT License.
