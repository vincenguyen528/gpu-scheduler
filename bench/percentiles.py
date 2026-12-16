# AI assistance: ChatGPT assisted with this analysis script.

import csv
import math
import subprocess

workloads = ["convoy", "mixed", "starvation"]

policies = [
    "fcfs", "sjf", "srtf", "rr",
    "mlfq", "priority", "aging", "lottery"
]


def percentile(values, percent):
    values = sorted(values)
    index = math.ceil(percent / 100 * len(values)) - 1
    return values[max(0, index)]


with open("results/latency_percentiles.csv", "w",
          newline="") as file:

    writer = csv.writer(file)

    writer.writerow([
        "workload", "policy", "jobs",
        "response_p50", "response_p95", "response_p99",
        "turnaround_p50", "turnaround_p95",
        "turnaround_p99"
    ])

    for workload in workloads:
        for policy in policies:
            responses = []
            turnarounds = []

            for run in range(5):
                output = subprocess.check_output(
                    [
                        "./scheduler",
                        f"workloads/{workload}.txt",
                        policy,
                        "4"
                    ],
                    text=True
                )

                for line in output.splitlines():
                    fields = line.split()

                    if len(fields) == 4 and all(
                        field.isdigit() for field in fields
                    ):
                        turnarounds.append(int(fields[2]))
                        responses.append(int(fields[3]))

            if not responses:
                raise RuntimeError("No job metrics found")

            writer.writerow([
                workload,
                policy,
                len(responses),
                percentile(responses, 50),
                percentile(responses, 95),
                percentile(responses, 99),
                percentile(turnarounds, 50),
                percentile(turnarounds, 95),
                percentile(turnarounds, 99)
            ])

print("Latency percentile analysis completed.")