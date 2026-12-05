# P1: Infix to Postfix Conversion (Stack)

**Topic:** Stack and Queue Applications

## Problem Statement
Given an infix expression containing single-character operands (letters/digits), the operators `+ - * / ^`, and parentheses, convert it to its equivalent postfix expression using a stack.

## Algorithm
1. Scan the infix expression left to right.
2. If the character is an operand, append it to the output.
3. If it is `(`, push it onto the stack.
4. If it is `)`, pop operators to the output until `(` is found, then discard `(`.
5. If it is an operator, pop operators from the stack to the output while the stack top has higher precedence (or equal precedence, for left-associative operators), then push the current operator.
6. After the scan, pop all remaining operators to the output.

**Precedence:** `^` (3, right-associative) > `*` `/` (2) > `+` `-` (1)

## Compile and Run
```
gcc -Wall -o main.exe main.c
main.exe
```

## Sample Input / Output
```
Enter infix expression: a+b*(c^d-e)
Postfix: abcd^e-*+
```

## Test Cases
| # | Infix | Postfix | Tests | Result |
|---|-------|---------|-------|--------|
| 1 | `a+b*(c^d-e)` | `abcd^e-*+` | Mixed operators and parentheses | Pass |
| 2 | `a^b^c` | `abc^^` | Right-associativity of `^` | Pass |
| 3 | `(a+b)*c-d/e` | `ab+c*de/-` | Parentheses and precedence | Pass |
| 4 | `a-b-c` | `ab-c-` | Left-associativity | Pass |

## Complexity Analysis
- **Time:** O(n). Each character is scanned once and pushed/popped at most once.
- **Space:** O(n). The stack and the output string each hold up to n characters.