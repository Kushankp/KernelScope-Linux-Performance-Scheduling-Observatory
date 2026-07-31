from __future__ import annotations

import argparse
from pathlib import Path

from .dashboard import load_jsonl, render_html


def main() -> int:
    parser = argparse.ArgumentParser(description="Render a KernelScope HTML dashboard")
    parser.add_argument("input", type=Path, help="JSONL metrics input")
    parser.add_argument("output", type=Path, help="HTML output")
    parser.add_argument("--title", default="KernelScope Session")
    args = parser.parse_args()

    points = load_jsonl(args.input)
    args.output.write_text(render_html(points, args.title), encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
