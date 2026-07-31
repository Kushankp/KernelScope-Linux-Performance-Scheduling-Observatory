# KernelScope Dashboard

The dashboard package renders KernelScope JSONL metric sessions into a self-contained HTML page with Plotly charts for load, memory utilization, and context switches.

```bash
cd python/dashboard
python3 -m kernelscope_dashboard ../../sample_data/session.jsonl dashboard.html
python3 -m pytest
```
