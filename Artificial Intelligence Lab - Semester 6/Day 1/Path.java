
import java.util.*;

public class Path {
    public static void main(String[] args) {
        int[][] graph = { { 1, 1, 1, 1, 1, 1, 1, 1 },
                { 1, 1, 1, 1, 1, 1, 0, 1 },
                { 1, 0, 1, 1, 1, 0, 1, 1 },
                { 1, 1, 1, 1, 0, 1, 1, 1 },
                { 1, 0, 1, 1, 1, 1, 0, 999 } };

        bfs(graph, 0, 0);
    }
    
    private static void bfs(int graph[][], int xx, int yy) {
        Queue<Node> q = new LinkedList<>();
        Set<Node> visited = new HashSet<>();
        q.add(new Node(xx, yy));
        while (!q.isEmpty()) {
            Node n = q.poll();
            if (n.x + 1 < graph.length && graph[n.x + 1][n.y] != 0) {
                q.add(new Node(n.x + 1, n.y));
            }
            if (n.y + 1 < graph[0].length && graph[n.x][n.y + 1] != 0) {
                q.add(new Node(n.x, n.y + 1));
            }
            if (n.x - 1 >= 0 && graph[n.x - 1][n.y] != 0) {
                q.add(new Node(n.x - 1, n.y));
            }
            if (n.y - 1 >= 0 && graph[n.x][n.y - 1] != 0) {
                q.add(new Node(n.x, n.y - 1));
            }
            visited.add(n);
            //System.out.println("Visited: ("+n.x+"," +n.y+")");
            if (graph[n.x][n.y] == 999) {
                System.out.println("Reached the goal at (" + n.x + ", " + n.y + ")");
                return;
            }
        }
    }
}

class Node {
    int x;
    int y;

    Node(int xx, int yy) {
        x = xx;
        y = yy;
    }
}

