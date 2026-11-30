/*
 * Tower of Hanoi solved recursively.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: O(2^n) time and O(n) recursion stack space.
 * Assumption: Disk count is limited to 15 to keep the output practical.
 */
#include <stdio.h>

static void moveDisks(int count, char source, char destination, char auxiliary) {
    if (count == 1) {
        printf("Move disk 1 from %c to %c\n", source, destination);
        return;
    }

    moveDisks(count - 1, source, auxiliary, destination);
    printf("Move disk %d from %c to %c\n", count, source, destination);
    moveDisks(count - 1, auxiliary, destination, source);
}

int main(void) {
    int diskCount;

    printf("Enter number of disks (1-15): ");
    if (scanf("%d", &diskCount) != 1 || diskCount < 1 || diskCount > 15) {
        printf("Invalid disk count.\n");
        return 1;
    }

    printf("Required moves: %llu\n", (1ULL << diskCount) - 1ULL);
    moveDisks(diskCount, 'A', 'C', 'B');
    return 0;
}
