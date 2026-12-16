# GPU Cluster Job Scheduler

## 1. Project Overview

This project implements a discrete-time job scheduling simulator in C11 for CS 4310 Operating Systems at California State Polytechnic University, Pomona.

The simulator compares eight scheduling policies:

- First Come First Served (FCFS)
- Shortest Job First (SJF)
- Shortest Remaining Time First (SRTF)
- Round Robin (RR)
- Multilevel Feedback Queue (MLFQ)
- Strict Priority
- Priority Scheduling with Aging
- Lottery Scheduling

Three workloads are used to evaluate convoy effects, mixed CPU/I/O execution, and starvation.

The simulator reports waiting time, turnaround time, response time, maximum waiting time, throughput, context switches, and Gantt traces.

## 2. Prerequisites

The project was developed and tested using:

- Ubuntu 26.04.1 LTS (WSL2)
- GCC 15.2.0
- GNU Make 4.4.1
- Python 3
- Bash
- Git

Experimental hardware:

- AMD Ryzen 7 8700F
- 8 physical cores and 16 logical processors
- 15 GiB of memory available to WSL2

No external Python packages or physical GPU are required.

## 3. Build Instructions

From the root project directory, run:

```bash
make
```

The Makefile produces two executables:

- `scheduler`: Main scheduling simulator.
- `lottery`: Standalone lottery fairness experiment.

To remove compiled executables:

```bash
make clean
```

## 4. Run Instructions

The scheduler accepts the following arguments:

```bash
./scheduler <workload> <policy> [quantum]
```

Example commands:

```bash
./scheduler workloads/convoy.txt fcfs
./scheduler workloads/convoy.txt sjf
./scheduler workloads/convoy.txt srtf
./scheduler workloads/convoy.txt rr 4
./scheduler workloads/convoy.txt mlfq
./scheduler workloads/starvation.txt priority
./scheduler workloads/starvation.txt aging
./scheduler workloads/mixed.txt lottery
```

The default Round Robin quantum is 4. MLFQ uses three queues with quanta of 2, 4, and 8.

Each workload file contains five integer fields per job:

```text
job_id arrival_time cpu_burst io_burst priority
```

Lower numerical priority values indicate higher priority under strict priority scheduling. Under lottery scheduling, the priority field represents the number of tickets.

Jobs with I/O block halfway through their CPU execution. The I/O model assumes that jobs requiring I/O have at least two CPU execution units.

SJF and SRTF use remaining total CPU execution time when selecting jobs.

## 5. Reproduce Experimental Results

Run the automated correctness tests:

```bash
bash tests/test_scheduler.sh
```

Run the Round Robin quantum sweep:

```bash
bash bench/quantum_sweep.sh
```

Run the main benchmark:

```bash
bash bench/benchmark.sh
```

Generate benchmark summary statistics:

```bash
python3 bench/summarize.py
```

Run the standalone lottery fairness experiment:

```bash
./lottery 100000
```

The benchmark evaluates eight policies across three workloads with five repetitions per configuration, producing 120 measurements.

The lottery experiments use a fixed random seed of 42 for reproducibility.

### Experimental Results

The `results/` directory contains:

- Raw benchmark measurements
- Benchmark summary statistics
- Round Robin quantum sweep results
- Automated correctness test results
- Lottery fairness results
- Representative Gantt traces
- Experimental system specifications

### Starvation Demonstration

Strict priority scheduling demonstrates prolonged postponement of a low-priority job.

```bash
./scheduler workloads/starvation.txt priority
```

Priority aging mitigates this behavior by improving the effective priority of waiting jobs.

```bash
./scheduler workloads/starvation.txt aging
```

In the supplied workload, aging reduces maximum waiting time from 90 to 45 simulation units.

### Limitations

This project simulates a single shared execution resource rather than a physical GPU cluster. Context switches are counted but do not introduce simulated execution delays.

Program runtime measurements include process startup, output capture, and shell timing overhead. The measurements were collected in WSL2 and should not be interpreted as physical GPU performance.

### AI Assistance Disclosure

OpenAI ChatGPT was used to assist with implementation, testing scripts, benchmarking scripts, debugging, and documentation. AI-assisted source files include attribution comments. Compilation, execution, and experimental data collection were performed on the development machine.

### License

This project is distributed under the MIT License.