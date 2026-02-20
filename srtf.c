#include "scheduler.h"

void srtf(Process p[], int n)
{
    int completed = 0;
    int time = 0;
    int i;

    for (i = 0; i < n; i++) {
        p[i].remaining = p[i].burst;
    }

    while (completed < n) {
        int best = -1;

        for (i = 0; i < n; i++) {
            if (p[i].arrival > time || p[i].remaining <= 0) {
                continue;
            }

            if (best == -1 || p[i].remaining < p[best].remaining ||
                (p[i].remaining == p[best].remaining && p[i].arrival < p[best].arrival)) {
                best = i;
            }
        }

        if (best == -1) {
            time++;
            continue;
        }

        p[best].remaining--;
        time++;

        if (p[best].remaining == 0) {
            p[best].finish = time;
            p[best].turnaround = p[best].finish - p[best].arrival;
            p[best].waiting = p[best].turnaround - p[best].burst;
            completed++;
        }
    }
}
