#include <stdio.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c)
{
    stack[++top] = c;
}

char pop(void)
{
    return stack[top--];
}

int isMatching(char open, char close)
{
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

int main(void)
{
    char expr[MAX];
    int i, ok = 1;
    char c;

    printf("Enter expression: ");
    if (fgets(expr, sizeof(expr), stdin) == NULL)
        return 1;
    expr[strcspn(expr, "\n")] = '\0';

    for (i = 0; expr[i] != '\0'; i++)
    {
        c = expr[i];

        if (c == '(' || c == '[' || c == '{')
        {
            push(c);
        }
        else if (c == ')' || c == ']' || c == '}')
        {
            if (top == -1 || !isMatching(stack[top], c))
            {
                printf("Not balanced: unexpected '%c' at position %d\n", c, i + 1);
                ok = 0;
                break;
            }
            pop();
        }
    }

    if (ok && top != -1)
    {
        printf("Not balanced: '%c' is never closed\n", stack[top]);
        ok = 0;
    }

    if (ok)
        printf("Balanced\n");
    return 0;
}