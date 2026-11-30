/*
 * Breadth-first and depth-first graph traversal using an adjacency matrix.
 * Source: DSA2 avvessment2.docx (extracted from supplied material).
 * Complexity: O(V²) time and O(V) auxiliary space; matrix O(V²).
 * Original algorithm retained; documentation added.
 */
#include <stdio.h>
#include <stdlib.h>

int adj[20][20];
int visited[20];
int n;

void BFS(int start) {
    int queue[20], front = 0, rear = 0;
    for (int i = 0; i < n; i++) visited[i] = 0;

    printf("%d ", start);
    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int curr = queue[front++];
        for (int i = 0; i < n; i++) {
            if (adj[curr][i] == 1 && !visited[i]) {
                printf("%d ", i);
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

void DFS(int v) {
    printf("%d ", v);
    visited[v] = 1;
    for (int i = 0; i < n; i++) {
        if (adj[v][i] == 1 && !visited[i]) {
            DFS(i);
        }
    }
}

int main() {
    int choice, startNode, u, v, edges;

    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter number of edges: ");
    scanf("%d", &edges);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) adj[i][j] = 0;

    printf("Enter edges (source destination):\n");
    for (int i = 0; i < edges; i++) {
        scanf("%d %d", &u, &v);
        if (u < n && v < n) {
            adj[u][v] = 1;
            adj[v][u] = 1;
        }
    }

    while (1) {
        printf("\n--- Graph Menu ---");
        printf("\n1. BFS");
        printf("\n2. DFS");
        printf("\n3. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 3) break;

        printf("Enter start vertex: ");
        scanf("%d", &startNode);

        for (int i = 0; i < n; i++) visited[i] = 0;

        if (choice == 1) {
            printf("BFS Traversal: ");
            BFS(startNode);
        } else if (choice == 2) {
            printf("DFS Traversal: ");
            DFS(startNode);
        }
        printf("\n");
    }
    return 0;
}
