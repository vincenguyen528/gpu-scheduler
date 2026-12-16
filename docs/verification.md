# Manual Scheduling Verification

## Five-Job Convoy Workload

The convoy workload contains five jobs with different arrival times and CPU bursts. All jobs have equal priority and no I/O blocking.

| Job | Arrival | CPU Burst |
|---|---:|---:|
| 1 | 0 | 20 |
| 2 | 1 | 3 |
| 3 | 2 | 2 |
| 4 | 3 | 4 |
| 5 | 4 | 1 |

## FCFS Manual Calculation

FCFS executes jobs in arrival order without preemption.

Gantt trace:

```text
0 -- J1 -- 20 -- J2 -- 23 -- J3 -- 25 -- J4 -- 29 -- J5 -- 30
```

| Job | Start | Finish | Waiting | Turnaround | Response |
|---|---:|---:|---:|---:|---:|
| 1 | 0 | 20 | 0 | 20 | 0 |
| 2 | 20 | 23 | 19 | 22 | 19 |
| 3 | 23 | 25 | 21 | 23 | 21 |
| 4 | 25 | 29 | 22 | 26 | 22 |
| 5 | 29 | 30 | 25 | 26 | 25 |

Formulas:

- Turnaround time = Finish time - Arrival time
- Waiting time = Turnaround time - CPU burst
- Response time = First start time - Arrival time
- Throughput = Completed jobs / Total simulation time

Manual results:

- Average waiting time = 87 / 5 = 17.40
- Average turnaround time = 117 / 5 = 23.40
- Average response time = 87 / 5 = 17.40
- Maximum waiting time = 25
- Throughput = 5 / 30 = 0.1667
- Context switches = 4

## Comparison with Simulator

| Metric | Manual | Simulator |
|---|---:|---:|
| Average waiting | 17.40 | 17.40 |
| Average turnaround | 23.40 | 23.40 |
| Average response | 17.40 | 17.40 |
| Maximum waiting | 25 | 25 |
| Throughput | 0.1667 | 0.1667 |
| Context switches | 4 | 4 |
| Total simulation time | 30 | 30 |

All manually calculated metrics match the simulator output.

## Starvation and Aging Verification

The strict priority workload demonstrates prolonged postponement of a low-priority job. Priority aging improves the effective priority of waiting jobs.

| Metric | Strict Priority | Priority Aging |
|---|---:|---:|
| Average waiting | 27.00 | 25.00 |
| Average turnaround | 36.50 | 34.50 |
| Average response | 27.00 | 24.50 |
| Maximum waiting | 90 | 45 |
| Context switches | 9 | 10 |

Priority aging reduces maximum waiting time by 50% for this workload. This demonstrates mitigation of prolonged postponement, rather than a general proof of starvation prevention.

## Automated Verification

The automated correctness test suite completed with 12 passing tests and zero failures.

Raw simulator outputs and benchmark measurements are available in the results directory.

## AI Assistance

ChatGPT assisted with preparing the manual calculations and verification documentation