# P4: Expression Tree from Postfix

**Topic:** Trees and Tree Traversals

## Problem Statement
Given a postfix expression with single-digit operands and the operators `+ - * / ^`, construct the expression tree, display its inorder, preorder and postorder traversals, and evaluate the expression. This continues P1, which produces the postfix expression from an infix one.

## Algorithm
1. Scan the postfix expression left to right.
2. If the character is an **operand**, create a leaf node and push it onto a stack of node pointers.
3. If the character is an **operator**, pop two nodes (the first popped is the right child, the second is the left child). Create a node for the operator with these two children and push it back.
4. After the scan, the stack must hold exactly one node, which is the root. Otherwise the expression is invalid.
5. **Traversals:**
   - Inorder gives the infix form (with brackets).
   - Preorder gives the prefix form.
   - Postorder gives the original postfix form.
6. **Evaluate** recursively: a leaf returns its digit, and an operator node applies its operator to the values of its left and right subtrees. Division by zero and negative exponents are reported as errors.
7. Free the tree (children first, then the parent).

## Compile and Run
```
gcc -Wall -o main.exe main.c
main.exe
```

## Sample Input / Output
```
Enter postfix expression (single-digit operands): 53+82-*
Inorder (infix)     : ((5+3)*(8-2))
Preorder (prefix)   : *+53-82
Postorder (postfix) : 53+82-*
Value               : 48
```

## Test Cases
| # | Postfix input | Inorder | Preorder | Postorder | Value | Tests | Result |
|---|---------------|---------|----------|-----------|-------|-------|--------|
| 1 | `53+82-*` | ((5+3)*(8-2)) | *+53-82 | 53+82-* | 48 | General expression | Pass |
| 2 | `7` | 7 | 7 | 7 | 7 | Single operand | Pass |
| 3 | `23^4*` | ((2^3)*4) | *^234 | 23^4* | 32 | Power operator | Pass |
| 4 | `82/` | (8/2) | /82 | 82/ | 4 | Division | Pass |
| 5 | `53+*` | n/a | n/a | n/a | Invalid postfix expression | Operator missing an operand | Pass |
| 6 | `234*+5-` | ((2+(3*4))-5) | -+2*345 | 234*+5- | 9 | Deeper chain | Pass |
| 7 | `80/` | (8/0) | /80 | 80/ | Error: division by zero or negative exponent | Division by zero | Pass |

## Complexity Analysis
- **Time:** O(n). Building the tree, each traversal and the evaluation each visit every node once.
- **Space:** O(n) for the tree nodes and the construction stack, plus O(h) for the recursion stack (h = height of the tree).