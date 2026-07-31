# Benchmark Report

KernelScope includes a benchmark runner designed to measure collector latency, collector throughput, analysis throughput, and reporting overhead.

Current benchmark command:

```bash
kernelscope benchmark --iterations 100
```

Output columns:

```text
name,iterations,elapsed_nanoseconds,operations_per_second
```

The benchmark intentionally exercises the same collector path as production commands so it captures parsing and kernel-interface read costs.
