/*
 * Matrix chain multiplication using bottom-up dynamic programming.
 * Source: New AI-assisted practice implementation (2026).
 * Complexity: O(n³) time and O(n²) auxiliary space.
 * Assumption: Matrix dimensions are positive and at most 10000.
 */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_MATRICES 100
#define MAX_DIMENSION 10000

static void displayOrder(int split[][MAX_MATRICES], int start, int end) {
    if (start == end) {
        printf("A%d", start + 1);
        return;
    }
    printf("(");
    displayOrder(split, start, split[start][end]);
    printf(" x ");
    displayOrder(split, split[start][end] + 1, end);
    printf(")");
}

int main(void) {
    long long cost[MAX_MATRICES][MAX_MATRICES] = {{0}};
    int split[MAX_MATRICES][MAX_MATRICES] = {{0}};
    int dimensions[MAX_MATRICES + 1];
    int matrixCount;

    printf("Enter number of matrices (1-%d): ", MAX_MATRICES);
    if (scanf("%d", &matrixCount) != 1 || matrixCount < 1 || matrixCount > MAX_MATRICES) {
        printf("Invalid matrix count.\n");
        return 1;
    }

    printf("Enter %d dimensions (p0 p1 ... p%d):\n", matrixCount + 1, matrixCount);
    for (int index = 0; index <= matrixCount; index++) {
        if (scanf("%d", &dimensions[index]) != 1 || dimensions[index] <= 0 ||
            dimensions[index] > MAX_DIMENSION) {
            printf("Each dimension must be between 1 and %d.\n", MAX_DIMENSION);
            return 1;
        }
    }

    for (int length = 2; length <= matrixCount; length++) {
        for (int start = 0; start <= matrixCount - length; start++) {
            int end = start + length - 1;
            cost[start][end] = LLONG_MAX;
            for (int middle = start; middle < end; middle++) {
                long long candidate = cost[start][middle] + cost[middle + 1][end] +
                    (long long)dimensions[start] * dimensions[middle + 1] * dimensions[end + 1];
                if (candidate < cost[start][end]) {
                    cost[start][end] = candidate;
                    split[start][end] = middle;
                }
            }
        }
    }

    printf("Minimum scalar multiplications: %lld\n", cost[0][matrixCount - 1]);
    printf("Optimal order: ");
    displayOrder(split, 0, matrixCount - 1);
    printf("\n");
    return 0;
}
