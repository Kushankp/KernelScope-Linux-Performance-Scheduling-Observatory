# KernelScope

[![CI](https://github.com/Kushankp/KernelScope-Linux-Performance-Scheduling-Observatory/actions/workflows/ci.yml/badge.svg)](https://github.com/Kushankp/KernelScope-Linux-Performance-Scheduling-Observatory/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](CMakeLists.txt)

KernelScope is a Linux performance and scheduling observatory for systems engineers. It collects operating-system metrics directly from kernel interfaces, builds analyzable snapshots of scheduler and resource behavior, and provides the foundation for regression detection, alerting, benchmarking, reporting, and dashboard visualization.

This repository is structured as a production-grade open-source diagnostics platform, not a demo application. Milestone 1 establishes the architecture, build system, dependency management, CLI surface, logging, collector interfaces, tests, CI, and documentation baseline.

## Current Capabilities

- Modern CMake project with C++20 targets.
- Dependency management through CMake `FetchContent`.
- CLI11 command surface for the planned `kernelscope` workflows.
- spdlog-based diagnostic logging.
- RAII-oriented metrics collector interface.
- Linux procfs snapshot collector for `/proc/stat`, `/proc/loadavg`, `/proc/meminfo`, and `/proc/net/dev`.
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
  +--> Reports and Dashboards
```

Milestone 1 includes the collector contract and a concrete procfs collector. Later milestones will add scheduler analysis, regression detectors, alert policies, historical storage, benchmarking, and Python dashboards.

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
./build/kernelscope --proc-root tests/fixtures/proc snapshot
```

The `snapshot` command returns a JSON summary of collected kernel metrics. Other top-level commands are registered in Milestone 1 so their contracts are stable before feature implementation.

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
- [Roadmap](docs/roadmap.md)
- [Contributing](CONTRIBUTING.md)

## License

KernelScope is released under the MIT License.
