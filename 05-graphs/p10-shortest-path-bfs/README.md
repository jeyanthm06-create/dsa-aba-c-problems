# P10: Shortest Path in an Unweighted Graph using BFS

**Topic:** Graphs and Traversals

## Problem Statement
Read an undirected, unweighted graph and a source and destination vertex. Using BFS, print the shortest distance from the source to every vertex, and print the shortest path from the source to the destination.

## Concept
- BFS explores the graph level by level, so the first time it reaches a vertex is along a path with the fewest edges. This holds only because every edge has the same cost.
- `dist[v]` stores the number of edges on a shortest path from the source. It starts at -1, which means both "not visited yet" and, if BFS never reaches the vertex, "unreachable".
- `parent[v]` stores the vertex BFS came from. Following the parent links back from the destination to the source gives the path.

## Algorithm
1. Set `dist[v] = -1` and `parent[v] = -1` for all vertices. Set `dist[src] = 0` and enqueue `src`.
2. While the queue is not empty: dequeue `u`. For each neighbour `w` of `u` with `dist[w] == -1`, set `dist[w] = dist[u] + 1` and `parent[w] = u`, then enqueue `w`.
3. Print `dist` for every vertex (`unreachable` if -1).
4. If `dist[dest] == -1`, print that there is no path. Otherwise print the path by following `parent` links back to the source (recursively, so it prints in forward order).

## Compile and Run
```
gcc -Wall -o main.exe main.c
main.exe
```

## Sample Input / Output
```
Enter number of vertices (1 to 50): 7
Enter number of edges: 7
Enter 7 edges (u v), vertices are 0 to 6: 0 1 0 2 1 3 2 3 3 4 4 5 1 4
Enter source vertex: 0
Enter destination vertex: 5
Distance from 0:
0: 0
1: 1
2: 1
3: 2
4: 2
5: 3
6: unreachable
Shortest path from 0 to 5: 0 -> 1 -> 4 -> 5 (length 3)
```

## Test Cases
| # | Vertices | Edges | Source | Destination | Output | Tests | Result |
|---|----------|-------|--------|-------------|--------|-------|--------|
| 1 | 7 | `0 1 0 2 1 3 2 3 3 4 4 5 1 4` | 0 | 5 | 0 -> 1 -> 4 -> 5 (length 3), vertex 6 unreachable | General graph | Pass |
| 2 | 1 | (none) | 0 | 0 | 0 (length 0) | Single vertex, source equals destination | Pass |
| 3 | 5 | `0 1 1 2 2 3 3 4` | 0 | 4 | 0 -> 1 -> 2 -> 3 -> 4 (length 4) | Path graph | Pass |
| 4 | 4 | `0 1 2 3` | 0 | 2 | No path from 0 to 2 | Disconnected graph | Pass |
| 5 | 4 | `0 1 1 2 2 3 3 0` | 0 | 2 | 0 -> 1 -> 2 (length 2) | Cycle, equal shortest paths | Pass |
| 6 | 3 | `0 5` | 0 | 2 | Invalid edge 0 5 ignored, No path from 0 to 2 | Invalid edge ignored | Pass |
| 7 | 3 | `0 1` | 9 | n/a | Invalid source vertex | Invalid source | Pass |

## Complexity Analysis
- **Time:** O(V + E). Each vertex is enqueued once and each adjacency list is scanned once.
- **Space:** O(V + E) for the adjacency list, plus O(V) for `dist`, `parent` and the queue. Printing the path uses an O(V) recursion stack in the worst case.