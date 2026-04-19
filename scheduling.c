#include <stdio.h>
#include <string.h>

#define MAX_PROCESSES 10

typedef struct {
    int pid;           // Process ID
    int arrival_time;  // When process arrives
    int burst_time;    // CPU time needed
    int completion_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
} Process;

// FCFS (First Come First Served) Scheduling
void fcfs_scheduling(Process processes[], int n) {
    printf("\n========== FCFS SCHEDULING ==========\n");
    
    int current_time = 0;
    
    for (int i = 0; i < n; i++) {
        // If CPU is idle before process arrives, advance time
        if (current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }
        
        // Calculate metrics
        processes[i].response_time = current_time - processes[i].arrival_time;
        current_time += processes[i].burst_time;
        processes[i].completion_time = current_time;
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
    }
}

// SJF (Shortest Job First) Scheduling
void sjf_scheduling(Process processes[], int n) {
    printf("\n========== SJF SCHEDULING ==========\n");
    
    Process temp[MAX_PROCESSES];
    memcpy(temp, processes, sizeof(Process) * n);
    
    // Sort by burst time
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (temp[j].burst_time > temp[j + 1].burst_time) {
                Process t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }
    
    int current_time = 0;
    
    for (int i = 0; i < n; i++) {
        if (current_time < temp[i].arrival_time) {
            current_time = temp[i].arrival_time;
        }
        
        temp[i].response_time = current_time - temp[i].arrival_time;
        current_time += temp[i].burst_time;
        temp[i].completion_time = current_time;
        temp[i].turnaround_time = temp[i].completion_time - temp[i].arrival_time;
        temp[i].waiting_time = temp[i].turnaround_time - temp[i].burst_time;
    }
    
    // Copy back to original array
    memcpy(processes, temp, sizeof(Process) * n);
}

// Display scheduling results
void display_results(Process processes[], int n) {
    float avg_turnaround = 0, avg_waiting = 0, avg_response = 0;
    int total_burst = 0;
    
    printf("\nProcess | Arrival | Burst | Completion | Turnaround | Waiting | Response\n");
    printf("--------|---------|-------|------------|------------|---------|----------\n");
    
    for (int i = 0; i < n; i++) {
        printf("  P%-3d  |   %2d    |  %2d   |    %2d      |    %2d      |   %2d    |   %2d\n",
               processes[i].pid,
               processes[i].arrival_time,
               processes[i].burst_time,
               processes[i].completion_time,
               processes[i].turnaround_time,
               processes[i].waiting_time,
               processes[i].response_time);
        
        avg_turnaround += processes[i].turnaround_time;
        avg_waiting += processes[i].waiting_time;
        avg_response += processes[i].response_time;
        total_burst += processes[i].burst_time;
    }
    
    printf("\n--- METRICS ---\n");
    printf("Average Turnaround Time: %.2f\n", avg_turnaround / n);
    printf("Average Waiting Time: %.2f\n", avg_waiting / n);
    printf("Average Response Time: %.2f\n", avg_response / n);
    printf("CPU Utilization: %.2f%%\n", (total_burst * 100.0) / processes[n-1].completion_time);
}

int main() {
    // Sample processes: PID, Arrival Time, Burst Time
    Process processes[MAX_PROCESSES] = {
        {1, 0, 8, 0, 0, 0, 0},
        {2, 1, 4, 0, 0, 0, 0},
        {3, 2, 2, 0, 0, 0, 0},
        {4, 3, 1, 0, 0, 0, 0},
    };
    
    int n = 4;  // Number of processes
    
    // FCFS Scheduling
    Process fcfs_proc[MAX_PROCESSES];
    memcpy(fcfs_proc, processes, sizeof(Process) * n);
    fcfs_scheduling(fcfs_proc, n);
    display_results(fcfs_proc, n);
    
    // SJF Scheduling
    printf("\n\n");
    Process sjf_proc[MAX_PROCESSES];
    memcpy(sjf_proc, processes, sizeof(Process) * n);
    sjf_scheduling(sjf_proc, n);
    display_results(sjf_proc, n);
    
    return 0;
}
