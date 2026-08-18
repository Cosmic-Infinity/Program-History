/*
Aim of the program: Given a directed weighted graph G (V, E) where weight indicates distance. Vertices will be numbered consecutively from 1 to n (user input), and edges will have varying distances or lengths.
●	Determine the length of the shortest path between every pair of vertices using Floyd-Warshall's algorithm.
●	Display the intermediate vertices on the shortest-path from the given pair of vertices (u,v).
Note# The graph G can be read from an input file "inDiAdjMat2.dat" that contains cost adjacency matrix. The expected output could be a shorted-path weight matrix and the path consisting of intermediate vertices.
Content of the input file "inDiAdjMat2.dat" could be
0	3	8	0	-4
0	0	0	1	7
0	4	0	0	0
2	0	-5	0	0
0	0	0	6	0


Input:
Number of Vertices: 5
Enter the source and destination vertex: 2 5
Output:
0	1	-3	2	-4
3	0	-4	1	-1
7	4	0	5	3
2	-1	-5	0	-2
8	5	1	6	0
Shortest Path from vertex 2 to vertex 5: 2-->4-->1-->5
Path weight: -1
*/

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define INF 999999

void printPath(int parent[][100], int i, int j) {
    if (i == j) {
        printf("%d", i + 1);
        return;
    }
    if (parent[i][j] == -1) {
        printf("No path exists");
        return;
    }

    printPath(parent, i, parent[i][j]);
    printf(" -> %d", j + 1);
}

void floydWarshall(int n) {
    int dist[100][100], parent[100][100];
    FILE* fp = fopen("inDiAdjMat2.dat", "r");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int val;
            fscanf(fp, "%d", &val);

            if (i == j) {
                dist[i][j] = 0;
                parent[i][j] = -1;
            } else if (val == 0) {
                dist[i][j] = INF;
                parent[i][j] = -1;
            } else {
                dist[i][j] = val;
                parent[i][j] = i;
            }
        }
    }
    fclose(fp);

    for (int k = 0; k < n; k++) {  // Floyd-Warshall
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        parent[i][j] = parent[k][j];
                    }
                }
            }
        }
    }

    int src, dest;
    printf("Enter the source and destination vertex: ");
    scanf("%d %d", &src, &dest);
    src--;   // 0-indexed
    dest--;  // 0-indexed

    printf("Output:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == INF) {
                printf("INF\t");
            } else {
                printf("%d\t", dist[i][j]);
            }
        }
        printf("\n");
    }

    // Print the path
    if (dist[src][dest] == INF) {
        printf("No path exists from %d to %d\n", src + 1, dest + 1);
    } else {
        printf("Shortest Path from %d to %d: ", src + 1, dest + 1);
        printPath(parent, src, dest);
        printf("\nPath weight: %d\n", dist[src][dest]);
    }
}

int main() {
    int n;
    printf("Number of Vertices: ");
    scanf("%d", &n);

    floydWarshall(n);

    return 0;
}
