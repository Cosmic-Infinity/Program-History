#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX 101

int graph[MAX][MAX];
int dist[MAX];
bool visited[MAX];
int prev[MAX];

void printPath(int target) {
    if (prev[target] == -1) {
        printf("%d", target);
        return;
    }
    printPath(prev[target]);
    printf("->%d", target);
}

void dijkstra(int n, int source) {
    for (int i = 1; i <= n; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
        prev[i] = -1;
    }
    dist[source] = 0;

    for (int count = 1; count <= n; count++) {
        int u = -1;
        for (int i = 1; i <= n; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        }

        visited[u] = true;

        for (int v = 1; v <= n; v++) {
            if (graph[u][v] && !visited[v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                prev[v] = u;
            }
        }
    }

    printf("%-10s%-15s%-10s%-10s\n", "Source", "Destination", "Cost", "Path");
    for (int i = 1; i <= n; i++) {
        printf("%-10d%-15d%-10d", source, i, dist[i]);
        if (i == source) {
            printf("-\n");
        } else if (dist[i] == INT_MAX) {
            printf("No Path\n");
        } else {
            printPath(i);
            printf("\n");
        }
    }
}

int main() {
    int n, source;
    FILE* file = fopen("dat.txt", "r");
    if (!file) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter source node (1 to %d): ", n);
    scanf("%d", &source);

    // Read adjacency matrix from file
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            fscanf(file, "%d", &graph[i][j]);

    fclose(file);

    dijkstra(n, source);
    return 0;
}