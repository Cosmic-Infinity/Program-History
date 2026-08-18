#A roomba is trying to reach from top left to bottom right of a grid.
# the grid has layout 1=path available, 0 = path blocked, 999 is the destination
# use bfs/dfs to find the path
#possible movement directions are restricted to up, down, left, right

from collections import deque

def bfs(graph, start):
    visited = set()
    queue = deque([start])
    rows = len(graph)
    cols = len(graph[0])
    while queue:
        node = queue.popleft() #grab a node from the queue
        if node not in visited: #when node hasn't been explored yet
            visited.add(node)
            print("Visiting:", node)
            if node[0] > 0: #check top
                if graph[node[0]-1][node[1]] == 1 or graph[node[0]-1][node[1]] == 999:
                    queue.append((node[0]-1, node[1]))
            if node[0] < rows - 1: #check bottom
                if graph[node[0]+1][node[1]] == 1 or graph[node[0]+1][node[1]] == 999:
                    queue.append((node[0]+1, node[1]))
            if node[1] > 0: #check left
                if graph[node[0]][node[1]-1] == 1 or graph[node[0]][node[1]-1] == 999:
                    queue.append((node[0], node[1]-1))
            if node[1] < cols - 1: #check right
                if graph[node[0]][node[1]+1] == 1 or graph[node[0]][node[1]+1] == 999:
                    queue.append((node[0], node[1]+1))
            if graph[node[0]][node[1]] == 999: #check target
                print("Found target at:", node)
                return node
    print("BFS complete")
    return visited

def main():
    # Example graph represented as adjacency list
    graph = [[1, 1, 0],
             [1, 1, 1],
             [1, 0, 1],
             [1, 1, 999]]
    bfs(graph, (0, 0)) #start at (0,0)

main()