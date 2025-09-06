#include <stdio.h>

struct Process {
    int id, arrival, burst, waiting, turnaround, remaining;
};

void fcfs(struct Process p[], int n) {
    int time = 0;
    printf("\n=== FCFS Scheduling ===\n");
    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival) time = p[i].arrival; // CPU idle
        p[i].waiting = time - p[i].arrival;
        time += p[i].burst;
        p[i].turnaround = p[i].waiting + p[i].burst;
    }
}

void sjf(struct Process p[], int n) {
    int done = 0, time = 0;
    printf("\n=== SJF Scheduling ===\n");
    while (done < n) {
        int idx = -1, min = 1e9;
        for (int i = 0; i < n; i++) {
            if (p[i].remaining > 0 && p[i].arrival <= time && p[i].burst < min) {
                min = p[i].burst;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }
        p[idx].waiting = time - p[idx].arrival;
        time += p[idx].burst;
        p[idx].remaining = 0;
        p[idx].turnaround = p[idx].waiting + p[idx].burst;
        done++;
    }
}

void roundRobin(struct Process p[], int n, int quantum) {
    int done = 0, time = 0;
    printf("\n=== Round Robin Scheduling ===\n");
    while (done < n) {
        for (int i = 0; i < n; i++) {
            if (p[i].remaining > 0 && p[i].arrival <= time) {
                int exec = (p[i].remaining > quantum) ? quantum : p[i].remaining;
                p[i].remaining -= exec;
                time += exec;
                if (p[i].remaining == 0) {
                    p[i].turnaround = time - p[i].arrival;
                    p[i].waiting = p[i].turnaround - p[i].burst;
                    done++;
                }
            }
        }
        time++;
    }
}

void display(struct Process p[], int n) {
    float avgW = 0, avgT = 0;
    printf("\nProcess | Arrival | Burst | Waiting | Turnaround\n");
    for (int i = 0; i < n; i++) {
        printf("P%d      |   %d     |   %d   |   %d     |   %d\n", 
               p[i].id, p[i].arrival, p[i].burst, p[i].waiting, p[i].turnaround);
        avgW += p[i].waiting;
        avgT += p[i].turnaround;
    }
    printf("\nAverage Waiting Time = %.2f", avgW/n);
    printf("\nAverage Turnaround Time = %.2f\n", avgT/n);
}

int main() {
    int n, choice, quantum;
    printf("CPU Scheduling Simulator\n");
    printf("-------------------------\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    for (int i = 0; i < n; i++) {
        p[i].id = i+1;
        printf("Enter Arrival Time and Burst Time for P%d: ", i+1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
        p[i].remaining = p[i].burst;
        p[i].waiting = p[i].turnaround = 0;
    }

    printf("\nChoose Algorithm:\n1) First Come First Serve (FCFS)\n2) Shortest Job First (SJF)\n3) Round Robin\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) fcfs(p, n);
    else if (choice == 2) sjf(p, n);
    else if (choice == 3) {
        printf("Enter Time Quantum: ");
        scanf("%d", &quantum);
        roundRobin(p, n, quantum);
    } else {
        printf("Invalid choice!\n");
        return 0;
    }

    display(p, n);
    return 0;
}
