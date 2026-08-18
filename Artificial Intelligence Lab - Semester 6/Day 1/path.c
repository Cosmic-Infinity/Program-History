#include <stdio.h>
void bfs(int graph[5][8], int startX, int startY) {
    int visited[5][8] = {0};
    int distance[5][8] = {0};  // Array to store cost
    int queue[50][2];          // Increased size slightly to prevent overflow
    int front = 0, rear = 0;

    queue[rear][0] = startX;
    queue[rear][1] = startY;
    rear++;
    visited[startX][startY] = 1;
    distance[startX][startY] = 0;  // Cost at start is 0

    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    while (front < rear) {
        int x = queue[front][0];
        int y = queue[front][1];
        front++;

        // Process the current node
        printf("Visiting node (%d, %d) at Cost: %d\n", x, y, distance[x][y]);

        for (int i = 0; i < 4; i++) {
            int newX = x + directions[i][0];
            int newY = y + directions[i][1];

            if (newX >= 0 && newX < 5 && newY >= 0 && newY < 8 &&
                graph[newX][newY] != 0 && !visited[newX][newY]) {
                distance[newX][newY] = distance[x][y] + 1;  // Calculate cost
                queue[rear][0] = newX;
                queue[rear][1] = newY;
                rear++;

                if (graph[newX][newY] == 999) {
                    printf("Reached the goal at (%d, %d) with Total Cost: %d\n", newX, newY, distance[newX][newY]);
                    continue;
                }
                visited[newX][newY] = 1;
            }
        }
    }
}

int main() {
    int graph[5][8] = {{1, 1, 1, 1, 1, 1, 1, 1},
                       {1, 1, 1, 1, 1, 1, 0, 1},
                       {1, 0, 1, 1, 1, 0, 1, 1},
                       {1, 1, 1, 1, 0, 1, 1, 1},
                       {1, 0, 1, 1, 1, 1, 0, 999}};
    bfs(graph, 0, 0);
    return 0;
}
