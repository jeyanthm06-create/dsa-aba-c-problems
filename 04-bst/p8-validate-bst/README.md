# P8: Validate a Binary Search Tree

**Topic:** Binary Search Trees (BST)

## Problem Statement
Read a binary tree (given in preorder, with `-1` marking a missing child) and check whether it is a valid binary search tree. If it is not, report the key that breaks the BST property.

## Concept
A tree is a valid BST if, for every node, all keys in its left subtree are smaller and all keys in its right subtree are larger.

A common mistake is to compare each node only with its parent. That misses cases like this:

```
      5
     / \
    1   6
       / \
      3   7
```

Here 3 is smaller than its parent 6, so a parent-only check passes. But 3 sits in the right subtree of 5, so it must be greater than 5. The tree is not a valid BST.

The correct check carries an allowed range `(lo, hi)` down the tree. Every node must satisfy `lo < key < hi`.

## Algorithm
1. Build the tree from the preorder input (`-1` means no child).
2. Call `isBST(root, -infinity, +infinity)`. The bounds are stored as `long long` so keys equal to `INT_MIN` or `INT_MAX` are handled correctly.
3. **isBST(node, lo, hi):**
   - If `node` is NULL, return valid.
   - If `node->data <= lo` or `node->data >= hi`, record the key and return invalid.
   - Check the left subtree with range `(lo, node->data)`.
   - Check the right subtree with range `(node->data, hi)`.
4. Equality is rejected, so duplicate keys make the tree invalid.
5. Print `Valid BST`, or the offending key.
6. Free the whole tree at the end.

## Compile and Run
```
gcc -Wall -o main.exe main.c
main.exe
```

## Sample Input / Output
```
Enter tree in preorder (-1 for no child): 5 1 -1 -1 6 3 -1 -1 7 -1 -1
Inorder: 1 5 3 6 7
Not a valid BST: key 3 violates the allowed range
```

## Test Cases
| # | Input (preorder) | Output | Tests | Result |
|---|------------------|--------|-------|--------|
| 1 | `8 3 1 -1 -1 6 4 -1 -1 7 -1 -1 10 -1 14 13 -1 -1 -1` | Inorder 1 3 4 6 7 8 10 13 14, Valid BST | Valid 9-node BST | Pass |
| 2 | `5 1 -1 -1 6 3 -1 -1 7 -1 -1` | Inorder 1 5 3 6 7, Not a valid BST: key 3 | Node valid against its parent but wrong against an ancestor | Pass |
| 3 | `2147483647 -1 -1` | Inorder 2147483647, Valid BST | Single node at INT_MAX | Pass |
| 4 | `-1` | Tree is empty | Empty tree | Pass |
| 5 | `10 15 -1 -1 -1` | Inorder 15 10, Not a valid BST: key 15 | Left child bigger than parent | Pass |
| 6 | `5 5 -1 -1 -1` | Inorder 5 5, Not a valid BST: key 5 | Duplicate key | Pass |

## Complexity Analysis
- **Time:** O(n), because each node is visited once.
- **Space:** O(h) for the recursion stack, where h is the height of the tree (O(n) in the worst case for a skewed tree), plus O(n) for the nodes.