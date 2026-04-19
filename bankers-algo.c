#include <stdio.h>
#include <string.h>

#define PROCESSES 3
#define RESOURCES 2

int is_safe(int available[], int allocated[][RESOURCES], 
            int maximum[][RESOURCES], int safe_seq[]) {
    
    int finish[PROCESSES] = {0};
    int work[RESOURCES];
    memcpy(work, available, sizeof(int) * RESOURCES);
    
    for (int count = 0; count < PROCESSES; count++) {
        int found = 0;
        
        for (int i = 0; i < PROCESSES; i++) {
            if (!finish[i]) {
                int can_allocate = 1;
                
                for (int j = 0; j < RESOURCES; j++) {
                    int need = maximum[i][j] - allocated[i][j];
                    if (need > work[j]) {
                        can_allocate = 0;
                        break;
                    }
                }
                
                if (can_allocate) {
                    for (int j = 0; j < RESOURCES; j++) {
                        work[j] += allocated[i][j];
                    }
                    safe_seq[count] = i;
                    finish[i] = 1;
                    found = 1;
                    break;
                }
            }
        }
        
        if (!found) return 0;  // Unsafe
    }
    return 1;  // Safe
}

int main() {
    int available[RESOURCES] = {1, 1};
    
    int allocated[PROCESSES][RESOURCES] = {
        {0, 1},
        {1, 0},
        {1, 1}
    };
    
    int maximum[PROCESSES][RESOURCES] = {
        {2, 2},
        {2, 1},
        {3, 2}
    };
    
    int safe_seq[PROCESSES];
    
    printf("========= BANKER'S ALGORITHM (SIMPLE) =========\n\n");
    printf("Available: %d %d\n", available[0], available[1]);
    printf("\nAllocated | Maximum\n");
    for (int i = 0; i < PROCESSES; i++) {
        printf("P%d: %d %d | %d %d\n", i, allocated[i][0], allocated[i][1],
               maximum[i][0], maximum[i][1]);
    }
    
    if (is_safe(available, allocated, maximum, safe_seq)) {
        printf("\n✓ SAFE STATE\n");
        printf("Safe Sequence: ");
        for (int i = 0; i < PROCESSES; i++) {
            printf("P%d ", safe_seq[i]);
        }
        printf("\n");
    } else {
        printf("\n✗ UNSAFE STATE - DEADLOCK POSSIBLE\n");
    }
    
    return 0;
}
