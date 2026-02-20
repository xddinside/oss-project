#include "scheduler.h"

void round_robin(Process p[], int n, int quantum)
{
    int queue[MAX_TIME + MAX];
    int front = 0;
    int rear = 0;
    int in_queue[MAX] = {0};
    int completed = 0;
    int time = 0;
    int i, j;

    /* Sort by arrival time first. */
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
        p[i].remaining = p[i].burst;
    }

    /* Add processes that arrive at time 0. */
    for (i = 0; i < n; i++) {
        if (p[i].arrival <= time) {
            queue[rear++] = i;
            in_queue[i] = 1;
        }
    }

    while (completed < n) {
        if (front == rear) {
            time++;

            for (i = 0; i < n; i++) {
                if (!in_queue[i] && p[i].remaining > 0 && p[i].arrival <= time) {
                    queue[rear++] = i;
                    in_queue[i] = 1;
                }
            }
            continue;
        }

        {
            int idx = queue[front++];
            int run_time = quantum;

            if (p[idx].remaining < run_time) {
                run_time = p[idx].remaining;
            }

            for (i = 0; i < run_time; i++) {
                time++;
                p[idx].remaining--;

                for (j = 0; j < n; j++) {
                    if (!in_queue[j] && p[j].remaining > 0 && p[j].arrival <= time) {
                        queue[rear++] = j;
                        in_queue[j] = 1;
                    }
                }
            }

            if (p[idx].remaining == 0) {
                p[idx].finish = time;
                p[idx].turnaround = p[idx].finish - p[idx].arrival;
                p[idx].waiting = p[idx].turnaround - p[idx].burst;
                completed++;
            } else {
                queue[rear++] = idx;
            }
        }
    }
}
