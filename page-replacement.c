#include <stdio.h>
#include <string.h>

#define FRAMES 3

void fifo(int pages[], int n) {
    int frame[FRAMES], front = 0;
    memset(frame, -1, sizeof(frame));
    int faults = 0, hits = 0;
    
    printf("========== FIFO PAGE REPLACEMENT ==========\n");
    printf("Pages: ");
    for (int i = 0; i < n; i++) printf("%d ", pages[i]);
    printf("\n\n");
    
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < FRAMES; j++) {
            if (frame[j] == pages[i]) {
                found = 1;
                hits++;
                break;
            }
        }
        
        if (!found) {
            frame[front] = pages[i];
            front = (front + 1) % FRAMES;
            faults++;
        }
        
        printf("Page %d: ", pages[i]);
        for (int j = 0; j < FRAMES; j++) {
            printf("%d ", frame[j]);
        }
        printf("%s\n", found ? "[HIT]" : "[FAULT]");
    }
    
    printf("\nPage Hits: %d, Page Faults: %d\n", hits, faults);
    printf("Hit Ratio: %.2f%%, Miss Ratio: %.2f%%\n", 
           (float)hits/n*100, (float)faults/n*100);
}

void lru(int pages[], int n) {
    int frame[FRAMES], last[FRAMES];
    memset(frame, -1, sizeof(frame));
    memset(last, -1, sizeof(last));
    int faults = 0, hits = 0, time_cnt = 0;
    
    printf("\n\n========== LRU PAGE REPLACEMENT ==========\n");
    printf("Pages: ");
    for (int i = 0; i < n; i++) printf("%d ", pages[i]);
    printf("\n\n");
    
    for (int i = 0; i < n; i++) {
        int found = 0, j;
        
        for (j = 0; j < FRAMES; j++) {
            if (frame[j] == pages[i]) {
                found = 1;
                hits++;
                last[j] = time_cnt++;
                break;
            }
        }
        
        if (!found) {
            faults++;
            for (j = 0; j < FRAMES; j++) {
                if (frame[j] == -1) {
                    frame[j] = pages[i];
                    last[j] = time_cnt++;
                    break;
                }
            }
            
            if (j == FRAMES) {
                int lru_idx = 0;
                for (int k = 1; k < FRAMES; k++) {
                    if (last[k] < last[lru_idx]) lru_idx = k;
                }
                frame[lru_idx] = pages[i];
                last[lru_idx] = time_cnt++;
            }
        }
        
        printf("Page %d: ", pages[i]);
        for (j = 0; j < FRAMES; j++) {
            printf("%d ", frame[j]);
        }
        printf("%s\n", found ? "[HIT]" : "[FAULT]");
    }
    
    printf("\nPage Hits: %d, Page Faults: %d\n", hits, faults);
    printf("Hit Ratio: %.2f%%, Miss Ratio: %.2f%%\n", 
           (float)hits/n*100, (float)faults/n*100);
}

int main() {
    int pages[] = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3};
    int n = sizeof(pages) / sizeof(pages[0]);
    
    printf("===== PAGE REPLACEMENT ANALYSIS =====\n");
    printf("Frames: %d\n", FRAMES);
    
    fifo(pages, n);
    lru(pages, n);
    
    return 0;
}
