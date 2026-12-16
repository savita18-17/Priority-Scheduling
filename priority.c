
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROC 20
#define MAX_SLICES (2 * MAX_PROC + 1)
#define MAX_TIME 100000
#define MAX_PRIORITY 100

typedef struct {
    int id, at, bt, pr, start, ct, done;
} Process;

typedef struct {
    int idle, idx, start, end;
} Slice;

int read_int(char *msg, int min, int max) {
    int x;
    printf("%s", msg);

    if (scanf("%d", &x) != 1) {
        printf("\nError: input must be a whole number.\n");
        exit(1);
    }

    printf("%d\n", x);

    if (x < min || x > max) {
        printf("Error: value must be between %d and %d.\n",
               min, max);
        exit(1);
    }

    return x;
}

int better(Process a, Process b) {
    if (a.pr != b.pr)
        return a.pr < b.pr;
    if (a.at != b.at)
        return a.at < b.at;
    return a.id < b.id;
}

int pick(Process p[], int n, int t) {
    int i, best = -1;

    for (i = 0; i < n; i++) {
        if (p[i].done || p[i].at > t)
            continue;

        if (best < 0 || better(p[i], p[best]))
            best = i;
    }

    return best;
}

int next_arrival(Process p[], int n) {
    int i, m = -1;

    for (i = 0; i < n; i++)
        if (!p[i].done && (m < 0 || p[i].at < m))
            m = p[i].at;

    return m;
}

void print_waiting(Process p[], int n, int t) {
    int used[MAX_PROC] = {0};
    int i, k, best, count = 0;

    for (k = 0; k < n; k++) {
        best = -1;

        for (i = 0; i < n; i++) {
            if (p[i].done || p[i].at > t || used[i])
                continue;

            if (best < 0 || better(p[i], p[best]))
                best = i;
        }

        if (best < 0)
            break;

        used[best] = 1;

        printf("%sP%d(%d)", count ? " " : "",
               p[best].id, p[best].pr);
        count++;
    }

    if (count == 0)
        printf("empty");
}

int main() {
    Process p[MAX_PROC];
    Slice s[MAX_SLICES];

    int n, i, t = 0, done = 0, ns = 0;

    printf("PRIORITY SCHEDULING SIMULATOR (NON-PREEMPTIVE)\n");
    printf("Smaller priority number = higher priority\n");
    printf("----------------------------------------------\n");

    n = read_int("Enter number of processes (1-20): ",
                 1, MAX_PROC);

    for (i = 0; i < n; i++) {
        char msg[64];

        p[i].id = i + 1;

        sprintf(msg, "P%d arrival time (>= 0): ", i + 1);
        p[i].at = read_int(msg, 0, MAX_TIME);

        sprintf(msg, "P%d burst time (>= 1): ", i + 1);
        p[i].bt = read_int(msg, 1, MAX_TIME);

        sprintf(msg, "P%d priority (1-100): ", i + 1);
        p[i].pr = read_int(msg, 1, MAX_PRIORITY);

        p[i].start = -1;
        p[i].ct = 0;
        p[i].done = 0;
    }

    printf("\nAlgorithm: Priority Scheduling, NON-PREEMPTIVE\n");
    printf("\nStep trace\n");

    printf("%-5s %-9s %-8s %-9s %-6s %s\n",
           "Step", "Interval", "Running",
           "Priority", "Burst", "Waiting after (priority)");

    while (done < n) {
        int idx = pick(p, n, t);
        char name[8];

        if (idx < 0) {
            int resume = next_arrival(p, n);

            s[ns].idle = 1;
            s[ns].idx = -1;
            s[ns].start = t;
            s[ns].end = resume;
            ns++;

            printf("%-5d %3d-%-5d %-8s %-9s %-6d %s\n",
                   ns, t, resume, "idle", "-", resume - t, "-");

            t = resume;
            continue;
        }

        p[idx].start = t;

        s[ns].idle = 0;
        s[ns].idx = idx;
        s[ns].start = t;
        s[ns].end = t + p[idx].bt;
        ns++;

        t += p[idx].bt;

        p[idx].ct = t;
        p[idx].done = 1;
        done++;

        sprintf(name, "P%d", p[idx].id);

        printf("%-5d %3d-%-5d %-8s %-9d %-6d ",
               ns, s[ns - 1].start, t,
               name, p[idx].pr, p[idx].bt);

        print_waiting(p, n, t);
        printf("\n");
    }

    printf("\nExecution order: ");

    for (i = 0; i < ns; i++) {
        if (s[i].idle)
            printf("idle");
        else
            printf("P%d", p[s[i].idx].id);

        if (i < ns - 1)
            printf(" -> ");
    }

    printf("\n\nGantt chart:\n");

    for (i = 0; i < ns; i++) {
        if (s[i].idle)
            printf("| idle ");
        else
            printf("| P%-3d ", p[s[i].idx].id);
    }

    printf("|\n");

    for (i = 0; i < ns; i++)
        printf("%-7d", s[i].start);

    printf("%d\n", s[ns - 1].end);

    {
        double sum_tat = 0, sum_wt = 0, sum_rt = 0;
        int busy = 0;

        printf("\n%-8s %-8s %-7s %-9s %-11s %-11s %-9s %s\n",
               "Process", "Arrival", "Burst", "Priority",
               "Completion", "Turnaround", "Waiting", "Response");

        for (i = 0; i < n; i++) {
            int tat = p[i].ct - p[i].at;
            int wt = tat - p[i].bt;
            int rt = p[i].start - p[i].at;

            printf("P%-7d %-8d %-7d %-9d %-11d %-11d %-9d %d\n",
                   p[i].id, p[i].at, p[i].bt, p[i].pr,
                   p[i].ct, tat, wt, rt);

            sum_tat += tat;
            sum_wt += wt;
            sum_rt += rt;
            busy += p[i].bt;
        }

        printf("\nAverage turnaround time = %.2f\n",
               sum_tat / n);

        printf("Average waiting time    = %.2f\n",
               sum_wt / n);

        printf("Average response time   = %.2f\n",
               sum_rt / n);

        printf("Total time = %d, CPU utilization = %.2f%%\n",
               t, 100.0 * busy / t);
    }

    return 0;
}
