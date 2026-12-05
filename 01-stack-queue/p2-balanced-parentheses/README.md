# P2: Balanced Parentheses Checker (Stack)

**Topic:** Stack and Queue Applications

## Problem Statement
Given an expression containing the brackets `()`, `[]` and `{}` along with other characters, check whether the brackets are balanced. Every opening bracket must be closed by the same type of bracket, in the correct order. Report the first error found.

## Algorithm
1. Scan the expression left to right, and ignore characters that are not brackets.
2. If the character is an opening bracket (`(`, `[`, `{`), push it onto the stack.
3. If the character is a closing bracket, check the stack:
   - If the stack is empty, or the top is not the matching opening bracket, report **Not balanced** and stop.
   - Otherwise, pop the top.
4. After the scan, if the stack is not empty, report **Not balanced** (an opening bracket was never closed).
5. If no error occurred and the stack is empty, report **Balanced**.

## Compile and Run
```
gcc -Wall -o main.exe main.c
main.exe
```

## Sample Input / Output
```
Enter expression: {[a+b]*(c-d)}
Balanced
```

## Test Cases
| # | Input | Output | Tests | Result |
|---|-------|--------|-------|--------|
| 1 | `{[a+b]*(c-d)}` | Balanced | Mixed brackets, nested | Pass |
| 2 | `((a+b)` | Not balanced: '(' is never closed | Unclosed opening bracket | Pass |
| 3 | `a+b)` | Not balanced: unexpected ')' at position 4 | Closing bracket with empty stack | Pass |
| 4 | `{[}]` | Not balanced: unexpected '}' at position 3 | Wrong nesting order | Pass |
| 5 | `[(a+b)*c]-{d}` | Balanced | Multiple bracket groups | Pass |

## Complexity Analysis
- **Time:** O(n). Each character is scanned once, and each bracket is pushed and popped at most once.
- **Space:** O(n). In the worst case (all opening brackets) the stack holds n characters.
