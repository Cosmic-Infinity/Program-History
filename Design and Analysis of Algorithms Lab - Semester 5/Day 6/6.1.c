/*
6.1 Aim of the program: Given an undirected weighted connected graph G(V, E) and starring vertex ‘s’.
Maintain a Min-Priority Queue ‘Q’ from the vertex set V and apply Prim’s algorithm to
● Find the minimum spanning tree T(V, E’). Display the cost adjacency matrix of ‘T’.
● Display total cost of the minimum spanning tree T.
Note# Nodes will be numbered consecutively from 1 to n (user input), and edges will have varying weight.
The graph G can be read from an input file “inUnAdjMat.dat” that contains cost adjacency matrix.
The expected output could be displayed as the cost adjacency matrix of the minimum spanning tree and total cost of the tree.
*/

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int minKey(int n, int key[], bool mstSet[]) {
    int min = INT_MAX, min_index = -1;

    for (int v = 0; v < n; v++) {
        if (mstSet[v] == false && key[v] < min) {
            min = key[v];
            min_index = v;
        }
    }
    return min_index;
}

void primMST(int n, int graph[n][n], int start) {
    int parent[n];
    int key[n];
    bool mstSet[n];

    for (int i = 0; i < n; i++) {
        key[i] = INT_MAX;
        mstSet[i] = false;
    }

    key[start] = 0;
    parent[start] = -1;

    for (int count = 0; count < n - 1; count++) {
        int u = minKey(n, key, mstSet);
        mstSet[u] = true;

        for (int v = 0; v < n; v++) {
            if (graph[u][v] && mstSet[v] == false && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    printf("Cost Adjacency Matrix of the Minimum Spanning Tree:\n");
    int mstGraph[n][n];
    int totalCost = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            mstGraph[i][j] = 0;
        }
    }

    for (int i = 1; i < n; i++) {
        mstGraph[parent[i]][i] = graph[i][parent[i]];
        mstGraph[i][parent[i]] = graph[i][parent[i]];
        totalCost += graph[i][parent[i]];
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d\t", mstGraph[i][j]);
        }
        printf("\n");
    }

    printf("\nTotal Weight of the Spanning Tree: %d\n", totalCost);
}

int main() {
    int n, start;

    printf("Enter the Number of Vertices: ");
    scanf("%d", &n);

    printf("Enter the Starting Vertex: ");
    scanf("%d", &start);

    // Convert to 0-indexed
    start = start - 1;

    if (start < 0 || start >= n) {
        printf("Invalid starting vertex!\n");
        return 1;
    }

    FILE* file = fopen("inUnAdjMat.dat", "r");
    if (file == NULL) {
        printf("Error opening file inUnAdjMat.dat\n");
        return 1;
    }

    int graph[n][n];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (fscanf(file, "%d", &graph[i][j]) != 1) {
                printf("Error reading matrix from file.\n");
                fclose(file);
                return 1;
            }
        }
    }

    fclose(file);

    primMST(n, graph, start);

    return 0;
}