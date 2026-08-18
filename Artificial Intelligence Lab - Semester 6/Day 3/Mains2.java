//solve the water jug problem using BFS. Assume two jugs of capacity 3L and 4L respectively.

import java.util.*;

public class Mains2 {
    static boolean pathfound;

    public static void main(String[] args) {
        System.out.println("Assumeing water jugs of 3L, 4L");
        Scanner ob = new Scanner(System.in);
        System.out.println("Enter final state of Jug 1");
        int f1 = ob.nextInt();
        System.out.println("Enter final state of Jug 2");
        int f2 = ob.nextInt();
        ob.close();
        pathfound = false;
        bfs(f1, f2);
        if (!pathfound) {
            System.out.println("This final state is not possible");
        }
    }

    public static void bfs(int f1, int f2) {
        Queue<StateWJ> q = new LinkedList<>(); // bfs queue
        Set<StateWJ> visited = new HashSet<>(); // track visited
        q.offer(new StateWJ(0, 0, "", null)); // initial state

        while (!q.isEmpty()) {
            StateWJ current = q.poll();
            if (current.j1 == f1 && current.j2 == f2) {
                System.out
                        .println(
                                "Reached Final State: J1: " + current.j1 + ", J2: " + current.j2 + "\n\nPath Trace:");
                printPath(current);
                pathfound = true;
                break;
            }
            if (visited.contains(new StateWJ(current.j1, current.j2, "", null)))
                continue;
            else {
                // rules
                System.out.println(
                        "EXPLORED: Jug 1(3L) = " + current.j1 + " Jug 2(4L) = " + current.j2 + " via Rule: "
                                + current.rule);
                visited.add(new StateWJ(current.j1, current.j2, "", null));
                if (current.j1 < 3) {
                    q.offer(new StateWJ(3, current.j2, "Fill J1 to full", current));
                }
                if (current.j2 < 4) {
                    q.offer(new StateWJ(current.j1, 4, "Fill J2 to full", current));
                }
                if (current.j1 == 3) {
                    q.offer(new StateWJ(0, current.j2, "Empty J1 on ground", current));
                }
                if (current.j2 == 4) {
                    q.offer(new StateWJ(current.j1, 0, "Empty J2 on ground", current));
                }
                if (current.j1 > 0 && current.j2 < 4) {
                    int pourAmount = Math.min(current.j1, 4 - current.j2);
                    q.offer(new StateWJ(current.j1 - pourAmount, current.j2 + pourAmount, "Pour J1 into J2", current));
                }
                if (current.j1 < 3 && current.j2 > 0) {
                    int pourAmount = Math.min(current.j2, 3 - current.j1);
                    q.offer(new StateWJ(current.j1 + pourAmount, current.j2 - pourAmount, "Pour J2 into J1", current));
                }
            }
        }
        // System.out.println("This final state is not possible");
    }

    public static void printPath(StateWJ state) {
        if (state == null)
            return;
        printPath(state.parent);
        if (state.rule != "")
            System.out.println("Action: " + state.rule + " \t=> Result: J1: " + state.j1 + ", J2: " + state.j2);
    }
}

class StateWJ {
    int j1;
    int j2;
    String rule;
    StateWJ parent;

    StateWJ(int j1, int j2, String r, StateWJ p) {
        this.j1 = j1;
        this.j2 = j2;
        this.rule = r;
        this.parent = p;
    }

    public boolean equals(Object o) {
        if (this == o)
            return true;
        if (o == null || getClass() != o.getClass())
            return false;
        StateWJ state = (StateWJ) o;
        return j1 == state.j1 && j2 == state.j2;
    }

    public int hashCode() {
        return Objects.hash(j1, j2);
    }
}