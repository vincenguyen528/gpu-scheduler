
/* AI-assisted implementation using OpenAI ChatGPT. */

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

    int blocked_until;
    int io_done;
    int ready;
    int queue_order;
    int level;
    int slice;
} Job;

// Load jobs from the workload file.
int load_jobs(const char *filename, Job jobs[]) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("Unable to open workload");
        return -1;
    }

    int count = 0;

    while (count < MAX_JOBS) {
        Job job = {0};

        int fields = fscanf(file, "%d %d %d %d %d",
                            &job.id, &job.arrival,
                            &job.burst, &job.io,
                            &job.priority);

        if (fields == EOF) {
            break;
        }

        if (fields != 5 || job.burst <= 0 ||
            job.arrival < 0 || job.io < 0 ||
            job.priority < 1) {
            fclose(file);
            return -1;
        }

        job.remaining = job.burst;
        job.start = -1;
        job.finish = -1;
        job.blocked_until = -1;

        jobs[count++] = job;
    }

    fclose(file);
    return count;
}

// Calculate the priority after applying aging.
int effective_priority(Job job) {
    int priority = job.priority - job.waiting / 5;

    return priority < 1 ? 1 : priority;
}

// Compare two ready jobs according to the policy.
int better_job(Job a, Job b, const char *policy) {
    if (strcmp(policy, "sjf") == 0) {
        if (a.remaining != b.remaining)
            return a.remaining < b.remaining;
    }

    if (strcmp(policy, "srtf") == 0) {
        if (a.remaining != b.remaining)
            return a.remaining < b.remaining;
    }

    if (strcmp(policy, "priority") == 0) {
        if (a.priority != b.priority)
            return a.priority < b.priority;
    }

    if (strcmp(policy, "aging") == 0) {
        int pa = effective_priority(a);
        int pb = effective_priority(b);

        if (pa != pb)
            return pa < pb;
    }

    if (strcmp(policy, "mlfq") == 0) {
        if (a.level != b.level)
            return a.level < b.level;
    }

    return a.queue_order < b.queue_order;
}
// Select a ready job using lottery scheduling.
int select_lottery(Job jobs[], int count) {
    int total_tickets = 0;

    for (int i = 0; i < count; i++) {
        if (jobs[i].ready)
            total_tickets += jobs[i].priority;
    }

    if (total_tickets == 0)
        return -1;

    int winner = rand() % total_tickets;

    for (int i = 0; i < count; i++) {
        if (!jobs[i].ready)
            continue;

        winner -= jobs[i].priority;

        if (winner < 0)
            return i;
    }

    return -1;
}
// Print individual and average performance metrics.
void print_results(Job jobs[], int count,
                   int time, int switches) {
    double total_waiting = 0;
    double total_turnaround = 0;
    double total_response = 0;
    int max_waiting = 0;

    printf("\nJob\tWaiting\tTurnaround\tResponse\n");

    for (int i = 0; i < count; i++) {
        int turnaround = jobs[i].finish - jobs[i].arrival;
        int response = jobs[i].start - jobs[i].arrival;

        total_waiting += jobs[i].waiting;
        total_turnaround += turnaround;
        total_response += response;

        if (jobs[i].waiting > max_waiting)
            max_waiting = jobs[i].waiting;

        printf("%d\t%d\t%d\t\t%d\n",
               jobs[i].id, jobs[i].waiting,
               turnaround, response);
    }

    printf("\nAverage waiting: %.2f\n",
           total_waiting / count);

    printf("Average turnaround: %.2f\n",
           total_turnaround / count);

    printf("Average response: %.2f\n",
           total_response / count);

    printf("Maximum waiting: %d\n", max_waiting);

    printf("Throughput: %.4f jobs/unit\n",
           (double)count / time);

    printf("Context switches: %d\n", switches);
    printf("Total simulation time: %d\n", time);
}

// Run the scheduling simulation.
void simulate(Job jobs[], int count,
              const char *policy, int quantum) {
    int time = 0;
    int completed = 0;
    int current = -1;
    int previous = -1;
    int switches = 0;
    int order = 0;
    int requeue = -1;

    int mlfq_quantums[] = {2, 4, 8};

    int is_rr = strcmp(policy, "rr") == 0;
    int is_mlfq = strcmp(policy, "mlfq") == 0;

    int nonpreemptive =
        strcmp(policy, "fcfs") == 0 ||
        strcmp(policy, "sjf") == 0;

    printf("Policy: %s\n", policy);

    if (is_rr)
        printf("Quantum: %d\n", quantum);

    printf("Gantt trace:\n");

    while (completed < count) {

        // Admit newly arrived and unblocked jobs.
        for (int i = 0; i < count; i++) {
            if (jobs[i].remaining <= 0 ||
                jobs[i].ready || i == requeue)
                continue;

            if (jobs[i].arrival == time ||
                jobs[i].blocked_until == time) {

                jobs[i].ready = 1;
                jobs[i].queue_order = order++;
                jobs[i].blocked_until = -1;
            }
        }

        // Return expired jobs to the back of the queue.
        if (requeue != -1) {
            jobs[requeue].ready = 1;
            jobs[requeue].queue_order = order++;
            requeue = -1;
        }

        int selected = -1;

        // Select a job using lottery scheduling.
        if (strcmp(policy, "lottery") == 0) {
            selected = select_lottery(jobs, count);
        } else if (current != -1 && jobs[current].ready &&
                (nonpreemptive || is_rr)) {
            selected = current;
        } else {
            for (int i = 0; i < count; i++) {
                if (!jobs[i].ready)
                    continue;

                if (selected == -1 ||
                    better_job(jobs[i], jobs[selected],
                               policy)) {
                    selected = i;
                }
            }
        }

        // Advance time if no jobs are ready.
        if (selected == -1) {
            printf("[%d-%d] IDLE\n", time, time + 1);
            current = -1;
            previous = -1;
            time++;
            continue;
        }

        current = selected;

        if (previous != -1 && previous != current)
            switches++;

        if (jobs[current].start == -1)
            jobs[current].start = time;

        // Count time spent waiting in the ready queue.
        for (int i = 0; i < count; i++) {
            if (jobs[i].ready && i != current)
                jobs[i].waiting++;
        }

        printf("[%d-%d] Job %d\n",
               time, time + 1, jobs[current].id);

        jobs[current].remaining--;
        jobs[current].slice++;

        time++;
        previous = current;

        Job *job = &jobs[current];

        // Finish completed jobs.
        if (job->remaining == 0) {
            job->finish = time;
            job->ready = 0;
            completed++;
            current = -1;
            continue;
        }

        // Block jobs for I/O halfway through execution.
        if (job->io > 0 && !job->io_done &&
            job->burst - job->remaining >= job->burst / 2) {

            job->io_done = 1;
            job->blocked_until = time + job->io;
            job->ready = 0;
            job->slice = 0;

            current = -1;
            continue;
        }

        // Round Robin time quantum expiration.
        if (is_rr && job->slice >= quantum) {
            job->slice = 0;
            job->ready = 0;

            requeue = current;
            current = -1;
            continue;
        }

        // MLFQ time quantum expiration and demotion.
        if (is_mlfq &&
            job->slice >= mlfq_quantums[job->level]) {

            if (job->level < 2)
                job->level++;

            job->slice = 0;
            job->ready = 0;

            requeue = current;
            current = -1;
        }
    }

    print_results(jobs, count, time, switches);
}

int main(int argc, char *argv[]) {
    if (argc < 3 || argc > 4) {
        printf("Usage: %s <workload> <policy> [quantum]\n",
               argv[0]);
        return 1;
    }

    const char *policy = argv[2];

    if (strcmp(policy, "fcfs") != 0 &&
        strcmp(policy, "sjf") != 0 &&
        strcmp(policy, "srtf") != 0 &&
        strcmp(policy, "rr") != 0 &&
        strcmp(policy, "mlfq") != 0 &&
        strcmp(policy, "priority") != 0 &&
        strcmp(policy, "aging") != 0 &&
        strcmp(policy, "lottery") != 0) {

        printf("Invalid scheduling policy.\n");
        return 1;
    }

    int quantum = 4;

    if (argc == 4)
        quantum = atoi(argv[3]);

    if (quantum <= 0) {
        printf("Quantum must be positive.\n");
        return 1;
    }

    Job jobs[MAX_JOBS];

    int count = load_jobs(argv[1], jobs);

    if (count <= 0) {
        printf("Invalid or empty workload.\n");
        return 1;
    }

    srand(42);
    simulate(jobs, count, policy, quantum);

    return 0;
}
