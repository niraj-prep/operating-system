#include <stdio.h>
#include <string.h>

#define BLOCKS 50

void contiguous() {
    int disk[BLOCKS] = {0};
    
    printf("========== CONTIGUOUS ALLOCATION ==========\n");
    printf("File1 (5 blocks): Start=0, Size=5\n");
    printf("File2 (3 blocks): Start=10, Size=3\n\n");
    
    for (int i = 0; i < 5; i++) disk[i] = 1;
    for (int i = 10; i < 13; i++) disk[i] = 2;
    
    printf("Disk: ");
    for (int i = 0; i < 20; i++) printf("%d ", disk[i]);
    printf("\n");
}

void linked() {
    printf("\n========== LINKED ALLOCATION ==========\n");
    printf("File1 blocks: 5 -> 15 -> 32\n");
    printf("File2 blocks: 8 -> 20\n\n");
    
    printf("Advantages: No fragmentation\n");
    printf("Disadvantage: Slow random access\n");
}

void indexed() {
    int index[5] = {10, 18, 25, 42, 0};
    
    printf("\n========== INDEXED ALLOCATION ==========\n");
    printf("File1 Index Block: 0\n");
    printf("Data blocks: ");
    for (int i = 0; i < 4; i++) printf("%d ", index[i]);
    printf("\n\n");
    
    printf("Advantages: Fast access, no fragmentation\n");
}

int main() {
    printf("===== FILE ALLOCATION TECHNIQUES =====\n\n");
    
    contiguous();
    linked();
    indexed();
    
    return 0;
}
