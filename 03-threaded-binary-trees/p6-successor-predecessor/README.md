# P6: Inorder Successor and Predecessor in a Right-Threaded Tree

**Topic:** Threaded Binary Trees

## Problem Statement
Build a right-threaded binary search tree (as in P5), then for each query key, search the tree and print its inorder successor and inorder predecessor.

## Concept
The tree is only right-threaded, so the two directions are not symmetric:
- **Successor** is cheap. If `rthread == 1`, the thread is the successor (NULL for the largest key). Otherwise it is the leftmost node of the right subtree.
- **Predecessor** has no thread to follow. If the node has a left child, it is the rightmost node of the left subtree. If it has no left child, it is the last ancestor at which the search turned right.

## Algorithm
1. Build the tree by inserting keys (duplicates are ignored), as in P5.
2. **Search(key):** walk down from the root, going left if `key < node` and right otherwise. Record the last node at which the search moved right (`lastRight`). Stop at the key, or report not found if the path ends.
3. **Successor(node):** if `rthread == 1`, return `right` (the thread). Otherwise return the leftmost node of the right subtree.
4. **Predecessor(node):** if `left != NULL`, return the rightmost node of the left subtree. Otherwise return `lastRight`, which is NULL when the key is the smallest.
5. Print `none` when the successor or predecessor is NULL.

## Compile and Run
```
gcc -Wall -o main.exe main.c
main.exe
```

## Sample Input / Output
```
Enter number of nodes: 9
Enter 9 keys: 8 3 10 1 6 14 4 7 13
Inorder (using threads): 1 3 4 6 7 8 10 13 14
Enter number of queries: 5
Enter 5 keys to search: 6 1 14 8 5
Key 6: successor = 7, predecessor = 4
Key 1: successor = 3, predecessor = none
Key 14: successor = none, predecessor = 13
Key 8: successor = 10, predecessor = 7
Key 5 not found
```

## Test Cases
| # | Keys | Query | Output | Tests | Result |
|---|------|-------|--------|-------|--------|
| 1 | `8 3 10 1 6 14 4 7 13` | 6 | successor = 7, predecessor = 4 | Node with two children | Pass |
| 2 | same tree | 1 | successor = 3, predecessor = none | Smallest key | Pass |
| 3 | same tree | 14 | successor = none, predecessor = 13 | Largest key | Pass |
| 4 | same tree | 8 | successor = 10, predecessor = 7 | Root | Pass |
| 5 | same tree | 5 | Key 5 not found | Missing key | Pass |
| 6 | same tree | 10 | successor = 13, predecessor = 8 | Right child with a subtree | Pass |
| 7 | same tree | 13 | successor = 14, predecessor = 10 | Leaf with no left child (predecessor from lastRight) | Pass |
| 8 | same tree | 7 | successor = 8, predecessor = 6 | Threaded leaf | Pass |
| 9 | `5` | 5 | successor = none, predecessor = none | Single node | Pass |
| 10 | (0 nodes) | n/a | Tree is empty | Empty tree | Pass |
| 11 | `4 3 2 1` | 2 | successor = 3, predecessor = 1 | Left-skewed tree | Pass |
| 12 | `4 3 2 1` | 4 | successor = none, predecessor = 3 | Root of a left-skewed tree | Pass |

## Complexity Analysis
- **Search:** O(h), where h is the height of the tree.
- **Successor:** O(1) when the node is threaded, otherwise O(h).
- **Predecessor:** O(h).
- **Space:** O(n) for the nodes, and O(1) extra per query.