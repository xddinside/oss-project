#include "scheduler.h"

void priority_schedule(Process p[], int n)
{
    int done[MAX] = {0};
    int completed = 0;
    int time = 0;
    int i;

    while (completed < n) {
        int best = -1;

        for (i = 0; i < n; i++) {
            if (done[i]) {
                continue;
            }

            if (p[i].arrival > time) {
                continue;
            }

            /* Lower number means higher priority. */
            if (best == -1 || p[i].priority < p[best].priority ||
                (p[i].priority == p[best].priority && p[i].arrival < p[best].arrival)) {
                best = i;
            }
        }

        if (best == -1) {
            time++;
            continue;
        }

        for (i = 0; i < p[best].burst; i++) {
            time++;
        }

        p[best].finish = time;
        p[best].turnaround = p[best].finish - p[best].arrival;
        p[best].waiting = p[best].turnaround - p[best].burst;

        done[best] = 1;
        completed++;
    }
}
