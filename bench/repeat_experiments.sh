#!/bin/bash
# AI assistance: ChatGPT assisted with this experiment script.

set -e

mkdir -p results
make

# Repeat quantum sweep five times.
for run in 1 2 3 4 5; do
    bash bench/quantum_sweep.sh
    cp results/quantum_sweep.csv \
        "results/quantum_sweep_run_${run}.csv"
done

# Repeat lottery experiment with different seeds.
for seed in 42 43 44 45 46; do
    ./lottery 100000 "$seed" \
        > "results/lottery_seed_${seed}.txt"
done

# Repeat starvation demonstration.
for run in 1 2 3 4 5; do
    echo "Run $run"
    ./scheduler workloads/starvation.txt priority \
        | grep "Maximum waiting"
    ./scheduler workloads/starvation.txt aging \
        | grep "Maximum waiting"
done > results/starvation_repeated.txt

echo "Repeated experiments completed."