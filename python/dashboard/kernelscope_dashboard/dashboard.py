from __future__ import annotations

from dataclasses import dataclass
import json
from pathlib import Path
from typing import Iterable


@dataclass(frozen=True)
class MetricPoint:
    cpu_total_jiffies: int
    context_switches: int
    processes_created: int
    load_1m: float
    memory_utilization_percent: float
    network_interfaces: int


def load_jsonl(path: Path) -> list[MetricPoint]:
    points: list[MetricPoint] = []
    for line in path.read_text(encoding="utf-8").splitlines():
        if not line.strip():
            continue
        payload = json.loads(line)
        points.append(
            MetricPoint(
                cpu_total_jiffies=int(payload["cpu_total_jiffies"]),
                context_switches=int(payload["context_switches"]),
                processes_created=int(payload["processes_created"]),
                load_1m=float(payload["load_1m"]),
                memory_utilization_percent=float(payload["memory_utilization_percent"]),
                network_interfaces=int(payload["network_interfaces"]),
            )
        )
    return points


def render_html(points: Iterable[MetricPoint], title: str = "KernelScope Session") -> str:
    series = list(points)
    x_axis = list(range(len(series)))
    load = [point.load_1m for point in series]
    memory = [point.memory_utilization_percent for point in series]
    context_switches = [point.context_switches for point in series]
    payload = {
        "x": x_axis,
        "load": load,
        "memory": memory,
        "context_switches": context_switches,
    }
    return f"""<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>{title}</title>
  <script src="https://cdn.plot.ly/plotly-2.35.2.min.js"></script>
  <style>
    body {{ margin: 0; background: #101418; color: #e7edf3; font-family: Inter, system-ui, sans-serif; }}
    main {{ max-width: 1180px; margin: 0 auto; padding: 32px; }}
    h1 {{ font-size: 28px; font-weight: 650; }}
    .grid {{ display: grid; grid-template-columns: repeat(auto-fit, minmax(320px, 1fr)); gap: 16px; }}
    .panel {{ border: 1px solid #2b3642; border-radius: 8px; background: #151b22; padding: 16px; }}
    .chart {{ height: 320px; }}
  </style>
</head>
<body>
<main>
  <h1>{title}</h1>
  <section class="grid">
    <div class="panel"><div id="load" class="chart"></div></div>
    <div class="panel"><div id="memory" class="chart"></div></div>
    <div class="panel"><div id="context" class="chart"></div></div>
  </section>
</main>
<script>
const data = {json.dumps(payload)};
const layout = {{ paper_bgcolor: "#151b22", plot_bgcolor: "#151b22", font: {{ color: "#e7edf3" }} }};
Plotly.newPlot("load", [{{ x: data.x, y: data.load, type: "scatter", mode: "lines+markers", name: "load" }}], {{ ...layout, title: "Load Average" }});
Plotly.newPlot("memory", [{{ x: data.x, y: data.memory, type: "scatter", mode: "lines+markers", name: "memory" }}], {{ ...layout, title: "Memory Utilization" }});
Plotly.newPlot("context", [{{ x: data.x, y: data.context_switches, type: "bar", name: "context switches" }}], {{ ...layout, title: "Context Switches" }});
</script>
</body>
</html>
"""
