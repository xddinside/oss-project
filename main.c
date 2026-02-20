#include "scheduler.h"

static void read_from_file(Process p[], int *n)
{
    char file_name[256];
    FILE *fp;
    int i;

    printf("Enter file name: ");
    scanf("%255s", file_name);

    fp = fopen(file_name, "r");

    fscanf(fp, "%d", n);

    for (i = 0; i < *n; i++) {
        p[i].pid = i + 1;
        fscanf(fp, "%d %d %d", &p[i].arrival, &p[i].burst, &p[i].priority);
    }

    fclose(fp);
}

int main(void)
{
    Process p[MAX];
    int n = 0;
    int choice;
    int quantum = 2;

    printf("=== CPU Scheduling Simulator ===\n");
    printf("1. FCFS\n");
    printf("2. SJF (Non-preemptive)\n");
    printf("3. SRTF (Preemptive SJF)\n");
    printf("4. Priority (Non-preemptive)\n");
    printf("5. Round Robin\n");
    printf("Choose algorithm (1-5): ");
    scanf("%d", &choice);

    read_from_file(p, &n);

    if (choice == 5) {
        printf("Enter time quantum: ");
        scanf("%d", &quantum);
    }

    if (choice == 1) {
        fcfs(p, n);
        printf("\n--- FCFS ---\n");
    } else if (choice == 2) {
        sjf(p, n);
        printf("\n--- SJF (Non-preemptive) ---\n");
    } else if (choice == 3) {
        srtf(p, n);
        printf("\n--- SRTF (Preemptive) ---\n");
    } else if (choice == 4) {
        priority_schedule(p, n);
        printf("\n--- Priority (Non-preemptive) ---\n");
    } else {
        round_robin(p, n, quantum);
        printf("\n--- Round Robin ---\n");
    }

    print_stats(p, n);

    return 0;
}
