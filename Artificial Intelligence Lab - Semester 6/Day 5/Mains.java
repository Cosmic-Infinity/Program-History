import java.util.*;

public class Mains {
    // '1' = path, '0' = wall, 'S' = start, 'G' = goal
    static char[][] grid = {
            { '1', '1', '1', '1', 'G', '1', '1', '1' },
            { '1', '1', '1', '1', '1', '1', '1', '1' },
            { '1', '1', '0', '0', '0', '0', '1', '1' },
            { '1', '1', '0', '1', '1', '0', '1', '1' },
            { '1', '1', '0', '1', '1', '0', '1', '1' },
            { '1', '1', '1', '1', '1', '1', '1', '1' },
            { '1', '1', '1', '1', '1', '1', '1', '1' },
            { '1', '1', '1', 'S', '1', '1', '1', '1' }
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
            System.out.println("Goal at: (" + goal.x + ", " + goal.y + ")");

            // 2. Call the A* algorithm
            Node result = aStar(start, goal);

            // 3. Print the result
            if (result != null) {
                System.out.println("Path found!");
                reconstructPath(result);
            } else {
                System.out.println("No path found.");
            }
        } else {
            System.out.println("Start or Goal node not found in grid.");
        }
    }

    public static Node aStar(Node start, Node goal) {
        // PriorityQueue<Node> open = new PriorityQueue<>(); // frontier list sorted by
        // f cost
        // Map<Node, Node> openMap = new HashMap<>(); // optimization for O(1) lookup in
        // open set
        // Map<Node, Node> closed = new HashMap<>(); // visited nodes mapped to their
        // instance (to check g costs)

        // start.g = 0;
        // start.h = calculateHeuristic(start, goal);
        // start.f = start.g + start.h;

        // open.add(start);
        // openMap.put(start, start);

        // while (!open.isEmpty()) {
        // Node current = open.poll(); // 1. Poll the node with the lowest f score
        // openMap.remove(current);

        // if (current.equals(goal)) { // 2. Check if current node is the goal
        // return current;
        // }

        // closed.put(current, current); // 3. Add current to closed set

        // List<Node> neighbours = getNeighbors(current);

        // for (Node neighbor : neighbours) {
        // double current_g_cost = current.g + 1; // Assuming cost is 1. +
        // cost(current,neighbor) if weighted

        // if (closed.containsKey(neighbor)) { // the new node is in CLOSED?
        // Node closedNode = closed.get(neighbor);
        // if (current_g_cost >= closedNode.g) { // If the new path is not better,
        // ignore it
        // continue;
        // }
        // closed.remove(neighbor); // new path IS better, remove from closed to
        // re-process (inconsistent
        // // heuristics)
        // }

        // if (openMap.containsKey(neighbor)) { // the new node is in OPEN?
        // Node openNode = openMap.get(neighbor);
        // if (current_g_cost >= openNode.g) { // If the new path is not better, ignore
        // it
        // continue;
        // }
        // // If new path IS better, we must update it.
        // open.remove(openNode);
        // openMap.remove(openNode);
        // }

        // // If we are here, it's either a new node OR a node we found a better path to
        // neighbor.g = current_g_cost;
        // neighbor.h = calculateHeuristic(neighbor, goal);
        // neighbor.f = neighbor.g + neighbor.h;
        // neighbor.parent = current;

        // open.add(neighbor);
        // openMap.put(neighbor, neighbor);
        // }
        // }

        // return null;

        int rows = grid.length;
        int cols = grid[0].length;

        // a 2D array to track value of best g-score found so far for each cell
        double[][] bestG = new double[rows][cols];
        for (double[] row : bestG) {
            Arrays.fill(row, Double.MAX_VALUE);
        }

        PriorityQueue<Node> open = new PriorityQueue<>();

        start.g = 0;
        start.h = calculateHeuristic(start, goal);
        start.f = start.g + start.h;
        bestG[start.x][start.y] = 0;

        open.add(start);

        while (!open.isEmpty()) {
            Node current = open.poll();

            if (current.equals(goal)) {
                for (int r = 0; r < bestG.length; r++) {
                    System.out.println(Arrays.toString(bestG[r]));
                }
                return current;
            }

            // If we have found a shorter path to this node already, skip this one
            if (current.g > bestG[current.x][current.y]) {
                continue;
            }

            List<Node> neighbors = getNeighbors(current);

            for (Node neighbor : neighbors) {
                double newG = current.g + 1; // Assumption: cost is always 1

                if (newG < bestG[neighbor.x][neighbor.y]) {
                    bestG[neighbor.x][neighbor.y] = newG;

                    neighbor.g = newG;
                    neighbor.h = calculateHeuristic(neighbor, goal);
                    neighbor.f = neighbor.g + neighbor.h;
                    neighbor.parent = current;

                    open.add(neighbor);
                }
            }
        }

        return null;
    }

    // Heuristic function
    private static double calculateHeuristic(Node a, Node b) {
        int x1 = a.x, x2 = b.x;
        int y1 = a.y, y2 = b.y;
        double dist = Math.sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)); // euclidean
        return dist;
    }

    // Helper to get valid neighbors for a given node
    private static List<Node> getNeighbors(Node current) {
        List<Node> neighbors = new LinkedList<>();
        // find adjacent nodes (checking boundaries, obstacles, etc.)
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
    private static void reconstructPath(Node res) {
        Stack<Node> stack = new Stack<>();
        while (res != null) {
            stack.push(res);
            res = res.parent;
        }
        while (!stack.isEmpty()) {
            Node node = stack.pop();
            System.out.println("Mode : " + node.direction + " -> (" + node.x + "," + node.y + ")");
        }
    }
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