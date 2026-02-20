#include "scheduler.h"

void fcfs(Process p[], int n)
{
    int i, j;
    int time = 0;

    /* Sort by arrival time (and PID if arrival is same). */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (p[j].arrival > p[j + 1].arrival ||
                (p[j].arrival == p[j + 1].arrival && p[j].pid > p[j + 1].pid)) {
                Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

    for (i = 0; i < n; i++) {
        while (time < p[i].arrival) {
            time++;
        }

        for (j = 0; j < p[i].burst; j++) {
            time++;
        }

        p[i].finish = time;
        p[i].turnaround = p[i].finish - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }
}
