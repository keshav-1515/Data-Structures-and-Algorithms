/*
 * BFS distances in an unweighted graph.
 * Source: DSA2 avvessment2.docx (extracted from supplied material).
 * Complexity: O(V²) time and O(V) auxiliary space; matrix O(V²).
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
#include <stdlib.h>

int adj[20][20];
int dist[20];
int n;

void findShortestPath(int startNode) {
    int queue[20], front = 0, rear = 0;

    for (int i = 0; i < n; i++) {
        dist[i] = -1;
    }

    dist[startNode] = 0;
    queue[rear++] = startNode;

    while (front < rear) {
        int curr = queue[front++];

        for (int i = 0; i < n; i++) {
            if (adj[curr][i] == 1 && dist[i] == -1) {
                dist[i] = dist[curr] + 1;
                queue[rear++] = i;
            }
        }
    }
}

int main() {
    int edges, u, v, start;

    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter number of edges: ");
    scanf("%d", &edges);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) adj[i][j] = 0;

    printf("Enter edges (u v):\n");
    for (int i = 0; i < edges; i++) {
        scanf("%d %d", &u, &v);
        if (u < n && v < n) {
            adj[u][v] = 1;
            adj[v][u] = 1;
        }
    }

    printf("Enter the starting node for shortest path: ");
    scanf("%d", &start);

    findShortestPath(start);

    printf("\nShortest distances from node %d:\n", start);
    for (int i = 0; i < n; i++) {
        if (dist[i] != -1)
            printf("To node %d: %d edges\n", i, dist[i]);
        else
            printf("To node %d: Unreachable\n", i);
    }

    return 0;
}
