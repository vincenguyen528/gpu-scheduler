#!/usr/bin/env bash
# AI-assisted implementation using OpenAI ChatGPT.

set -euo pipefail

mkdir -p results

output="results/quantum_sweep.csv"

echo "workload,quantum,avg_waiting,avg_turnaround,avg_response,context_switches" > "$output"

for workload in convoy mixed starvation; do
    for quantum in $(seq 1 20); do

        result=$(./scheduler "workloads/$workload.txt" rr "$quantum")

        waiting=$(echo "$result" | awk '/^Average waiting:/ {print $3}')
        turnaround=$(echo "$result" | awk '/^Average turnaround:/ {print $3}')
        response=$(echo "$result" | awk '/^Average response:/ {print $3}')
        switches=$(echo "$result" | awk '/^Context switches:/ {print $3}')

        echo "$workload,$quantum,$waiting,$turnaround,$response,$switches" >> "$output"

    done
done

echo "Quantum sweep completed."
echo "Results saved to $output"

for workload in convoy mixed starvation; do
    echo
    echo "Best quantum for $workload:"

    awk -F, -v w="$workload" '$1 == w' "$output" |
        sort -t, -k3,3n -k2,2n |
        head -n 1
done