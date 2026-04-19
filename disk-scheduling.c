#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_REQUESTS 10

int compare(const void *a, const void *b) {
    return *(int*)a - *(int*)b;
}

void fcfs(int requests[], int n, int head) {
    int movement = 0;
    printf("========== FCFS DISK SCHEDULING ==========\n");
    printf("Request Order: ");
    for (int i = 0; i < n; i++) printf("%d ", requests[i]);
    printf("\n");
    printf("Head starts at: %d\n\n", head);
    
    for (int i = 0; i < n; i++) {
        movement += abs(requests[i] - head);
        printf("Move to %d: Distance = %d (Total = %d)\n", 
               requests[i], abs(requests[i] - head), movement);
        head = requests[i];
    }
    
    printf("\nTotal Head Movement: %d\n", movement);
}

void sstf(int requests[], int n, int head) {
    int temp[MAX_REQUESTS];
    memcpy(temp, requests, sizeof(int) * n);
    int visited[MAX_REQUESTS] = {0};
    int movement = 0;
    
    printf("\n========== SSTF DISK SCHEDULING ==========\n");
    printf("Request Order: ");
    for (int i = 0; i < n; i++) printf("%d ", requests[i]);
    printf("\nHead starts at: %d\n\n", head);
    
    for (int i = 0; i < n; i++) {
        int closest = -1, min_dist = 99999;
        
        for (int j = 0; j < n; j++) {
            if (!visited[j]) {
                int dist = abs(temp[j] - head);
                if (dist < min_dist) {
                    min_dist = dist;
                    closest = j;
                }
            }
        }
        
        visited[closest] = 1;
        movement += min_dist;
        printf("Move to %d: Distance = %d (Total = %d)\n", 
               temp[closest], min_dist, movement);
        head = temp[closest];
    }
    
    printf("\nTotal Head Movement: %d\n", movement);
}

void scan(int requests[], int n, int head, int disk_size) {
    int temp[MAX_REQUESTS];
    memcpy(temp, requests, sizeof(int) * n);
    qsort(temp, n, sizeof(int), compare);
    
    int movement = 0;
    printf("\n========== SCAN DISK SCHEDULING ==========\n");
    printf("Request Order: ");
    for (int i = 0; i < n; i++) printf("%d ", requests[i]);
    printf("\nHead starts at: %d, Disk size: %d\n\n", head, disk_size);
    
    // First go towards end
    for (int i = n - 1; i >= 0; i--) {
        if (temp[i] >= head) {
            movement += abs(temp[i] - head);
            printf("Move to %d: Distance = %d (Total = %d)\n", 
                   temp[i], abs(temp[i] - head), movement);
            head = temp[i];
        }
    }
    
    // Then go to beginning
    if (head != 0) {
        movement += head;
        printf("Move to 0: Distance = %d (Total = %d)\n", head, movement);
        head = 0;
    }
    
    // Service remaining requests
    for (int i = 0; i < n; i++) {
        if (temp[i] < head) {
            movement += abs(temp[i] - head);
            printf("Move to %d: Distance = %d (Total = %d)\n", 
                   temp[i], abs(temp[i] - head), movement);
            head = temp[i];
        }
    }
    
    printf("\nTotal Head Movement: %d\n", movement);
}

int main() {
    int requests[] = {82, 170, 43, 140, 24, 16, 190};
    int n = sizeof(requests) / sizeof(requests[0]);
    int head = 50;
    int disk_size = 200;
    
    printf("===== DISK SCHEDULING ALGORITHMS =====\n");
    printf("Total Requests: %d\n", n);
    printf("Initial Head Position: %d\n", head);
    printf("Disk Size: %d\n\n", disk_size);
    
    fcfs(requests, n, head);
    sstf(requests, n, head);
    scan(requests, n, head, disk_size);
    
    return 0;
}
