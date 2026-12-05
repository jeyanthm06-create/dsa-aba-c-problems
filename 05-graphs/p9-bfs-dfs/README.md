# P9: BFS and DFS Traversal using an Adjacency List

**Topic:** Graphs and Traversals

## Problem Statement
Read an undirected graph, store it as an adjacency list, and print its Breadth First Search (BFS) and Depth First Search (DFS) traversals from a given start vertex. Vertices not reachable from the start vertex are reported.

## Concept
- **Adjacency list:** each vertex keeps a linked list of its neighbours. Neighbours are appended at the end, so they are visited in input order.
- **BFS** visits vertices level by level using a **queue**.
- **DFS** goes as deep as possible before backtracking, using **recursion** (the call stack).
- A `visited` array stops the traversals from revisiting vertices, which is what makes cycles safe.

## Algorithm
**BFS(start):**
1. Mark `start` visited and enqueue it.
2. While the queue is not empty: dequeue `u`, print it, and enqueue every unvisited neighbour of `u` after marking it visited.

**DFS(u):**
1. Mark `u` visited and print it.
2. For each neighbour of `u` in list order, if it is unvisited, call DFS on it.

**After both traversals:** any vertex still unvisited is not reachable from the start vertex and is printed.

## Compile and Run
```
gcc -Wall -o main.exe main.c
main.exe
```

## Sample Input / Output
```
Enter number of vertices (1 to 50): 6
Enter number of edges: 5
Enter 5 edges (u v), vertices are 0 to 5: 0 1 0 2 1 3 2 3 3 4
Enter start vertex: 0
Adjacency list:
0: 1 2
1: 0 3
2: 0 3
3: 1 2 4
4: 3
5:
BFS: 0 1 2 3 4
DFS: 0 1 3 2 4
Not reachable from 0: 5
```

## Test Cases
| # | Vertices | Edges | Start | Output | Tests | Result |
|---|----------|-------|-------|--------|-------|--------|
| 1 | 6 | `0 1 0 2 1 3 2 3 3 4` | 0 | BFS: 0 1 2 3 4, DFS: 0 1 3 2 4, Not reachable: 5 | General graph with an isolated vertex | Pass |
| 2 | 1 | (none) | 0 | BFS: 0, DFS: 0 | Single vertex | Pass |
| 3 | 4 | `0 1 1 2 2 3` | 3 | BFS: 3 2 1 0, DFS: 3 2 1 0 | Path graph, start at the far end | Pass |
| 4 | 5 | `0 1 0 2 0 3 0 4` | 0 | BFS: 0 1 2 3 4, DFS: 0 1 2 3 4 | Star graph | Pass |
| 5 | 4 | `0 1 1 2 2 0 2 3` | 1 | BFS: 1 0 2 3, DFS: 1 0 2 3 | Cycle (visited check) | Pass |
| 6 | 3 | `0 5` | 0 | Invalid edge 0 5 ignored, BFS: 0, DFS: 0, Not reachable from 0: 1 2 | Invalid edge ignored, disconnected graph | Pass |
| 7 | 3 | `0 5` | 9 | Invalid edge 0 5 ignored, Invalid start vertex | Invalid start vertex | Pass |

## Complexity Analysis
- **Time:** O(V + E) for both BFS and DFS. Each vertex is visited once and each adjacency list is scanned once.
- **Space:** O(V + E) for the adjacency list, plus O(V) for the visited array and the BFS queue. DFS uses O(V) recursion stack in the worst case.