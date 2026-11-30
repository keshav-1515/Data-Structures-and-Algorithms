/*
 * Prim minimum spanning tree using an adjacency matrix.
 * Source: DSA2 avvessment2.docx (extracted from supplied material).
 * Complexity: O(V²) time; O(V) auxiliary space; matrix O(V²).
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
#include <stdbool.h>

int adj[20][20];
int n;

int minKey(int key[], bool mstSet[]) {
    int min = 9999, min_index;
    for (int v = 0; v < n; v++) {
        if (mstSet[v] == false && key[v] < min) {
            min = key[v], min_index = v;
        }
    }
    return min_index;
}

void primMST() {
    int parent[20];
    int key[20];
    bool mstSet[20];

    for (int i = 0; i < n; i++) {
        key[i] = 9999;
        mstSet[i] = false;
    }

    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < n - 1; count++) {
        int u = minKey(key, mstSet);
        mstSet[u] = true;

        for (int v = 0; v < n; v++) {
            if (adj[u][v] && mstSet[v] == false && adj[u][v] < key[v]) {
                parent[v] = u;
                key[v] = adj[u][v];
            }
        }
    }

    printf("\nEdge \tWeight\n");
    int totalCost = 0;
    for (int i = 1; i < n; i++) {
        printf("%d - %d \t%d \n", parent[i], i, adj[parent[i]][i]);
        totalCost += adj[parent[i]][i];
    }
    printf("Total Cost of MST: %d\n", totalCost);
}

int main() {
    int edges, u, v, w;

    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter number of edges: ");
    scanf("%d", &edges);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) adj[i][j] = 0;

    printf("Enter edges and weights (u v w):\n");
    for (int i = 0; i < edges; i++) {
        scanf("%d %d %d", &u, &v, &w);
        if (u < n && v < n) {
            adj[u][v] = w;
            adj[v][u] = w;
        }
    }

    primMST();

    return 0;
}
