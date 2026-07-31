from pathlib import Path

from kernelscope_dashboard import load_jsonl, render_html


def test_loads_jsonl_and_renders_html(tmp_path: Path) -> None:
    input_file = tmp_path / "metrics.jsonl"
    input_file.write_text(
        '{"cpu_total_jiffies":10,"context_switches":20,"processes_created":1,'
        '"load_1m":0.5,"memory_utilization_percent":25.0,"network_interfaces":2}\n',
        encoding="utf-8",
    )

    points = load_jsonl(input_file)
    html = render_html(points)

    assert len(points) == 1
    assert "Plotly.newPlot" in html
    assert "KernelScope Session" in html
