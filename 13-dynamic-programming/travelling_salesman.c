/*
 * Bitmask dynamic programming for travelling salesman.
 * Source: Assessment 3.docx (extracted from supplied material).
 * Complexity: O(n² 2^n) time and O(n 2^n) memo states (fixed maximum allocation).
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>

int n;
int dist[20][20];
int memo[1 << 20][20];
const int INF = 1e9;

int min(int a, int b) {
    return (a < b) ? a : b;
}

int tsp(int mask, int pos) {
    if (mask == (1 << n) - 1) {
        return dist[pos][0];
    }

    if (memo[mask][pos] != -1) {
        return memo[mask][pos];
    }

    int ans = INF;

    for (int city = 0; city < n; city++) {
        if ((mask & (1 << city)) == 0) {
            int newAns = dist[pos][city] + tsp(mask | (1 << city), city);
            ans = min(ans, newAns);
        }
    }

    return memo[mask][pos] = ans;
}

int main() {
    printf("Enter the number of cities: ");
    if (scanf("%d", &n) != 1) return 0;

    printf("Enter the distance matrix (%dx%d):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &dist[i][j]);
        }
    }

    for (int i = 0; i < (1 << n); i++) {
        for (int j = 0; j < n; j++) {
            memo[i][j] = -1;
        }
    }

    printf("\nThe minimum distance is: %d\n", tsp(1, 0));

    return 0;
}
