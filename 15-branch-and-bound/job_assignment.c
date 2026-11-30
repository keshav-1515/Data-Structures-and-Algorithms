/*
 * Job assignment using recursive search with cost pruning.
 * Source: Assessment 3.docx (extracted from supplied material).
 * Complexity: O(n·n!) conservative upper bound; O(n) auxiliary recursion/flags, O(n²) cost matrix.
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

int n;
int costMatrix[20][20];
int minTotalCost = INT_MAX;

void solve(int worker, int currentCost, bool jobAssigned[]) {
    if (worker == n) {
        if (currentCost < minTotalCost) {
            minTotalCost = currentCost;
        }
        return;
    }

    for (int job = 0; job < n; job++) {
        if (!jobAssigned[job]) {
            int newCost = currentCost + costMatrix[worker][job];

            if (newCost < minTotalCost) {
                jobAssigned[job] = true;
                solve(worker + 1, newCost, jobAssigned);
                jobAssigned[job] = false;
            }
        }
    }
}

int main() {
    printf("Enter number of workers/jobs: ");
    if (scanf("%d", &n) != 1) return 0;

    printf("Enter cost matrix (%dx%d):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &costMatrix[i][j]);
        }
    }

    bool jobAssigned[20];
    for (int i = 0; i < n; i++) {
        jobAssigned[i] = false;
    }

    solve(0, 0, jobAssigned);

    printf("\nMinimum cost: %d\n", minTotalCost);

    return 0;
}
