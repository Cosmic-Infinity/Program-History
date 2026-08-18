import java.util.*;

public class Mains {

    private State depthLimitedSearch(State current, int depth, int limit) {
        // dfs with depth limit using discrete stack to avoid system stack overflow due
        // to recursion
        Stack<State> stack = new Stack<>();
        stack.push(current);
        while (!stack.isEmpty()) {
            State state = stack.pop();
            if (state.isGoal()) {
                return state;
            }
            if (state.depth < limit) {
                if (state.zeroRow > 0) {
                    // up possible
                    int board[][] = copy_array(state.board); // deep copy
                    board[state.zeroRow][state.zeroCol] = board[state.zeroRow - 1][state.zeroCol];
                    board[state.zeroRow - 1][state.zeroCol] = 0;
                    stack.push(new State(board, state.zeroRow - 1, state.zeroCol, state.depth + 1, "UP", state));
                }
                if (state.zeroRow < state.board.length - 1) {
                    // down possible
                    int board[][] = copy_array(state.board); // deep copy
                    board[state.zeroRow][state.zeroCol] = board[state.zeroRow + 1][state.zeroCol];
                    board[state.zeroRow + 1][state.zeroCol] = 0;
                    stack.push(new State(board, state.zeroRow + 1, state.zeroCol, state.depth + 1, "DOWN", state));
                }
                if (state.zeroCol > 0) {
                    // left possible
                    int board[][] = copy_array(state.board); // deep copy
                    board[state.zeroRow][state.zeroCol] = board[state.zeroRow][state.zeroCol - 1];
                    board[state.zeroRow][state.zeroCol - 1] = 0;
                    stack.push(new State(board, state.zeroRow, state.zeroCol - 1, state.depth + 1, "LEFT", state));
                }
                if (state.zeroCol < state.board[0].length - 1) {
                    // right possible
                    int board[][] = copy_array(state.board); // deep copy
                    board[state.zeroRow][state.zeroCol] = board[state.zeroRow][state.zeroCol + 1];
                    board[state.zeroRow][state.zeroCol + 1] = 0;
                    stack.push(new State(board, state.zeroRow, state.zeroCol + 1, state.depth + 1, "RIGHT", state));
                }
            }
        }
        return null;
    }

    private int[][] copy_array(int[][] original) {
        int[][] copy = new int[original.length][original[0].length];
        for (int i = 0; i < original.length; i++) {
            System.arraycopy(original[i], 0, copy[i], 0, original[i].length);
        }
        return copy;
    }

    public void solve(int[][] startBoard) {// iterative deepening controller
        int depthLimit = 0;

        State initilState = null;
        for (int i = 0; i < startBoard.length; i++) { // these loops find the position of the empty tile, once at start
            for (int j = 0; j < startBoard[i].length; j++) {
                if (startBoard[i][j] == 0) { // find the empty tile and initialize the initial state using that info
                    initilState = new State(startBoard, i, j, 0, "-", null);
                    break;
                }
            }
        }

        while (true) { // iterative deepening loop
            State result = depthLimitedSearch(initilState, 0, depthLimit); // for each depth, tree is reconstructed and
                                                                           // searched
            if (result != null) { // solution found
                System.out.println("Solution found at depth limit: " + depthLimit);
                Stack<String> path = new Stack<>(); // using stack to reverse the path
                State temp = result;
                while (temp != null) { // backtrack to get the path
                    path.push(temp.path);
                    temp = temp.parent;
                }
                while (!path.isEmpty()) {
                    System.out.println(path.pop());
                }
                return;
            } else {
                System.out.println("No solution found at depth limit: " + depthLimit);
            }
            depthLimit++;
        }
    }

    public static void main(String[] args) {
        int[][] startBoard = {
                { 1, 2, 3 },
                { 4, 0, 5 },
                { 6, 7, 8 }
        };
        Mains solver = new Mains();
        solver.solve(startBoard);
    }
}

class State {
    int[][] board;
    int zeroRow, zeroCol; // Position of the empty tile
    int depth;
    String path;
    State parent; // storing a reference to parent state to backtrack

    State(int[][] board, int zeroRow, int zeroCol, int depth, String path, State parent) {
        this.board = board;
        this.zeroRow = zeroRow;
        this.zeroCol = zeroCol;
        this.depth = depth;
        this.path = path;
        this.parent = parent;
    }

    boolean isGoal() {
        int count = 1;
        for (int i = 0; i < board.length; i++) {
            for (int j = 0; j < board[i].length; j++) {
                if (count == 9)
                    count = 0;
                if (board[i][j] != count) {
                    return false;
                }
                count++;
            }
        }
        return true;
    }
}