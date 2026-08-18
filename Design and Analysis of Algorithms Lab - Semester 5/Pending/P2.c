/*
6.2 Aim of the program: Given an undirected weighted connected graph G(V, E). Apply Krushkal’s algorithm to
●	Find the minimum spanning tree T(V, E’) and Display the selected edges of G.
●	Display total cost of the minimum spanning tree T.
Note# Nodes will be numbered consecutively from 1 to n (user input), and edges will have varying weight. The weight matrix of the graph can be represented from the user’s input in the given format. The expected output could be the selected edge and the corresponding cost of the edge as per the sample output.
Input Format:
●	The first line contains two space-separated integers ‘n’ and ‘m’, the number of nodes and edges in the graph.
●	Each line ‘i’ of the ‘m’ subsequent lines contains three space-separated integers ‘u’, ‘v’ and ‘w’, that describe an edge (u, v) and weight ‘w’.

Input:
9 14
1 2 4
1 8 8
2 3 8
2 8 11
3 4 7
3 6 4
3 9 2
4 5 9
4 6 14
5 6 10
6 7 2
7 8 1
7 9 6
8 9 7

*/

#include <stdio.h>
#include <stdlib.h>

struct Edge {
    int u, v, w;
};

int parent[101];

int find(int x) {
    if (parent[x] == x) return x;
    return parent[x] = find(parent[x]);
}

void union_sets(int x, int y) {
    x = find(x);
    y = find(y);
    if (x != y) parent[x] = y;
}

int cmp(const void* a, const void* b) {
    return ((struct Edge*)a)->w - ((struct Edge*)b)->w;
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    struct Edge edges[100];
    for (int i = 0; i < m; i++) {
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].w);
    }
    qsort(edges, m, sizeof(struct Edge), cmp);
    for (int i = 1; i <= n; i++) parent[i] = i;
    int total = 0;
    printf("Selected edges:\n");
    for (int i = 0; i < m; i++) {
        int u = edges[i].u, v = edges[i].v, w = edges[i].w;
        if (find(u) != find(v)) {
            union_sets(u, v);
            printf("%d - %d : %d\n", u, v, w);
            total += w;
        }
    }
    printf("Total cost: %d\n", total);
    return 0;
}
