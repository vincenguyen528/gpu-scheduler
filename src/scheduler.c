// AI-assisted implementation using OpenAI ChatGPT.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JOBS 1000

typedef struct {
    int id;
    int arrival;
    int burst;
    int io;
    int priority;
    int remaining;
    int start;
    int finish;
    int waiting;
    int turnaround;
    int response;
} Job;

// Load jobs from a workload file.
int load_jobs(const char *filename, Job jobs[]) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("Unable to open workload");
        return -1;
    }

    int count = 0;

    while (count < MAX_JOBS &&
           fscanf(file, "%d %d %d %d %d",
                  &jobs[count].id,
                  &jobs[count].arrival,
                  &jobs[count].burst,
                  &jobs[count].io,
                  &jobs[count].priority) == 5) {

        jobs[count].remaining = jobs[count].burst;
        jobs[count].start = -1;
        jobs[count].finish = 0;
        jobs[count].waiting = 0;
        jobs[count].turnaround = 0;
        jobs[count].response = 0;

        count++;
    }

    fclose(file);
    return count;
}

// Display individual and average scheduling metrics.
void print_results(Job jobs[], int count,
                   int time, int switches) {
    double total_waiting = 0;
    double total_turnaround = 0;
    double total_response = 0;

    printf("\nJob\tWaiting\tTurnaround\tResponse\n");

    for (int i = 0; i < count; i++) {
        jobs[i].turnaround = jobs[i].finish - jobs[i].arrival;
        jobs[i].waiting = jobs[i].turnaround - jobs[i].burst;
        jobs[i].response = jobs[i].start - jobs[i].arrival;

        total_waiting += jobs[i].waiting;
        total_turnaround += jobs[i].turnaround;
        total_response += jobs[i].response;

        printf("%d\t%d\t%d\t\t%d\n",
               jobs[i].id,
               jobs[i].waiting,
               jobs[i].turnaround,
               jobs[i].response);
    }

    printf("\nAverage waiting: %.2f\n", total_waiting / count);
    printf("Average turnaround: %.2f\n", total_turnaround / count);
    printf("Average response: %.2f\n", total_response / count);
    printf("Throughput: %.4f jobs/unit\n", (double)count / time);
    printf("Context switches: %d\n", switches);
    printf("Total simulation time: %d\n", time);
}

// Simulate FCFS, SJF, or SRTF scheduling.
void simulate(Job jobs[], int count, const char *policy) {
    int time = 0;
    int completed = 0;
    int current = -1;
    int previous = -1;
    int switches = 0;

    printf("Policy: %s\n", policy);
    printf("Gantt trace:\n");

    while (completed < count) {
        int selected = -1;

        // Non-preemptive policies retain the running job.
        if (current != -1 &&
            jobs[current].remaining > 0 &&
            strcmp(policy, "srtf") != 0) {
            selected = current;
        } else {
            for (int i = 0; i < count; i++) {
                if (jobs[i].arrival > time ||
                    jobs[i].remaining <= 0) {
                    continue;
                }

                if (selected == -1) {
                    selected = i;
                } else if (strcmp(policy, "fcfs") == 0) {
                    if (jobs[i].arrival < jobs[selected].arrival) {
                        selected = i;
                    }
                } else if (strcmp(policy, "sjf") == 0) {
                    if (jobs[i].burst < jobs[selected].burst) {
                        selected = i;
                    }
                } else if (strcmp(policy, "srtf") == 0) {
                    if (jobs[i].remaining <
                        jobs[selected].remaining) {
                        selected = i;
                    }
                }
            }
        }

        if (selected == -1) {
            printf("[%d-%d] IDLE\n", time, time + 1);
            current = -1;
            previous = -1;
            time++;
            continue;
        }

        current = selected;

        if (previous != -1 && previous != current) {
            switches++;
        }

        if (jobs[current].start == -1) {
            jobs[current].start = time;
        }

        printf("[%d-%d] Job %d\n",
               time, time + 1, jobs[current].id);

        jobs[current].remaining--;
        time++;
        previous = current;

        if (jobs[current].remaining == 0) {
            jobs[current].finish = time;
            completed++;
            current = -1;
        }
    }

    print_results(jobs, count, time, switches);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <workload> <policy>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[2], "fcfs") != 0 &&
        strcmp(argv[2], "sjf") != 0 &&
        strcmp(argv[2], "srtf") != 0) {
        printf("Invalid scheduling policy.\n");
        return 1;
    }

    Job jobs[MAX_JOBS];

    int count = load_jobs(argv[1], jobs);

    if (count <= 0) {
        printf("No jobs loaded.\n");
        return 1;
    }

    simulate(jobs, count, argv[2]);

    return 0;
}