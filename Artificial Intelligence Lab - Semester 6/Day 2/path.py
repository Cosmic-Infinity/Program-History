#Find the no. of cells explored by the agent
#Output the path and length of the path


from collections import deque
import random

count = 0
def bfs(graph, start):
    rows = len(graph)
    cols = len(graph[0]) if rows > 0 else 0
    visited = set()
    queue = deque([start])
    visited.add(start)
    parent = {start: None}  # dictionary to track path
    global count
    
    while queue:
        node = queue.popleft()
        print("Visiting:", node)
        count += 1
        
        # Check if target
        if graph[node[0]][node[1]] == 999:
            # Reconstruct path
            path = []
            current = node
            while current is not None:
                path.append(current)
                current = parent[current]
            path.reverse()
            return path  # Return the path list
        
        # Directions: up, down, left, right
        directions = [(-1, 0), (1, 0), (0, -1), (0, 1)]
        random.shuffle(directions)  # Randomize exploration order
        for dr, dc in directions:
            nr, nc = node[0] + dr, node[1] + dc
            if 0 <= nr < rows and 0 <= nc < cols and (nr, nc) not in visited and graph[nr][nc] != 0:
                visited.add((nr, nc))
                queue.append((nr, nc))
                parent[(nr, nc)] = node  # Set parent
    
    #print("BFS complete")
    return None

def visualize_grid(graph, path):
    # Create a copy of the grid
    vis_grid = [row[:] for row in graph]
    # Mark path with '*'
    for r, c in path:
        if vis_grid[r][c] != 999:  # Don't overwrite target
            vis_grid[r][c] = '*'
    # Print the grid
    for row in vis_grid:
        print(' '.join(str(cell) for cell in row))

def main():
    # Example grid: 0=wall, 1=path, 999=target
    graph = [
        [1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1],
        [0, 1, 0, 1, 0, 1, 1, 0, 0, 1, 1],
        [1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1],
        [1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1],
        [1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1],
        [1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 1],
        [1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1],
        [1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1],
        [1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 999]
    ]
    result = bfs(graph, (0, 0))
    if result:
        print("Cells explored:", count)
        print("Path:", result)
        print("Number of cells in path:", len(result))
        print("\nVisualization:")
        visualize_grid(graph, result)
    else:
        print("Target not found/Path Blocked")

if __name__ == "__main__":
    main()