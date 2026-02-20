#include "scheduler.h"

void print_stats(Process p[], int n)
{
    int i;
    float total_turnaround = 0.0f;
    float total_waiting = 0.0f;

    printf("PID\tAT\tBT\tPRI\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid,
               p[i].arrival,
               p[i].burst,
               p[i].priority,
               p[i].finish,
               p[i].turnaround,
               p[i].waiting);

        total_turnaround += p[i].turnaround;
        total_waiting += p[i].waiting;
    }

    printf("\nAverage Turnaround Time: %.2f\n", total_turnaround / n);
    printf("Average Waiting Time   : %.2f\n", total_waiting / n);
}
