# AI-assisted implementation using OpenAI ChatGPT.

import csv
import statistics

groups = {}

# Load the raw benchmark results.
with open("results/benchmark.csv", newline="") as file:
    reader = csv.DictReader(file)

    for row in reader:
        key = (row["workload"], row["policy"])

        if key not in groups:
            groups[key] = []

        groups[key].append(row)

# Generate summary statistics for each configuration.
with open("results/benchmark_summary.csv", "w", newline="") as file:
    writer = csv.writer(file)

    writer.writerow([
        "workload",
        "policy",
        "runs",
        "avg_waiting",
        "avg_turnaround",
        "avg_response",
        "max_waiting",
        "throughput",
        "context_switches",
        "simulation_time",
        "min_runtime_ms",
        "median_runtime_ms",
        "max_runtime_ms",
        "stddev_runtime_ms"
    ])

    for (workload, policy), rows in groups.items():

        runtimes = [
            float(row["runtime_ms"]) for row in rows
        ]

        first = rows[0]

        writer.writerow([
            workload,
            policy,
            len(rows),
            first["avg_waiting"],
            first["avg_turnaround"],
            first["avg_response"],
            first["max_waiting"],
            first["throughput"],
            first["context_switches"],
            first["simulation_time"],
            f"{min(runtimes):.3f}",
            f"{statistics.median(runtimes):.3f}",
            f"{max(runtimes):.3f}",
            f"{statistics.stdev(runtimes):.3f}"
        ])

print("Benchmark summary completed.")
print("Configurations summarized:", len(groups))
print("Saved to results/benchmark_summary.csv")