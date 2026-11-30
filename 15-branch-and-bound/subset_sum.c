/*
 * Subset sum using depth-first branch and bound for positive integers.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: O(2^n) time in the worst case and O(n) auxiliary space.
 * Bounds prune branches that exceed the target or cannot reach it.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_VALUES 30

static int compareDescending(const void *first, const void *second) {
    int left = *(const int *)first;
    int right = *(const int *)second;
    return (right > left) - (right < left);
}

static int findSubset(const int values[], int count, int index, long long target,
                      long long currentSum, long long remainingSum,
                      int selected[]) {
    if (currentSum == target) {
        return 1;
    }
    if (index == count || currentSum > target || currentSum + remainingSum < target) {
        return 0;
    }

    selected[index] = 1;
    if (findSubset(values, count, index + 1, target,
                   currentSum + values[index], remainingSum - values[index], selected)) {
        return 1;
    }

    selected[index] = 0;
    return findSubset(values, count, index + 1, target,
                      currentSum, remainingSum - values[index], selected);
}

int main(void) {
    int values[MAX_VALUES];
    int selected[MAX_VALUES] = {0};
    int count;
    long long target;
    long long total = 0;
    char targetText[64];

    printf("Enter number of positive integers (1-%d): ", MAX_VALUES);
    if (scanf("%d", &count) != 1 || count < 1 || count > MAX_VALUES) {
        printf("Invalid value count.\n");
        return 1;
    }

    printf("Enter %d positive integers:\n", count);
    for (int index = 0; index < count; index++) {
        if (scanf("%d", &values[index]) != 1 || values[index] <= 0) {
            printf("All values must be positive integers.\n");
            return 1;
        }
        total += values[index];
    }

    printf("Enter target sum: ");
    if (scanf("%63s", targetText) != 1) {
        printf("Target must be a nonnegative integer.\n");
        return 1;
    }
    {
        char *end;
        errno = 0;
        target = strtoll(targetText, &end, 10);
        if (errno == ERANGE || *end != '\0' || target < 0) {
            printf("Target must be a nonnegative integer.\n");
            return 1;
        }
    }
    qsort(values, (size_t)count, sizeof(values[0]), compareDescending);
    if (findSubset(values, count, 0, target, 0, total, selected)) {
        printf("Subset found: ");
        if (target == 0) {
            printf("empty subset");
        } else {
            for (int index = 0; index < count; index++) {
                if (selected[index]) {
                    printf("%d ", values[index]);
                }
            }
        }
        printf("\n");
    } else {
        printf("No subset has the target sum.\n");
    }

    return 0;
}
