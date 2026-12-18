#!/usr/bin/env python3
"""Create charts from actual Adaptive Cache Engine CSV run results."""

import argparse
import csv
import os
import sys
from collections import defaultdict
from statistics import mean

try:
    import matplotlib.pyplot as plt
except ImportError:
    print("matplotlib is required. Install it with: sudo apt install python3-matplotlib")
    sys.exit(1)

ALGORITHMS = ["FIFO", "LRU", "ADAPTIVE"]
WORKLOADS = ["Repeated Hot Set", "Sequential Scan", "Changing Hot Set"]

REQUIRED_COLUMNS = {
    "Workload_Name",
    "Algorithm_Name",
    "Cache_Capacity_Entries",
    "Hit_Rate_Percent",
    "Adaptive_Policy_Switches_Count",
}


def load_rows(csv_path):
    if not os.path.isfile(csv_path):
        raise FileNotFoundError(f"CSV file not found: {csv_path}")

    with open(csv_path, "r", newline="", encoding="utf-8-sig") as file:
        reader = csv.DictReader(file)
        missing = REQUIRED_COLUMNS - set(reader.fieldnames or [])
        if missing:
            raise ValueError(
                "CSV columns do not match the detailed format. Missing: "
                + ", ".join(sorted(missing))
            )

        rows = []
        for line_number, row in enumerate(reader, start=2):
            try:
                rows.append({
                    "workload": row["Workload_Name"].strip(),
                    "algorithm": row["Algorithm_Name"].strip().upper(),
                    "capacity": int(row["Cache_Capacity_Entries"]),
                    "hit_rate": float(row["Hit_Rate_Percent"]),
                    "switches": int(row["Adaptive_Policy_Switches_Count"]),
                })
            except (TypeError, ValueError) as error:
                raise ValueError(f"Invalid numeric data at CSV line {line_number}: {error}") from error

    if not rows:
        raise ValueError("CSV contains only a header; run the C++ experiments first.")
    return rows


def aggregate(rows):
    # Average repeated executions of the same workload, capacity and policy.
    hit_values = defaultdict(list)
    switch_values = defaultdict(list)
    for row in rows:
        key = (row["workload"], row["capacity"], row["algorithm"])
        hit_values[key].append(row["hit_rate"])
        if row["algorithm"] == "ADAPTIVE":
            switch_values[(row["workload"], row["capacity"])].append(row["switches"])

    hit_means = {key: mean(values) for key, values in hit_values.items()}
    switch_means = {key: mean(values) for key, values in switch_values.items()}
    capacities = sorted({row["capacity"] for row in rows})
    workloads = [name for name in WORKLOADS if any(row["workload"] == name for row in rows)]
    return hit_means, switch_means, capacities, workloads


def save_algorithm_comparison(hit_means, workloads, capacity, output_dir):
    present = [w for w in workloads if any((w, capacity, a) in hit_means for a in ALGORITHMS)]
    if not present:
        print(f"[SKIP] No rows at cache capacity {capacity}; algorithm comparison chart skipped.")
        return

    x = list(range(len(present)))
    width = 0.24
    fig, ax = plt.subplots(figsize=(10, 6))
    for index, algorithm in enumerate(ALGORITHMS):
        values = [hit_means.get((workload, capacity, algorithm), float("nan")) for workload in present]
        offsets = [position + (index - 1) * width for position in x]
        ax.bar(offsets, values, width=width, label=algorithm)

    ax.set_title(f"Hit Rate Comparison by Workload (Cache Capacity = {capacity})")
    ax.set_xlabel("Workload")
    ax.set_ylabel("Hit Rate (%)")
    ax.set_ylim(0, 100)
    ax.set_xticks(x)
    ax.set_xticklabels(present, rotation=10, ha="right")
    ax.grid(axis="y", alpha=0.25)
    ax.legend()
    fig.tight_layout()
    path = os.path.join(output_dir, f"01_algorithm_comparison_capacity_{capacity}.png")
    fig.savefig(path, dpi=160)
    plt.close(fig)
    print(f"Created: {path}")


def save_capacity_charts(hit_means, workloads, capacities, output_dir):
    for workload in workloads:
        available = [
            capacity for capacity in capacities
            if any((workload, capacity, algorithm) in hit_means for algorithm in ALGORITHMS)
        ]
        if not available:
            continue

        fig, ax = plt.subplots(figsize=(8, 5))
        for algorithm in ALGORITHMS:
            values = [hit_means.get((workload, capacity, algorithm), float("nan"))
                      for capacity in available]
            ax.plot(available, values, marker="o", linewidth=2, label=algorithm)

        ax.set_title(f"Hit Rate vs Cache Capacity - {workload}")
        ax.set_xlabel("Cache Capacity (entries)")
        ax.set_ylabel("Hit Rate (%)")
        ax.set_ylim(0, 100)
        ax.set_xticks(available)
        ax.grid(True, alpha=0.25)
        ax.legend()
        fig.tight_layout()
        safe_name = workload.lower().replace(" ", "_")
        path = os.path.join(output_dir, f"02_hit_rate_vs_capacity_{safe_name}.png")
        fig.savefig(path, dpi=160)
        plt.close(fig)
        print(f"Created: {path}")


def save_adaptive_switch_chart(switch_means, workloads, capacities, output_dir):
    fig, ax = plt.subplots(figsize=(8, 5))
    plotted = False
    for workload in workloads:
        available = [capacity for capacity in capacities
                     if (workload, capacity) in switch_means]
        if not available:
            continue
        values = [switch_means[(workload, capacity)] for capacity in available]
        ax.plot(available, values, marker="o", linewidth=2, label=workload)
        plotted = True

    if not plotted:
        plt.close(fig)
        print("[SKIP] No Adaptive policy-switch data; switch chart skipped.")
        return

    ax.set_title("Adaptive Policy Switches vs Cache Capacity")
    ax.set_xlabel("Cache Capacity (entries)")
    ax.set_ylabel("Average Policy Switches")
    ax.set_xticks(capacities)
    ax.grid(True, alpha=0.25)
    ax.legend()
    fig.tight_layout()
    path = os.path.join(output_dir, "03_adaptive_policy_switches.png")
    fig.savefig(path, dpi=160)
    plt.close(fig)
    print(f"Created: {path}")


def save_workload_heatmap(hit_means, workloads, capacity, output_dir):
    present = [w for w in workloads if any((w, capacity, a) in hit_means for a in ALGORITHMS)]
    if not present:
        print(f"[SKIP] No rows at cache capacity {capacity}; workload heatmap skipped.")
        return

    matrix = []
    for algorithm in ALGORITHMS:
        matrix.append([hit_means.get((workload, capacity, algorithm), float("nan"))
                       for workload in present])

    fig, ax = plt.subplots(figsize=(9, 4.8))
    image = ax.imshow(matrix, aspect="auto", vmin=0, vmax=100)
    ax.set_title(f"Workload Comparison by Algorithm (Capacity = {capacity})")
    ax.set_xlabel("Workload")
    ax.set_ylabel("Algorithm")
    ax.set_xticks(range(len(present)))
    ax.set_xticklabels(present, rotation=10, ha="right")
    ax.set_yticks(range(len(ALGORITHMS)))
    ax.set_yticklabels(ALGORITHMS)

    for row_index, values in enumerate(matrix):
        for col_index, value in enumerate(values):
            if value == value:  # excludes NaN
                ax.text(col_index, row_index, f"{value:.2f}%", ha="center", va="center")

    fig.colorbar(image, ax=ax, label="Hit Rate (%)")
    fig.tight_layout()
    path = os.path.join(output_dir, f"04_workload_comparison_capacity_{capacity}.png")
    fig.savefig(path, dpi=160)
    plt.close(fig)
    print(f"Created: {path}")


def main():
    parser = argparse.ArgumentParser(
        description="Plot charts from real Adaptive Cache Engine CSV results."
    )
    parser.add_argument("--csv", default="results/workload_results_full.csv",
                        help="Path to the detailed CSV file")
    parser.add_argument("--output-dir", default="results/charts",
                        help="Directory where chart PNG files are saved")
    parser.add_argument("--capacity", type=int, default=4,
                        help="Capacity used for the fixed-capacity comparison charts")
    args = parser.parse_args()

    rows = load_rows(args.csv)
    hit_means, switch_means, capacities, workloads = aggregate(rows)
    os.makedirs(args.output_dir, exist_ok=True)

    print(f"Loaded {len(rows)} real result rows from: {args.csv}")
    print(f"Found workloads: {', '.join(workloads)}")
    print(f"Found cache capacities: {', '.join(map(str, capacities))}")

    save_algorithm_comparison(hit_means, workloads, args.capacity, args.output_dir)
    save_capacity_charts(hit_means, workloads, capacities, args.output_dir)
    save_adaptive_switch_chart(switch_means, workloads, capacities, args.output_dir)
    save_workload_heatmap(hit_means, workloads, args.capacity, args.output_dir)

    print("\nChart generation finished. All charts use values read from the CSV file.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError) as error:
        print(f"ERROR: {error}", file=sys.stderr)
        sys.exit(1)
