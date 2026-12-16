/* AI-assisted implementation using OpenAI ChatGPT. */

#include <stdio.h>
#include <stdlib.h>

#define NUM_JOBS 5

typedef struct {
    int id;
    int tickets;
    int wins;
} Job;

int main(int argc, char *argv[]) {
    int quanta = 100000;
    unsigned int seed = 42;

    if (argc > 1)
        quanta = atoi(argv[1]);

    if (argc > 2)
        seed = (unsigned int)strtoul(argv[2], NULL, 10);

    if (quanta <= 0) {
        printf("Quanta must be positive.\n");
        return 1;
    }

    Job jobs[NUM_JOBS] = {
        {1, 10, 0},
        {2, 20, 0},
        {3, 30, 0},
        {4, 40, 0},
        {5, 50, 0}
    };

    int total_tickets = 0;
    int previous = -1;
    int switches = 0;

    srand(seed);

    // Calculate the total number of tickets.
    for (int i = 0; i < NUM_JOBS; i++) {
        total_tickets += jobs[i].tickets;
    }

    // Select a winning ticket during each quantum.
    for (int q = 0; q < quanta; q++) {
        int winner = rand() % total_tickets;
        int cumulative = 0;

        for (int i = 0; i < NUM_JOBS; i++) {
            cumulative += jobs[i].tickets;

            if (winner < cumulative) {
                jobs[i].wins++;

                if (previous != -1 && previous != i)
                    switches++;

                previous = i;
                break;
            }
        }
    }

    printf("Lottery Scheduling\n");
    printf("Total quanta: %d\n", quanta);
    printf("Random seed: %u\n", seed);
    printf("Total tickets: %d\n\n", total_tickets);

    printf("Job\tTickets\tWins\tExpected\tActual\tError\n");

    // Compare expected and actual execution shares.
    for (int i = 0; i < NUM_JOBS; i++) {
        double expected =
            100.0 * jobs[i].tickets / total_tickets;

        double actual =
            100.0 * jobs[i].wins / quanta;

        double error = actual - expected;

        if (error < 0)
            error = -error;

        printf("%d\t%d\t%d\t%.2f%%\t\t%.2f%%\t%.2f%%\n",
               jobs[i].id,
               jobs[i].tickets,
               jobs[i].wins,
               expected,
               actual,
               error);
    }

    printf("\nContext switches: %d\n", switches);

    return 0;
}