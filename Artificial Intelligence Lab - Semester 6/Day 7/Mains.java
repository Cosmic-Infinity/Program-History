import java.util.*;

public class Mains {
    // '1' = path, '0' = wall, 'S' = start, 'G' = goal
    static char[][] grid = {
            { '1', '1', '1', '1', '1', '1', '1', '1', '1', '1', '1', '1', '1', '1', '1', 'G' },
            { '1', '1', '1', '1', '1', '1', '1', '1', '1', '1', '0', '1', '1', '1', '1', '1' },
            { '1', '1', '1', '0', '0', '0', '0', '1', '1', '1', '0', '0', '0', '0', '1', '1' },
            { '1', '1', '1', '0', '1', '1', '0', '1', '1', '1', '1', '1', '1', '0', '0', '1' },
            { '1', '1', '1', '0', '1', '1', '0', '1', '0', '0', '0', '1', '1', '1', '1', '1' },
            { '1', '1', '1', '1', '1', '1', '1', '1', '0', '0', '0', '1', '0', '0', '0', '1' },
            { '1', '1', '1', '1', '0', '0', '0', '1', '0', '0', '0', '1', '1', '1', '0', '1' },
            { '1', '1', 'S', '1', '1', '1', '1', '1', '1', '1', '1', '1', '1', '1', '0', '1' }
    };

    public static void main(String[] args) {
        Node start = null;
        Node goal = null;
        for (int r = 0; r < grid.length; r++) { // find Start ('S') and Goal ('G')
            for (int c = 0; c < grid[0].length; c++) {
                if (grid[r][c] == 'S') {
                    start = new Node(r, c);
                } else if (grid[r][c] == 'G') {
                    goal = new Node(r, c);
                }
            }
        }

        if (start != null && goal != null) {
            System.out.println("Started at: (" + start.x + ", " + start.y + ")");
            System.out.println("Goal at: (" + goal.x + ", " + goal.y + ")\n");

            runAlgorithm("Dijkstra", start, goal, 1.0, 0.0, "EUCLIDEAN");

            runAlgorithm("Greedy Best-First (Euclidean)", start, goal, 0.0, 1.0, "EUCLIDEAN");

            runAlgorithm("Standard A* (Euclidean)", start, goal, 1.0, 1.0, "EUCLIDEAN");

            runAlgorithm("Standard A* (Manhattan)", start, goal, 1.0, 1.0, "MANHATTAN");

            runAlgorithm("Weighted A* (w=5.0)", start, goal, 1.0, 5.0, "MANHATTAN");

        } else {
            System.out.println("Start or Goal node not found in grid.");
        }
    }

    public static void runAlgorithm(String name, Node startNode, Node goalNode, double w1, double w2,
            String heuristicType) {
        System.out.println("===============================");
        System.out.println("Running Strategy: " + name);

        Node s = new Node(startNode.x, startNode.y);
        Node g = new Node(goalNode.x, goalNode.y);

        long startTime = System.nanoTime();

        Node result = aStar(s, g, w1, w2, heuristicType);

        long endTime = System.nanoTime();

        if (result != null) {
            System.out.println("Status: Path Found (Complete)");
            System.out.println("Path Cost (Optimality): " + result.g);
        } else {
            System.out.println("Status: No path found (Incomplete)");
        }

        System.out.println("Execution Time: " + (endTime - startTime) / 1000 + " microseconds");
        System.out.println("===============================\n");
    }

    public static Node aStar(Node start, Node goal, double w_g, double w_h, String heuristicType) {

        int rows = grid.length;
        int cols = grid[0].length;
        int nodesExpanded = 0;

        double[][] bestG = new double[rows][cols];
        for (double[] row : bestG) {
            Arrays.fill(row, Double.MAX_VALUE);
        }

        PriorityQueue<Node> open = new PriorityQueue<>();

        start.g = 0;
        start.h = calculateHeuristic(start, goal, heuristicType);
        start.f = (w_g * start.g) + (w_h * start.h);

        bestG[start.x][start.y] = 0;

        open.add(start);

        while (!open.isEmpty()) {
            Node current = open.poll();

            nodesExpanded++;

            if (current.equals(goal)) {
                // System.out.println(Arrays.toString(bestG));
                System.out.println("Nodes Expanded (Complexity): " + nodesExpanded);
                return current;
            }

            // If we find shorter path to this node already, skip this
            if (current.g > bestG[current.x][current.y]) {
                continue;
            }

            List<Node> neighbors = getNeighbors(current);

            for (Node neighbor : neighbors) {
                double newG = current.g + 1; // Asuming cost is always 1

                if (newG < bestG[neighbor.x][neighbor.y]) {
                    bestG[neighbor.x][neighbor.y] = newG;

                    neighbor.g = newG;
                    neighbor.h = calculateHeuristic(neighbor, goal, heuristicType);
                    neighbor.f = (w_g * neighbor.g) + (w_h * neighbor.h);

                    neighbor.parent = current;

                    open.add(neighbor);
                }
            }
        }

        return null;
    }

    // --- MODIFIED: Heuristic function now supports switching ---
    private static double calculateHeuristic(Node a, Node b, String type) {
        int x1 = a.x, x2 = b.x;
        int y1 = a.y, y2 = b.y;

        if (type.equals("MANHATTAN")) {
            return Math.abs(x1 - x2) + Math.abs(y1 - y2);
        } else {
            double dist = Math.sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
            return dist;
        }
    }

    private static List<Node> getNeighbors(Node current) {
        List<Node> neighbors = new ArrayList<>();
        if (current.x > 0 && grid[current.x - 1][current.y] != '0') { // Up
            Node possible = new Node(current.x - 1, current.y);
            possible.direction = "UP";
            neighbors.add(possible);
        }
        if (current.x < grid.length - 1 && grid[current.x + 1][current.y] != '0') { // Down
            Node possible = new Node(current.x + 1, current.y);
            possible.direction = "DOWN";
            neighbors.add(possible);
        }
        if (current.y > 0 && grid[current.x][current.y - 1] != '0') { // Left
            Node possible = new Node(current.x, current.y - 1);
            possible.direction = "LEFT";
            neighbors.add(possible);
        }
        if (current.y < grid[0].length - 1 && grid[current.x][current.y + 1] != '0') { // Right
            Node possible = new Node(current.x, current.y + 1);
            possible.direction = "RIGHT";
            neighbors.add(possible);
        }
        return neighbors;
    }

    // Reconstruct path from goal to start using parent references
    // private static void reconstructPath(Node res) {
    // Stack<Node> stack = new Stack<>();
    // Node current = res;
    // while (current != null) {
    // stack.push(current);
    // current = current.parent;
    // }

    // // Create a copy of the grid for visualization
    // char[][] visualGrid = new char[grid.length][grid[0].length];
    // for (int i = 0; i < grid.length; i++) {
    // System.arraycopy(grid[i], 0, visualGrid[i], 0, grid[i].length);
    // }

    // while (!stack.isEmpty()) {
    // Node node = stack.pop();
    // if (visualGrid[node.x][node.y] != 'S' && visualGrid[node.x][node.y] != 'G') {
    // visualGrid[node.x][node.y] = '*'; // Mark path
    // }
    // // if (node.direction != null)
    // // System.out.println("Mode : " + node.direction + " -> (" + node.x + "," +
    // // node.y + ")");
    // }

    // System.out.println("Visualized Path:");
    // for (int i = 0; i < visualGrid.length; i++) {
    // for (int j = 0; j < visualGrid[i].length; j++) {
    // System.out.print(visualGrid[i][j] + " ");
    // }
    // System.out.println();
    // }
    // }
}

class Node implements Comparable<Node> {
    int x, y; // x,y coordinates
    double g; // path cost till now
    double h; // heuristic to goal
    double f; // total cost
    Node parent; // parent node for backtracking
    String direction; // direction from parent to this node

    public Node(int x, int y) {
        this.x = x;
        this.y = y;
    }

    @Override
    public int compareTo(Node other) {
        return Double.compare(this.f, other.f); // compare total costs
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj) // same reference
            return true;
        if (obj == null || getClass() != obj.getClass()) // null or different class
            return false;
        Node other = (Node) obj; // cast to Node
        if (this.x == other.x && this.y == other.y) // compare coordinates
            return true;
        return false;
    }

    @Override
    public int hashCode() {
        return Objects.hash(x, y); // coordinates -> hash
    }
}