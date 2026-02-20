#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 20
#define MAX_TIME 1000

typedef struct {
    int pid;
    int arrival;
    int burst;
    int priority;
    int remaining;
    int finish;
    int waiting;
    int turnaround;
} Process;

/* Scheduling algorithms */
void fcfs(Process p[], int n);
void sjf(Process p[], int n);
void srtf(Process p[], int n);
void priority_schedule(Process p[], int n);
void round_robin(Process p[], int n, int quantum);

/* Printing helpers */
void print_stats(Process p[], int n);

#endif
