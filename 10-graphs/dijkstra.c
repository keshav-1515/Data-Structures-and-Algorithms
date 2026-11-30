/*
 * Dijkstra shortest distances using an adjacency matrix.
 * Source: DSA2 avvessment2.docx (extracted from supplied material).
 * Complexity: O(V²) time; O(V) auxiliary space; matrix O(V²).
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
#include <stdbool.h>

int adj[20][20];
int dist[20];
bool visited[20];
int n;

int minDistance() {
    int min = 9999, min_index;
    for (int v = 0; v < n; v++) {
        if (!visited[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

void dijkstra(int start) {
    for (int i = 0; i < n; i++) {
        dist[i] = 9999;
        visited[i] = false;
    }

    dist[start] = 0;

    for (int count = 0; count < n - 1; count++) {
        int u = minDistance();
        visited[u] = true;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && adj[u][v] && dist[u] != 9999
               && dist[u] + adj[u][v] < dist[v]) {
               dist[v] = dist[u] + adj[u][v];
            }
        }
    }
}

int main() {
    int edges, u, v, w, start;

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

    printf("Enter starting node: ");
    scanf("%d", &start);

    dijkstra(start);

    printf("\nShortest path weights from node %d:\n", start);
    for (int i = 0; i < n; i++) {
        printf("To node %d: %d\n", i, dist[i]);
    }

    return 0;
}
