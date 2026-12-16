#!/usr/bin/env python3
# Copyright 2026 Citra Emulator Project / Azahar Emulator Project
# Licensed under GPLv3 or any later version
# Refer to the LICENSE.txt file included.

"""Summarize a PerfStats frame-time CSV produced by record_frame_times.

The input file contains one frame time per line, in milliseconds. The report
contains the average FPS, frame-time percentiles and the 1% / 0.1% low FPS
used by the Beta 2 performance protocol (docs/performance.md).
"""

import argparse
import json
import math
import statistics
import sys
from pathlib import Path


def read_frame_times(path: Path) -> list[float]:
    values: list[float] = []
    with path.open("r", encoding="utf-8") as csv_file:
        for line_number, raw_line in enumerate(csv_file, start=1):
            line = raw_line.strip()
            if not line:
                continue
            try:
                value = float(line)
            except ValueError:
                raise SystemExit(f"{path}:{line_number}: invalid frame time: {line!r}")
            if not math.isfinite(value) or value <= 0.0:
                raise SystemExit(f"{path}:{line_number}: frame time must be positive: {line!r}")
            values.append(value)
    if not values:
        raise SystemExit(f"{path}: no frame times found")
    return values


def percentile(sorted_values: list[float], percent: float) -> float:
    """Linear-interpolated percentile (the same definition used by NumPy)."""
    if len(sorted_values) == 1:
        return sorted_values[0]
    rank = (len(sorted_values) - 1) * (percent / 100.0)
    lower = math.floor(rank)
    upper = math.ceil(rank)
    if lower == upper:
        return sorted_values[lower]
    fraction = rank - lower
    return sorted_values[lower] + (sorted_values[upper] - sorted_values[lower]) * fraction


def low_fps(sorted_values: list[float], fraction: float) -> float:
    count = max(1, math.ceil(len(sorted_values) * fraction))
    worst = sorted_values[-count:]
    return 1000.0 / statistics.fmean(worst)


def select_frames(
    values: list[float],
    skip_frames: int,
    trim_tail_frames: int,
    last_seconds: float | None,
    last_frames: int | None,
) -> list[float]:
    if skip_frames:
        values = values[skip_frames:]
    if trim_tail_frames:
        values = values[:-trim_tail_frames] if trim_tail_frames < len(values) else []
    if last_seconds is not None:
        budget_ms = last_seconds * 1000.0
        selected: list[float] = []
        total_ms = 0.0
        for frame_time in reversed(values):
            if selected and total_ms + frame_time > budget_ms:
                break
            selected.append(frame_time)
            total_ms += frame_time
        values = list(reversed(selected))
    if last_frames is not None:
        values = values[-last_frames:]
    if not values:
        raise SystemExit("no frames left after applying the selection options")
    return values


def build_report(
    label: str, total_frames: int, frame_times: list[float]
) -> dict[str, float | int | str]:
    sorted_times = sorted(frame_times)
    total_ms = sum(frame_times)
    mean_ms = statistics.fmean(frame_times)
    return {
        "label": label,
        "total_frames": total_frames,
        "frames": len(frame_times),
        "recorded_seconds": total_ms / 1000.0,
        "mean_fps": 1000.0 / mean_ms,
        "one_percent_low_fps": low_fps(sorted_times, 0.01),
        "point_one_percent_low_fps": low_fps(sorted_times, 0.001),
        "mean_frame_ms": mean_ms,
        "p50_ms": percentile(sorted_times, 50.0),
        "p95_ms": percentile(sorted_times, 95.0),
        "p99_ms": percentile(sorted_times, 99.0),
        "min_ms": sorted_times[0],
        "max_ms": sorted_times[-1],
        "stdev_ms": statistics.stdev(frame_times) if len(frame_times) > 1 else 0.0,
    }


def print_text_report(report: dict[str, float | int | str]) -> None:
    print(f"label: {report['label']}")
    print(f"frames: {report['frames']} of {report['total_frames']}")
    print(f"recorded_seconds: {report['recorded_seconds']:.3f}")
    print(f"mean_fps: {report['mean_fps']:.2f}")
    print(f"1%_low_fps: {report['one_percent_low_fps']:.2f}")
    print(f"0.1%_low_fps: {report['point_one_percent_low_fps']:.2f}")
    print(f"mean_frame_ms: {report['mean_frame_ms']:.3f}")
    print(f"p50_ms: {report['p50_ms']:.3f}")
    print(f"p95_ms: {report['p95_ms']:.3f}")
    print(f"p99_ms: {report['p99_ms']:.3f}")
    print(f"min_ms: {report['min_ms']:.3f}")
    print(f"max_ms: {report['max_ms']:.3f}")
    print(f"stdev_ms: {report['stdev_ms']:.3f}")


def parse_args(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Summarize a PerfStats frame-time CSV.",
        epilog=(
            "The CSV must contain one positive frame time per line, in milliseconds, "
            "as written by the record_frame_times setting."
        ),
    )
    parser.add_argument("csv", type=Path, help="frame-time CSV to analyze")
    parser.add_argument("--label", default=None, help="label included in the report")
    parser.add_argument(
        "--skip-frames",
        type=int,
        default=0,
        metavar="N",
        help="drop the first N frames (warmup)",
    )
    parser.add_argument(
        "--trim-tail-frames",
        type=int,
        default=0,
        metavar="N",
        help="drop the last N frames (shutdown)",
    )
    selection = parser.add_mutually_exclusive_group()
    selection.add_argument(
        "--last-seconds",
        type=float,
        default=None,
        metavar="S",
        help="keep only the last S seconds of recorded frame time",
    )
    selection.add_argument(
        "--last-frames",
        type=int,
        default=None,
        metavar="N",
        help="keep only the last N frames (deterministic movie window)",
    )
    parser.add_argument("--json", action="store_true", help="print a JSON report")
    args = parser.parse_args(argv)
    if args.skip_frames < 0:
        parser.error("--skip-frames must be zero or positive")
    if args.trim_tail_frames < 0:
        parser.error("--trim-tail-frames must be zero or positive")
    if args.last_seconds is not None and args.last_seconds <= 0:
        parser.error("--last-seconds must be positive")
    if args.last_frames is not None and args.last_frames <= 0:
        parser.error("--last-frames must be positive")
    return args


def main(argv: list[str]) -> int:
    args = parse_args(argv)
    values = read_frame_times(args.csv)
    selected = select_frames(
        values, args.skip_frames, args.trim_tail_frames, args.last_seconds, args.last_frames
    )
    label = args.label if args.label is not None else args.csv.stem
    report = build_report(label, len(values), selected)
    if args.json:
        print(json.dumps(report, indent=2, ensure_ascii=False))
    else:
        print_text_report(report)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
