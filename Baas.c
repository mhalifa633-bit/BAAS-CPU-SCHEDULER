

#include <stdio.h>

#define MAX_PROCESSES 45
#define BASE_QUANTUM 2
#define MAX_QUANTUM 8

struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int priority;
    int first_start;
    int completion;
};

int main() {

    struct Process p[MAX_PROCESSES];

    int n, time = 0;
    int completed = 0;
    int total_burst = 0;

    double total_waiting = 0;
    double total_turnaround = 0;
    double total_response = 0;

    printf("\n====================================\n");
    printf(" BALANCED ADAPTIVE AGING SCHEDULER\n");
    printf("             BAAS\n");
    printf("====================================\n");

    printf("Enter number of processes (1-45): ");
    scanf("%d", &n);

    if (n < 1 || n > MAX_PROCESSES) {
        printf("Invalid number of processes!\n");
        return 1;
    }

    // Input processes
    for (int i = 0; i < n; i++) {

        p[i].pid = i + 1;

        printf("\nProcess P%d\n", p[i].pid);

        printf("Arrival Time: ");
        scanf("%d", &p[i].arrival);

        printf("Burst Time: ");
        scanf("%d", &p[i].burst);

        printf("Priority (1-5): ");
        scanf("%d", &p[i].priority);

        if (p[i].arrival < 0 ||
            p[i].burst <= 0 ||
            p[i].priority < 1 ||
            p[i].priority > 5) {

            printf("Invalid process information!\n");
            return 1;
        }

        p[i].remaining = p[i].burst;
        p[i].first_start = -1;
        p[i].completion = 0;

        total_burst += p[i].burst;
    }

    printf("\n========== SCHEDULING STARTED ==========\n");

    printf("\nGANTT CHART:\n");

    // Scheduling loop
    while (completed < n) {

        int selected = -1;
        double highest_score = -1;

        // Find the best available process
        for (int i = 0; i < n; i++) {

            if (p[i].remaining > 0 &&
                p[i].arrival <= time) {

                int executed = p[i].burst - p[i].remaining;

                int waiting = time - p[i].arrival - executed;

                double score =
                    ((waiting + 1.0) * 100.0) /
                    (p[i].remaining + 1.0)
                    + (p[i].priority * 10.0);

                if (selected == -1 ||
                    score > highest_score ||
                    (score == highest_score &&
                     p[i].arrival < p[selected].arrival)) {

                    highest_score = score;
                    selected = i;
                }
            }
        }

        // Handle CPU idle time
        if (selected == -1) {

            int next_arrival = -1;

            for (int i = 0; i < n; i++) {

                if (p[i].remaining > 0 &&
                    (next_arrival == -1 ||
                     p[i].arrival < next_arrival)) {

                    next_arrival = p[i].arrival;
                }
            }

            printf("| IDLE %d-%d ",
                   time, next_arrival);

            time = next_arrival;
            continue;
        }

        int executed =
            p[selected].burst - p[selected].remaining;

        int waiting =
            time - p[selected].arrival - executed;

        // Calculate adaptive quantum
        int quantum =
            BASE_QUANTUM + waiting / 3;

        if (quantum > MAX_QUANTUM) {
            quantum = MAX_QUANTUM;
        }

        int start = time;

        // Record first response time
        if (p[selected].first_start == -1) {
            p[selected].first_start = time;
        }

        // Execute process
        int run_time = quantum;

        if (run_time > p[selected].remaining) {
            run_time = p[selected].remaining;
        }

        p[selected].remaining -= run_time;
        time += run_time;

        printf("| P%d %d-%d ",
               p[selected].pid, start, time);

        // Check completion
        if (p[selected].remaining == 0) {

            p[selected].completion = time;
            completed++;

            printf("(COMPLETED)");
        }

    }

    printf("|\n");

    // Calculate performance
    printf("\n========== PERFORMANCE REPORT ==========\n");

    printf("\nPID\tAT\tBT\tCT\tWT\tTAT\tRT\n");

    for (int i = 0; i < n; i++) {

        int turnaround =
            p[i].completion - p[i].arrival;

        int waiting =
            turnaround - p[i].burst;

        int response =
            p[i].first_start - p[i].arrival;

        total_waiting += waiting;
        total_turnaround += turnaround;
        total_response += response;

        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid,
               p[i].arrival,
               p[i].burst,
               p[i].completion,
               waiting,
               turnaround,
               response);
    }

    printf("\n========== FINAL RESULTS ==========\n");

    printf("Average Waiting Time: %.2f\n",
           total_waiting / n);

    printf("Average Turnaround Time: %.2f\n",
           total_turnaround / n);

    printf("Average Response Time: %.2f\n",
           total_response / n);

    printf("CPU Utilization: %.2f%%\n",
           (total_burst * 100.0) / time);

    printf("Throughput: %.4f processes/unit time\n",
           (double)n / time);

    printf("\nTotal Processes: %d\n", n);

    printf("Completed Processes: %d\n", completed);

    printf("\nBAAS scheduling completed successfully!\n");

    return 0;
}