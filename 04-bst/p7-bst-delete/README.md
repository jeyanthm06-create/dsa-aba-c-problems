# P7: Deletion in a Binary Search Tree

**Topic:** Binary Search Trees (BST)

## Problem Statement
Build a binary search tree from a list of keys, then delete a given list of keys one by one. After each deletion, print the inorder traversal to show the tree is still a valid BST. The program also reports which of the three deletion cases applied to each key.

## Concept
Deleting a node from a BST has three cases:
- **Case 1: leaf node.** Remove it directly.
- **Case 2: one child.** Replace the node with its only child.
- **Case 3: two children.** Replace the node's value with its inorder successor (the smallest key in the right subtree), then delete the successor from the right subtree.

Replacing with the inorder successor keeps the BST ordering intact, and an inorder traversal always stays sorted.

## Algorithm
1. Build the tree by inserting keys (duplicates are ignored with a message).
2. Print the inorder traversal.
3. For each key to delete, search for it. If it is not found, print `Key <k> not found` and continue.
4. Otherwise classify the node (leaf, one child, two children) and print the case.
5. **deleteNode(root, key):**
   - If `key < root->data`, recurse into the left subtree. If `key > root->data`, recurse into the right subtree.
   - If the key matches and `left == NULL`, free the node and return `right` (covers leaf and right-child-only).
   - If the key matches and `right == NULL`, free the node and return `left`.
   - If both children exist, find the inorder successor (leftmost node of the right subtree), copy its value into the node, and delete the successor from the right subtree.
6. Print the inorder traversal, or `Tree is empty` if the root became NULL.
7. Free the whole tree at the end.

## Compile and Run
```
gcc -Wall -o main.exe main.c
main.exe
```

## Sample Input / Output
```
Enter number of nodes: 7
Enter 7 keys: 50 30 70 20 40 60 80
Inorder: 20 30 40 50 60 70 80
Enter number of deletions: 4
Enter 4 keys to delete: 20 30 50 100
Deleting 20 (leaf)
Inorder: 30 40 50 60 70 80
Deleting 30 (one child)
Inorder: 40 50 60 70 80
Deleting 50 (two children)
Inorder: 40 60 70 80
Key 100 not found
```

## Test Cases
| # | Keys | Delete | Output | Tests | Result |
|---|------|--------|--------|-------|--------|
| 1 | `50 30 70 20 40 60 80` | 20 | leaf, Inorder 30 40 50 60 70 80 | Leaf node | Pass |
| 2 | same tree (after test 1) | 30 | one child, Inorder 40 50 60 70 80 | Node with only a right child | Pass |
| 3 | same tree (after test 2) | 50 | two children, Inorder 40 60 70 80 | Root with two children | Pass |
| 4 | same tree | 100 | Key 100 not found | Missing key | Pass |
| 5 | `5` | 5 | leaf, Tree is empty | Single node (tree becomes empty) | Pass |
| 6 | (0 nodes) | n/a | Tree is empty | Empty tree | Pass |
| 7 | `10 20 30` | 10 | one child, Inorder 20 30 | Root with only a right child | Pass |
| 8 | `10 20 30` (after test 7) | 30 | leaf, Inorder 20 | Leaf at the end of a chain | Pass |
| 9 | `50 30 70 60 65 80` | 50 | two children, Inorder 30 60 65 70 80 | Successor (60) has its own right child (65) | Pass |
| 10 | `5 3 5 8 3` | 3 | Duplicate key 5 ignored, Duplicate key 3 ignored, Inorder 3 5 8, then leaf, Inorder 5 8 | Duplicate keys ignored | Pass |

## Complexity Analysis
- **Insert, search and delete:** O(h) each, where h is the height of the tree. This is O(log n) for a balanced tree and O(n) in the worst case (skewed tree).
- **Inorder traversal:** O(n).
- **Space:** O(n) for the nodes, plus O(h) for the recursion stack.