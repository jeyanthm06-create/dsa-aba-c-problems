# P3: Binary Tree Traversals (Recursive)

**Topic:** Trees and Tree Traversals

## Problem Statement
Construct a binary tree from user input and display its inorder, preorder and postorder traversals using recursion.

## Input Format
The tree is entered in **preorder**, with `-1` marking an empty (NULL) child.
Example: `1 2 4 -1 -1 5 -1 -1 3 -1 -1` builds the tree:
```
      1
     / \
    2   3
   / \
  4   5
```

## Algorithm
1. **Build:** read a value. If it is `-1`, return NULL. Otherwise create a node, then build its left subtree, then its right subtree recursively.
2. **Inorder:** traverse left subtree, visit root, traverse right subtree.
3. **Preorder:** visit root, traverse left subtree, traverse right subtree.
4. **Postorder:** traverse left subtree, traverse right subtree, visit root.
5. **Free:** release the left subtree, the right subtree, and then the root, to avoid memory leaks.

## Compile and Run
```
gcc -Wall -o main.exe main.c
main.exe
```

## Sample Input / Output
```
Enter nodes in preorder (-1 for no child): 1 2 4 -1 -1 5 -1 -1 3 -1 -1
Inorder   : 4 2 5 1 3
Preorder  : 1 2 4 5 3
Postorder : 4 5 2 3 1
```

## Test Cases
| # | Input | Inorder | Preorder | Postorder | Tests | Result |
|---|-------|---------|----------|-----------|-------|--------|
| 1 | `1 2 4 -1 -1 5 -1 -1 3 -1 -1` | 4 2 5 1 3 | 1 2 4 5 3 | 4 5 2 3 1 | General tree | Pass |
| 2 | `10 -1 -1` | 10 | 10 | 10 | Single node | Pass |
| 3 | `1 2 3 -1 -1 -1 -1` | 3 2 1 | 1 2 3 | 3 2 1 | Left-skewed tree | Pass |
| 4 | `-1` | Tree is empty | Tree is empty | Tree is empty | Empty tree | Pass |
| 5 | `1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1` | 4 2 5 1 6 3 7 | 1 2 4 5 3 6 7 | 4 5 2 6 7 3 1 | Complete tree, 7 nodes | Pass |

## Complexity Analysis
- **Time:** O(n). Each node is visited exactly once in every traversal.
- **Space:** O(h), where h is the height of the tree, for the recursion stack. This is O(log n) for a balanced tree and O(n) for a skewed tree. The tree itself takes O(n) space.