# User Guide

## Snapshot

Collect a single point-in-time metrics snapshot:

```bash
kernelscope snapshot
```

The command emits JSON with CPU jiffies, context switches, process creation count, one-minute load average, memory utilization, and network interface count.

## Monitor

Collect a short timeline:

```bash
kernelscope monitor --samples 10 --interval-ms 500
```

Each sample is emitted as JSONL so it can be redirected into replay or dashboard tooling.

## Analyze and Alerts

```bash
kernelscope analyze
kernelscope alerts
```

Analysis emits severity, category, message, observed value, and threshold. Alerts convert findings into operational alert records.

## Reports

```bash
kernelscope report > report.md
```

Reports summarize the current snapshot and alert state in Markdown.

## Benchmark

```bash
kernelscope benchmark --iterations 100
```

Benchmarks report operation name, iteration count, elapsed nanoseconds, and operations per second.

## Dashboard

```bash
python3 -m kernelscope_dashboard sample_data/session.jsonl dashboard.html
```

The dashboard renders load, memory, and context-switch timelines.
