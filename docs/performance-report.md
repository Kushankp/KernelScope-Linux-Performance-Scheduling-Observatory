# Performance Report

## Design Targets

- Low allocation rate in hot collector paths.
- Value-type snapshots for predictable ownership.
- Interface-driven collectors for fixture replay and future kernel interfaces.
- Bounded in-memory timelines to prevent unbounded growth.
- Concurrent execution through a fixed-size thread pool.

## Current Risk Areas

- CMake dependency downloads require network access on a clean machine.
- The local development environment used for this commit did not have CMake installed, so CI is the authoritative build check.
- Live procfs behavior varies across Linux kernel versions; tests use deterministic fixtures for parser behavior.
