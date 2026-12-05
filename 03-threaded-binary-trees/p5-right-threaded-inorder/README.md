# P5: Right-Threaded Binary Tree (Insert + Inorder Traversal)

**Topic:** Threaded Binary Trees

## Problem Statement
Construct a right-threaded binary search tree by inserting keys one by one, and traverse it in inorder **without recursion and without a stack**, using only the threads.

## Concept
In an ordinary binary tree, every node without a right child stores NULL in its `right` pointer. In a right-threaded tree that pointer is reused as a **thread** pointing to the node's inorder successor. The `rthread` flag tells the two cases apart:
- `rthread = 1`: `right` is a thread to the inorder successor (NULL for the last node).
- `rthread = 0`: `right` is a normal right child.

## Algorithm
**Insert(key):**
1. Walk down from the root. Go left if `key < node`. Go right only if `rthread == 0`. If `rthread == 1`, stop: the new node belongs there. If the key already exists, ignore it.
2. If the new node becomes a **left child**, its right thread points to its parent (its inorder successor).
3. If the new node becomes a **right child**, it inherits the parent's old right thread, and the parent's `right` now points to the new node with `rthread = 0`.

**Inorder traversal:**
1. Start at the leftmost node of the tree.
2. Print the node. If `rthread == 1`, follow the thread to the successor. Otherwise move to the leftmost node of the right subtree.
3. Stop when the next pointer is NULL.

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
```

## Test Cases
| # | Number of nodes | Keys | Output | Tests | Result |
|---|-----------------|------|--------|-------|--------|
| 1 | 9 | `8 3 10 1 6 14 4 7 13` | 1 3 4 6 7 8 10 13 14 | General tree | Pass |
| 2 | 1 | `5` | 5 | Single node | Pass |
| 3 | 0 | (none) | Tree is empty | Empty tree | Pass |
| 4 | 5 | `1 2 3 4 5` | 1 2 3 4 5 | Right-skewed (real right children) | Pass |
| 5 | 5 | `5 4 3 2 1` | 1 2 3 4 5 | Left-skewed (mostly threads) | Pass |
| 6 | 6 | `5 3 5 8 3 9` | Duplicate key 5 ignored, Duplicate key 3 ignored, 3 5 8 9 | Duplicate keys | Pass |

## Complexity Analysis
- **Insert:** O(h) per key, where h is the height of the tree. This is O(log n) for a balanced tree and O(n) for a skewed tree.
- **Inorder traversal:** O(n) time. Each node is visited once, and each pointer is followed a constant number of times.
- **Extra space for traversal:** O(1). No recursion stack and no explicit stack, which is the main advantage of threading.
- **Total space:** O(n) for the nodes.