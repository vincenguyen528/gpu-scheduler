#!/usr/bin/env bash
# AI-assisted implementation using OpenAI ChatGPT.

set -euo pipefail

mkdir -p results/traces

output="results/benchmark.csv"

echo "workload,policy,run,avg_waiting,avg_turnaround,avg_response,max_waiting,throughput,context_switches,simulation_time,runtime_ms" > "$output"

for workload in convoy mixed starvation; do

    for policy in fcfs sjf srtf rr mlfq priority aging lottery; do

        echo "Benchmarking $workload - $policy"

        for run in $(seq 1 5); do

            start=$(date +%s%N)

            result=$(./scheduler "workloads/$workload.txt" "$policy" 4)

            end=$(date +%s%N)

            runtime=$(awk -v ns="$((end - start))" \
                'BEGIN {printf "%.3f", ns / 1000000}')

            waiting=$(echo "$result" |
                awk '/^Average waiting:/ {print $3}')

            turnaround=$(echo "$result" |
                awk '/^Average turnaround:/ {print $3}')

            response=$(echo "$result" |
                awk '/^Average response:/ {print $3}')

            max_waiting=$(echo "$result" |
                awk '/^Maximum waiting:/ {print $3}')

            throughput=$(echo "$result" |
                awk '/^Throughput:/ {print $2}')

            switches=$(echo "$result" |
                awk '/^Context switches:/ {print $3}')

            simulation_time=$(echo "$result" |
                awk '/^Total simulation time:/ {print $4}')

            echo "$workload,$policy,$run,$waiting,$turnaround,$response,$max_waiting,$throughput,$switches,$simulation_time,$runtime" >> "$output"

            # Save one representative trace per configuration.
            if [ "$run" -eq 1 ]; then
                echo "$result" > "results/traces/${workload}_${policy}.txt"
            fi

        done
    done
done

echo
echo "Benchmark completed."
echo "Results saved to $output"